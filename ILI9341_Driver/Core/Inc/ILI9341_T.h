
#include "stm32f1xx_hal.h" // Adjust according to your STM32 series
#include "main.h"
// Define commands
#define XPT2046_CMD_READ_X 0x98
#define XPT2046_CMD_READ_Y 0xD8
#define XPT2046_CMD_READ_Z1 0xB0
#define XPT2046_CMD_READ_Z2 0xC0


void ILI9341_T_SendData(uint8_t data);
