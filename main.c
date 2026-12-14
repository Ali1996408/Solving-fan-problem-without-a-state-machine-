/*
 * Startup workaround for fan regulator.
 *
 * At power-up TEMP_STATE_OK is not yet reached.
 * A temporary cooling request is applied to provide
 * startup load for the 9V fan regulator.
 *
 * fan_started prevents this sequence from running again
 * if the temperature sensor is disconnected later.
 */

#include "bsp.h"
#include "flash_storage.h"
#include "temp_sensor.h"
#include <stdlib.h>

typedef enum
{
    STATE_STARTUP,
    STATE_NORMAL,
    STATE_SENSOR_ERROR,
 //   STATE_EDIT_SETPOINT
} SystemState_t;


static void Delay(volatile uint32_t t)
{
    while(t--)
    {
        __NOP();
    }
}


int main(void)
{
    uint16_t SetPoint;
    uint16_t saved_setpoint;
    uint8_t  last_enter = 1;      
    uint32_t adc_timer = 0;
    uint16_t ActualTemp = 0;
//    uint8_t fan_started = 0;
	static uint32_t startup_counter = 0;
	SystemState_t State = STATE_STARTUP;

	

    /* 1. Initialize hardware */
    BSP_Init();
    BSP_ADC_Init();     /* Initialize the ADC hardware */
   // TempSensor_Init();  /* Initialize the temperature math */
    BSP_DisplayTimerInit();

    /* Initialize PA7 as Output for the Error LED */
    RCU->HCLKCFG_bit.GPIOAEN = 1; 
    GPIOA->DENSET = (1 << 7);     
    GPIOA->OUTENSET = (1 << 7);   
    GPIOA->DATAOUTCLR = (1 << 7); /* Start with LED OFF */

    /* 2. Load setpoint from flash */
    SetPoint = Flash_ReadSetpoint();

    if (SetPoint < 20 || SetPoint > 380)   
    {
        SetPoint = 200;                    
    }

    saved_setpoint = SetPoint;      

 

       while(1)
    {
			
			
     /* 1. Periodic Temperature Update */
     /* 2. Always get the latest state */

			uint8_t temp_state = TempSensor_GetState();
        adc_timer++;
        if (adc_timer >= 3000) 
        {
            adc_timer = 0;
            TempSensor_Update(); 
            ActualTemp = (uint16_t)(TempSensor_GetTempFloat());
        } 
       
switch(State)
{
    case STATE_STARTUP:
			
		 GPIOA->DATAOUTSET = COOL_PIN_MSK;

    startup_counter++;

    if(startup_counter > 100000)
    {
        GPIOA->DATAOUTCLR = COOL_PIN_MSK;
        State = STATE_NORMAL;
    }
        break;

    case STATE_NORMAL:
			
		
			    GPIOA->DATAOUTCLR = (1 << 7);
		
		if(temp_state != TEMP_STATE_OK)
    {
        State = STATE_SENSOR_ERROR;
              break;

    }
		if(ActualTemp < (SetPoint)) {
    GPIOA->DATAOUTSET = HEAT_PIN_MSK;
    GPIOA->DATAOUTCLR = COOL_PIN_MSK;
}
		// kamera khranenie can't be bellow 2 degrees that's why we force it to get to 1.9
else if(ActualTemp > (SetPoint-1))  {
    GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
    GPIOA->DATAOUTSET = COOL_PIN_MSK;
}
else {
    GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
    GPIOA->DATAOUTCLR = COOL_PIN_MSK;
}

if (BSP_ButtonEnter_Read() == 0)
{
    BSP_DisplayNumber(SetPoint);
}
else
{
    BSP_DisplayNumber(ActualTemp);
}

  break;
 

//    case STATE_EDIT_SETPOINT:
//        break;

   case STATE_SENSOR_ERROR:

    GPIOA->DATAOUTSET = (1 << 7);
	 
if (BSP_ButtonEnter_Read() == 0)
{
    BSP_DisplayNumber(SetPoint);
}

else 
	
{
	 BSP_DisplayDashes();
}
    GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
    GPIOA->DATAOUTCLR = COOL_PIN_MSK;

   

    if(temp_state == TEMP_STATE_OK)
    {
        State = STATE_NORMAL;
    }

    break;
}
 
			
       


//               if(temp_state != TEMP_STATE_OK)
//{
//    GPIOA->DATAOUTSET = (1 << 7);

//    if(fan_started == 0)
//    {
//        GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
//        GPIOA->DATAOUTSET = COOL_PIN_MSK;

//        startup_counter++;

//        if(startup_counter > 10000)
//        {
//            GPIOA->DATAOUTCLR = COOL_PIN_MSK;
//            fan_started = 1;
//        }
//    }
//    else
//    {
//        /* Real sensor fault */
//        GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
//        GPIOA->DATAOUTCLR = COOL_PIN_MSK;
//    }
//}
//        else
//        {
//            GPIOA->DATAOUTCLR = (1 << 7); 

//            if(ActualTemp < SetPoint) {
//                GPIOA->DATAOUTSET = HEAT_PIN_MSK;
//                GPIOA->DATAOUTCLR = COOL_PIN_MSK;
//            }
//            else if(ActualTemp > SetPoint) {
//                GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
//                GPIOA->DATAOUTSET = COOL_PIN_MSK;
//            }
//            else {
//                GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
//                GPIOA->DATAOUTCLR = COOL_PIN_MSK;
//            }

//            if (BSP_ButtonEnter_Read() == 0) {
//                BSP_DisplayNumber(SetPoint);                  
//            } 
//            else {
//                BSP_DisplayNumber(ActualTemp);      
//            }
//            BSP_DisplayTask(); /* Draw numbers normally */
//        }
//				
//        /* Always run the multiplexing for the display */
//        //BSP_DisplayTask();

//        /* 4. Button Logic */
if(State == STATE_NORMAL || State== STATE_SENSOR_ERROR)
{
        if(BSP_ButtonEnter_Read() == 0)
        {
           
                if(BSP_ButtonInc_Read() == 0)
                {
                    if(SetPoint < 380) SetPoint++;

                    while(BSP_ButtonInc_Read() == 0)
                    {
                        BSP_DisplayNumber(SetPoint);
                        BSP_DisplayTask();
                        for(volatile uint32_t d = 0; d < 500000; d++) {
                            if((d & 0x01FF) == 0) BSP_DisplayTask();
                            __NOP();
                        }
                        if(BSP_ButtonInc_Read() == 0 && SetPoint < 380) SetPoint++;
                    }
                }
                else if(BSP_ButtonDec_Read() != 0)
                {
                    if(SetPoint > 20) SetPoint--;
                    while(BSP_ButtonDec_Read() != 0)
                    {
                        BSP_DisplayNumber(SetPoint);
                        BSP_DisplayTask();
                        for(volatile uint32_t d = 0; d < 500000; d++) {
                            if((d & 0x01FF) == 0) BSP_DisplayTask();
                            __NOP();
                        }
                        if(BSP_ButtonDec_Read() != 0 && SetPoint > 20) SetPoint--;
                    }
                }
            }
        

        /* 5. Save to Flash */
        {
            uint8_t enter_now = (BSP_ButtonEnter_Read() == 0);
            if (last_enter && !enter_now && SetPoint != saved_setpoint)
            {
                __disable_irq();
                Flash_WriteSetpoint(SetPoint);
                __enable_irq();
                saved_setpoint = SetPoint;
            }
            last_enter = enter_now;
        } 
				
				
				//adoptive filter make coefficient 0.2f if the difference is more than 1 degree if not 0.9 
				if (abs(SetPoint-ActualTemp)>10)
					
				{
					coefficient=0.2f;
				}
				else
				{
					coefficient=0.7f;
				}
				
				Delay(10000);
			}
				
    }
}
