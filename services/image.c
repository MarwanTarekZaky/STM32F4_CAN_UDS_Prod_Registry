
#include "image.h"
#include "hal_port.h"
#include "crc32.h"
static uint32_t g_base; static uint32_t g_size; static uint32_t g_w; static uint32_t g_crc;
int image_begin(uint32_t base, uint32_t size){ g_base=base; g_size=size; g_w=0; g_crc=0; return hal_flash_erase(g_base,g_size); }
int image_write(const uint8_t* data, size_t n){ if(g_w+n>g_size) return -1; int r=hal_flash_prog(g_base+g_w,data,n); if(r<0) return r; g_crc^=crc32(data,(unsigned)n); g_w+=n; return 0; }
int image_end(uint32_t* crc){ *crc=g_crc; return 0; }
