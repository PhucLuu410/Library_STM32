#include "ILI9341_T.h"

extern SPI_HandleTypeDef hspi2;



void ILI9341_T_SendData(uint8_t data)
{
	HAL_SPI_Transmit(&hspi2, &data , 1 ,HAL_MAX_DELAY);
}


