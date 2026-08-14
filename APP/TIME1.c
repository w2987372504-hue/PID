#include "TIME1.h"
#include "stm8l15x.h"

/*******************************************************************************
** Function:  void TIM4_Init()
** Purpose:   Init TIMER4 to generate a 1ms periodic interrupt
**            (16MHz / 128 prescaler / 125 reload = 1kHz)
** Input:     None
** Output:    None
*******************************************************************************/
void TIM4_Init()
{
  disableInterrupts();                                             /* disable global interrupts */
  CLK_PeripheralClockConfig(CLK_Peripheral_TIM4, ENABLE);          /* enable TIM4 clock */
  TIM4_TimeBaseInit(TIM4_Prescaler_128, 125);                      /* 125kHz timer clock, ARR=125 -> 1ms tick */
  TIM4_ITConfig(TIM4_IT_Update, ENABLE);                           /* enable update interrupt */
  TIM4_Cmd(ENABLE);                                                /* start TIM4 */
  enableInterrupts();                                              /* enable global interrupts */
}
