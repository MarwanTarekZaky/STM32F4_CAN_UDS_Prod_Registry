
#include "did_registry.h"
#include "hal_port.h"
#include "kv.h"
#include "image.h"
#include "dtc.h"
#include <string.h>
static int rd_str(const char* s, uint8_t* out, size_t m){ size_t n=strlen(s); if(n>m) return -1; memcpy(out,s,n); return (int)n; }
int did_rd_vin(uint8_t* out, size_t m){ return rd_str("WDB9634031A000001",out,m); }
int did_rd_sw(uint8_t* out, size_t m){ return rd_str("FW_1.0.0",out,m); }
int did_rd_ecu(uint8_t* out, size_t m){ return rd_str("STM32F4_CAN_UDS",out,m); }
int did_rd_uptime(uint8_t* out, size_t m){ if(m<4) return -1; uint32_t t=hal_time_ms(); out[0]=t>>24; out[1]=t>>16; out[2]=t>>8; out[3]=t; return 4; }
int did_rd_kv(uint8_t* out, size_t m){ uint8_t v[256]; int n=kv_get("cfg",v,sizeof(v)); if(n<0||n>(int)m) return -1; memcpy(out,v,n); return n; }
int did_wr_kv(const uint8_t* in, size_t n){ return kv_set("cfg",in,n); }
int did_rd_image_crc(uint8_t* out, size_t m){ if(m<4) return -1; uint32_t c; image_end(&c); out[0]=c>>24; out[1]=c>>16; out[2]=c>>8; out[3]=c; return 4; }
int did_rd_dtc_count(uint8_t* out, size_t m){ if(m<2) return -1; int n=dtc_count(); out[0]=(uint8_t)(n>>8); out[1]=(uint8_t)n; return 2; }
struct entry{ uint16_t did; did_read_fn r; did_write_fn w; };
static struct entry T[]={
  {0xF190,did_rd_vin,0},
  {0xF187,did_rd_sw,0},
  {0xF1A0,did_rd_ecu,0},
  {0xF1A1,did_rd_uptime,0},
  {0xF1B0,did_rd_kv,did_wr_kv},
  {0xF1B1,did_rd_image_crc,0},
  {0xF1B2,did_rd_dtc_count,0}
};
int did_lookup(uint16_t did, did_read_fn* r, did_write_fn* w){ for(size_t i=0;i<sizeof(T)/sizeof(T[0]);i++){ if(T[i].did==did){ if(r) *r=T[i].r; if(w) *w=T[i].w; return 0; } } return -1; }
