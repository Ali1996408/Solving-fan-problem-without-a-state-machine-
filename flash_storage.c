/* flash_storage.c */
#include "flash_storage.h"
#include "K1921VK035.h"

#define FLASH_USER_ADDR     0x0000FC00
#define MFLASH_WRITE        0xC0DE0002
#define MFLASH_SECTOR_ERASE 0xC0DE0004

uint16_t Flash_ReadSetpoint(void)
{
    return *((uint16_t*)FLASH_USER_ADDR);
}

void Flash_WriteSetpoint(uint16_t setpoint)
{
    MFLASH->ADDR = FLASH_USER_ADDR;
    MFLASH->CMD  = MFLASH_SECTOR_ERASE;
    while(MFLASH->STAT & 1);

    MFLASH->ADDR         = FLASH_USER_ADDR;
    MFLASH->DATA[0].DATA = (uint32_t)setpoint;
    MFLASH->DATA[1].DATA = 0xFFFFFFFFu;

    MFLASH->CMD = MFLASH_WRITE;
    while(MFLASH->STAT & 1);
}