#ifndef __ULTRASONIC_H
#define	__ULTRASONIC_H
#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"


extern int end_distance;
extern uint8_t flag_buzzer_start;
extern uint8_t flag_ultra_stop;
extern uint8_t Ultrasound_stop_flag;
extern uint8_t flag_sound;
	
void Ultrasound_Init(void);
float Test_Distance(void);
void Ultrasound_stop(void);

#endif /* __ADC_H */

