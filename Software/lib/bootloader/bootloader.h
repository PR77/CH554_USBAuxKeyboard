/********************************** (C) COPYRIGHT *******************************
* File Name     : BOOTLOADER.H
* Author        : Paul Raspa (PR77)
* License       : MIT
* Version       : V1.0
* Date          : 2024/12/17
* Description   : CH554 Bootloader entry
*******************************************************************************/

#ifndef __CH554_BOOTLOADER_H__
#define __CH554_BOOTLOADER_H__

#include <stdint.h>
#include "ch554.h"

#define BOOTLOADER_APPLICATION_KEY      0x5AA5

extern void bootloader_initialise(void);
inline uint8_t bootloader_checkBootloaderRequest(void);
void bootloader_applicationTriggerRequest(uint16_t requestKey);
extern void (* __code bootloader_enter)(void);

#endif // __CH554_BOOTLOADER_H__