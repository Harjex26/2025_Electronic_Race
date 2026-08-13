#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

/*
  * @brief  编码器定时器中断初始化
  * @param  无
  * @retval 无
	* @tips   无
*/
void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	TIM_InternalClockConfig(TIM2);//右
	TIM_InternalClockConfig(TIM3);//左
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructureL;
	TIM_TimeBaseInitStructureL.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructureL.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructureL.TIM_Period = 3000 - 1;
	TIM_TimeBaseInitStructureL.TIM_Prescaler = 7200 - 1;
	TIM_TimeBaseInitStructureL.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructureL);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructureR;
	TIM_TimeBaseInitStructureR.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructureR.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructureR.TIM_Period = 3000 - 1;
	TIM_TimeBaseInitStructureR.TIM_Prescaler = 7200 - 1;
	TIM_TimeBaseInitStructureR.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructureR);
	
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	TIM_ClearFlag(TIM3, TIM_FLAG_Update);
	
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure2;
	NVIC_InitStructure2.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure2.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure2.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure2.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure2);
	
	NVIC_InitTypeDef NVIC_InitStructure3;
	NVIC_InitStructure3.NVIC_IRQChannel = TIM3_IRQn;
	NVIC_InitStructure3.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure3.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure3.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure3);
	
	TIM_Cmd(TIM2, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
}

/*
  * @brief  TIM2中断函数
  * @param  无
  * @retval 无
	* @tips   中断函数，无需调用
*/
void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		//Encoder_SpeedR = Encoder_GetR();
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}

/*
  * @brief  TIM3中断函数
  * @param  无
  * @retval 无
	* @tips   中断函数，无需调用
*/
void TIM3_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
	{
		//Encoder_SpeedL = Encoder_GetL();
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	}
}

