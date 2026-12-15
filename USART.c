#include "USART.h"

void USART_Begin(long baudios){
    TRISCbits.TRISC6=0;
    TRISCbits.TRISC7=1;
    SPBRG = (uint8_t)((_XTAL_FREQ/(16L*baudios))-1L);
    //SPBRG=64;
    TXSTA=0B00100110; //Se habilita la tx, alta velocidad, asincroono.
    RCSTA=0B10010000; //Se habilita la rx, recepcion continua.
}

void USART_Transmit(char dato){
    TXREG=dato;
    while(!TRMT);
}

void USART_PrintText(const char *buffer)
{
  while (*buffer!=NULL) {
    USART_Transmit(*buffer++);
  }
}

void USART_PrintTextln(const char *buffer)
{
	while (*buffer!=NULL) {
		USART_Transmit(*buffer++);
	}
	USART_Transmit('\r');
	USART_Transmit('\n');
}

void USART_PrintNum(unsigned long n, uint8_t baseN)
{
  char buf[8 * sizeof(long) + 1]; // Assumes 8-bit chars plus zero byte.
	char *str = &buf[sizeof(buf) - 1];

	*str = '\0';

	// prevent crash if called with base == 1
	if (baseN < 2) baseN = 10;

	do {
		char c = n % baseN;
		n /= baseN;

		*--str = c < 10 ? c + '0' : c + 'A' - 10;

	} while(n);
	
	while (*str!='\0') {
		USART_Transmit(*str);
		str++;
	}
}
void USART_PrintNumber(long n, uint8_t baseN)
{
  if (baseN == 0) {
		USART_Transmit(n);
		} else if (baseN == 10) {
		if (n < 0) {
			USART_Transmit('-');
			n = -n;
			USART_PrintNum(n, 10);
			}else{
			USART_PrintNum(n, 10);
		}
		} else {
		USART_PrintNum(n, baseN);
	}
}

void USART_PrintNumberln(long n, uint8_t baseN)
{
	USART_PrintNumber(n, baseN);
	USART_Transmit('\r');
	USART_Transmit('\n');
}