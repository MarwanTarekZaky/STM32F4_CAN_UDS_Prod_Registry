
#ifndef UDS_CORE_H
#define UDS_CORE_H
#include <stddef.h>
#include <stdint.h>
int uds_handle(const uint8_t* req, size_t n, uint8_t* resp, size_t m);
#endif
