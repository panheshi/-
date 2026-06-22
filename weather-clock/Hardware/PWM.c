#include "stm32f10x.h"                  // Device header
#include <stdbool.h>
#include <stdint.h>
#include "PWM.h"

void pwm_init(uint32_t period_us)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = period_us - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //计数器递增时，CNT < CCR 输出高电平，CNT > CCR 输出低电平
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //定时器通道输出使能
    TIM_OCInitStructure.TIM_Pulse = 0;  //占空比 = TIM_Pulse / 定时器自动重装载值
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; //高极性：定时器有效电平时，输出高电平；无效时输出低电平。
	TIM_OC1Init(TIM3, &TIM_OCInitStructure);
    TIM_OC2Init(TIM3, &TIM_OCInitStructure);
    TIM_OC3Init(TIM3, &TIM_OCInitStructure);
    TIM_OC4Init(TIM3, &TIM_OCInitStructure);
	
	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);  //使能比较寄存器预装载模式。
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);

    TIM_ARRPreloadConfig(TIM3, ENABLE);	
}

void pwm_set_duty(uint32_t ch,uint32_t duty_us)
{
	switch(ch)
	{
		case 1: TIM_SetCompare1(TIM3, duty_us); break;
        case 2: TIM_SetCompare2(TIM3, duty_us); break;
        case 3: TIM_SetCompare3(TIM3, duty_us); break;
        case 4: TIM_SetCompare4(TIM3, duty_us); break;
		default:break;
	}
}

void pwm_start(void)
{
    TIM_Cmd(TIM3, ENABLE);
}

void pwm_stop(void)
{
    TIM_Cmd(TIM3, DISABLE);
}

