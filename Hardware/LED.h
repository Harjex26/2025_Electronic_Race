#ifndef	__LED_H
#define	__LED_H

#include "stm32f10x.h"                  // Device header

#define GPIO_PROT		GPIOB
#define LED_GPIO_PIN1	  GPIO_Pin_3
#define LED_GPIO_PIN2	  GPIO_Pin_4
#define BEEP_GPIO_PIN	  GPIO_Pin_0

void BEEP_AND_LED_Init(void);
void BEEP_AND_LED_Toggle(void);
void BEEP_AND_LED_On(void);
void BEEP_AND_LED_Off(void);

#endif
