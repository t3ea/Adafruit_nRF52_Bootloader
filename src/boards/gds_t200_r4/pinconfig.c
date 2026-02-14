#include "boards.h"
#include "uf2/configkeys.h"
#include "nrf_gpio.h"

// Pin 33 = P1.01 = power enable latch
// OR'd with power button in hardware: either HIGH keeps power on.
// During bootloader, we control this pin so that:
//   - Normal boot: LOW (user holds button, app will latch HIGH)
//   - BLE DFU mode: HIGH (no button/USB, latch power for transfer)
//   - Teardown: LOW (release latch; USB or button holds power,
//     or device powers off for clean cold boot after BLE DFU)
#define PWR_EN_PIN  33

void board_init2(void) {
    nrf_gpio_cfg_output(PWR_EN_PIN);

    if (NRF_POWER->GPREGRET == 0xA8) {
        // BLE OTA DFU mode -- latch power for duration of transfer
        nrf_gpio_pin_set(PWR_EN_PIN);
    } else {
        // Normal boot -- user holds button, app will latch later
        nrf_gpio_pin_clear(PWR_EN_PIN);
    }
}

void board_teardown2(void) {
    // Drive LOW: release power latch.
    // - Normal boot: user holds button, app latches HIGH in initVariant()
    // - USB connected: USB power holds, app latches HIGH in initVariant()
    // - After BLE DFU: device powers off for clean cold boot with new firmware
    nrf_gpio_cfg_output(PWR_EN_PIN);
    nrf_gpio_pin_clear(PWR_EN_PIN);
}

__attribute__((used, section(".bootloaderConfig")))
const uint32_t bootloaderConfig[] =
{
  /* CF2 START */
  CFG_MAGIC0, CFG_MAGIC1,                       // magic
  5, 100,                                       // used entries, total entries

  204, 0x100000,                                // FLASH_BYTES = 0x100000 (1MB)
  205, 0x40000,                                 // RAM_BYTES = 0x40000 (256KB)
  208, (USB_DESC_VID << 16) | USB_DESC_UF2_PID, // BOOTLOADER_BOARD_ID = USB VID+PID
  209, 0xada52840,                              // UF2_FAMILY = 0xada52840
  210, 0x20,                                    // PINS_PORT_SIZE = PA_32

  0, 0, 0, 0, 0, 0, 0, 0
  /* CF2 END */
};
