#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

/*
  * @brief  PWM初始化
  * @param  无
  * @retval 无
	* @tips   无
*/
void PWM_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM1);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 10000 - 1;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;		//PSC//5ms
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;		//CCR
	TIM_OC1Init(TIM1, &TIM_OCInitStructure);
	TIM_OC4Init(TIM1, &TIM_OCInitStructure);
	
	TIM_ClearFlag(TIM1, TIM_FLAG_Update);
	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM1, ENABLE);
	TIM_CtrlPWMOutputs(TIM1, ENABLE);
}

/*
  * @brief  PWM设置定时器1的占空比
  * @param  占空比数值
  * @retval 无
	* @tips   无
*/
void PWM_SetCompare1(uint16_t Compare)
{
	TIM_SetCompare1(TIM1, Compare);
}

/*
  * @brief  PWM设置定时器2的占空比
  * @param  占空比数值
  * @retval 无
	* @tips   无
*/
void PWM_SetCompare4(uint16_t Compare)
{
	TIM_SetCompare4(TIM1, Compare);
}

int16_t Last_Track_Error=0;
float Speed_OUTL=00,Speed_OUTR=00,Error_Out=0;

int16_t W_Speed=0;

int PID_Target_SpeedL=70;
int PID_Target_SpeedR=70;
Incremental_Pid_Parameter I_V_Speed_PIDL = {110,310, 0 , 0 , 0};//PI-L
Incremental_Pid_Parameter I_V_Speed_PIDR = {110,310, 0 , 0 , 0};//PI-R
Positional_Error_Pid_Parameter P_Error2_PID = {120,20,20,0};//Double-PD    

uint8_t isAvoid523=0;
void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		if(isAvoid523!=1)
		{
			Encoder_SpeedL=Encoder_GetL();
			Encoder_SpeedR=Encoder_GetR();
			
			Speed_OUTL=Incremental_Pid(&I_V_Speed_PIDL,PID_Target_SpeedL,Encoder_SpeedL);
			Speed_OUTR=Incremental_Pid(&I_V_Speed_PIDR,PID_Target_SpeedR,Encoder_SpeedR);
			
			/*if(Speed_OUTL>50) Speed_OUTL=50;
			else if(Speed_OUTL<-50) Speed_OUTL=-50;
			if(Speed_OUTR>50) Speed_OUTR=50;
			else if(Speed_OUTR<-50) Speed_OUTR=-50;*/
			
			Last_Track_Error = Final_Track_Error;
			
			
			//W_Speed=Get_Stable_Gyroz(W_Speed);
			
			Error_Out=Final_Track_Error*(P_Error2_PID.Kp)+
							Final_Track_Error*abs(Final_Track_Error)*(P_Error2_PID.Kp2)+
							(Final_Track_Error-Last_Track_Error)*(P_Error2_PID.Kd)+
							W_Speed*(P_Error2_PID.GKd);
			
			/*if(Error_Out>40) Error_Out=40;
			else if(Error_Out<-40) Error_Out=-40;*/
			
			SpeedL=Speed_OUTL+Error_Out;
			SpeedR=Speed_OUTR-Error_Out;
			
			if(SpeedL>6500) SpeedL=6500;
			else if(SpeedL<-6500) SpeedL=-6500;
			if(SpeedR>6500) SpeedR=6500;
			else if(SpeedR<-6500) SpeedR=-6500;
			Motor_SetSpeedL(SpeedL);
		  Motor_SetSpeedR(SpeedR);
		}
		/*else 
		{
			do{
			SpeedL=0;
			SpeedR=0;
			TIM_Cmd(TIM1, DISABLE);
			}
			while(1);
			
		}*/
		
		
		
		
		static int i=0;
		i++;
		
    if(end_distance<45&&((5*i)%(int)end_distance==0)&&flag_buzzer_start==1)
    {    
        BEEP_AND_LED_On();
    
    }
    else{
        BEEP_AND_LED_Off();
    }
		if(i>=2555555) i=0;
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
