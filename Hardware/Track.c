/************************************************************************************

注意：虚线停车部分需要加上占空比归零






**************************************************************************************/

#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

#define L3  GPIO_Pin_12
#define L2  GPIO_Pin_13
#define L1  GPIO_Pin_14
#define M   GPIO_Pin_15
#define R1  GPIO_Pin_15
#define R2  GPIO_Pin_14
#define R3  GPIO_Pin_13

int i, j, k;								//循环必要
int flag_into_roll = 0;			//标志入环
uint8_t flag_will_stop = 0; //标志虚线
int count_black = 0;
//-------------------------------------------------------------------------------------------------------------------
//  @brief     循迹模块初始化
//  @return     void
//  @since      v1.1
//  Sample usage:   void Track_GPIO_Init();
//-------------------------------------------------------------------------------------------------------------------
void Track_GPIO_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
	RCC_LSEConfig(RCC_LSE_OFF);
	
	GPIO_InitTypeDef GPIO_InitStructure_track_B;
	GPIO_InitStructure_track_B.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStructure_track_B.GPIO_Pin = L3|L2|L1|M;
	GPIO_InitStructure_track_B.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure_track_B);
	
	GPIO_InitTypeDef GPIO_InitStructure_track_C;
	GPIO_InitStructure_track_C.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStructure_track_C.GPIO_Pin = R1|R2|R3;
	GPIO_InitStructure_track_C.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure_track_C);
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief     检测光电管的I/O口的值
//  @return     void
//  @since      v1.1
//  Sample usage:   
//-------------------------------------------------------------------------------------------------------------------
int L3_S, L25_S, L2_S, L15_S, L1_S, L05_S, M_S, R05_S, R1_S, R15_S, R2_S, R25_S, R3_S; //初始化所有真灯，假灯
int num_follow[7] = { 0 };

void get_io_number(int *arr)
{
	L3_S = GPIO_ReadInputDataBit(GPIOB, L3);	arr[0] = L3_S;							       //真灯检测
	L2_S = GPIO_ReadInputDataBit(GPIOB, L2);	arr[1] = L2_S;
	L1_S = GPIO_ReadInputDataBit(GPIOB, L1);	arr[2] = L1_S;
	M_S = GPIO_ReadInputDataBit(GPIOB, M);	  arr[3] = M_S;
	R1_S = GPIO_ReadInputDataBit(GPIOC, R1);	arr[4] = R1_S;
	R2_S = GPIO_ReadInputDataBit(GPIOC, R2);	arr[5] = R2_S;
	R3_S = GPIO_ReadInputDataBit(GPIOC, R3);	arr[6] = R3_S;
	
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief     获取对应误差
//  @return     int
//  @since      v1.1
//  Sample usage:   Final_Track_Error =  Get_Track_Error();
//-------------------------------------------------------------------------------------------------------------------
int Final_Track_Error=0;  // 喂给误差环的值 
int weight[13] = { -32, -20 , -15 , -12 , -8 , -5 , 0 , 5 , 8 , 12 , 15 , 20 , 32 };//{0,0,0,0,0,0,0};
int Get_Track_Error(void)
{
	get_io_number(num_follow);
	if (L3_S && L2_S && (!L1_S) && (!M_S) && (!R1_S) && (!R2_S) && (!R3_S))  L25_S = 1; else L25_S = 0;//假灯检测
	if ((!L3_S) && L2_S && L1_S && (!M_S) && (!R1_S) && (!R2_S) && (!R3_S))  L15_S = 1; else L15_S = 0;
	if ((!L3_S) && (!L2_S) && L1_S && M_S && (!R1_S) && (!R2_S) && (!R3_S))  L05_S = 1; else L05_S = 0;
	if ((!L3_S) && (!L2_S) && (!L1_S) && M_S && R1_S && (!R2_S) && (!R3_S))  R05_S = 1; else R05_S = 0;
	if ((!L3_S) && (!L2_S) && (!L1_S) && (!M_S) && R1_S && R2_S && (!R3_S))  R15_S = 1; else R15_S = 0;
	if ((!L3_S) && (!L2_S) && (!L1_S) && (!M_S) && (!R1_S) && R2_S && R3_S)  R25_S = 1; else R25_S = 0;

	//if (flag_into_roll) return 20;  

	Final_Track_Error = L3_S* weight[0]
									+L25_S* weight[1]
									+L2_S * weight[2]
									+L15_S* weight[3]
									+L1_S * weight[4]
									+L05_S* weight[5]
									+ M_S * weight[6]
									+R05_S* weight[7]
									+R1_S * weight[8]
									+R15_S* weight[9]
									+R2_S * weight[10]
									+R25_S* weight[11]
									+R3_S * weight[12]
									;
									
	return Final_Track_Error;
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief     统计黑块数
//  @return     int
//  @since      v1.1
//  Sample usage:   num_black =  int count_of_black(num_follow);
//-------------------------------------------------------------------------------------------------------------------
int num_black = 0 ,cnt_light = 0,cnt_dark = 0;
uint8_t flag_find_black = 0 , flag_may_be_find_contin_light = 0;
int count_of_black(int* arr)
{
	if (flag_find_black == 0 )		//没有识别到黑块 && 为非虚线，避免虚线进行干扰
	{
		cnt_dark = 0;
		
		for (i = 0; i < 7; i++)		//
		{	
			if (arr[i])	cnt_dark++;
		}

		for (i = 0; i < 7; i++)		//
		{	
			if (cnt_dark >= 3 || (arr[2] && arr[3] && arr[4]) || (arr[1] && arr[2] && arr[3]) || (arr[3] && arr[4] && arr[5]) || (arr[0] && arr[1] && arr[2]) || (arr[4] && arr[5] && arr[6]))	
			{
				flag_find_black = 1;
				BEEP_AND_LED_On();
				break;
			}
			else {flag_find_black = 0;}
		}
	}

	if (flag_find_black == 1)		//识别到黑块，等待变为正常循迹（具体要有多少亮灯，还需要具体分析）
	{
		cnt_light = 0;
		for (i = 0; i < 7; i++)
		{
			if (arr[i] == 1)  cnt_light++;
			if (cnt_light < 3 && i == 6)
			{
				num_black++;
				flag_find_black = 0;
				BEEP_AND_LED_On();
			}
		} 
	}
	return	num_black;
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief     进入“派型”环岛
//  @return     void
//  @since      v1.1
//  Sample usage:   go_into_roll(num_follow);
//-------------------------------------------------------------------------------------------------------------------
uint8_t flag_into_2 = 0,cnt_523 = 0;

void go_into_roll(int* arr)
{
	if ((!arr[0]) && (!arr[1]) && (arr[2] || arr[3] || arr[4]) && (!arr[5]) && arr[6] && flag_sound == 0)	
	{
		flag_into_roll = 1;	//0号与中间的寻到
		Delay_ms(20);
		PID_Target_SpeedR=0;
		Final_Track_Error = 25;
		Delay_ms(220);			//250   220
		PID_Target_SpeedR = 60;
		cnt_523 ++;
		if (cnt_523 >=2 ) flag_into_roll = 2;
		//flag_into_2 = 1;

	}
	if ((!arr[0]) && (!arr[1]) && (arr[2] || arr[3]) && (!arr[4]) && (arr[5]) && (!arr[6]))
	{
		flag_into_roll = 1;	//0号与中间的寻到
		Delay_ms(20);
		PID_Target_SpeedR=0;
		Final_Track_Error = 25;
		Delay_ms(220);			//250   220
		PID_Target_SpeedR = 60;
		cnt_523 ++;
		if (cnt_523 >=2 ) flag_into_roll = 2;
		//flag_into_2 = 1;

	}
//	if ((!arr[0]) && (!arr[1]) && (arr[2] || arr[3]) && (!arr[4]) && arr[5] && (!arr[6]))	
//	{
//		flag_into_roll = 1;	//1号与中间的寻到
//		PID_Target_SpeedR=0;
//		Final_Track_Error = 25;
//		Delay_ms(250);
//		//flag_into_2 = 1;

//	}
	
//	if ((!arr[0]) && (!arr[1]) && (!arr[2]) && (!arr[3])&& arr[4] && (arr[5]) && arr[6])	
//	{
//		flag_into_roll = 1;	//0号与中间的寻到
//		PID_Target_SpeedR=0;
//		
//		//flag_into_2 = 1;

//	}
//	
//	if (flag_into_2 == 1 && (!arr[0]) && (!arr[1]) && (!arr[2]) && (!arr[3]) && (!arr[4]) && arr[5] && arr[6])
//	{
//		flag_into_roll = 1;	//1号与中间的寻到
//		PID_Target_SpeedR=0;
//		flag_into_2 = 0;
//	}
//	if (flag_into_2 == 1 && (!arr[0]) && ((arr[1]) || (arr[2])) && (!arr[3]) && (!arr[4]) && (arr[5] || arr[6]))
//	{
//		flag_into_roll = 1;	//1号与中间的寻到
//		PID_Target_SpeedR=0;
//		flag_into_2 = 0;
//	}
	
	if (flag_into_roll == 1 && flag_into_roll == 2)
	{
		if ((!arr[0]) && (!arr[1]) && ((!arr[2]) && (arr[3])) && (!arr[4]) && (!arr[5]) && (!arr[6]))
		{
			flag_into_roll = 2;
		}
	}
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief     虚线停车
//  @return     void
//  @since      v1.1
//  Sample usage:   ready_to_stop(num_follow);
//-------------------------------------------------------------------------------------------------------------------
int cnt_xuxian = 0;

void ready_to_stop(int* arr)
{
	cnt_xuxian = 0;

		if (((arr[0]) || (arr[1])|| (arr[2])) && (arr[3] || arr[4]) && ((arr[5]) || arr[6]) && (flag_into_roll == 3))
		{
			flag_will_stop = 1;
		}
		else  flag_will_stop = 0;

	if (flag_will_stop)
	{
			Delay_ms(10);
		while(1)
			stop_moving_stop();
	}
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief     避障
//  @return     void
//  @since      v1.1
//  Sample usage:   
//-------------------------------------------------------------------------------------------------------------------
int16_t Encoder_Counter=0;
uint8_t Follow_Line_Contonue_Flag=0;
void Avoid(void)
{
	
	/*while(Delay_ms(50)!=1)
	{
		PID_Target_SpeedL=0;
		PID_Target_SpeedR=30;
	}
	while(Delay_ms(1000)!=1)
	{
		PID_Target_SpeedL=40;
		PID_Target_SpeedR=40;
	}
	while(Delay_ms(50)!=1)
	{
		PID_Target_SpeedL=30;
		PID_Target_SpeedR=0;
	}*/
//	PID_Target_SpeedL=0;
//	PID_Target_SpeedR=50;
	
	/*static int16_t encoL,encoR;
	while(!(encoL<-571&&encoR>521))
	{	
		encoL+=Encoder_SpeedL;
		encoR+=Encoder_SpeedR;
		Motor_SetSpeedL(-5000);
		Motor_SetSpeedR(5000);
	}
	
//	PID_Target_SpeedL=40;
//	PID_Target_SpeedR=40;

	while(!(encoL>2601&&encoR>3874))
	{
		encoL+=Encoder_SpeedL;
		encoR+=Encoder_SpeedR;
		Motor_SetSpeedL(4000);
		Motor_SetSpeedR(4000);
	}
	
//	PID_Target_SpeedL=50;
//	PID_Target_SpeedR=0;

	while(!(encoL>3877&&encoR>2947))
	{
		encoL+=Encoder_SpeedL;
		encoR+=Encoder_SpeedR;
		Motor_SetSpeedL(5000);
		Motor_SetSpeedR(0);
	}
	
	while(!(encoL>7690&&encoR>6880))
	{
		encoL+=Encoder_SpeedL;
		encoR+=Encoder_SpeedR;
		Motor_SetSpeedL(4000);
		Motor_SetSpeedR(4000);
	}*/
	Motor_SetSpeedL(-3000);
	Motor_SetSpeedR(2000);
	Delay_ms(140);
//	Motor_SetSpeedL(3000);
//	Motor_SetSpeedR(3000);
//	Delay_ms(140);
	Motor_SetSpeedL(3000);
	Motor_SetSpeedR(3000);
		Delay_ms(140);
		
	BEEP_AND_LED_On();
	Motor_SetSpeedL(3000);
	Motor_SetSpeedR(-2000);
	Delay_ms(600);
//	Motor_SetSpeedL(5000);
//	Motor_SetSpeedR(5000);
//	Delay_ms(640);
	isAvoid523=0;
	/*if(Encoder_Counter < 800)
	{
		PID_Target_SpeedL=20;
		PID_Target_SpeedR=30;
		Encoder_Counter+=Encoder_SpeedL;
	}
	else 
	{
		PID_Target_SpeedL=30;
		PID_Target_SpeedR=20;
	}
	if(arr[0]||arr[1]||arr[2]||arr[3]||arr[4]||arr[5]||arr[6]) Follow_Line_Contonue_Flag=1;
	else Follow_Line_Contonue_Flag=0;
	if(Encoder_Counter > 250 && Follow_Line_Contonue_Flag==1)
	{
		PID_Target_SpeedL=40;
		PID_Target_SpeedR=40;
	}*/
}
