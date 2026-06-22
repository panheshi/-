#include "stm32f10x.h"                  // Device header
#include <stdbool.h>
#include "Key_Exti.h"
#include "Delay.h"

#define 	KEY_PIN		GPIO_Pin_10 
#define  	Key_Port	GPIOB
#define KEY_EXTI_PORT_SRC   GPIO_PortSourceGPIOB
#define KEY_EXTI_PIN_SRC    GPIO_PinSource10
#define KEY_EXTI_LINE       EXTI_Line10
void Key_Exti_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);  //开启AFIO时钟
	
	GPIO_InitTypeDef Key_InitStructure;
	Key_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	Key_InitStructure.GPIO_Pin = KEY_PIN;
	Key_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Init(Key_Port,&Key_InitStructure);	
	

	
	GPIO_EXTILineConfig(KEY_EXTI_PORT_SRC,KEY_EXTI_PIN_SRC );  //绑定exti中断引脚
	
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line =	KEY_EXTI_LINE;  //中断引脚
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_InitTypeDef NVIC_InitStructure; 
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn; 
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStructure);
	
}

static bool Key_Pressed(void)
{
	return GPIO_ReadInputDataBit(Key_Port,KEY_PIN) == Bit_RESET;	//上拉输入，低电平有效
}

static void key_wait_release(void)
{
	while(Key_Pressed());
}



static Key_press_callback_t Key_press_callback;   //回调函数

void Key_Exti_Register(Key_press_callback_t callback)
{
	Key_press_callback = callback;	
}

void EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetITStatus(KEY_EXTI_LINE) == SET)	//判断标志位
	{	
		if(Key_Pressed())
		{
			Delay_ms(20);
			
			key_wait_release();	
			Delay_ms(20);
			
			if(Key_press_callback)   //判断函数是否为空
				Key_press_callback();
		}
	}
	EXTI_ClearITPendingBit(KEY_EXTI_LINE);
}









