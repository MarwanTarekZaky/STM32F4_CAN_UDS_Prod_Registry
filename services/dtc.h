
#ifndef DTC_H
#define DTC_H
#include <stdint.h>
int dtc_set(uint32_t code);
int dtc_clear(uint32_t code);
int dtc_count(void);
int dtc_get(int idx, uint32_t* code);
#endif
