
#include <stdio.h>
#include <string.h>
#include "transport/isotp.h"
#include "uds/uds_core.h"
int main(){ uint8_t req[]={0x22,0xF1,0x90}; uint8_t fr[16][8]; size_t nf=isotp_pack_sf_ff(req,3,fr,16); isotp_rx_t rx; isotp_rx_init(&rx); uint8_t pdu[4096]; size_t plen=0; for(size_t i=0;i<nf;i++){ isotp_rx_feed(&rx,fr[i],pdu,&plen); } uint8_t resp[4096]; int r=uds_handle(pdu,plen,resp,sizeof(resp)); for(int i=0;i<r;i++) putchar(resp[i]); putchar('
'); return 0; }
