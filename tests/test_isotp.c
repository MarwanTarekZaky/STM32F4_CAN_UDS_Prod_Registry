
#include <assert.h>
#include <string.h>
#include "transport/isotp.h"
int main(){ const char* s="Hello ISO-TP"; uint8_t fr[16][8]; size_t nf=isotp_pack_sf_ff((const uint8_t*)s,strlen(s),fr,16); isotp_rx_t rx; isotp_rx_init(&rx); uint8_t out[128]; size_t out_len=0; for(size_t i=0;i<nf;i++) isotp_rx_feed(&rx,fr[i],out,&out_len); assert(out_len==strlen(s)); assert(memcmp(out,s,out_len)==0); return 0; }
