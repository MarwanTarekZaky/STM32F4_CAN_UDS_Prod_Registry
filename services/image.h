
#ifndef IMAGE_H
#define IMAGE_H
#include <stddef.h>
#include <stdint.h>
int image_begin(uint32_t base, uint32_t size);
int image_write(const uint8_t* data, size_t n);
int image_end(uint32_t* crc);
#endif
