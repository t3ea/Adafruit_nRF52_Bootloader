MCU_SUB_VARIANT = nrf52840
SD_VERSION = 6.1.1

# Disable UF2 drag-and-drop mass storage (keeps CDC serial DFU and BLE OTA).
# Must be a CFLAG because tusb_config.h does not include board.h.
CFLAGS += -DDISABLE_UF2
