#include "stm8l15x.h"
#include "delay.h"
#include <stdio.h>
#include <string.h>
#include "LED.h"
#include "KEY.h"
#include "USART1.h"
#include "TIME1.h"
#include "NT.h"
#include "ADCw.h"
#include "PWM.h"

/* ================== 控制参数 ================== */
#define TARGET       150.0f    /* 目标角度(度)                        */
#define CTRL_MS      20       /* 控制周期(ms)                        */
#define OUT_LIMIT    20       /* 输出上限(ms)，=周期=满速            */
#define DEADBAND     0.3f     /* 死区(度)：误差小于它则停机           */
#define I_SEP        3.0f     /* 积分分离阈值(度)。≈1/Kp=2.5°取整加余量：
                                  P项在误差<2.5°时输出<1ms推不动电机，积分才上岗；
                                  误差大时不积分，防积分饱和。改Kp要跟着改      */
#define KI_LIMIT     70.0f    /* 积分限幅，防饱和。按 Ki×KI_LIMIT≈OUT_LIMIT 配对
                                  （现 Ki=0.05 → 最大贡献3.5ms≈17%占空，蠕动平缓；
                                   若接近目标后推不动，加到200=10ms=50%）      */
#define BRAKE_MS     10       /* 换向刹车(ms)，防H桥直通             */

/* 注意：以下参数是按"16MHz + 20ms采样周期"标定的。
 * 若改时钟/控制周期，积分≈除、微分≈乘（见PID_代码讲解.md FAQ） */
float Kp = 0.4f;   /* 比例：越大反应越猛，太大震荡 */
float Ki = 0.05f;  /* 积分：消除静差（采样变快8倍，从0.3÷8） */
float Kd = 3.0f;   /* 微分：抑制过冲（采样变快8倍，从0.5×4） */

/* ============ 全局变量（中断与主循环共享，须volatile） ============ */
typedef enum { STOP, FWD, REV } Dir_t;   /* 电机方向类型 */

volatile Dir_t   DirNow;     /* 当前实际方向（引脚状态依据） */
volatile Dir_t   DirWant;    /* 目标方向（PID算出，待执行）  */
volatile uint8_t BrakeCnt;   /* 换向刹车倒计时(ms)           */
volatile uint8_t TonMs;      /* 本周期剩余通电时间(ms)       */
volatile float   Actaul;     /* 当前角度(度)，供显示         */

static void MotorOutput(Dir_t d);
static void PidControl(void);

/* ================== 主循环：只显示角度，控制全在中断里 ================== */
void main()
{
  CLK_SYSCLKDivConfig(CLK_SYSCLKDiv_1);   /* 系统时钟：HSI 16MHz，不分频 */
  GPIO_Init(GPIOC , GPIO_Pin_0, GPIO_Mode_Out_PP_High_Fast);
  GPIO_Init(GPIOC , GPIO_Pin_1, GPIO_Mode_Out_PP_High_Fast);
  Seg_Init();
  TIM4_Init();
  Adcw_Init();

  while(1)
  {
    /* 关中断快照，防止读到被中断改写一半的float */
    float a;
    int b,s,g,f;
    disableInterrupts();
    a = Actaul;
    enableInterrupts();

    /* 显示 XXX.X 度 */
    b = (int)a/100;        /* 百位   */
    s = (int)a/10%10;      /* 十位   */
    g = (int)a%10;         /* 个位   */
    f = (int)(a*10)%10;    /* 十分位 */
    Show(b,0,0);
    Show(s,1,0);
    Show(g,2,1);           /* 个位带小数点 */
    Show(f,3,0);
  }
}

/* 方向→引脚：FWD=PC0高PC1低，REV相反，STOP=两脚都高(刹车) */
static void MotorOutput(Dir_t d)
{
  if (d == FWD)
  {
    GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,SET);
    GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,RESET);
  }
  else if (d == REV)
  {
    GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,RESET);
    GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,SET);
  }
  else
  {
    GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,SET);
    GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,SET);
  }
}

/* 每20ms一次：采样 → PID → 映射为"方向 + 通电时间" */
static void PidControl(void)
{
  static float IntSum = 0.0f;    /* 积分项            */
  static float Actaul1 = 0.0f;   /* 上次角度，供D项   */
  float Error, Out;
  uint16_t ADValue;

  /* 1. 采样换算角度（先转float再除，避免整数除法丢精度） */
  ADValue = AdcwGetValue();
  Actaul  = (float)ADValue/4095.0f*360.0f;

  Error = TARGET - Actaul;

  /* 2. 死区：误差足够小就停机并清积分，防抖动 */
  if (Error > -DEADBAND && Error < DEADBAND)
  {
    IntSum = 0.0f;
    DirWant = STOP;
    TonMs = 0;
    if (DirNow != STOP)
    {
      DirNow = STOP;
      MotorOutput(STOP);
    }
    Actaul1 = Actaul;
    return;
  }

  /* 3. 积分分离 + 限幅（抗饱和） */
  if (Error > -I_SEP && Error < I_SEP)
  {
    IntSum += Error;
    if (IntSum >  KI_LIMIT) IntSum =  KI_LIMIT;
    if (IntSum < -KI_LIMIT) IntSum = -KI_LIMIT;
  }

  /* 4. PID公式：D用测量值微分（目标跳变无冲击） */
  Out = Kp*Error + Ki*IntSum + Kd*(Actaul1 - Actaul);

  /* 5. 输出限幅 */
  if (Out >  OUT_LIMIT) Out =  OUT_LIMIT;
  if (Out < -OUT_LIMIT) Out = -OUT_LIMIT;

  /* 6. 映射为 方向+通电时间；|Out|<1ms视为停（脉冲太短推不动电机） */
  if (Out > 1.0f)
  {
    DirWant = FWD;
    TonMs = (uint8_t)Out;
  }
  else if (Out < -1.0f)
  {
    DirWant = REV;
    TonMs = (uint8_t)(-Out);
  }
  else
  {
    DirWant = STOP;
    TonMs = 0;
    if (DirNow != STOP)
    {
      DirNow = STOP;
      MotorOutput(STOP);
    }
  }

  /* 7. 正反转互换先刹车（非阻塞倒计时），防H桥直通 */
  {
    Dir_t dn = DirNow;
    if (DirWant != dn && dn != STOP)
    {
      GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,SET);
      GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,SET);
      BrakeCnt = BRAKE_MS;
    }
    else
    {
      Dir_t dw = DirWant;
      DirNow = dw;
      MotorOutput(dw);
    }
  }

  Actaul1 = Actaul;
}

/* TIM4 1ms中断：①刹车倒计时 → ②软PWM断电 → ③满20ms算PID */
INTERRUPT_HANDLER(TIM4_UPD_OVF_TRG_IRQHandler, 25)
{
  static uint16_t Tick = 0;

  if (TIM4_GetFlagStatus(TIM4_FLAG_Update) == SET)
  {
    TIM4_ClearITPendingBit(TIM4_IT_Update);

    /* ① 换向刹车倒计时：到0才输出目标方向 */
    if (BrakeCnt > 0)
    {
      BrakeCnt--;
      if (BrakeCnt == 0)
      {
        Dir_t d = DirWant;
        DirNow = d;
        MotorOutput(d);
      }
    }
    /* ② 软PWM：通电时间到0就断电 */
    else if (DirNow != STOP)
    {
      if (TonMs > 0)
      {
        TonMs--;
        if (TonMs == 0)
        {
          DirNow = STOP;
          MotorOutput(STOP);
        }
      }
      else  /* 安全保护：TonMs为0禁止持续通电 */
      {
        DirNow = STOP;
        MotorOutput(STOP);
      }
    }

    /* ③ 每满CTRL_MS算一次PID，采样周期固定 */
    if (++Tick >= CTRL_MS)
    {
      Tick = 0;
      PidControl();
    }
  }
}
