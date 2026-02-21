
#include "uds_core.h"
#include <string.h>
#include <stdint.h>
#include "did_registry.h"
#include "routine_registry.h"
#include "image.h"
#include "kv.h"
#include "dtc.h"
int uds_handle(const uint8_t* q, size_t n, uint8_t* r, size_t m){ if(n==0) return 0; uint8_t sid=q[0]; if(sid==0x10){ if(n<2) return 0; r[0]=0x50; r[1]=q[1]; return 2; } if(sid==0x3E){ r[0]=0x7E; return 1; } if(sid==0x27){ if(n<2) return 0; uint8_t sub=q[1]; if(sub==1){ r[0]=0x67; r[1]=1; r[2]=0xAA; return 3; } if(sub==2){ if(n<3) return 0; uint8_t k=q[2]; if((uint8_t)(0xAA^0xFF)!=k){ r[0]=0x7F; r[1]=0x27; r[2]=0x35; return 3; } r[0]=0x67; r[1]=2; return 2; } r[0]=0x7F; r[1]=0x27; r[2]=0x12; return 3; } if(sid==0x22){ if(n<3) return 0; uint16_t did=(q[1]<<8)|q[2]; did_read_fn rf=0; did_write_fn wf=0; if(did_lookup(did,&rf,&wf)<0||!rf){ r[0]=0x7F; r[1]=0x22; r[2]=0x31; return 3; } r[0]=0x62; r[1]=q[1]; r[2]=q[2]; int k=rf(&r[3],m-3); if(k<0){ r[0]=0x7F; r[1]=0x22; r[2]=0x13; return 3; } return 3+k; } if(sid==0x2E){ if(n<4) return 0; uint16_t did=(q[1]<<8)|q[2]; did_read_fn rf=0; did_write_fn wf=0; if(did_lookup(did,&rf,&wf)<0||!wf){ r[0]=0x7F; r[1]=0x2E; r[2]=0x31; return 3; } int e=wf(&q[3],n-3); if(e<0){ r[0]=0x7F; r[1]=0x2E; r[2]=0x31; return 3; } r[0]=0x6E; r[1]=q[1]; r[2]=q[2]; return 3; } if(sid==0x31){ if(n<2) return 0; uint8_t sub=q[1]; if(sub==1){ if(n<6) return 0; uint16_t rid=(q[2]<<8)|q[3]; uint16_t il=(q[4]<<8)|q[5]; if(6+il>n) return 0; routine_start_fn s=0; if(routine_lookup(rid,&s)<0){ r[0]=0x7F; r[1]=0x31; r[2]=0x12; return 3; } uint8_t out[512]; uint16_t ol=sizeof(out); int st=s(&q[6],il,out,&ol); if(st==0){ r[0]=0x71; r[1]=1; r[2]=q[2]; r[3]=q[3]; memcpy(&r[4],out,ol); return 4+ol; } r[0]=0x7F; r[1]=0x31; r[2]=0x31; return 3; } }
 if(sid==0x34){ r[0]=0x74; r[1]=0x20; image_begin(0,256*1024); return 2; }
 if(sid==0x36){ if(n<3) return 0; uint8_t blk=q[1]; size_t len=n-2; int e=image_write(&q[2],len); if(e<0){ r[0]=0x7F; r[1]=0x36; r[2]=0x72; return 3; } r[0]=0x76; r[1]=blk; return 2; }
 if(sid==0x37){ uint32_t c; image_end(&c); r[0]=0x77; r[1]=(uint8_t)(c>>24); r[2]=(uint8_t)(c>>16); r[3]=(uint8_t)(c>>8); r[4]=(uint8_t)c; return 5; }
 if(sid==0x11){ r[0]=0x51; r[1]=0x01; return 2; }
 if(sid==0x14){ int e=dtc_count(); (void)e; r[0]=0x54; return 1; }
 return 0; }
