#include "ws2812.h"
#include "stdio.h"


#define MAX_LED 8
#define USE_BRIGHTNESS 0
#define PI 3.14159265
#define TIM4_CLOCK_HZ  31400000  // From your clock tree: 64MHz
#define WS_PERIOD      39        // 80 counts × 15.625ns = 1.25µs
#define WS_BIT1        25        // 51 × 15.625ns = 0.797µs
#define WS_BIT0        13        // 26 × 15.625ns = 0.406µs
#define RESET_PULSE_US 80        // 80µs minimum reset
static uint16_t pwmData[(24*MAX_LED)+ 100] ;
static uint8_t LED_Data[MAX_LED][4];
static volatile uint8_t datasentflag;

static Led_RGB_st Led_RGB_Value_st;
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
    uint32_t reset_counts;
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

    // Add RESET pulse ONCE after ALL LEDs
    reset_counts = 80 * 31.4;
    for (uint32_t i = 0; i < reset_counts; i++)
    {
        pwmData[index++] = 0;
    }

    // Start DMA transmission
    datasentflag = 0;
    returnvalue = HAL_TIM_PWM_Start_DMA(htim, TIM_CHANNEL_2, (uint32_t *)pwmData, index);

    if(returnvalue != HAL_OK)
    {
    	printf("Error");
    }
    else
    {
        // Wait for completion
        while (!datasentflag) {};
        datasentflag = 0;

        // Hold LOW for 80µs minimum
    //    HAL_Delay(10);

    }


}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{

    if (htim->Instance == TIM4)
    {
	    HAL_TIM_PWM_Stop_DMA(htim, TIM_CHANNEL_2);
	    datasentflag=1;
    }
}
