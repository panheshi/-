#include "stm32f10x.h"                  // Device header

#define Led_Pin		GPIO_Pin_1
void Led_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef Led_InitStructure;
	Led_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	Led_InitStructure.GPIO_Pin = Led_Pin;
	Led_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&Led_InitStructure);
	
	GPIO_SetBits(GPIOA,Led_Pin);
}

void Led_On(void)
{
	GPIO_SetBits(GPIOA,Led_Pin);
}
void Led_Off(void)
{
	GPIO_ResetBits(GPIOA,Led_Pin);
}

void Led_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOA,Led_Pin)==1)
	{
		GPIO_ResetBits(GPIOA,Led_Pin);
	}
	else
	{
		GPIO_SetBits(GPIOA,Led_Pin);
	}
}

