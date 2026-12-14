#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

#include <stdint.h>


#define TEMP_STATE_OK       0
#define TEMP_STATE_UNDER    1  /* Below 0°C */
#define TEMP_STATE_OVER     2  /* Above 50°C */
uint8_t TempSensor_GetState(void);


void TempSensor_Update(void);
float TempSensor_GetTempFloat(void);
uint8_t TempSensor_GetState(void);
extern float coefficient;
#endif
