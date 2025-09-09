#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED_LED   (1U << 1)   // PF1
#define BLUE_LED  (1U << 2)   // PF2
#define SW1       (1U << 4)   // PF4 (Switch 1)

void SysTick_Init(void);
int SysTick_OneSecondElapsed(void);

int main(void)
{
    // Enable Port F clock
    SYSCTL_RCGCGPIO_R |= (1U << 5);
    while ((SYSCTL_PRGPIO_R & (1U << 5)) == 0) {} // Wait until ready

    // Set PF1 (RED) and PF2 (BLUE) as output
    GPIO_PORTF_DIR_R |= (RED_LED | BLUE_LED);
    GPIO_PORTF_DEN_R |= (RED_LED | BLUE_LED | SW1);

    // Make PF4 (SW1) input with pull-up
    GPIO_PORTF_DIR_R &= ~SW1;     // Input
    GPIO_PORTF_PUR_R |= SW1;      // Enable pull-up resistor

    SysTick_Init();  // Start SysTick timer

    while (1)
    {
        // --- Task 1: RED LED toggling every 1s ---
        if (SysTick_OneSecondElapsed())
        {
            GPIO_PORTF_DATA_R ^= RED_LED;  // Toggle RED LED
        }

        // --- Task 2: BLUE LED follows switch ---
        if ((GPIO_PORTF_DATA_R & SW1) == 0) // If SW1 pressed (active low)
        {
            GPIO_PORTF_DATA_R |= BLUE_LED;  // Turn ON BLUE LED
        }
        else
        {
            GPIO_PORTF_DATA_R &= ~BLUE_LED; // Turn OFF BLUE LED
        }
    }
}

void SysTick_Init(void)
{
    NVIC_ST_CTRL_R = 0;                  // Disable SysTick
    NVIC_ST_RELOAD_R = 16000000 - 1;     // 1 second (16 MHz clock)
    NVIC_ST_CURRENT_R = 0;               // Clear current
    NVIC_ST_CTRL_R = 0x5;                // Enable SysTick, use system clock, no interrupts
}

int SysTick_OneSecondElapsed(void)
{
    if (NVIC_ST_CTRL_R & 0x10000)  // Check COUNT flag
    {
        return 1;   // 1 second passed
    }
    return 0;
}
