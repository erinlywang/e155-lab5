
// main.h
// Erin Wang
// eringwang@hmc.edu
// 10/6/25

#ifndef MAIN_H
#define MAIN_H

#include "STM32L432KC.h"
#include <stm32l432xx.h>

///////////////////////////////////////////////////////////////////////////////
// Custom defines
///////////////////////////////////////////////////////////////////////////////

#define LED_PIN PA5
#define BUTTON_PIN PA4
#define DELAY_TIM TIM2
void configureInterrupt(int pin);

void EXTI1_ALead(int pin1, int pin2, int counter);
void EXTI2_BLead(int pin1, int pin2, int counter);
void computeVelocity(int counter);

#endif // MAIN_H
