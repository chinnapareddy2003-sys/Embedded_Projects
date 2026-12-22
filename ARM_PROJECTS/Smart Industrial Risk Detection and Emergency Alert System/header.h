#include<lpc21xx.h>

extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern void uart0_tx_string(char *ptr);
extern void uart0_integer(int num);
extern void uart0_float(float num);

extern void adc_init(void);
extern unsigned int adc_read(unsigned int ch_num);

extern void init_timer1_intr(void);
extern void temp_read(void);