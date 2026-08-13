#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

/*
  * @brief  电机初始化
  * @param  无
  * @retval 无
	* @tips   无
*/
void Motor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructureA;
	GPIO_InitStructureA.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructureA.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructureA.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructureA);
	
	GPIO_InitTypeDef GPIO_InitStructureB;
	GPIO_InitStructureB.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructureB.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_InitStructureB  .GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructureB);
	
	PWM_Init();
}

/*
  * @brief  设置左轮占空比
  * @param  占空比数值
  * @retval 无
	* @tips   范围-100~100
*/
void Motor_SetSpeedR(int16_t Speed)
{
	if(Speed>=0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_5);
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);
		PWM_SetCompare1(Speed);
	}
	else
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_4);
		GPIO_ResetBits(GPIOA, GPIO_Pin_5);
		PWM_SetCompare1(-Speed);
	}
}

/*
  * @brief  设置右轮占空比
  * @param  占空比数值
  * @retval 无
	* @tips   范围-100~100
*/
void Motor_SetSpeedL(int16_t Speed)
{
	if(Speed>=0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_10);
		GPIO_ResetBits(GPIOB, GPIO_Pin_11);
		PWM_SetCompare4(Speed);
	}
	else
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_11);
		GPIO_ResetBits(GPIOB, GPIO_Pin_10);
		PWM_SetCompare4(-Speed);
	}
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief   		进行停车
//  @return     void
//  @since      v1.1
//  Sample usage:   stop_moving_stop();
//-------------------------------------------------------------------------------------------------------------------

void stop_moving_stop()
{
		PWM_SetCompare1(0);
		PWM_SetCompare4(0);
		PWM_SetCompare1(0);
		TIM_Cmd(TIM1, DISABLE);
}






