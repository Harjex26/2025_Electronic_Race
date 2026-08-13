#ifndef __TIMER_H
#define __TIMER_H
extern u16 msHcCount;

void Timer_Init(void);
void TIM2_Int_Init(void);
void TIM3_IRQHandler(void);
void TIM4_Int_Init(void);
void TIM4_IRQHandler(void);
#endif
