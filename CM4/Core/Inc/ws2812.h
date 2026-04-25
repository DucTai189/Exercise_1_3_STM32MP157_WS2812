#ifndef __WS2812_H
#define __WS2812_H
#include "math.h"
#include "stm32mp1xx_hal.h"
#include "string.h"
typedef struct
{
	uint8_t Red;
	uint8_t Green;
  	uint8_t Blue;
}Led_RGB_st;

void WS2812_SetColor(uint32_t Color);
void WS2812_Set_LED (int LEDnum, Led_RGB_st Led_RGB_st);
void WS2812_Send (TIM_HandleTypeDef *htim, uint32_t Channel);

#endif
