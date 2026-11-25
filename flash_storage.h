/* flash_storage.h */
#ifndef FLASH_STORAGE_H
#define FLASH_STORAGE_H
#include <stdint.h>
uint16_t Flash_ReadSetpoint(void);
void     Flash_WriteSetpoint(uint16_t setpoint);
#endif