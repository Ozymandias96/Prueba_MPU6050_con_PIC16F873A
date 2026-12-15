# Prueba MPU6050 con PIC16F873A

Proyecto de prueba para leer los datos brutos del sensor inercial MPU6050 desde un PIC16F873A. La comunicacion I2C se realiza en modo maestro a 100 kHz y los datos se envian por UART al puerto serie cada 500 ms.

## Caracteristicas

- Microcontrolador: PIC16F873A.
- Sensor: MPU6050.
- Comunicacion I2C: modulo MSSP de la MCU, 100 kHz.
- Comunicacion serial: UART a 74880 bps segun la llamada al programa.
- Reloj del proyecto: cristal HS de 10 MHz.
- Verificacion de conexion mediante el registro WHO_AM_I.
- Lectura bruta de:
  - Acelerometro: ejes X, Y y Z.
  - Giroscopio: ejes X, Y y Z.
- Rangos configurados:
  - Acelerometro: +/- 2 g.
  - Giroscopio: +/- 250 grados por segundo.
  - Reloj: PLL generado por el giroscopio X.

## Conexiones

| PIC16F873A | MPU6050 / periferico |
|---|---|
| RC3 / SCL | SCL |
| RC4 / SDA | SDA |
| RC6 / TX | RX del adaptador USB-UART |
| RC7 / RX | TX del adaptador USB-UART |
| VSS | GND |
| VDD | 3.3 V o 5 V segun el modulo |

Si el modulo MPU6050 no incorpora regulador de tension compatible con 5 V, alimentelo con 3.3 V. Los niveles logicos de I2C deben ser compatibles con la tension usada.

Conecte resistencias de pull-up externas de aproximadamente 4.7 kOhm entre SDA y VDD, y entre SCL y VDD si el modulo no las incluye. Comparta GND entre el PIC, el MPU6050 y el adaptador serie.

El pin AD0 del MPU6050 debe quedar a GND para usar su direccion predeterminada de 0x68. Si AD0 se conecta a VDD, la direccion cambia a 0x69.

## Estructura del proyecto

- `main.c`: inicializa UART y MPU6050; verifica la conexion y muestra las muestras periodicamente.
- `BDME_MPU6050.c/.h`: configuracion y lectura de registros del MPU6050.
- `I2C.c/.h`: funciones I2C maestro basadas en el modulo MSSP.
- `USART.c/.h`: funciones de envio por UART y conversion a texto.
- `dist/default/production/`: archivo HEX compilado y demas artefactos de produccion.

## Compilacion

El proyecto esta configurado para:

- MPLAB X IDE.
- Compilador XC8.
- Dispositivo objetivo PIC16F873A.
- Oscilador HS de 10 MHz.
- Herramienta de grabacion PICkit 2.

Para compilarlo:

1. Abra `Prueba_MPU6050.X` en MPLAB X IDE.
2. Seleccione el dispositivo PIC16F873A.
3. Compile con el toolchain XC8.
4. Programe el PIC con el archivo generado en `dist/default/production/Prueba_MPU6050.X.production.hex`.

## Resultado por puerto serie

El programa transmite primero:

```text
Iniciando.
Conexion: 1
```

Un valor `1` indica que el registro WHO_AM_I coincide con el valor esperado por el controlador. Un valor `0` indica que no se pudo verificar la conexion.

Durante la ejecucion, muestra cada muestra con el siguiente formato:

```text
0
A/G: ax  ay  az  /  gx  gy  gz
```

La primera linea es el estado devuelto por la lectura I2C:

- `0`: lectura completada.
- `1`, `2` o `3`: error durante las operaciones de direccion o registro I2C.

Ejemplo:

```text
0
A/G: 1200 -40 16384 / 15 -3 8
```

Las seis cantidades son valores enteros de 16 bits sin conversion a unidades fisicas:

| Datos | Contenido |
|---|---|
| `ax`, `ay`, `az` | Aceleracion bruta |
| `gx`, `gy`, `gz` | Velocidad angular bruta |

Con los rangos configurados, las escalas ideales son aproximadamente:

- Acelerometro: 16384 LSB/g.
- Giroscopio: 131 LSB/(grado por segundo).

Estas conversiones no se aplican en el programa; los datos se muestran tal como llegan del sensor.

## Solucion de problemas

- **Conexion: 0**: revise la alimentacion, GND, SDA, SCL, AD0 y las resistencias de pull-up.
- **Datos siempre en cero**: confirme que el MPU6050 haya salido del modo sleep y que SDA/SCL tengan la direccion correcta.
- **Caracteres incorrectos en el terminal**: configure el puerto serie con la velocidad efectiva de 78125 bps. El valor de 74880 del codigo produce este ajuste con un cristal de 10 MHz en el calculo empleado por el PIC.
- **Errores I2C periodicos**: revise la longitud y calidad de los cables, use pull-ups apropiadas y confirme que todas las partes compartan GND.
- **Direccion incorrecta**: con AD0 a GND se usa 0x68; con AD0 a VDD se usa 0x69.
