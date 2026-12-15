/* 
 * File:   USART.h
 * Author: david
 *
 * Created on 1 de abril de 2020, 07:01 PM
 */

#ifndef USART_H
#define	USART_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <xc.h>
#include <stdint.h>
#include <stdlib.h>
    
#ifndef _XTAL_FREQ
    #define _XTAL_FREQ 10000000
#endif

void USART_Begin(long baudios);    
void USART_Transmit(char dato);
void USART_PrintText(const char *buffer);
void USART_PrintTextln(const char *buffer);
void USART_PrintNum(unsigned long n, uint8_t baseN);
void USART_PrintNumber(long n, uint8_t baseN);
void USART_PrintNumberln(long n, uint8_t baseN);

#ifdef	__cplusplus
}
#endif

#endif	/* USART_H */

