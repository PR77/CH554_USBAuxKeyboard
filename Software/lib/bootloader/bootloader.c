/********************************** (C) COPYRIGHT *******************************
* File Name     : BOOTLOADER.h
* Author        : Paul Raspa (PR77)
* License       : MIT
* Version       : V1.0
* Date          : 2024/12/17
* Description   : CH554 Bootloader entry
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include <compiler.h>
#include <string.h>
#include <stdlib.h>
#include "ch554.h"
#include "bootloader.h"
#include "bootloader_cfg.h"

SBIT(BOOTLOADER_REQUEST, BOOTLOADER_PORT, BOOTLOADER_PIN);

static uint16_t applicationTriggerRequested = 0;

void bootloader_initialise(void) {

    BOOTLOADER_MOD_OC = BOOTLOADER_MOD_OC & ~(1 << BOOTLOADER_PIN);
    BOOTLOADER_DIR_PU = BOOTLOADER_DIR_PU | (1 << BOOTLOADER_PIN);

    applicationTriggerRequested = 0;
}

inline uint8_t bootloader_checkBootloaderRequest(void) {
    
    // BOOTLOADER_REQUEST input is active LOW or check for BOOTLOADER_APPLICATION_KEY
    return (!BOOTLOADER_REQUEST || (applicationTriggerRequested == BOOTLOADER_APPLICATION_KEY));
}

void bootloader_applicationTriggerRequest(uint16_t requestKey) {

    if (requestKey == BOOTLOADER_APPLICATION_KEY) {
        applicationTriggerRequested = BOOTLOADER_APPLICATION_KEY;
    }
}

void (* __code bootloader_enter)(void) = BOOT_LOAD_ADDR;