#ifndef HT1621_PORT_H_
#define HT1621_PORT_H_

#include <stddef.h>
#include <stdint.h>

// ------------ Interface selection (Only one should be defined) ------------ //

// #define HT1621_USE_GPIO_INTERFACE // Use GPIO Bit Banging Interface
#define HT1621_USE_SPI_INTERFACE // Use SPI Interface

// ---------------- User to implement the following functions --------------- //

/**
 * @brief Initialize the HT1621 port layer (Called in HT1621_Init())
 */
void HT1621_Port_Init(void);

/**
 * @brief Set the CS pin state. Used by both GPIO and SPI interfaces.
 *
 * @param state 0 or 1
 */
void HT1621_Port_SetCSPin(uint8_t state);

#if defined(HT1621_USE_GPIO_INTERFACE)

/**
 * @brief Set the WR pin state
 *
 * @param state 0 or 1
 */
void HT1621_Port_SetWRPin(uint8_t state);

/**
 * @brief Set the Data pin state
 *
 * @param state 0 or 1
 */
void HT1621_Port_SetDataPin(uint8_t state);

/**
 * @brief Delay for specified microseconds
 *
 * @param us Microseconds to delay
 */
void HT1621_Port_DelayUS(uint32_t us);

#elif defined(HT1621_USE_SPI_INTERFACE)

/**
 * @brief Transmit data over SPI. CPOL = 1, CPHA = 1
 *
 * @param data Pointer to data buffer
 * @param length Length of data in bytes
 */
void HT1621_Port_SPITransmit(uint8_t *data, size_t length);

#endif

#endif