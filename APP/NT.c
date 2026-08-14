#include "NT.h"
#include "stm8l15x.h"

// 共阳极数码管段码表（0~F）
// 共阳极：低电平点亮，所以段码是共阴极段码的取反
const uint8_t SegCode[16] = {
    0xC0,  // 0    (0x3F取反)
    0xF9,  // 1    (0x06取反)
    0xA4,  // 2    (0x5B取反)
    0xB0,  // 3    (0x4F取反)
    0x99,  // 4    (0x66取反)
    0x92,  // 5    (0x6D取反)
    0x82,  // 6    (0x7D取反)
    0xF8,  // 7    (0x07取反)
    0x80,  // 8    (0x7F取反)
    0x90,  // 9    (0x6F取反)
    0x88,  // A    (0x77取反)
    0x83,  // B    (0x7C取反)
    0xC6,  // C    (0x39取反)
    0xA1,  // D    (0x5E取反)
    0x86,  // E    (0x79取反)
    0x8E   // F    (0x71取反)
};

// 带小数点的共阳极段码表
const uint8_t SegCodeWithDot[16] = {
    0x40,  // 0.   (0xC0 & 0x7F，小数点低电平点亮)
    0x79,  // 1.   (0xF9 & 0x7F)
    0x24,  // 2.   (0xA4 & 0x7F)
    0x30,  // 3.   (0xB0 & 0x7F)
    0x19,  // 4.   (0x99 & 0x7F)
    0x12,  // 5.   (0x92 & 0x7F)
    0x02,  // 6.   (0x82 & 0x7F)
    0x78,  // 7.   (0xF8 & 0x7F)
    0x00,  // 8.   (0x80 & 0x7F)
    0x10,  // 9.   (0x90 & 0x7F)
    0x08,  // A.   (0x88 & 0x7F)
    0x03,  // B.   (0x83 & 0x7F)
    0x46,  // C.   (0xC6 & 0x7F)
    0x21,  // D.   (0xA1 & 0x7F)
    0x06,  // E.   (0x86 & 0x7F)
    0x0E   // F.   (0x8E & 0x7F)
};

#define COM1  GPIO_Pin_0  // 第1位数码管
#define COM2  GPIO_Pin_1  // 第2位数码管
#define COM3  GPIO_Pin_2  // 第3位数码管
#define COM4  GPIO_Pin_3  // 第4位数码管
#define COM_ALL (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3)

// 段选引脚定义（PB0~PB7）
#define SEG_A  GPIO_Pin_0
#define SEG_B  GPIO_Pin_1
#define SEG_C  GPIO_Pin_2
#define SEG_D  GPIO_Pin_3
#define SEG_E  GPIO_Pin_4
#define SEG_F  GPIO_Pin_5
#define SEG_G  GPIO_Pin_6
#define SEG_DP GPIO_Pin_7  // 小数点
#define SEG_ALL (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | \
                 GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7)

uint8_t DisplayBuffer[4] = {0, 0, 0, 0};
uint8_t DisplayDot[4] = {0, 0, 0, 0};  // 小数点控制：1=点亮，0=熄灭

void Seg_Init(void)
{
    // 【共阳极修改】位选：高电平选中，初始为低电平（关闭所有位选）
    GPIO_Init(GPIOD, COM_ALL, GPIO_Mode_Out_PP_Low_Fast);
    
    // 【共阳极修改】段选：低电平点亮，初始为高电平（所有段熄灭）
    GPIO_Init(GPIOB, SEG_ALL, GPIO_Mode_Out_PP_High_Fast);
    
    // 【共阳极修改】初始状态：所有位选关闭（低电平），所有段熄灭（高电平）
    GPIOD->ODR &= ~COM_ALL;  // PD0~PD3 置低（关闭所有位选）
    GPIOB->ODR |= SEG_ALL;   // PB0~PB7 置高（熄灭所有段）
}

/**
 * @brief 在指定位置显示数字（共阳极版本，支持小数点）
 * @param num 要显示的数字（0~15，对应0~F）
 * @param pos 位置（0~3，对应4个数码管）
 * @param dot 小数点控制（0=熄灭，1=点亮）
 */
void Seg_DisplayAt(unsigned char num, unsigned char pos, unsigned char dot)
{
    unsigned char segCode;
    
    // 参数检查
    if (num > 15 || pos > 3) return;
    
    // 1. 关闭所有位选（消隐，防止重影）- 【共阳极修改】置低电平关闭
    GPIOD->ODR &= ~COM_ALL;  // PD0~PD3 全部置低（关闭所有位选）
    
    // 2. 选择段码（根据是否需要小数点）
    if (dot)
        segCode = SegCodeWithDot[num];  // 带小数点
    else
        segCode = SegCode[num];          // 不带小数点
    
    // 3. 设置段码到 PB0~PB7
    // 【共阳极修改】段码已经是低电平点亮，直接输出
    GPIOB->ODR = (GPIOB->ODR & 0xFF00) | segCode;  // 清除低8位，保留高8位
    
    // 4. 打开对应的位选 - 【共阳极修改】高电平选中
    // 将对应位置高（1），其他位保持低（0）
    GPIOD->ODR |= (1 << pos);  // 例如 pos=0: 置位bit0，选中COM1
}

void Show(unsigned char num, unsigned char pos, unsigned char dot) //显示多位数据
{
  Seg_DisplayAt(num,pos,dot);
  delay(1);
  GPIOB->ODR=0xFF;
}

/*
// ========== 以下是动态扫描相关函数（共阳极修改） ==========

// 添加扫描变量
static uint8_t CurrentScanPos = 0;

// 定时器中断服务函数（例如TIM4中断，1ms）
#pragma vector = TIM4_UIF_vector
__interrupt void TIM4_UIF_IRQHandler(void)
{
    // 【共阳极修改】关闭所有位选（置低电平）
    GPIOD->ODR &= ~COM_ALL;
    
    // 显示当前位置
    Seg_DisplayAt(DisplayBuffer[CurrentScanPos], CurrentScanPos, DisplayDot[CurrentScanPos]);
    
    // 更新扫描位置
    CurrentScanPos++;
    if(CurrentScanPos >= 4) CurrentScanPos = 0;
    
    TIM4_ClearITPendingBit(TIM4_IT_Update);
}

// 初始化定时器
void Timer_Init(void)
{
    TIM4_TimeBaseInit(TIM4_Prescaler_128, 125);  // 约1ms @ 16MHz
    TIM4_ITConfig(TIM4_IT_Update, ENABLE);
    TIM4_Cmd(ENABLE);
    enableInterrupts();
}

// 显示4位数字（带小数点控制）
void Seg_DisplayNumber(uint16_t number, uint8_t dotPos)
{
    DisplayBuffer[0] = number / 1000 % 10;
    DisplayBuffer[1] = number / 100 % 10;
    DisplayBuffer[2] = number / 10 % 10;
    DisplayBuffer[3] = number % 10;
    
    // 设置小数点位置
    for(uint8_t i = 0; i < 4; i++) {
        DisplayDot[i] = (i == dotPos) ? 1 : 0;
    }
}

// 显示自定义内容
void Seg_DisplayCustom(uint8_t *data, uint8_t *dot)
{
    for(uint8_t i = 0; i < 4; i++) {
        if(data[i] <= 15) {
            DisplayBuffer[i] = data[i];
            DisplayDot[i] = dot[i];
        }
    }
}

// 清空显示
void Seg_Clear(void)
{
    for(uint8_t i = 0; i < 4; i++) {
        DisplayBuffer[i] = 0;
        DisplayDot[i] = 0;
    }
}
*/