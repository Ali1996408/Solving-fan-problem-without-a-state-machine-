#include "bsp.h"

static volatile uint32_t DisplayValue = 0;
static volatile uint8_t DisplayDashesMode = 0;
static volatile uint8_t ActiveDigit = 0;
static volatile uint8_t DispHundreds = 0;
static volatile uint8_t DispTens = 0;
static volatile uint8_t DispOnes = 0;

static const uint8_t segTable[10] =
{
    0x3F, //0
    0x06, //1
    0x5B, //2
    0x4F, //3
    0x66, //4
    0x6D, //5
    0x7D, //6
    0x07, //7
    0x7F, //8
    0x6F  //9
};


void BSP_Init(void)
{
    RCU->HCLKCFG_bit.GPIOAEN = 1;
    RCU->HRSTCFG_bit.GPIOAEN = 1;

    RCU->HCLKCFG_bit.GPIOBEN = 1;
    RCU->HRSTCFG_bit.GPIOBEN = 1;
	GPIOB->ALTFUNCCLR = SEG_MASK | DIG_MASK;

GPIOB->DENSET = SEG_MASK | DIG_MASK;

GPIOB->OUTENSET = SEG_MASK | DIG_MASK;

    /* Buttons */

    GPIOA->DENSET =
        BTN_INC_PIN_MSK |
        BTN_DEC_PIN_MSK |
        BTN_ENTER_PIN_MSK;

    GPIOA->OUTENCLR =
        BTN_INC_PIN_MSK |
        BTN_DEC_PIN_MSK |
        BTN_ENTER_PIN_MSK;
				
    // Enable digital function on the pin
    LED_PORT->DENSET = LED_PIN_MSK;

    // Configure pin as output
    LED_PORT->OUTENSET = LED_PIN_MSK;

/* First clear the 2 bits corresponding to PA1, then set to 2 (pull-down) */
GPIOA->PULLMODE = (GPIOA->PULLMODE & ~GPIO_PULLMODE_PIN1_Msk)
                | (GPIO_PULLMODE_PIN1_PD << GPIO_PULLMODE_PIN1_Pos);
    /* Display */

    GPIOB->DENSET = SEG_MASK | DIG_MASK;

    GPIOB->OUTENSET = SEG_MASK | DIG_MASK;

    GPIOB->DATAOUTSET = DIG_MASK;
		/* Heater PA8 */
GPIOA->DENSET   = HEAT_PIN_MSK;
GPIOA->OUTENSET = HEAT_PIN_MSK;

/* Cooler PA9 */
GPIOA->DENSET   = COOL_PIN_MSK;
GPIOA->OUTENSET = COOL_PIN_MSK;

/* Start OFF */
GPIOA->DATAOUTCLR = HEAT_PIN_MSK;
GPIOA->DATAOUTCLR = COOL_PIN_MSK;
}
uint32_t BSP_ButtonInc_Read(void)
{
    return (BTN_INC_PORT->DATA & BTN_INC_PIN_MSK);
}

uint32_t BSP_ButtonDec_Read(void)
{
    return (BTN_DEC_PORT->DATA & BTN_DEC_PIN_MSK);
}

uint32_t BSP_ButtonEnter_Read(void)
{
    return (BTN_ENTER_PORT->DATA & BTN_ENTER_PIN_MSK);
}
void BSP_DisplayNumber(uint16_t value)
{
    DisplayDashesMode = 0;

    if(value > 999)
    {
        value = 999;
    }

    DisplayValue = value;

    DispHundreds = value / 100;
    DispTens     = (value / 10) % 10;
    DispOnes     = value % 10;
}

static void SetSegments(uint8_t pattern)
{
    GPIOB->DATAOUTSET = DIG_MASK;  // ALL DIGITS OFF

    GPIOB->DATAOUTCLR = SEG_MASK;

    uint32_t out = 0;

    if(pattern & (1<<0)) out |= (1<<11);
    if(pattern & (1<<1)) out |= (1<<10);
    if(pattern & (1<<2)) out |= (1<<9);
    if(pattern & (1<<3)) out |= (1<<8);
    if(pattern & (1<<4)) out |= (1<<7);
    if(pattern & (1<<5)) out |= (1<<6);
    if(pattern & (1<<6)) out |= (1<<5);
    if(pattern & (1<<7)) out |= (1<<4);

    GPIOB->DATAOUTSET = out;
}
static void SelectDigit(uint8_t digit)
{
    GPIOB->DATAOUTCLR = DIG_MASK;

    switch(digit)
    {
        case 0:
          GPIOB->DATAOUTSET = DIG3_PIN_MSK;
            break;

        case 1:
            GPIOB->DATAOUTSET = DIG2_PIN_MSK;
            break;

        case 2:
            GPIOB->DATAOUTSET = DIG1_PIN_MSK;
            break;
    }
}
static void SetSegmentsDP(uint8_t pattern, uint8_t dp)
{
    if(dp)
    {
        pattern |= (1 << 7);
    }

    SetSegments(pattern);
}
void BSP_DisplayTask(void)
{
    /* Empty - display now refreshed by timer interrupt */
}
void BSP_DisplayDashes(void)
{
   DisplayDashesMode = 1;
}

void BSP_ADC_Init(void)
{
    /* 1. Clock configuration based on official NIIET example */
    RCU->ADCCFG_bit.CLKSEL = 1;  /* Clock source (usually PLL) */
    RCU->ADCCFG_bit.DIVEN = 1;   /* Enable divider */
    RCU->ADCCFG_bit.DIVN = 1;    /* Divide by (DIVN+1) = 2 */
    RCU->ADCCFG_bit.CLKEN = 1;   /* Enable ADC clocking */
    RCU->ADCCFG_bit.RSTDIS = 1;  /* Release reset */

    /* 2. Configure GPIOB Pins 0 and 1 as ANALOG */
    TEMP_ADC_PORT->OUTENCLR = (TEMP_ADC_PIN_0 | TEMP_ADC_PIN_1);
    TEMP_ADC_PORT->INMODE |= (3 << 0) | (3 << 2); 
    TEMP_ADC_PORT->PULLMODE &= ~(TEMP_ADC_PIN_0 | TEMP_ADC_PIN_1);

    /* 3. Initialize ADC Module */
    ADC->ACTL_bit.ADCEN = 1; 
    
    /* The official example waits for ADCRDY after enabling */
    while(!ADC->ACTL_bit.ADCRDY); 

	   for(volatile uint32_t i = 0; i < 500000; i++) { __NOP(); }

    /* 4. Configure Sequencer 0 for Two Conversions */
    ADC->SEQ[0].SRQSEL_bit.RQ0 = 0; /* Channel 0 (PB0) */
    ADC->SEQ[0].SRQSEL_bit.RQ1 = 1; /* Channel 1 (PB1) */
    
 ADC->SEQ[0].SRQCTL_bit.RQMAX = 1;   /* two channels */

/* Hardware averaging */
ADC->SEQ[0].SRQCTL_bit.QAVGVAL = 4; /* average 4 scans */
ADC->SEQ[0].SRQCTL_bit.QAVGEN  = 1; /* enable averaging */
/* NEW TEST */
    ADC->SEQ[0].SCCTL_bit.RCNT   = 3;
    ADC->SEQ[0].SCCTL_bit.RAVGEN = 1;

    
    /* Event Multiplexer to Software (0) */
    ADC->EMUX_bit.EM0 = 0; 

    /* Enable Sequencer 0 */
    ADC->SEQEN_bit.SEQEN0 = 1;

    /* 5. Initial start (as in the example) */
    ADC->SEQSYNC_bit.SYNC0 = 1;
    ADC->SEQSYNC_bit.GSYNC = 1;
}

uint32_t BSP_ADC_ReadDifferential(void)
{
    uint32_t timeout = 50000; 
    uint16_t val0 = 0;
    uint16_t val1 = 0;

    /* Wait for the sequencer to finish */
    while(ADC->BSTAT_bit.SEQBUSY0 == 1) 
    {
        timeout--;
        if(timeout == 0) break; 
    }

    /* Read the first value (PB0) */
    if (ADC->SEQ[0].SFLOAD_bit.VAL > 0) {
        val0 = (uint16_t)(ADC->SEQ[0].SFIFO & 0x0FFF);
    }

    /* Read the second value (PB1) */
    if (ADC->SEQ[0].SFLOAD_bit.VAL > 0) {
        val1 = (uint16_t)(ADC->SEQ[0].SFIFO & 0x0FFF);
    }
    
    /* Clear sync flags and trigger the NEXT conversion */
    ADC->SEQSYNC_bit.SYNC0 = 0;
    ADC->SEQSYNC_bit.GSYNC = 0;
    
    ADC->SEQSYNC_bit.SYNC0 = 1;
    ADC->SEQSYNC_bit.GSYNC = 1;

    /* Pack them: PB1 in upper 16 bits, PB0 in lower 16 bits */
    return ((uint32_t)val1 << 16) | val0;
}

void BSP_DisplayTimerInit(void)
{
    RCU->PCLKCFG_bit.TMR0EN = 1;
    RCU->PRSTCFG_bit.TMR0EN = 1;

    TMR0->LOAD = 300000  - 1;

    TMR0->CTRL_bit.INTEN = 1;

    NVIC_EnableIRQ(TMR0_IRQn);

    TMR0->CTRL_bit.ON = 1;
}
void TMR0_IRQHandler(void)
{
    

    /* Clear Timer Interrupt */
    TMR0->INTSTATUS = 1;

    GPIOB->DATAOUTSET = DIG_MASK;
    GPIOB->DATAOUTCLR = SEG_MASK;

    if(DisplayDashesMode)
    {
        SetSegments(0x40);   /* '-' */

        SelectDigit(ActiveDigit);
    }
    else
    {
      

        switch(ActiveDigit)
        {
            case 0:
                SetSegments(segTable[DispOnes]);
                SelectDigit(0);
                break;

            case 1:
                SetSegmentsDP(segTable[DispTens],1);
                SelectDigit(1);
                break;

            case 2:
                SetSegments(segTable[DispHundreds]);
                SelectDigit(2);
                break;
        }
    }

    ActiveDigit++;

    if(ActiveDigit >= 3)
    {
        ActiveDigit = 0;
    }
}