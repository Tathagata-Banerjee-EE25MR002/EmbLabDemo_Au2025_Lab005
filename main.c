#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED (1U << 1)   // PF1 (RED LED pin)

void SysTick_Init(void);
void SysTick_Delay500ms(void);

int main(void)
{
    // Enable clock for Port F (where the LEDs are)
    SYSCTL_RCGCGPIO_R |= (1U << 5);      // Enable Port F clock
    while ((SYSCTL_PRGPIO_R & (1U << 5)) == 0) {} // Wait until ready

    // Set PF1 (RED LED) as output
    GPIO_PORTF_DIR_R |= RED_LED;   // Make PF1 output
    GPIO_PORTF_DEN_R |= RED_LED;   // Enable PF1 digital function

    SysTick_Init();  // Setup SysTick timer

    while (1)
    {
        GPIO_PORTF_DATA_R ^= RED_LED; // Toggle RED LED
        SysTick_Delay500ms();         // Wait 500 ms
    }
}

void SysTick_Init(void)
{
    NVIC_ST_CTRL_R = 0;                // Disable SysTick
    NVIC_ST_RELOAD_R = 16000000/2 - 1; // 500 ms delay (16MHz clock / 2)
    NVIC_ST_CURRENT_R = 0;             // Clear current value
    NVIC_ST_CTRL_R = 0x5;              // Enable SysTick, system clock, no interrupts
}

void SysTick_Delay500ms(void)
{
    while ((NVIC_ST_CTRL_R & 0x10000) == 0) {
        // Wait until COUNT flag is set
    }
}
