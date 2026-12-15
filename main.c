/*
 * File:   main.c
 * Author: david
 *
 * Created on 2 de abril de 2020, 02:29 PM
 */

// PIC16F873A Configuration Bit Settings

// 'C' source line config statements#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)


// CONFIG
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = ON       // Brown-out Reset Enable bit (BOR enabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#include <stdint.h>
#include "USART.h"
#include "BDME_MPU6050.h"

int ax, ay, az, gx, gy, gz;
void main(void) {
    USART_Begin(74880L);
    USART_PrintTextln("Iniciando.");
    BDME_Initialize(MPU6050_DEFAULT_ADDRESS);
    USART_PrintText("Conexion: ");
    USART_PrintNumberln(BDME_TestConnection(MPU6050_DEFAULT_ADDRESS), 10);
    __delay_ms(2000);
    while(1){
        USART_PrintNumberln(BDME_Raw6Motion(MPU6050_DEFAULT_ADDRESS, &ax, &ay, &az, &gx, &gy, &gz), 10);
        USART_PrintText("A/G: ");
        USART_PrintNumber(ax, 10);
		USART_Transmit('\t');
		USART_PrintNumber(ay, 10);
		USART_Transmit('\t');
		USART_PrintNumber(az, 10);
		USART_PrintText("	/	");
		USART_PrintNumber(gx, 10);
		USART_Transmit('\t');
		USART_PrintNumber(gy, 10);
		USART_Transmit('\t');
		USART_PrintNumber(gz, 10);
		USART_PrintTextln("");
        __delay_ms(500);
    }
    return;
}
