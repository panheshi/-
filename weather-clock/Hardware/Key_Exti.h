#ifndef __KEY_EXTI_H
#define __KEY_EXTI_H

#include <stdbool.h>

typedef void (*Key_press_callback_t)(void);  //定义函数类型

void Key_Exti_Init(void);

static bool Key_Pressed(void);
static void key_wait_release(void);

static Key_press_callback_t Key_press_callback;

void Key_Exti_Register(Key_press_callback_t callback);

void EXTI15_10_IRQHandler(void);







#endif
