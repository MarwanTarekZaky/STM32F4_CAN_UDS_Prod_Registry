
#ifndef ROUTINE_REGISTRY_H
#define ROUTINE_REGISTRY_H
#include <stdint.h>
#include <stddef.h>
typedef int (*routine_start_fn)(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len);
int routine_lookup(uint16_t rid, routine_start_fn* s);
int rt_crc_region(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len);
int rt_erase_region(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len);
int rt_echo(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len);
int rt_dtc_snapshot(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len);
#endif
