#include "I2C.h"

//Inicialización del módulo SSP en modo I2C, maestro y a 100Kbps////
void I2C_Master_Begin(void){
    TRISCbits.TRISC3=1; //pin SCL como una entrada digital
    TRISCbits.TRISC4=1; //pin SDA como una entrada digital
    SSPSTAT=0b10000000; // velocidad standar, bus I2C
    SSPCON=0b00101000;  // I2C modo maestro velocidad estandar=Fosc/(4*SSPADD+1)
    SSPCON2=0b00000000; // comunicación I2C no iniciada
    //Se usa la formula: SSPADD=(Fosc(hz)/(4*Velocidad(bps)))-1
    SSPADD=24;           //Una velocidad de 100Kbps con un oscilador de 10Mhz
}
 
// Función de espera: mientras se esté iniciada una comunicación,
// esté habilitado una recepción, esté habilitado una parada
// esté habilitado un reinicio de la comunicación, esté iniciada
// una comunicación o se este transmitiendo, el IC2 PIC se esperará
// antes de realizar algún trabajo.
 
void I2C_Master_Wait(void){
    while((SSPCON2 & 0b00011111) || (SSPSTAT & 0b00000100));
}

// Función de inicio de la comunicación I2C PIC 
void I2C_Master_Start(void){
    I2C_Master_Wait();        //espera que se cumplan las condiciones adecuadas
    SSPCON2bits.SEN = 1; //inicia la comunicación i2c
}

// Función de reinicio de la comunicación I2C PIC 
void I2C_Master_Restart(void){
    I2C_Master_Wait();         //espera que se cumplan las condiciones adecuadas
    SSPCON2bits.RSEN = 1; //reinicia la comunicación i2c
}
    
// Función de parada de la comunicación I2C PIC.
void I2C_Master_Stop(void){
    I2C_Master_Wait();        //espera que se cumplan las condiciones adecuadas
    SSPCON2bits.PEN = 1; //detener la comunicación i2c
}
 

//Función de transmisión de datos del maestro al esclavo
//esta función devolverá un 0 si el esclavo a recibido
//el dato. 
uint8_t I2C_Master_Transmit(uint8_t dato){
    I2C_Master_Wait();   //espera que se cumplan las condiciones adecuadas
    SSPBUF = dato;  //cargar en el registro SSPBUF el dato a enviar
    return  ACKSTAT;//devuelve un 0 si la transmisión es correcta
}

//Función de recepción de datos enviados por el esclavo al maestro
//esta función es para leer los datos que están en el esclavo. 
uint8_t I2C_Master_Receive(uint8_t continuous){
 
    uint8_t datoleido; //variable para guardar el dato que se reciba o lea
                             //del esclavo
 
    I2C_Master_Wait();         //espera que se cumplan las condiciones adecuadas
    SSPCON2bits.RCEN = 1; //reinicia la comunicación i2c, ya que la comunicación
                          //se ha tenido que iniciar antes, para enviar la
                          //dirección del esclavo y del registro a leer
 
    I2C_Master_Wait();         //espera que se cumplan las condiciones adecuadas
    datoleido = SSPBUF;   //el dato recibido en el registro SSPBUF
                          //se guarda en la variable datoleido
 
    I2C_Master_Wait();         //espera que se cumplan las condiciones adecuadas
 
    SSPCON2bits.ACKDT = continuous;  //Si no se quiere recibir mas datos 1
                                     //Si se van a recibir mas datos será 0
    SSPCON2bits.ACKEN = 1;//Se habilita el envio del bit almacenado en ACKDT
    
    return datoleido;
}


uint8_t I2C_Master_ReadBytes(uint8_t devAddr, uint8_t regAddr, uint8_t length, uint8_t *data) {
	//return USI_I2C_Master_Start_Transmission(USI_MASTER_READ, devAddr, regAddr, length, data);
    I2C_Master_Start();    //Inicia la comunicación serial i2C PIC
    
    //Se envia la direccion del maestro con el bit para escribir
    if(I2C_Master_Transmit(devAddr<<1)){
        return 1;
    }
    if(I2C_Master_Transmit(regAddr)){    //Se envia el registro a leer
        return 2;
    }
    //Despues se reinicia la comunicacion I2C
    I2C_Master_Restart();
 
    //Se vuelve a enviar la direccion con el bit de lectura.
    if(I2C_Master_Transmit((devAddr<<1)|0x01)){
        return 3;
    }
    
    while(length>0){
        if(length>1){
            *data = I2C_Master_Receive(0); //Continuo
        }else{
            *data = I2C_Master_Receive(1); //Fin de recepcion
        }
        data++;
        length--;
    }
    //Una vez que el esclavo recibe el dato se terminará la comunicación I2C
    I2C_Master_Stop();
    
    return 0;
}

uint8_t I2C_Master_ReadBits(uint8_t devAddr, uint8_t regAddr, uint8_t bitStart, uint8_t length, uint8_t *data) {
	// 01101001 read byte
	// 76543210 bit numbers
	//    xxx   args: bitStart=4, length=3
	//    010   masked
	//   -> 010 shifted
	uint8_t count, b;
	if ((count = I2C_Master_ReadBytes(devAddr, regAddr, 1, &b)) == 0) {
		uint8_t mask = ((1 << length) - 1) << (bitStart - length + 1);
		b &= mask;
		b >>= (bitStart - length + 1);
		*data = b;
	}
	return count;
}

uint8_t I2C_Master_WriteBytes(uint8_t devAddr, uint8_t regAddr, uint8_t length, uint8_t *data) {
	//return USI_I2C_Master_Start_Transmission(USI_MASTER_WRITE, devAddr, regAddr, length, data);
    I2C_Master_Start();    //Inicia la comunicación serial i2C PIC
 
    //Se envia la direccion del maestro con el bit para escribir
    if(I2C_Master_Transmit(devAddr<<1)){
        return 1;
    }
    
    if(I2C_Master_Transmit(regAddr)){    //El registro
        return 2;
    }
    //Lo que sigue es enviar el dato a la dirección del registro de la memoria
    //EEPROM donde se guardará el dato.
    while(length>0){
        if(I2C_Master_Transmit(*data)){
            return 3;
        }
        data++;
        length--;
    }
    //Una vez que el esclavo recibe el dato se terminará la comunicación I2C
    I2C_Master_Stop();
    
    return 0;
}

uint8_t I2C_Master_WriteBits(uint8_t devAddr, uint8_t regAddr, uint8_t bitStart, uint8_t length, uint8_t data) {
	//      010 value to write
	// 76543210 bit numbers
	//    xxx   args: bitStart=4, length=3
	// 00011100 mask byte
	// 10101111 original value (sample)
	// 10100011 original & ~mask
	// 10101011 masked | value
	uint8_t b;
	if (I2C_Master_ReadBytes(devAddr, regAddr, 1, &b) == 0) {
		uint8_t mask = ((1 << length) - 1) << (bitStart - length + 1);
		data <<= (bitStart - length + 1); // shift data into correct position
		data &= mask; // zero all non-important bits in data
		b &= ~(mask); // zero all important bits in existing byte
		b |= data; // combine data with existing byte
		return I2C_Master_WriteBytes(devAddr, regAddr, 1, &b);
		} else {
		return 1; //Error
	}
}

uint8_t I2C_Master_WriteBit(uint8_t devAddr, uint8_t regAddr, uint8_t bitNum, uint8_t data) {
	uint8_t b;
	if(I2C_Master_ReadBytes(devAddr, regAddr, 1, &b) != 0)
        return 1; //Error
	b = (data != 0) ? (b | (1 << bitNum)) : (b & ~(1 << bitNum));
	return I2C_Master_WriteBytes(devAddr, regAddr, 1, &b);
}