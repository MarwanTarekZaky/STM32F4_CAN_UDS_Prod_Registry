
#ifndef DID_REGISTRY_H
#define DID_REGISTRY_H
#include <stdint.h>
#include <stddef.h>
typedef int (*did_read_fn)(uint8_t* out, size_t m);
typedef int (*did_write_fn)(const uint8_t* in, size_t n);
int did_lookup(uint16_t did, did_read_fn* r, did_write_fn* w);
int did_rd_vin(uint8_t* out, size_t m);
int did_rd_sw(uint8_t* out, size_t m);
int did_rd_ecu(uint8_t* out, size_t m);
int did_rd_uptime(uint8_t* out, size_t m);
int did_rd_kv(uint8_t* out, size_t m);
int did_wr_kv(const uint8_t* in, size_t n);
int did_rd_image_crc(uint8_t* out, size_t m);
int did_rd_dtc_count(uint8_t* out, size_t m);
#endif
