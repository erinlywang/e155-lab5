/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************

-------------------------- END-OF-HEADER -----------------------------

File    : main.c
Purpose : Generic application start

*/

#include <stdio.h>
#include <stm32l432xx.h>
#include "main.h"

#define PPR 408;

int counter;

/*********************************************************************
*
*       main()
*
*  Function description
*   Application entry point.
*/


int main(void) {
  // Enable PA1 as input for A
    gpioEnable(GPIO_PORT_A);
    pinMode(1, GPIO_INPUT);
    GPIOA->PUPDR |= _VAL2FLD(GPIO_PUPDR_PUPD1, 0b10); // Set PA1 as pull-down

    // Enable PA2 as input for B
    gpioEnable(GPIO_PORT_A);
    pinMode(2, GPIO_INPUT);
    GPIOA->PUPDR |= _VAL2FLD(GPIO_PUPDR_PUPD2, 0b10); // Set PA2 as pull-down

    // Initialize timer
    RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;
    initTIM(DELAY_TIM);

    // TODO
    // 1. Enable SYSCFG clock domain in RCC
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // 2. Configure EXTICR for the input GPIO pins
    SYSCFG->EXTICR[1] |= _VAL2FLD(SYSCFG_EXTICR1_EXTI1, 0b000); // Select PA1
    SYSCFG->EXTICR[1] |= _VAL2FLD(SYSCFG_EXTICR1_EXTI2, 0b000); // Select PA2

    // Enable interrupts globally
    __enable_irq();

    configureInterrupt(1); // Configure interrupt for rising and falling edge of GPIOA PA1 pin
    
    configureInterrupt(2); // Configure interrupt for rising and falling edge of GPIOA PA2 pin
   
    // 4. Turn on EXTI interrupt in NVIC_ISER
    NVIC->ISER[0] |= (1 << EXTI1_IRQn);
    NVIC->ISER[0] |= (1 << EXTI2_IRQn);

    while(1){ 
        delay_millis(TIM2, 1000);
        computeVelocity(counter);
        counter = 0;       
    }

}

// EXTI1 Triggers on the rising and falling edge of quadrature encoder signal A
// At the interrupt, if A and B are equal (moving CCW) then the counter decreases
// if A and B are not equal (moving CW) then the counter increases
void EXTI1_IRQHandler(void) {
    // Check if PA1 was what triggered our interrupt
    if (EXTI->PR1 & (1 << gpioPinOffset(1))) {
        // If so, clear the interrupt (NB: Write 1 to reset.)
        EXTI->PR1 |= (1 << gpioPinOffset(1));
        
        // Check A: 0, B: 0 or A: 1, B: 1 --> CCW
        if (digitalRead(1) == digitalRead(2)) counter--;

        // Check A: 1, B: 0 or A: 0, B: 1 --> CW
        else counter++;


    }
}

// EXTI2 Triggers on the rising and falling edge of quadrature encoder signal B
// At the interrupt, if A and B are equal (moving CW) then the counter increases
// if A and B are not equal (moving CCW) then the counter decreases
void EXTI2_IRQHandler(void) {
    // Check if PA2 was what triggered our interrupt
    if (EXTI->PR1 & (1 << gpioPinOffset(2))) {
        // If so, clear the interrupt (NB: Write 1 to reset.)
        EXTI->PR1 |= (1 << gpioPinOffset(2));
        
        // Check A: 0, B: 0 or A: 1, B: 1 --> CW
        if (digitalRead(1) == digitalRead(2)) counter++;

        // Check A: 1, B: 0 or A: 0, B: 1 --> CCW
        else counter--;

    }
}

void configureInterrupt(int pin) {
    // TODO: Configure interrupt for falling edge of GPIO pin for button
    // 1. Configure mask bit
    EXTI->IMR1 |= (1 << gpioPinOffset(pin)); // Configure the mask bit
    // 2. Enable rising edge trigger
    EXTI->RTSR1 |= (1 << gpioPinOffset(pin));// Disable rising edge trigger
    // 3. Enable falling edge trigger
    EXTI->FTSR1 |= (1 << gpioPinOffset(pin));// Enable falling edge trigger
}

void computeVelocity(int counter) {
    printf("Counter = %d\n", counter);
    float pps = counter/4.0;
    float rps = pps/PPR;

    printf("Velocity = %f\n", rps);
}
/*************************** End of file ****************************/



