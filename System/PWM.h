#ifndef __PWM_H
#define __PWM_H

extern uint8_t isAvoid523;
extern int PID_Target_SpeedL;
extern int PID_Target_SpeedR;
extern int16_t SpeedL,SpeedR;
extern int16_t Encoder_SpeedL,Encoder_SpeedR;
void PWM_Init(void);
void PWM_SetCompare1(uint16_t Compare);
void PWM_SetCompare4(uint16_t Compare);

#endif
