/*
 * ILI9341.c
 *
 *  Created on: Oct 29, 2024
 *      Author: luuph
 */
#include "ILI9341.h"
#include <math.h>
extern SPI_HandleTypeDef hspi1;

const uint8_t font5x7[] = {
    // ASCII 32 - Space
    0x00, 0x00, 0x00, 0x00, 0x00, // 32 - Space
    // ASCII 33 - !
    0x00, 0x00, 0x5E, 0x00, 0x00, // 33 - !
    // ASCII 34 - "
    0x00, 0x1C, 0x00, 0x1C, 0x00, // 34 - "
    // ASCII 35 - #
    0x36, 0x3F, 0x36, 0x3F, 0x36, // 35 - #
    // ASCII 36 - $
    0x12, 0x3E, 0x12, 0x3E, 0x10, // 36 - $
    // ASCII 37 - %
    0x23, 0x12, 0x08, 0x04, 0x02, // 37 - %
    // ASCII 38 - &
    0x1E, 0x21, 0x15, 0x12, 0x0D, // 38 - &
    // ASCII 39 - '
    0x00, 0x00, 0x1E, 0x00, 0x00, // 39 - '
    // ASCII 40 - (
    0x0E, 0x11, 0x00, 0x00, 0x00, // 40 - (
    // ASCII 41 - )
    0x00, 0x11, 0x0E, 0x00, 0x00, // 41 - )
    // ASCII 42 - *
    0x1A, 0x1C, 0x1A, 0x00, 0x00, // 42 - *
    // ASCII 43 - +
    0x04, 0x04, 0x3E, 0x04, 0x04, // 43 - +
    // ASCII 44 - ,
    0x00, 0x00, 0x0C, 0x08, 0x00, // 44 - ,
    // ASCII 45 - -
    0x00, 0x00, 0x1C, 0x00, 0x00, // 45 - -
    // ASCII 46 - .
    0x00, 0x00, 0x0C, 0x00, 0x00, // 46 - .
    // ASCII 47 - /
    0x02, 0x04, 0x08, 0x10, 0x00, // 47 - /
    // ASCII 48 - 0
    0x3E, 0x41, 0x41, 0x41, 0x3E, // 48 - 0
    // ASCII 49 - 1
    0x00, 0x42, 0xFF, 0x00, 0x00, // 49 - 1
    // ASCII 50 - 2
    0x42, 0xC2, 0xA2, 0x92, 0x8E, // 50 - 2
    // ASCII 51 - 3
    0x21, 0x41, 0x89, 0x89, 0x76, // 51 - 3
    // ASCII 52 - 4
    0x18, 0x14, 0x12, 0xFF, 0x10, // 52 - 4
    // ASCII 53 - 5
    0x4F, 0x89, 0x89, 0x89, 0x71, // 53 - 5
    // ASCII 54 - 6
    0x7E, 0x91, 0x91, 0x91, 0x62, // 54 - 6
    // ASCII 55 - 7
    0x01, 0x01, 0xF1, 0x09, 0x07, // 55 - 7
    // ASCII 56 - 8
    0x76, 0x89, 0x89, 0x89, 0x76, // 56 - 8
    // ASCII 57 - 9
    0x4E, 0x91, 0x91, 0x91, 0x7E, // 57 - 9
    // ASCII 58 - :
    0x00, 0x6C, 0x6C, 0x00, 0x00, // 58 - :
    // ASCII 59 - ;
    0x00, 0x5C, 0x6C, 0x00, 0x00, // 59 - ;
    // ASCII 60 - <
    0x08, 0x14, 0x22, 0x41, 0x00, // 60 - <
    // ASCII 61 - =
    0x14, 0x14, 0x14, 0x14, 0x14, // 61 - =
    // ASCII 62 - >
    0x00, 0x41, 0x22, 0x14, 0x08, // 62 - >
    // ASCII 63 - ?
    0x02, 0x01, 0xA1, 0x09, 0x06, // 63 - ?
    // ASCII 64 - @
    0x3E, 0x41, 0x5D, 0x55, 0x1E, // 64 - @
    // ASCII 65 - A
    0xFE, 0x09, 0x09, 0x09, 0xFE, // 65 - A
    // ASCII 66 - B
    0xFF, 0x91, 0x91, 0x91, 0x6E, // 66 - B
    // ASCII 67 - C
    0x3E, 0x41, 0x41, 0x41, 0x22, // 67 - C
    // ASCII 68 - D
    0xFF, 0x41, 0x41, 0x41, 0x3E, // 68 - D
    // ASCII 69 - E
    0xFF, 0x91, 0x91, 0x91, 0x91, // 69 - E
    // ASCII 70 - F
    0xFF, 0x11, 0x11, 0x11, 0x01, // 70 - F
    // ASCII 71 - G
    0x3E, 0x41, 0x91, 0x91, 0xF2, // 71 - G
    // ASCII 72 - H
    0xFF, 0x08, 0x08, 0x08, 0xFF, // 72 - H
    // ASCII 73 - I
    0x00, 0x41, 0xFF, 0x41, 0x00, // 73 - I
    // ASCII 74 - J
    0x20, 0x40, 0x41, 0x3F, 0x01, // 74 - J
    // ASCII 75 - K
    0xFF, 0x08, 0x14, 0x22, 0x41, // 75 - K
    // ASCII 76 - L
    0xFF, 0x40, 0x40, 0x40, 0x40, // 76 - L
    // ASCII 77 - M
    0xFF, 0x02, 0x0C, 0x02, 0xFF, // 77 - M
    // ASCII 78 - N
    0xFF, 0x04, 0x08, 0x10, 0xFF, // 78 - N
    // ASCII 79 - O
    0x3E, 0x41, 0x41, 0x41, 0x3E, // 79 - O
    // ASCII 80 - P
    0xFF,
};





void ILI9341_SendData(uint8_t data) {
	HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, 1);
	HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);
}

void ILI9341_SendCommand(uint8_t command) {
	HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, 0);
	HAL_SPI_Transmit(&hspi1, &command, 1, HAL_MAX_DELAY);
}

void ILI9341_SWReset(void) {
	ILI9341_SendCommand(ILI9341_SWRESET);
}

void ILI9341_SleepOut(void) {
	ILI9341_SendCommand(ILI9341_SLPOUT);
}

void ILI9341_DisplayOn(void) {
	ILI9341_SendCommand(ILI9341_DISPON);
}

void ILI9341_ReadDisplayStatus(void) {
	ILI9341_SendCommand(0x09);
	ILI9341_SendData(0x80);
	ILI9341_SendData(0x53);
	ILI9341_SendData(0x04);
	ILI9341_SendData(0x00);
}

void ILI9341_SetAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
	ILI9341_SendCommand(ILI9341_CASET);
	ILI9341_SendData(x0 >> 8);
	ILI9341_SendData(x0 & 0xFF);
	ILI9341_SendData(x1 >> 8);
	ILI9341_SendData(x1 & 0xFF);

	ILI9341_SendCommand(ILI9341_PASET);
	ILI9341_SendData(y0 >> 8);
	ILI9341_SendData(y0 & 0xFF);
	ILI9341_SendData(y1 >> 8);
	ILI9341_SendData(y1 & 0xFF);
}

void ILI9341_Init(void) {
	// Software reset
	ILI9341_SendCommand(ILI9341_SWRESET);
	HAL_Delay(100);

	// Exit sleep mode
	ILI9341_SendCommand(ILI9341_SLPOUT);
	HAL_Delay(120);

	// Set the pixel format
	ILI9341_SendCommand(ILI9341_PIXFMT);
	ILI9341_SendData(0x55); // 16-bit color
	HAL_Delay(10);

	ILI9341_SendCommand(ILI9341_MADCTL);
	ILI9341_SendData(MADCTL_BGR);

	// Set the frame rate control
	ILI9341_SendCommand(ILI9341_FRMCTR1);
	ILI9341_SendData(0x00);
	ILI9341_SendData(0x18);

	// Set display function control
	ILI9341_SendCommand(ILI9341_DFUNCTR);
	ILI9341_SendData(0x08);
	ILI9341_SendData(0x82);
	ILI9341_SendData(0x27);

	// Set gamma correction
	ILI9341_SendCommand(ILI9341_GAMMASET);
	ILI9341_SendData(0x01);

	// More gamma settings
	ILI9341_SendCommand(ILI9341_GMCTRP1);
	ILI9341_SendData(0x0F);
	ILI9341_SendData(0x31);
	ILI9341_SendData(0x2B);
	ILI9341_SendData(0x0C);
	ILI9341_SendData(0x0E);
	ILI9341_SendData(0x08);
	ILI9341_SendData(0x4E);
	ILI9341_SendData(0xF1);
	ILI9341_SendData(0x37);
	ILI9341_SendData(0x07);
	ILI9341_SendData(0x10);
	ILI9341_SendData(0x03);
	ILI9341_SendData(0x0E);
	ILI9341_SendData(0x09);
	ILI9341_SendData(0x00);

	ILI9341_SendCommand(ILI9341_GMCTRN1);
	ILI9341_SendData(0x00);
	ILI9341_SendData(0x0E);
	ILI9341_SendData(0x14);
	ILI9341_SendData(0x03);
	ILI9341_SendData(0x11);
	ILI9341_SendData(0x07);
	ILI9341_SendData(0x31);
	ILI9341_SendData(0xC1);
	ILI9341_SendData(0x48);
	ILI9341_SendData(0x08);
	ILI9341_SendData(0x0F);
	ILI9341_SendData(0x0C);
	ILI9341_SendData(0x31);
	ILI9341_SendData(0x36);
	ILI9341_SendData(0x0F);

	// Turn on display
	ILI9341_SendCommand(ILI9341_DISPON);
	HAL_Delay(120);
}

void ILI9341_FillScreen(uint16_t color) {
	ILI9341_SetAddrWindow(0, 0, ILI9341_TFTWIDTH - 1, ILI9341_TFTHEIGHT - 1);

	uint32_t totalPixels = ILI9341_TFTWIDTH * ILI9341_TFTHEIGHT;

	ILI9341_SendCommand(ILI9341_RAMWR);

	for (uint32_t i = 0; i < totalPixels; i++) {
		ILI9341_SendData(color >> 8);
		ILI9341_SendData(color & 0xFF);
	}
}

void ILI9341_MemoryWrite(uint8_t data) {
	ILI9341_SendCommand(ILI9341_RAMWR);
	ILI9341_SendData(data);
}

void ILI9341_ColorSet(uint8_t colorSet) {
	ILI9341_SendCommand(0x2D);
	ILI9341_SendData(colorSet);
}

void ILI9341_GotoXY(uint16_t x, uint16_t y) {
	ILI9341_SetAddrWindow(x, y, x, y);
}

void ILI9341_MemoryAccessControl(void) {
	ILI9341_SendCommand(0x36);

}

void ILI9341_WriteChar(char ch) {
	ILI9341_SendCommand(0x2C);

}

void ILI9341_DrawPixel(int16_t x, int16_t y, uint16_t color) {
	if ((x >= 0) && (x < ILI9341_TFTWIDTH) && (y >= 0)
			&& (y < ILI9341_TFTHEIGHT)) {
		ILI9341_SetAddrWindow(x, y, x, y);
		ILI9341_SendCommand(ILI9341_RAMWR);
		ILI9341_SendData(color >> 8);
		ILI9341_SendData(color & 0xFF);
	}
}

void ILI9341_DrawRectangle(int16_t x, int16_t y, int16_t width, int16_t length,
		uint16_t color) {
	for (int a = x; a < width; a++) {
		for (int i = y; i < length; i++) {
			ILI9341_DrawPixel(i, a, color);
		}
	}
}

void ILI9341_DrawChar(char ch , uint8_t x ,uint8_t y)
{
	for (int a = ch - (32 - (ch - 32)*4) ; a < ((ch - (32 - (ch - 32)*4)) + 5); a++)
	{
		for (int i = 0; i < 8; i++)
		{
			if ((font5x7[a] >> i & 0x01) == 1)
			{
				ILI9341_DrawPixel(x, y+i, ILI9341_BLACK);
			}
		}
		x++;
	}
}

void ILI9341_DrawString(char *st,uint8_t x ,uint8_t y)
{
	while(*st != '\0')
	{
		ILI9341_DrawChar(*st , x , y);
		st++;
		x = x + 8;
	}
}
