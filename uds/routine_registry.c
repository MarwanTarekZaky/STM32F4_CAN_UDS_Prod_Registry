
#include "routine_registry.h"
#include "hal_port.h"
#include "crc32.h"
#include "dtc.h"
#include <string.h>
int rt_crc_region(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len){ if(in_len<8||*out_len<4) return -1; uint32_t off=(in[0]<<24)|(in[1]<<16)|(in[2]<<8)|in[3]; uint32_t len=(in[4]<<24)|(in[5]<<16)|(in[6]<<8)|in[7]; if(len>4096) return -1; uint8_t buf[4096]; if(hal_flash_read(off,buf,len)<0) return -1; uint32_t c=crc32(buf,len); out[0]=c>>24; out[1]=c>>16; out[2]=c>>8; out[3]=c; *out_len=4; return 0; }
int rt_erase_region(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len){ if(in_len<8) return -1; uint32_t off=(in[0]<<24)|(in[1]<<16)|(in[2]<<8)|in[3]; uint32_t len=(in[4]<<24)|(in[5]<<16)|(in[6]<<8)|in[7]; return hal_flash_erase(off,len); }
int rt_echo(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len){ if(*out_len<in_len) return -1; memcpy(out,in,in_len); *out_len=in_len; return 0; }
int rt_dtc_snapshot(const uint8_t* in, uint16_t in_len, uint8_t* out, uint16_t* out_len){ int n=dtc_count(); if(*out_len<2+4*n) return -1; out[0]=(uint8_t)(n>>8); out[1]=(uint8_t)n; for(int i=0;i<n;i++){ uint32_t c; dtc_get(i,&c); out[2+4*i]=c>>24; out[3+4*i]=c>>16; out[4+4*i]=c>>8; out[5+4*i]=c; } *out_len=2+4*n; return 0; }
struct item{ uint16_t id; routine_start_fn start; };
static struct item R[]={ {0x0101,rt_crc_region}, {0x0102,rt_erase_region}, {0x0201,rt_echo}, {0x0301,rt_dtc_snapshot} };
int routine_lookup(uint16_t rid, routine_start_fn* s){ for(size_t i=0;i<sizeof(R)/sizeof(R[0]);i++){ if(R[i].id==rid){ *s=R[i].start; return 0; } } return -1; }
