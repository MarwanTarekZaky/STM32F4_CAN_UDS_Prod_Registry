
#include "dtc.h"
static uint32_t D[256]; static int N;
int dtc_set(uint32_t c){ if(N>=256) return -1; for(int i=0;i<N;i++) if(D[i]==c) return 0; D[N++]=c; return 0; }
int dtc_clear(uint32_t c){ for(int i=0;i<N;i++) if(D[i]==c){ for(int j=i+1;j<N;j++) D[j-1]=D[j]; N--; return 0; } return -1; }
int dtc_count(void){ return N; }
int dtc_get(int i, uint32_t* c){ if(i<0||i>=N) return -1; *c=D[i]; return 0; }
