#ifndef BSP_H
#define BSP_H

#include "K1921VK035.h"

/* ADC for Temperature Sensor */
#define TEMP_ADC_PORT       GPIOB
#define TEMP_ADC_PIN_0      (1 << 0)  /* B0 */
#define TEMP_ADC_PIN_1      (1 << 1)  /* B1 */

void BSP_ADC_Init(void);
uint16_t BSP_ADC_Read(uint8_t channel);

/* Buttons */

#define BTN_INC_PORT GPIOA
#define BTN_INC_PIN_POS 0
#define BTN_INC_PIN_MSK (1 << BTN_INC_PIN_POS)

#define BTN_DEC_PORT GPIOA
#define BTN_DEC_PIN_POS 1
#define BTN_DEC_PIN_MSK (1 << BTN_DEC_PIN_POS)

#define BTN_ENTER_PORT GPIOA
#define BTN_ENTER_PIN_POS 10
#define BTN_ENTER_PIN_MSK (1 << BTN_ENTER_PIN_POS)

#define LED_PORT GPIOA
#define LED_PIN_POS 7
#define LED_PIN_MSK (1 << LED_PIN_POS)
/* 7-segment display */

#define SEG_PORT GPIOB
#define SEG_MASK ((1<<4)|(1<<5)|(1<<6)|(1<<7)| \
                  (1<<8)|(1<<9)|(1<<10)|(1<<11))


#define DIG1_PIN_MSK (1 << 13)
#define DIG2_PIN_MSK (1 << 14)
#define DIG3_PIN_MSK (1 << 15)

#define DIG_MASK (DIG1_PIN_MSK | \
                  DIG2_PIN_MSK | \
                  DIG3_PIN_MSK )
									
#define HEAT_PORT GPIOA
#define HEAT_PIN_MSK (1 << 8)

#define COOL_PORT GPIOA
#define COOL_PIN_MSK (1 << 9)

/* Init */

void BSP_Init(void);

/* Buttons */

uint32_t BSP_ButtonInc_Read(void);
uint32_t BSP_ButtonDec_Read(void);
uint32_t BSP_ButtonEnter_Read(void);

/* Display */

void BSP_DisplayNumber(uint16_t value);
void BSP_DisplayTask(void);

/* ADC */
uint32_t BSP_ADC_ReadDifferential(void);
void BSP_DisplayDashes(void);

// timer
void BSP_DisplayTimerInit(void);


#endif
