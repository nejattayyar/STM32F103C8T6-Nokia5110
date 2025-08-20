#include "Nokia5110.h"
#include "font6x8.h"  // ASCII tablosu
extern SPI_HandleTypeDef hspi1;
extern const uint8_t font6x8[][6];

void NOKIA_LCD_Reset(void){
    LCD_RST_LOW();
    HAL_Delay(50);
    LCD_RST_HIGH();
}

// Byte yazma (SPI üzerinden)
void NOKIA_LCD_WriteByte(uint8_t data, uint8_t isData){
    if(isData) LCD_DC_HIGH();
    else LCD_DC_LOW();

    LCD_CS_LOW();
    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);
    LCD_CS_HIGH();
}
void NOKIA_LCD_SetCursor(uint8_t x, uint8_t y) {
    // x: 0–83, y: 0–5 (çünkü her satır 8 piksel yüksek)
    NOKIA_LCD_WriteByte(0x80 | x, 0); // X adresi
    NOKIA_LCD_WriteByte(0x40 | y, 0); // Y adresi
}

void NOKIA_LCD_Clear(void){
    for(int i=0; i<504; i++)
        NOKIA_LCD_WriteByte(0x00, 1);
    NOKIA_LCD_SetCursor(0,0);
}

void NOKIA_LCD_Init(void){
    NOKIA_LCD_Reset();

    // Extended komut seti
    NOKIA_LCD_WriteByte(0x21, 0); // komut
    NOKIA_LCD_WriteByte(0x80 | 0x3C, 0); // kontrast

    // LCD bias ve sıcaklık kontrolü (datasheet önerisi)
    NOKIA_LCD_WriteByte(0x04, 0);   // temp coefficient
    NOKIA_LCD_WriteByte(0x14, 0);   // bias system

    // Normal komut seti
    NOKIA_LCD_WriteByte(0x20, 0); // komut
    NOKIA_LCD_WriteByte(0x0C, 0); // display normal mod

    // Cursor’u (0,0)’a çek
    NOKIA_LCD_SetCursor(0,0);
}

// Tek karakter yazdırma
void NOKIA_LCD_WriteChar(char c) {
    if (c < 32 || c > 127) {
        c = ' ';  // desteklenmeyen karakter boşluk olsun
    }

    for (int i = 0; i < 6; i++) {
        NOKIA_LCD_WriteByte(font6x8[c - 32][i], 1);  // 1 → data (komut değil)
    }
    NOKIA_LCD_WriteByte(0x00, 1); // karakterler arası boşluk
}
// String yazdırma
void NOKIA_LCD_WriteString(char* str) {
    while (*str) {
        NOKIA_LCD_WriteChar(*str++);
    }
}
void NOKIA_LCD_TestContrast(void) {
   for (uint8_t contrast = 60; contrast < 62; contrast++) {
        // Extended instruction set
        NOKIA_LCD_WriteByte(0x21, 0);
        NOKIA_LCD_WriteByte(0x80 | contrast, 0);  // kontrast değeri
        // Normal mode
        NOKIA_LCD_WriteByte(0x20, 0);
        NOKIA_LCD_WriteByte(0x0C, 0);

        NOKIA_LCD_Clear();
        NOKIA_LCD_WriteString("Test");

        HAL_Delay(200);  // kontrast geçişini görebilmek için
    }
}


