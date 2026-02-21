
#ifndef ISOTP_H
#define ISOTP_H
#include <stdint.h>
#include <stddef.h>
typedef enum{ISOTP_OK=0,ISOTP_MORE,ISOTP_WAIT,ISOTP_ERR} isotp_status_t;
typedef struct{ uint8_t rxbuf[16384]; size_t rx_len; size_t rx_off; uint8_t next_sn; int receiving; uint8_t bs; uint8_t stmin; } isotp_rx_t;
typedef struct{ const uint8_t* tx; size_t tx_len; size_t tx_off; uint8_t sn; uint8_t bs_cfg; uint8_t bs_cnt; uint8_t stmin; } isotp_tx_t;
void isotp_rx_init(isotp_rx_t* r);
void isotp_tx_init(isotp_tx_t* t);
size_t isotp_pack_sf_ff(const uint8_t* p, size_t n, uint8_t frames[][8], size_t maxf);
isotp_status_t isotp_rx_feed(isotp_rx_t* r, const uint8_t f[8], uint8_t* out, size_t* out_len);
void isotp_tx_begin(isotp_tx_t* t, const uint8_t* p, size_t n, uint8_t bs, uint8_t st);
int isotp_tx_next(isotp_tx_t* t, uint8_t f[8]);
void isotp_tx_on_fc(isotp_tx_t* t, uint8_t fs, uint8_t bs, uint8_t st);
#endif
