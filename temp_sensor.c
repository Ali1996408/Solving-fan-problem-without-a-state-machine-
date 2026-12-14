#include "temp_sensor.h"
#include "bsp.h"

/* Use a float so we don't lose precision during filtering */
static float current_temp_x10 = 0.0f; 
static uint8_t temp_state = TEMP_STATE_UNDER;
 float coefficient=0.7f;

void TempSensor_Update(void)
{
    float sum_diff = 0.0f; 
    int i;
    int valid_samples = 0;
    
    for(i = 0; i < 200; i++)
    {
        uint32_t raw = BSP_ADC_ReadDifferential();
        float tmp1 = (float)(raw & 0xFFFF);
        float tmp2 = (float)((raw >> 16) & 0xFFFF);
        float diff = tmp2 - tmp1;

        /* Check if the ADC is just reading extreme noise (Wire disconnected) */
        /* A valid PT1000 difference is usually between -400 and +400 */
        if (diff > -400 && diff < 400) {
            sum_diff += diff;
            valid_samples++;
        }
        for(volatile int d = 0; d < 200; d++) { __NOP(); }
    }

    /* If 90% of the samples were garbage (noise), the wire is broken */
    if (valid_samples < 10) 
    {
        temp_state = TEMP_STATE_UNDER;
        current_temp_x10 = 0.0f;
        return; /* Exit immediately so we don't show a fake temperature */
    }

    float average_diff = sum_diff / (float)valid_samples;
  //   float calculated_temp = (-0.493f * average_diff - 2.7f + 3.0f - 0.5f-2.5f-0.5f) * 10.0f; //Kamera inkubirovanie sistemni block nomer 3
   float calculated_temp = (-0.493f * average_diff - 2.7f + 3.0f - 0.5f-2.2f) * 10.0f; //Kamera khraneia sistemni block nomer 3
  
    static float smoothed_temp = 200.0f;
		
		
		
    smoothed_temp = (smoothed_temp * coefficient) + (calculated_temp * (1-coefficient));

    current_temp_x10 = smoothed_temp;

    if (current_temp_x10 < 5.0f) {
        temp_state = TEMP_STATE_UNDER;
    } else if (current_temp_x10 > 500.0f) {
        temp_state = TEMP_STATE_OVER;
    } else {
        temp_state = TEMP_STATE_OK;
    }
}

float TempSensor_GetTempFloat(void)
{
    return current_temp_x10;
}

uint8_t TempSensor_GetState(void)
{
    return temp_state;
}
