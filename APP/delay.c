#include "delay.h"

/**
 * delay(ms): software-loop delay, calibrated for a 16 MHz system clock.
 *
 * Verified with the IAR STM8 compiler (default optimization):
 *   - inner loop: DECW + TNZW + JRNE = 3 cycles per iteration
 *   - outer loop overhead: ~7 cycles per iteration
 *   -> 3 * 5330 + 7 = 15997 cycles per "ms" unit
 *   -> 15997 / 16 MHz = 0.9998 ms
 *
 * Accuracy depends on the 16 MHz clock (CLK_SYSCLKDiv_1, set in main)
 * and on the compiler's code generation.
 */
void delay(unsigned int ms)
{
  unsigned int x, y;
  for(x = ms; x > 0; x--)           /* outer loop: ms iterations */
    for(y = 5330; y > 0; y--);      /* inner loop: calibrated for 1 ms */
}
