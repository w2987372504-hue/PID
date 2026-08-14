#include "Adcw.h"

void Adcw_Init()
{
CLK_PeripheralClockConfig(CLK_Peripheral_ADC1, ENABLE);

GPIO_Init(GPIOA , GPIO_Pin_4 , GPIO_Mode_In_FL_No_IT);

ADC_Init(ADC1,ADC_ConversionMode_Continuous,ADC_Resolution_12Bit,ADC_Prescaler_2);
ADC_SamplingTimeConfig(ADC1, ADC_Group_SlowChannels, ADC_SamplingTime_48Cycles);

ADC_ChannelCmd(ADC1,ADC_Channel_2,ENABLE);                                                       

ADC_Cmd(ADC1,ENABLE);
ADC_SoftwareStartConv(ADC1);
}

uint16_t AdcwGetValue()
{
    uint16_t i, z = 0;
    for(i = 0; i < 16; i++)
    {
        ADC_SoftwareStartConv(ADC1);
        while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
        ADC_ClearFlag(ADC1, ADC_FLAG_EOC);
        z += ADC_GetConversionValue(ADC1);
    }
    z /= 16;
    return z;
}













