#include "LED.h"




void LED_Init(void)
{
  GPIO_Init(GPIOC , GPIO_Pin_7 , GPIO_Mode_Out_PP_Low_Fast);  //初始化LED总的控制引脚
  GPIO_Init(GPIOB , GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5
            |GPIO_Pin_6|GPIO_Pin_7, GPIO_Mode_Out_PP_Low_Fast);
  
  GPIO_WriteBit(GPIOC , GPIO_Pin_7 ,RESET);//上电默认关灯
  GPIO_Write(GPIOB,0xFF);
  
}
/**
  * 函    数：LED1开启
  * 参    数：无
  * 返 回 值：无      总的控制引脚    C7
  */
void LED_ALL_ON(void)
{
	GPIO_WriteBit(GPIOC , GPIO_Pin_7 ,SET);  //设置  C7为高，所有led有电
}

void LED_ALL_OFF(void)
{
	GPIO_WriteBit(GPIOC , GPIO_Pin_7 ,RESET);//设置PC7输出低电平 ，使LED总灭  
}



//其余灯输出低电平亮，输出高电平灭
void LED_OPEN_ON(void)//灯open
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_0 ,RESET);
}
void LED_OPEN_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_0 ,SET);
}


void LED_SHUT_ON(void)//灯SHUT
{

	GPIO_WriteBit(GPIOB , GPIO_Pin_1 ,RESET);
}
void LED_SHUT_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_1 ,SET);
}

void LED_RUSA_ON(void)//灯RUSA
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_2 ,RESET);
}
void LED_RUSA_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_2 ,SET);
}

void LED_OPEN1_ON(void)//灯OPEN1
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_3 ,RESET);
}
void LED_OPEN1_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_3 ,SET);
}
void LED_STOP_ON(void)//灯STOP
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_4 ,RESET);
}
void LED_STOP_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_4 ,SET);
}
void LED_SHUT1_ON(void)//灯SHUT1
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_5 ,RESET);
}
void LED_SHUT1_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_5 ,SET);
}
void LED_AUTO_ON(void)//灯AUTO
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_6 ,RESET);
}
void LED_AUTO_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_6 ,SET);
}
void LED_MANU_ON(void)//灯MANU
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_7 ,RESET);
}
void LED_MANU_OFF(void)
{
	GPIO_WriteBit(GPIOB , GPIO_Pin_7 ,SET);
}