#include "stm32f10x.h"                  // Device header

void My_DMA_Init()
{
	RCC_APB1PeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	DMA_InitTypeDef DMA_InitStructure;
	DMA_InitStructure.DMA_BufferSize = 8;
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;   //外设作为目标地址（目的地）
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
	DMA_InitStructure.DMA_MemoryBaseAddr = ;
	DMA_InitStructure.DMA_MemoryDataSize
	DMA_InitStructure.DMA_MemoryInc
	DMA_InitStructure.DMA_Mode
	DMA_InitStructure.DMA_PeripheralBaseAddr
	DMA_InitStructure.DMA_PeripheralDataSize
	DMA_InitStructure.DMA_PeripheralInc
	DMA_InitStructure.DMA_Priority
	DMA_Init();
}
