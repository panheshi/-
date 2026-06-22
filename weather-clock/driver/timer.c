#include "stm32f10x.h"                  // Device header
#include "stdbool.h"
#include "stdint.h"
#include "timer.h"

static timer_elapsed_callback_t timer_elapsed_callback;

void timer_init(uint32_t period_us)
{
	TIM_TimeBaseInitTypeDef TimeBaseStructure;
	TimeBaseStructure.TIM_ClockDivision = 0;
	TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //默认向上计数模式
	TimeBaseStructure.TIM_Period = period_us - 1;
	TimeBaseStructure.TIM_Prescaler = 72 -1;
	TIM_TimeBaseInit(TIM2,&TimeBaseStructure);
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;  //抢占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//响应优先级，同抢占优先级下，响应越小，中断优先响应
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

void timer_start(void)
{
	TIM_Cmd(TIM2,ENABLE);
}

void timer_stop(void)
{
    TIM_Cmd(TIM2, DISABLE);
}

void timer_elapsed_register(timer_elapsed_callback_t callback)
{
	timer_elapsed_callback = callback;
}

void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
		
		if(timer_elapsed_callback)
		{
			timer_elapsed_callback();
		}
	}
}

