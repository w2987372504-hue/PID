#include "key.h"
#include "delay.h"




void KEY4_IInit()
{
  GPIO_Init(GPIOD, GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7 , GPIO_Mode_In_PU_No_IT);     //初始化KEY4，设置为上拉电阻输入并且禁止中断模式
}


//按键识别
uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;		//定义变量，默认键码值为0
	
	if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_5) == 0)			//读PD5输入寄存器的状态，如果为0，则代表按键1按下
	{
		delay(20);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_5) == 0);	//等待按键松手
		delay(20);											//延时消抖
		KeyNum = 1;												//置键码为1
	}
	
	if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_6) == 0)			
	{
		delay(20);											
		while (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_6) == 0);	
		delay(20);											
		KeyNum = 2;												
	}
        if (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_7) == 0)			
	{
		delay(20);											
		while (GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_7) == 0);	
		delay(20);											
		KeyNum = 3;												
	}
	
	return KeyNum;			//返回键码值，如果没有按键按下，所有if都不成立，则键码为默认值0
        
}
