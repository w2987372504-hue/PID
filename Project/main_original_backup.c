/* ============================================================
 * 原始 main.c 备份（2026-08-14 修改前的版本，仅存档对照用）
 * 当前生效的是 main.c，本文件不参与编译
 * ============================================================ */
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

uint16_t Count,Flag,i,k;
void main()
{
  float Target,Actaul,Out;
  float Kp=0.2,Ki=0,Kd=0;
  float Error0,Error1,ErrorInt;
  uint16_t g,s,b;
  float ADValue;
  CLK_SYSCLKDivConfig(CLK_SYSCLKDiv_1);
  GPIO_Init(GPIOC , GPIO_Pin_0, GPIO_Mode_Out_PP_High_Fast);
  GPIO_Init(GPIOC , GPIO_Pin_1, GPIO_Mode_Out_PP_High_Fast);
  Seg_Init();
  TIM4_Init();
  Adcw_Init();
  while(1)
  {
    Target=90;
    if(Flag==1)
    {
      ADValue=AdcwGetValue();
        Actaul=(float)(ADValue/4095*360);
        Error1=Error0;
        Error0=Target-Actaul;
        if(Ki!=0.0)
        {
          ErrorInt+=Error0;
        }
        else
        {
          ErrorInt+=0;
        }
        if(Error0<=3 && Error0>=-3)
        {
          Out=0;
        }
       else
       {
        Out=Kp*Error0+Ki*ErrorInt+Kd*(Error0-Error1);
       }


        if(Out>0)
        {
          if(i==2)
          {
          GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,SET);
          delay(10);
          }
          GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,RESET);
          i=1;
        }

        else if(Out<0)
        {
          if(i==1)
          {
          GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,SET);
          delay(10);
          }
          GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,RESET);
          i=2;
        }
        else
        {
          GPIO_WriteBit(GPIOC , GPIO_Pin_0 ,SET);
          GPIO_WriteBit(GPIOC , GPIO_Pin_1 ,SET);
        }
        Flag=0;
    }
    g=(int)(Actaul)%10;
    s=(int)(Actaul/10)%10;
    b=(int)(Actaul)/100;
    Show(b,1,0);
    Show(s,2,0);
    Show(g,3,0);
    Show(8,0,1);
  }
}


INTERRUPT_HANDLER(TIM4_UPD_OVF_TRG_IRQHandler, 25)
{
    if (TIM4_GetFlagStatus(TIM4_FLAG_Update) == SET)
    {
        Count++;

        if(Count>=50)
        {
          Count=0;

          Flag=1;
        }

        TIM4_ClearITPendingBit(TIM4_IT_Update);
    }
}
