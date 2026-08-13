#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

void Init_All(void)
{
	Timer_Init();
	ADCx_Init();
	PWM_Init();
	MyI2C_Init();
	USART1_Config();
	BEEP_AND_LED_Init();
	Key_Init();
	OLED_Init();
	Encoder_Init();
	Motor_Init();
	MPU6050_Init();
	Ultrasound_Init();
	Track_GPIO_Init();
}
