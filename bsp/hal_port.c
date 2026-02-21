
#include "hal_port.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static void (*g_rx)(uint8_t)=0;
int hal_uart_tx(const uint8_t* d, size_t n){ return (int)fwrite(d,1,n,stdout); }
void hal_uart_rx_start(void (*on_byte)(uint8_t)){ g_rx=on_byte; }
int hal_can_send(uint32_t id, const uint8_t* data, uint8_t dlc){ (void)id; (void)data; (void)dlc; return 0; }
int hal_can_recv(uint32_t* id, uint8_t* data, uint8_t* dlc){ (void)id; (void)data; (void)dlc; return -1; }
int hal_flash_erase(uint32_t off, uint32_t len){ FILE* f=fopen("flash.bin","r+b"); if(!f) f=fopen("flash.bin","w+b"); if(!f) return -1; fseek(f,0,SEEK_END); long sz=ftell(f); if(sz < (long)(off+len)){ fseek(f,0,SEEK_END); for(uint32_t i=sz;i<off+len;i++) fputc(0xFF,f); } fseek(f,off,SEEK_SET); for(uint32_t i=0;i<len;i++) fputc(0xFF,f); fclose(f); return 0; }
int hal_flash_prog(uint32_t off, const uint8_t* data, uint32_t len){ FILE* f=fopen("flash.bin","r+b"); if(!f) f=fopen("flash.bin","w+b"); if(!f) return -1; fseek(f,off,SEEK_SET); fwrite(data,1,len,f); fclose(f); return 0; }
int hal_flash_read(uint32_t off, uint8_t* data, uint32_t len){ FILE* f=fopen("flash.bin","rb"); if(!f) return -1; fseek(f,off,SEEK_SET); size_t r=fread(data,1,len,f); fclose(f); return r==(size_t)len?0:-1; }
uint32_t hal_time_ms(void){ struct timespec ts; clock_gettime(CLOCK_REALTIME,&ts); return (uint32_t)(ts.tv_sec*1000ull + ts.tv_nsec/1000000ull); }
