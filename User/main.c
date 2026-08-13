#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

int16_t SpeedL,SpeedR;
int16_t Encoder_SpeedL,Encoder_SpeedR;
int16_t Pause_CountL=1102;
int16_t Pause_CountR=0;//×ó£º-571£¬ÓÒ£º521      // ×ó£º2601 ÓÒ£º3874   // ×ó£º3877  ÓÒ£º2947 // ×ó £º7690 ÓÒ£º6880
uint8_t keynum=0;
uint8_t mode=0;
uint8_t Ultrasound_stop_flag=1;

int main()
{
	
		Key_Init();
		while(1)
		{
			keynum=Key_GetNum();
			if(keynum==1)
			{
					mode=1;
				break;
			}
			else if(keynum==2)
			{
					mode=2;
				break;
			}
		}		
		Init_All();
		count_black = 0;
		while(1)
		{
			//BEEP_AND_LED_Off();
			Final_Track_Error =  Get_Track_Error();
			if (flag_into_roll != 3)
			go_into_roll(num_follow);
			if (flag_into_roll == 2 && num_follow[3] && (!num_follow[6]) && (!num_follow[5]) && (!num_follow[4]) && (!num_follow[2]) && (!num_follow[1]) && (!num_follow[0]))
			flag_into_roll = 3;
			if (flag_into_roll == 0)
			count_black = count_of_black(num_follow);
			/*Pause_CountL+=Encoder_SpeedL;
			OLED_ShowSignedNum(2,1,Pause_CountL,8);
			Pause_CountR+=Encoder_SpeedR;
			OLED_ShowSignedNum(3,1,Pause_CountR,8);*/
			ready_to_stop(num_follow);
			//if (!flag_into_roll)
			if (flag_will_stop && (!flag_ultra_stop)) break;
			Ultrasound_stop();
			if (flag_into_roll == 0)
			count_black = count_of_black(num_follow);
			//if(Ultrasound_stop_flag==1) Ultrasound_stop();
			OLED_ShowNum(1,1,end_distance,5);
			OLED_ShowSignedNum(2,1,count_black,6);
			OLED_ShowSignedNum(3,1,Encoder_SpeedL,4);
			OLED_ShowSignedNum(4,1,Encoder_SpeedR,4);
			if (flag_into_roll == 0)
			count_black = count_of_black(num_follow);
//			Motor_SetSpeedL(SpeedL);
//			Motor_SetSpeedR(SpeedR);
			
//			Delay_ms(100);
//			BEEP_AND_LED_Off();
//			Delay_ms(100);

			
		/*Avoid();*/
		}
}
