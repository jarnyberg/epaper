#include "epaper.h"
#include <string.h>

#define EPD_WIDTH   800
#define EPD_HEIGHT  480
#define EPD_ARRAY   (EPD_WIDTH * EPD_HEIGHT / 8)

static uint8_t buffer[EPD_ARRAY];

/* ================= HARDWARE CONTROL ================= */

static void EPD_Reset(void)
{
    HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(200);
    HAL_GPIO_WritePin(RST_GPIO_Port, RST_Pin, GPIO_PIN_SET);
    HAL_Delay(200);
}

static void EPD_WaitBusy(void)
{
    // UC8179: BUSY LOW = busy, HIGH = idle
    while(HAL_GPIO_ReadPin(BUSY_GPIO_Port, BUSY_Pin) == GPIO_PIN_RESET)
    {
        HAL_Delay(5);
    }
}

/* ================= INITIALIZATION ================= */

void EPD_Init(void)
{
    EPD_Reset();

    // Power setting
    EPD_W21_WriteCMD(0x01);
    EPD_W21_WriteDATA(0x07);
    EPD_W21_WriteDATA(0x07);
    EPD_W21_WriteDATA(0x3F);
    EPD_W21_WriteDATA(0x3F);

    // Booster soft start
    EPD_W21_WriteCMD(0x06);
    EPD_W21_WriteDATA(0x17);
    EPD_W21_WriteDATA(0x17);
    EPD_W21_WriteDATA(0x28);
    EPD_W21_WriteDATA(0x17);

    // Power on
    EPD_W21_WriteCMD(0x04);
    EPD_WaitBusy();

    // Panel setting
    EPD_W21_WriteCMD(0x00);
    EPD_W21_WriteDATA(0x1F);

    // Resolution 800×480
    EPD_W21_WriteCMD(0x61);
    EPD_W21_WriteDATA(0x03);  // 800 >> 8
    EPD_W21_WriteDATA(0x20);  // 800 & 0xFF
    EPD_W21_WriteDATA(0x01);  // 480 >> 8
    EPD_W21_WriteDATA(0xE0);  // 480 & 0xFF

    // Data entry mode (REQUIRED)
    EPD_W21_WriteCMD(0x11);
    EPD_W21_WriteDATA(0x03);

    // VCOM and data interval
    EPD_W21_WriteCMD(0x50);
    EPD_W21_WriteDATA(0x10);
    EPD_W21_WriteDATA(0x07);

    // TCON
    EPD_W21_WriteCMD(0x60);
    EPD_W21_WriteDATA(0x22);
}

/* ================= IMAGE MEMORY ================= */

static void EPD_WriteOldImage(uint8_t color)
{
    EPD_W21_WriteCMD(0x10);
    for(uint32_t i = 0; i < EPD_ARRAY; i++)
        EPD_W21_WriteDATA(color);
}

static void EPD_WriteNewImage(uint8_t *buf)
{
    EPD_W21_WriteCMD(0x13);
    for(uint32_t i = 0; i < EPD_ARRAY; i++)
        EPD_W21_WriteDATA(buf[i]);
}

/* ================= DISPLAY UPDATE ================= */

void EPD_Update(void)
{
    EPD_W21_WriteCMD(0x12);   // Display refresh
    HAL_Delay(10);
    EPD_WaitBusy();
}

/* ================= TEST PATTERN ================= */

void EPD_TestPattern(void)
{
    memset(buffer, 0xFF, sizeof(buffer));  // white background

    // vertical black bars
    for(uint32_t y = 0; y < EPD_HEIGHT; y++)
    {
        for(uint32_t x = 0; x < EPD_WIDTH; x++)
        {
            if((x / 50) % 2 == 0)
            {
                uint32_t index = (x + y * EPD_WIDTH) / 8;
                buffer[index] &= ~(0x80 >> (x % 8));
            }
        }
    }

    EPD_WriteOldImage(0xFF);      // previous frame = white
    EPD_WriteNewImage(buffer);    // new frame = pattern
    EPD_Update();
}
