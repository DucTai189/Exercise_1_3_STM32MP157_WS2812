#include "ws2812.h"
#include <stdio.h>
#include <stdint.h>

#define MAX_LED 8
#define USE_BRIGHTNESS 0
#define PI 3.14159265
#define TIM4_CLOCK_HZ  (64000000/1000000)  // From your clock tree: 64MHz
#define WS_PERIOD      79        // 80 counts × (1/TIM4_CLOCK_HZ) = 1.25µs
#define WS_BIT1        50        // 50 × 15.625ns = 0.781µs
#define WS_BIT0        26        // 26 × 15.625ns = 0.406µs
#define PADDING_DATA   80        //// pull down the DIN at lease 50µs after transferring 24bit*3 ,  50µs minimum reset => select 60µs/1.25µs = 48
 uint16_t pwmData[(24*MAX_LED)+ PADDING_DATA] ;
 uint8_t LED_Data[MAX_LED][4];
const uint32_t WS2812_Colors[100] = {
	    // 0-19: Your original colors
	    0xFF0000, // 0: Red
	    0xFF8000, // 1: Orange
	    0xFFFF00, // 2: Yellow
	    0x80FF00, // 3: Lime Green
	    0x00FF00, // 4: Pure Green
	    0x00FF80, // 5: Mint / Spring Green
	    0x00FFFF, // 6: Cyan
	    0x0080FF, // 7: Sky Blue
	    0x0000FF, // 8: Pure Blue
	    0x8000FF, // 9: Purple
	    0xFF00FF, // 10: Magenta
	    0xFF0080, // 11: Pink
	    0xFFFFFF, // 12: Pure White
	    0xFFC878, // 13: Warm White
	    0xFFD700, // 14: Gold
	    0x008080, // 15: Teal
	    0x000080, // 16: Navy Blue
	    0x800000, // 17: Maroon / Dim Red
	    0x808000, // 18: Olive
	    0x4B0082, // 19: Indigo

	    // 20-29: More Reds & Oranges
	    0xFF2000, // 20: Vermilion
	    0xFF4000, // 21: Orange-Red
	    0xFF6000, // 22: Bright Orange-Red
	    0xFF9000, // 23: Dark Orange
	    0xFFA000, // 24: Golden Orange
	    0xFFB000, // 25: Honey Orange
	    0xFFC800, // 26: Deep Yellow-Orange
	    0xFFE000, // 27: Golden Yellow
	    0xEFFF00, // 28: Lemon Yellow
	    0xDFFF00, // 29: Chartreuse

	    // 30-39: More Greens
	    0xCFFF00, // 30: Lime
	    0xBFFF00, // 31: Bright Lime
	    0xAFFF00, // 32: Green-Yellow
	    0x9FFF00, // 33: Olive Yellow
	    0x70FF00, // 34: Spring Green
	    0x60FF00, // 35: Bright Green
	    0x50FF00, // 36: Neon Green
	    0x40FF00, // 37: Pure Lime
	    0x30FF00, // 38: Light Green
	    0x20FF00, // 39: Soft Green

	    // 40-49: More Cyan & Blues
	    0x10FF00, // 40: Pale Green
	    0x00FF20, // 41: Emerald
	    0x00FF40, // 42: Mint
	    0x00FF60, // 43: Seafoam
	    0x00FFA0, // 44: Light Teal
	    0x00FFC0, // 45: Pale Cyan
	    0x00FFE0, // 46: Ice Blue
	    0x00E0FF, // 47: Light Sky Blue
	    0x00C0FF, // 48: Sky Blue
	    0x00A0FF, // 49: Deep Sky Blue

	    // 50-59: More Blues & Purples
	    0x0060FF, // 50: Bright Blue
	    0x0040FF, // 51: Royal Blue
	    0x0020FF, // 52: Medium Blue
	    0x1000FF, // 53: Ultramarine
	    0x2000FF, // 54: Deep Blue
	    0x3000FF, // 55: Dark Blue
	    0x4000FF, // 56: Blue-Purple
	    0x5000FF, // 57: Purple-Blue
	    0x6000FF, // 58: Deep Purple
	    0x7000FF, // 59: Purple

	    // 60-69: More Purples & Magentas
	    0x9000FF, // 60: Violet
	    0xA000FF, // 61: Bright Purple
	    0xB000FF, // 62: Magenta-Purple
	    0xC000FF, // 63: Light Purple
	    0xD000FF, // 64: Orchid
	    0xE000FF, // 65: Heliotrope
	    0xF000FF, // 66: Electric Purple
	    0xFF00E0, // 67: Deep Pink
	    0xFF00C0, // 68: Hot Pink
	    0xFF00A0, // 69: Bright Pink

	    // 70-79: More Pinks
	    0xFF0060, // 70: Light Pink
	    0xFF0040, // 71: Soft Pink
	    0xFF0020, // 72: Pale Pink
	    0xFF0010, // 73: Rose
	    0xFF2000, // 74: Red-Orange Pink
	    0xFF4080, // 75: Coral Pink
	    0xFF6090, // 76: Salmon Pink
	    0xFF80A0, // 77: Light Salmon
	    0xFFA0B0, // 78: Baby Pink
	    0xFFC0D0, // 79: Pastel Pink

	    // 80-89: Pastels & Soft Colors
	    0xFFE0C0, // 80: Warm White
	    0xFFD8B0, // 81: Soft Warm White
	    0xFFC8A0, // 82: Candle Light
	    0xFFF0D0, // 83: Cream
	    0xFFF5E0, // 84: Ivory
	    0xFFFAF0, // 85: Floral White
	    0xFFFFF0, // 86: Honeydew
	    0xF0FFF0, // 87: Mint Cream
	    0xF5FFFA, // 88: Mint White
	    0xE0FFFF, // 89: Light Cyan

	    // 90-99: Special / Muted Colors
	    0xF0FFFF, // 90: Azure
	    0xF0F8FF, // 91: Alice Blue
	    0xE6E6FA, // 92: Lavender
	    0xD8BFD8, // 93: Thistle
	    0x006060, // 94: Dark Teal
	    0x004040, // 95: Deep Teal
	    0x600000, // 96: Dark Red
	    0x606000, // 97: Dark Olive
	    0x000060, // 98: Deep Navy
	    0x2E0854  // 99: Deep Purple
};
Led_RGB_st Led_RGB_Value_st;
void WS2812_SetColor(uint32_t Color)
{
	Led_RGB_Value_st.Green = Color >>16;
	Led_RGB_Value_st.Red = Color >>8;
	Led_RGB_Value_st.Blue = Color & 0xFF;
	for (uint8_t led = 0; led < MAX_LED; led++)
	{
		WS2812_Set_LED(led, Led_RGB_Value_st);
	}
}
void WS2812_Set_LED (int LEDnum, Led_RGB_st Led_RGB_st)
{
	LED_Data[LEDnum][0] = LEDnum;
	LED_Data[LEDnum][1] = Led_RGB_st.Green;
	LED_Data[LEDnum][2] = Led_RGB_st.Red;
	LED_Data[LEDnum][3] = Led_RGB_st.Blue;
}
void WS2812_Send ( TIM_HandleTypeDef *htim, uint32_t Channel)
{
    uint32_t index = 0;
    uint32_t color;
    uint8_t led ;
    int8_t bit ;
    HAL_StatusTypeDef returnvalue = HAL_OK;
    // Build complete frame for ALL LEDs
    for (led = 0; led < MAX_LED; led++)  // Use different variable name!
    {

        color = ((LED_Data[led][1] << 16) | (LED_Data[led][2] << 8) | LED_Data[led][3]);

        // Send 24 bits per LED (MSB first)
        for (bit = 23; bit >= 0; bit--)  // Use 'bit' not 'i'
        {
            if (color & (1 << bit))
                pwmData[index] = WS_BIT1;
            else
                pwmData[index] = WS_BIT0;
            index++;
        }
    }

    //Add RESET pulse ONCE after ALL LEDs (>= 50ns)
   for (uint32_t i = 0; i < PADDING_DATA; i++)
   {
       pwmData[index++] = 0;
   }

   if((htim != NULL)&&((htim->hdma[Channel]->State == HAL_DMA_STATE_READY) || (htim->hdma[Channel]->State == HAL_DMA_STATE_RESET)))
   {
	    // Start DMA transmission
	    returnvalue = HAL_TIM_PWM_Start_DMA(htim, Channel, (uint32_t *)pwmData, index);
	    if (returnvalue != HAL_OK)
	    {
	    	// TO DO
	    }
   }
   else
   {
	   // DMA is busy. Re-try next cycle
   }

}
//
//void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
//{
//
//    if (htim->Instance == TIM4)
//    {
//	  //  HAL_TIM_PWM_Stop_DMA(htim, TIM_CHANNEL_2);
//    }
//}
