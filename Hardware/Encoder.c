#include "stm32f10x.h"                  // Device header
#include "ST_All_Headfile.h"

/*
  * @brief  编码器初始化
  * @param  无
  * @retval 无
	* @tips   无
*/
void Encoder_Init(void)
{
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7| GPIO_Pin_2| GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);	
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

	/*输入捕获初始化*/
	TIM_ICInitTypeDef TIM_ICInitStructureL;
	TIM_ICStructInit(&TIM_ICInitStructureL);
	TIM_ICInitStructureL.TIM_Channel = TIM_Channel_1;
	TIM_ICInitStructureL.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM3, &TIM_ICInitStructureL);
	TIM_ICInitStructureL.TIM_Channel = TIM_Channel_2;
	TIM_ICInitStructureL.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM3, &TIM_ICInitStructureL);
	
	TIM_ICInitTypeDef TIM_ICInitStructureR;
	TIM_ICStructInit(&TIM_ICInitStructureR);
	TIM_ICInitStructureR.TIM_Channel = TIM_Channel_1;
	TIM_ICInitStructureR.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM2, &TIM_ICInitStructureR);
	TIM_ICInitStructureR.TIM_Channel = TIM_Channel_2;
	TIM_ICInitStructureR.TIM_ICFilter = 0xF;
	TIM_ICInit(TIM2, &TIM_ICInitStructureR);
	
	/*编码器接口配置以及TIM使能*/
	TIM_EncoderInterfaceConfig(TIM3, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	TIM_Cmd(TIM3, ENABLE);
	TIM_EncoderInterfaceConfig(TIM2, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	TIM_Cmd(TIM2, ENABLE);
}

/*
  * @brief  获取左编码器的增量值
  * @param  无
  * @retval 编码器当前值(增量)
	* @tips   每次调用会清零
*/
int16_t Encoder_GetL(void)
{
	int16_t Temp;
	Temp = -TIM_GetCounter(TIM3);
	TIM_SetCounter(TIM3, 0);
	return Temp;
}

/*
  * @brief  获取右编码器的增量值
  * @param  无
  * @retval 编码器当前值(增量)
	* @tips   每次调用会清零
*/
int16_t Encoder_GetR(void)
{
	int16_t Temp;
	Temp = TIM_GetCounter(TIM2);
	TIM_SetCounter(TIM2, 0);
	return Temp;
}
