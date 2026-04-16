#include "spi.h"

// SPI timeout period
#define SPI_TIMEOUT_MS          10

extern SPI_HandleTypeDef hspi2;

// SPI write command
void EPD_W21_WriteCMD(uint8_t command)
{
    HAL_GPIO_WritePin(EPAP_CS_N_GPIO_Port, EPAP_CS_N_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(EPAP_D_C_GPIO_Port, EPAP_D_C_Pin, GPIO_PIN_RESET); // D/C# 0:command 1:data
    taskNotifySPI(&hspi2, &command, 1, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(EPAP_CS_N_GPIO_Port, EPAP_CS_N_Pin, GPIO_PIN_SET);
}

// SPI write data
void EPD_W21_WriteDATA(uint8_t data)
{
    HAL_GPIO_WritePin(EPAP_CS_N_GPIO_Port, EPAP_CS_N_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(EPAP_D_C_GPIO_Port, EPAP_D_C_Pin, GPIO_PIN_SET); // D/C# 0:command 1:data
    taskNotifySPI(&hspi2, &data, 1, SPI_TIMEOUT_MS);
    HAL_GPIO_WritePin(EPAP_CS_N_GPIO_Port, EPAP_CS_N_Pin, GPIO_PIN_SET);
}
