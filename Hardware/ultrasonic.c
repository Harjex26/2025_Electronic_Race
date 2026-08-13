#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

uint16_t Cnt;
uint16_t OverCnt;
void Ultrasound_Init(){
		
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//trig
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;//echo
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM4);
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 60000 - 1;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;		//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);

}
float Test_Distance(){
	GPIO_SetBits(GPIOA,GPIO_Pin_2);
	Delay_us(20);
	GPIO_ResetBits(GPIOA,GPIO_Pin_2);
	while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==RESET){
		Final_Track_Error =  Get_Track_Error();
		if (flag_into_roll != 3)
			go_into_roll(num_follow);
			if (flag_into_roll == 0)
			count_black = count_of_black(num_follow);
			ready_to_stop(num_follow);
	};
	TIM_Cmd(TIM4, ENABLE);
	while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_3)==SET){
		Final_Track_Error =  Get_Track_Error();
		if (flag_into_roll != 3)
			go_into_roll(num_follow);
		if (flag_into_roll == 0)
		count_black = count_of_black(num_follow);
		ready_to_stop(num_follow);
	};
	TIM_Cmd(TIM4, DISABLE);
	Cnt=TIM_GetCounter(TIM4);
	float distance=(Cnt*1.0/10*0.34)/2;
	TIM4->CNT=0;
	//Delay_ms(100);
	return distance;
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      ³¬Éù²¨Í£³µ
//  @return     void
//  @since      v1.1
//  Sample usage:   void Ultrasound_stop();
//-------------------------------------------------------------------------------------------------------------------
int get_distance = 100, last_distance = 100, end_distance = 100;
uint8_t flag_ultra_stop = 0 ,flag_buzzer_start = 0 ,flag_sound = 0;

void Ultrasound_stop()
{
		last_distance = get_distance ;
		get_distance = (int)Test_Distance();
		end_distance = (int)((last_distance + get_distance)/2); 
	
		if (end_distance < 75)
		{
				
				flag_buzzer_start=1;
				if (end_distance <= 17)
				{
					if(mode==1 && end_distance < 10) {stop_moving_stop();flag_sound = 1;}
					else  flag_sound = 0;
					
					if(mode==2)
					{
						isAvoid523=1;
						TIM_Cmd(TIM1, ENABLE);
						
						Motor_SetSpeedL(-3000);
						Motor_SetSpeedR(2000);
						Delay_ms(140);
					//	Motor_SetSpeedL(3000);
					//	Motor_SetSpeedR(3000);
					//	Delay_ms(140);
						Motor_SetSpeedL(3000);
						Motor_SetSpeedR(3000);
							Delay_ms(640);
							
						BEEP_AND_LED_On();
						Motor_SetSpeedL(3000);
						Motor_SetSpeedR(-2000);
						Delay_ms(320);
						
						Motor_SetSpeedL(3000);
						Motor_SetSpeedR(3000);
						Delay_ms(350);
						
						Motor_SetSpeedL(3500);
						Motor_SetSpeedR(3000);
						Delay_ms(300);
						
						Motor_SetSpeedL(-200);
						Motor_SetSpeedR(3000);
						Delay_ms(300);
					}
	//				Motor_SetSpeedL(-2000);
	//					Motor_SetSpeedR(1500);
					isAvoid523=0;
							
				  //Ultrasound_stop_flag=0;
					Final_Track_Error = 0;
						//flag_ultra_stop = 1;
				}
		}
		else 
		{
			
				flag_buzzer_start=0;
			  flag_ultra_stop = 0;
				TIM_Cmd(TIM1, ENABLE);
		}
		
}






