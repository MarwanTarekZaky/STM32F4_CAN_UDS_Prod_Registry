
#include <assert.h>
#include <string.h>
#include "services/kv.h"
int main(){ assert(kv_init(0,8192)==0); assert(kv_set("cfg",(const uint8_t*)"abc",3)==0); uint8_t o[8]; int r=kv_get("cfg",o,sizeof(o)); assert(r==3 && memcmp(o,"abc",3)==0); return 0; }
