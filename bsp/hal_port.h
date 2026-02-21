
#ifndef HAL_PORT_H
#define HAL_PORT_H
#include <stdint.h>
#include <stddef.h>
int  hal_uart_tx(const uint8_t* data, size_t n);
void hal_uart_rx_start(void (*on_byte)(uint8_t));
int  hal_can_send(uint32_t id, const uint8_t* data, uint8_t dlc);
int  hal_can_recv(uint32_t* id, uint8_t* data, uint8_t* dlc);
int  hal_flash_erase(uint32_t off, uint32_t len);
int  hal_flash_prog(uint32_t off, const uint8_t* data, uint32_t len);
int  hal_flash_read(uint32_t off, uint8_t* data, uint32_t len);
uint32_t hal_time_ms(void);
#endif
