
#include <assert.h>
#include <string.h>
#include "uds/uds_core.h"
int main(){ uint8_t req[]={0x10,0x02}; uint8_t resp[32]; int r=uds_handle(req,2,resp,sizeof(resp)); assert(r==2 && resp[0]==0x50 && resp[1]==0x02); uint8_t r2[]={0x22,0xF1,0x90}; uint8_t buf[128]; int rlen=uds_handle(r2,3,buf,sizeof(buf)); assert(rlen>3 && buf[0]==0x62 && buf[1]==0xF1 && buf[2]==0x90); return 0; }
