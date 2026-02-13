/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2024 Blackhawk Enterprise
 *
 * Board definition for GDS T200 R4 (RAK4630-based)
 *
 * Notes:
 *   - LEDs are controlled via I2C to SAMD21 keypad controller, not GPIO.
 *     Set LEDS_NUMBER=0 to disable GPIO LED code in bootloader.
 *   - No DFU button on this board.
 *   - Uses external 32kHz crystal (LFXO).
 */

#ifndef GDS_T200_R4_H
#define GDS_T200_R4_H

/*------------------------------------------------------------------*/
/* LED
 *------------------------------------------------------------------*/
// T200 R4 has no direct GPIO LEDs -- they are driven by SAMD21 over I2C.
// Bootloader DFU status is indicated by BLE advertisement name instead.
#define LEDS_NUMBER       0

/*------------------------------------------------------------------*/
/* BUTTON
 *------------------------------------------------------------------*/
// No DFU button on this board

//--------------------------------------------------------------------+
// BLE OTA
//--------------------------------------------------------------------+
#define BLEDIS_MANUFACTURER  "Blackhawk Enterprise"
#define BLEDIS_MODEL         "GDS T200 R4"
#define DEVICE_NAME          "T200_DFU"

//--------------------------------------------------------------------+
// USB
//--------------------------------------------------------------------+
// Disable UF2 drag-and-drop mass storage drive.
// CDC serial DFU and BLE OTA remain available.
// See tusb_config.h for how DISABLE_UF2 suppresses CFG_TUD_MSC.
#define DISABLE_UF2           1

#define USB_DESC_VID          0x239A
#define USB_DESC_UF2_PID      0x0029
#define USB_DESC_CDC_ONLY_PID 0x002A

#define UF2_PRODUCT_NAME      "GDS T200 R4"
#define UF2_BOARD_ID          "nRF52840-GDS-T200-R4"
#define UF2_INDEX_URL         "https://www.blackhawkenterprise.com"

#endif // GDS_T200_R4_H
