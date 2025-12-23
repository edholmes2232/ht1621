/**
 * @file ht1621_port_stm32.c
 *
 * @author Ed Holmes (ed.holmes(at)me.com)
 * @brief HT1621 porting layer for STM32 HAL
 * @date 2025-11-09
 *
 */

#include "ht1621_port.h"

// main.h includes the HAL header for the correct STM32 family
#include "main.h"
#include "stm32f446xx.h"

void HT1621_Port_SetCSPin(uint8_t state)
{
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, state == 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

#if defined(HT1621_USE_GPIO_INTERFACE)

void HT1621_Port_Init(void)
{
    // GPIO pins are initialised in main()

    // Initialise DWT cycle counter for microsecond delay

    // Enable TRC
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    // Reset the cycle counter
    DWT->CYCCNT = 0;
    // Enable the cycle counter
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}
void HT1621_Port_SetWRPin(uint8_t state)
{
    HAL_GPIO_WritePin(LCD_CLK_GPIO_Port, LCD_CLK_Pin, state == 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void HT1621_Port_SetDataPin(uint8_t state)
{
    HAL_GPIO_WritePin(LCD_DATA_GPIO_Port, LCD_DATA_Pin, state == 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void HT1621_Port_DelayUS(uint32_t us)
{
    uint32_t start_tick = DWT->CYCCNT;
    uint32_t cycles_per_us = HAL_RCC_GetHCLKFreq() / 1000000;
    uint32_t delay_cycles = us * cycles_per_us;
    // Number of cycles to wait
    while ((DWT->CYCCNT - start_tick) < delay_cycles)
        ;
}

#elif defined(HT1621_USE_SPI_INTERFACE)

#include "spi.h"

// SPI port to use
#define HT1621_SPI_PORT hspi2

void HT1621_Port_Init(void)
{
    // SPI is initialised in main()
}

void HT1621_Port_SPITransmit(uint8_t *data, size_t length)
{
    // Transmit data over SPI using HAL
    HAL_SPI_Transmit(&HT1621_SPI_PORT, data, length, HAL_MAX_DELAY);
}

#endif