/* 
 * File:   I2C.h
 * Author: david
 *
 * Created on 2 de abril de 2020, 09:56 AM
 */

#ifndef I2C_H
#define	I2C_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <xc.h>
#include <stdio.h>
#include <stdint.h>
    
#ifndef _XTAL_FREQ
    #define _XTAL_FREQ 10000000
#endif

void I2C_Master_Begin(void);      //función para iniciar el módulo SSP en modo I2C PIC
void I2C_Master_Wait(void);       //función de espera
void I2C_Master_Start(void);   //función que inicia la comunicación I2C PIC
void I2C_Master_Restart(void); //función que reinicia la comunicación I2C PIC
void I2C_Master_Stop(void);      //función que detiene la comunicación I2C PIC
uint8_t I2C_Master_Transmit(uint8_t dato); //función para enviar o escribir
                                             //datos en el esclavo
uint8_t I2C_Master_Receive(uint8_t continuous);  //función para recibir o leer datos del esclavo

uint8_t I2C_Master_ReadBytes(uint8_t devAddr, uint8_t regAddr, uint8_t length, uint8_t *data);
uint8_t I2C_Master_ReadBits(uint8_t devAddr, uint8_t regAddr, uint8_t bitStart, uint8_t length, uint8_t *data);
uint8_t I2C_Master_WriteBytes(uint8_t devAddr, uint8_t regAddr, uint8_t length, uint8_t *data);
uint8_t I2C_Master_WriteBits(uint8_t devAddr, uint8_t regAddr, uint8_t bitStart, uint8_t length, uint8_t data);
uint8_t I2C_Master_WriteBit(uint8_t devAddr, uint8_t regAddr, uint8_t bitNum, uint8_t data);


#ifdef	__cplusplus
}
#endif

#endif	/* I2C_H */

