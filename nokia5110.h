#ifndef NOKIA5110_H
#define NOKIA5110_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

// SPI ve Pinleri
extern SPI_HandleTypeDef hspi1;
#define LCD_CS_LOW()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define LCD_CS_HIGH() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)
#define LCD_DC_LOW()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET)
#define LCD_DC_HIGH() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET)
#define LCD_RST_LOW() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET)
#define LCD_RST_HIGH() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET)

// Fonksiyon prototipleri
void NOKIA_LCD_Init(void);
void NOKIA_LCD_Reset(void);
void NOKIA_LCD_Clear(void);
void NOKIA_LCD_WriteByte(uint8_t data, uint8_t isData);
void NOKIA_LCD_WriteChar(char c);
void NOKIA_LCD_WriteString(char* str);
void NOKIA_LCD_TestContrast(void);
void NOKIA_LCD_SetCursor(uint8_t, uint8_t);
#endif
