#ifndef __WS2812_H
#define __WS2812_H
#include "main.h"
//#include "string.h"
typedef struct
{
	uint8_t Red;
	uint8_t Green;
  	uint8_t Blue;
}Led_RGB_st;
//
extern const uint32_t WS2812_Colors[100];
void WS2812_SetColor(uint32_t Color);
void WS2812_Set_LED (int LEDnum, Led_RGB_st Led_RGB_st);
void WS2812_Send (TIM_HandleTypeDef *htim, uint32_t Channel);
//
#endif
