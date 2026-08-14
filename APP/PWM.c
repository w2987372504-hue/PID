#include "stm8l15x.h"
#include "delay.h"




void PWM_Init()
{
  
  CLK_SYSCLKDivConfig(CLK_SYSCLKDiv_1);
  CLK_PeripheralClockConfig(CLK_Peripheral_TIM1 , ENABLE);
  TIM1_TimeBaseInit(15 , TIM1_CounterMode_Up , 99 , 0);
  
  GPIO_Init(GPIOD , GPIO_Pin_4 , GPIO_Mode_Out_PP_High_Fast);
  
  TIM1_OC2Init(TIM1_OCMode_PWM2 ,          
               TIM1_OutputState_Enable ,   
               TIM1_OutputNState_Disable , 
               100,                       
               TIM1_OCPolarity_Low ,       
               TIM1_OCNPolarity_Low ,      
               TIM1_OCIdleState_Set ,      
               TIM1_OCNIdleState_Reset
               );
  
  TIM1_CCxCmd(TIM1_Channel_2 , ENABLE);    
  TIM1_CtrlPWMOutputs(ENABLE);             
  TIM1_Cmd(ENABLE);                        
}



void Zkb(uint16_t x)
{
  TIM1_SetCompare2(x);
  
}






