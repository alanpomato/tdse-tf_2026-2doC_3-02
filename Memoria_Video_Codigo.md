<div align="center">

# Universidad de Buenos Aires
## Facultad de Ingeniería

*TA134 – Taller de Sistemas Embebidos*

# Memoria del Trabajo Final: Máquina expendedora inteligente

Prototipo de máquina expendedora de tres canales con control local y comunicación Bluetooth.

**Curso 3 – Grupo 02 · 2.º cuatrimestre de 2026**

| **Integrante** | **Padrón** |
|---|---:|
| Delle Coste, Mateo | 112543 |
| Guerrero, Deivy | 110420 |
| Pomato, Alan | 94721 |

*Docentes:* Dr. Ing. Ariel Lutenberg, Ing. Juan Manuel Cruz e Ing. Gonzalo Musso  
*Repositorio:* <https://github.com/alanpomato/tdse-tf_2026-2doC_3-02>

</div>

---

# Índice general

- [Capítulo 1: Introducción general](#capítulo-1-introducción-general)
  - [1.1 Objetivo y descripción del trabajo](#11-objetivo-y-descripción-del-trabajo)
  - [1.2 Sistemas comerciales de referencia](#12-sistemas-comerciales-de-referencia)
  - [1.3 Alcance del prototipo](#13-alcance-del-prototipo)
- [Capítulo 2: Introducción específica](#capítulo-2-introducción-específica)
  - [2.1 Requisitos del sistema](#21-requisitos-del-sistema)
  - [2.1.1 Revisión de los requisitos generales de TA134](#211-revisión-de-los-requisitos-generales-de-ta134)
  - [2.2 Casos de uso](#22-casos-de-uso)
  - [2.3 Módulos y componentes utilizados](#23-módulos-y-componentes-utilizados)
- [Capítulo 3: Diseño e implementación](#capítulo-3-diseño-e-implementación)
  - [3.1 Hardware](#31-hardware)
  - [3.2 Firmware](#32-firmware)
- [Capítulo 4: Ensayos y resultados](#capítulo-4-ensayos-y-resultados)
  - [4.1 Pruebas de hardware y consumo](#41-pruebas-de-hardware-y-consumo)
  - [4.2 Pruebas de firmware y tiempos de ejecución](#42-pruebas-de-firmware-y-tiempos-de-ejecución)
  - [4.3 Pruebas de integración](#43-pruebas-de-integración)
  - [4.4 Estado de cumplimiento de requisitos](#44-estado-de-cumplimiento-de-requisitos)
  - [4.5 Comparación con sistemas comerciales](#45-comparación-con-sistemas-comerciales)
  - [4.6 Archivos del proyecto](#46-archivos-del-proyecto)
- [Capítulo 5: Conclusiones](#capítulo-5-conclusiones)
- [Capítulo 6: Uso de herramientas de inteligencia artificial](#capítulo-6-uso-de-herramientas-de-inteligencia-artificial)
- [Capítulo 7: Bibliografía y referencias](#capítulo-7-bibliografía-y-referencias)

---

# Capítulo 1: Introducción general

## 1.1 Objetivo y descripción del trabajo

Una máquina expendedora tiene que resolver varias tareas sin intervención permanente de una persona: mostrar los productos disponibles, recibir un pago, comprobar que la compra pueda realizarse y entregar el producto elegido. En los equipos comerciales, estas funciones suelen estar integradas en controladores propietarios, lo que hace que modificar su funcionamiento o agregar una interfaz propia no siempre sea sencillo.


El objetivo de este trabajo fue desarrollar un prototipo de tres canales utilizando una placa NUCLEO-F103RB. Se denomina canal a cada posición de producto, con su propio mecanismo de despacho. El usuario puede recorrer los canales desde una botonera, cargar crédito mediante un pulsador que simula el ingreso de monedas y confirmar una compra. Para realizar la entrega, el microcontrolador acciona el servomotor correspondiente y espera la confirmación de una barrera infrarroja. Si el producto no es detectado dentro del tiempo previsto, el sistema informa una falla por atasco.

También se incorporaron otras funciones complementarias: La temperatura se mide con un sensor analógico, los precios y el inventario se guardan en una EEPROM externa y se implementó una comunicación Bluetooth para consultar y modificar información desde una aplicación móvil. La aplicación se desarrolló con MIT App Inventor y sus funciones previstas permiten la consulta de *stock*, precios, ventas y recaudación, además de la modificación remota de precios y cantidades cuando la máquina se encuentra en modo de configuración. El estado de las pruebas de integración se detalla en el capítulo 4.

La Figura 1.1 presenta el diagrama en bloques general del prototipo, mostrando los principales módulos que lo componen y la forma en que se relacionan con la unidad de control STM32F103RB.

![](docs/Diagrama_en_bloques.png)

<p align="center"><em>Figura 1.1: Diagrama en bloques general del sistema, con sus interfaces de usuario, sensores, unidad de control, actuadores, almacenamiento y comunicación inalámbrica.</em></p>

## 1.2 Sistemas comerciales de referencia

Para tener un punto de comparación se consideraron dos propuestas comerciales disponibles en Argentina: [Vendify](https://www.vendify.com.ar/) [3] y [Smart Vending](https://www.smartvending.com.ar/) [4]. Ambas ofrecen soluciones de expendio orientadas a comercios y espacios de uso público. La tabla 1.1 resume algunas características generales informadas por las empresas.

| **Característica** | **Vendify [3]** | **Smart Vending [4]** |
|---|---|---|
| Capacidad | Equipos con varias bandejas y espirales para distintos productos. | Soluciones con varios canales y configuraciones de mayor capacidad. |
| Interfaz local | Pantalla y teclado para seleccionar productos. | Pantalla y botonera de operación. |
| Medios de pago | Alternativas de pago en efectivo y medios digitales. | Alternativas de pago en efectivo y medios digitales. |
| Gestión | Servicios de seguimiento y administración del equipo. | Herramientas de gestión de *stock* y recaudación. |
| Plataforma | Solución comercial orientada a la operación de vending. | Solución comercial orientada a operadores. |

<p align="center"><em>Tabla 1.1: Comparación preliminar de características de sistemas comerciales de vending.</em></p>

## 1.3 Alcance del prototipo

El prototipo se limitó a tres canales de despacho. Incluye la selección de productos desde la interfaz local, la carga simulada de crédito, el control de tres servomotores, la detección óptica de entrega, el manejo de fallas por atasco y temperatura, y el almacenamiento de la configuración y las estadísticas de venta en una EEPROM externa.

Además, se desarrolló una aplicación móvil en MIT App Inventor para comunicarse con el equipo mediante BLE. El archivo del proyecto se ubica en `app_mobile/MaquinaExpendedora.aia`.

No se incluyeron un gabinete metálico de uso industrial, un sistema de refrigeración activa ni mecanismos reales de cobro. El ingreso de dinero se representa con un pulsador y el inventario se administra como una cantidad lógica almacenada en memoria; no se utiliza un sensor físico dedicado para contar productos dentro de cada canal.

# Capítulo 2: Introducción específica

En este capítulo se explican los cambios que tuvo la propuesta durante el desarrollo, los casos de uso principales y los componentes elegidos para armar el prototipo.

## 2.1 Requisitos del sistema

La propuesta inicial se fue ajustando a medida que se definieron el montaje y la interfaz. El cambio más visible fue reemplazar el *joystick* previsto originalmente por una botonera y una llave selectora. También se incorporó la medición de temperatura y se eligió una memoria EEPROM externa para guardar los datos de configuración.

Los principales cambios fueron los siguientes:

- La navegación que inicialmente se había planteado con un *joystick* se resolvió mediante los pulsadores NEXT, ENTER y ESC. La llave `SW_SETUP` permite seleccionar el modo de configuración.
- Para conservar precios, *stock*, ventas y recaudación se utiliza una EEPROM externa conectada por I2C. Las transferencias se realizan mediante interrupciones y la espera del ciclo interno de escritura se maneja desde una máquina de estados temporizada. La EEPROM también tiene un tiempo propio de escritura, por lo que el *firmware* debe considerar si está disponible antes de iniciar una nueva operación.
- Se agregó la medición de temperatura mediante ADC. Cuando la temperatura supera los 30 °C, la máquina pasa al modo de falla térmica; la recuperación se habilita al bajar de 28 °C.

La tabla 2.1 resume los requisitos funcionales y el estado que tiene cada uno en el *firmware*. Los estados indicados describen la implementación; la verificación completa mediante ensayos se presenta por separado en el capítulo 4.



| **Grupo** | **ID** | **Descripción** | **Estado / observación** |
|---|---:|---|---|
| Compra | 1.1 | Seleccionar un producto entre tres canales desde la interfaz local. | Implementado en *firmware*. |
| Compra | 1.2 | Comprobar que exista *stock* antes de habilitar la compra. | Implementado; el *stock* es lógico. |
| Compra | 1.3 | Acumular crédito y confirmar la compra mediante un pago simulado. | Implementado; cada pulso agrega $500. |
| Compra | 1.4 | Accionar el mecanismo del canal seleccionado. | Implementado. |
| Despacho | 2.1 | Utilizar un mecanismo motorizado para entregar el producto. | Implementado mediante tres canales PWM. |
| Despacho | 2.2 | Detectar la salida del producto con un sensor infrarrojo. | Implementado. |
| Despacho | 2.3 | Actualizar *stock* y recaudación cuando se confirma la entrega. | Implementado en la lógica de control. |
| Despacho | 2.4 | Detener el motor e informar una falla si no se detecta la entrega en 15 s. | Implementado en la máquina de estados. |
| Interfaz | 3.1 | Navegar, seleccionar y confirmar mediante pulsadores. | Implementado. |
| Interfaz | 3.2 | Navegar mediante *joystick* analógico. | Reemplazado por botonera y llave `SW_SETUP`. |
| Interfaz | 3.3 | Mostrar productos, precios, crédito, *stock* y estado en un LCD. | Implementado en un LCD 20×4. |
| Interfaz | 3.4 | Informar estados y fallas con LED y *buzzer*. | Implementado. |
| Configuración | 4.1 | Modificar precios y *stock* desde el modo local de configuración. | Implementado. |
| Configuración | 4.2 | Guardar precios, *stock*, ventas y recaudación en EEPROM externa I2C. | Implementado; falta robustecer el reintento si la memoria está ocupada. |
| Configuración | 4.3 | Recuperar los datos guardados al encender la máquina. | Implementado. |
| Comunicación | 5.1 | Comunicar la máquina con una aplicación móvil mediante BLE. | Implementado. |
| Comunicación | 5.2 | Consultar *stock*, precios, ventas y recaudación desde la aplicación. | Implementado. |
| Comunicación | 5.3 | Modificar *stock* y precios desde la aplicación. | Comandos implementados; solo se aceptan en `SETUP`. |
| Comunicación | 5.4 | Informar el resultado de cada operación solicitada. | Se responden `OK`, `BUSY` o `ERR` según el caso. `OK` no garantiza que la escritura en EEPROM haya finalizado. |
| Supervisión | 6.1 | Medir temperatura por ADC y entrar en falla al superar 30 °C. | Implementado con histéresis de 2 °C. |

<p align="center"><em>Tabla 2.1: Requisitos funcionales del sistema y estado de implementación en el firmware.</em></p>

## 2.1.1 Revisión de los requisitos generales de TA134

Además de los requisitos propios de la máquina, la cátedra establece condiciones de *hardware* y de programación que deben respetarse en el trabajo final [1]. Al revisar el montaje y el código se identificaron los siguientes puntos:

- **Placa base:** el montaje definitivo utiliza placas experimentales perforadas, con componentes y conectores soldados. Esta alternativa está contemplada en la pauta. Para documentarla, se incluyen fotografías del conjunto y de la placa de usuario.
- **Protoboard y cables Dupont:** no forman parte del montaje definitivo. Se utilizaron hilos de cable UTP soldados para realizar las interconexiones.
- **DIP switches:** Selección de modo: para seleccionar entre los modos NORMAL y SETUP se implementó una llave selectora (SW_SETUP) conectada a una entrada GPIO del microcontrolador. Esta solución permite cambiar el modo de funcionamiento de la máquina directamente desde el hardware.
- **Arquitectura de ejecución:** el programa funciona sin sistema operativo, con un *Super-Loop* y un *tick* de 1 ms generado por SysTick. El lazo ejecuta ocho tareas en un orden fijo. La medición del tiempo total de la vuelta, incluyendo el costo del ejecutivo y las interrupciones, todavía debe incorporarse.
- **Tareas no bloqueantes:** durante el funcionamiento normal, las tareas periféricas trabajan con máquinas de estado y operaciones temporizadas o por interrupciones. La inicialización del LCD contiene retardos de arranque, pero se ejecuta una sola vez antes de comenzar el lazo principal.
- **Bajo consumo:** está previsto ingresar al modo Sleep al final de cada vuelta, de modo que el procesador quede detenido hasta la próxima interrupción. En esta versión la llamada se encuentra comentada en app.c, por lo que se habilitará y medirá su efecto en la entrega final (ver 4.1.2).
- **Comunicación con periféricos:** se utilizan I2C para la EEPROM y UART para el módulo BLE. La lectura del ADC y las comunicaciones serie se atienden mediante interrupciones, mientras que las tareas de aplicación se ejecutan desde el ejecutivo cíclico.

## 2.2 Casos de uso

Se definieron tres casos de uso para describir las operaciones principales: comprar un producto, modificar la configuración local y consultar o actualizar datos desde la aplicación móvil.

<p align="center"><em>Tabla 2.2: Caso de uso CU-01 — Compra de un producto.</em></p>

| **Elemento** | **Descripción** |
|---|---|
| Disparador | Una persona quiere comprar uno de los productos disponibles. |
| Precondiciones | La máquina está encendida, en modo NORMAL (`ST_SYS_ESPERA`) y no se encuentra en una condición de falla. |
| Flujo principal | 1. El usuario carga crédito con el pulsador de moneda. 2. Recorre los canales con NEXT y consulta el precio y el *stock* en el LCD. 3. Presiona ENTER para confirmar. 4. El sistema comprueba que haya *stock* y crédito suficiente, y acciona el servo del canal elegido. 5. La barrera infrarroja detecta la entrega. 6. Se detiene el servo, se descuenta el *stock* y el crédito, se actualizan las ventas y la recaudación, y se solicita guardar la información en EEPROM. |
| Alternativas | Si no alcanza el crédito o no hay *stock*, se muestra el motivo durante 5 s y se vuelve a la pantalla de espera. Si no se detecta la entrega dentro de 15 s, se detiene el servo y se ingresa en falla por atasco. Para salir de esa falla se debe presionar ESC. |

<p align="center"><em>Tabla 2.3: Caso de uso CU-02 — Configuración local de precios y stock.</em></p>

| **Elemento** | **Descripción** |
|---|---|
| Disparador | El operador cambia la llave `SW_SETUP` a la posición de configuración. |
| Precondiciones | La máquina está encendida y reconoce el cambio de posición de la llave. |
| Flujo principal | 1. Se muestra el menú principal de SETUP. 2. El operador ingresa con ENTER y selecciona un canal con NEXT. 3. Elige si desea editar el precio o el *stock*. 4. Modifica el valor mediante NEXT y confirma con ENTER. 5. Al volver la llave a la posición NORMAL, el sistema solicita guardar la configuración en EEPROM. |
| Alternativas | Se puede volver al menú anterior mediante ESC. |

<p align="center"><em>Tabla 2.4: Caso de uso CU-03 — Consulta y modificación desde la aplicación móvil.</em></p>

| **Elemento** | **Descripción** |
|---|---|
| Disparador | El operador se conecta al módulo BLE desde la aplicación móvil. |
| Precondiciones | La máquina está encendida y el enlace BLE se encuentra disponible. |
| Flujo principal | 1. La aplicación envía una consulta (`STOCK?`, `PRECIO?` o `VENTAS?`) terminada en salto de línea. 2. El STM32 procesa el comando y devuelve los valores actuales. 3. Para modificar precios o *stock*, se envía `PRECIO,n,v` o `STOCK,n,v`. 4. El sistema comprueba que esté en `ST_SYS_MAIN`, valida el canal y el rango, actualiza la RAM y solicita guardar los datos en EEPROM. |
| Alternativas | Si se intenta modificar información fuera de SETUP, el equipo responde `BUSY`. Si el comando reconocido tiene formato o valores inválidos, responde `ERR`. La respuesta `OK` confirma que el comando fue aceptado y que los datos se actualizaron en RAM; no confirma por sí sola que la EEPROM terminó de escribirlos. |

## 2.3 Módulos y componentes utilizados

### 2.3.1 Placa de desarrollo NUCLEO-F103RB

La unidad de control es una NUCLEO-F103RB, basada en el microcontrolador STM32F103RBT6. El microcontrolador utiliza un núcleo ARM Cortex-M3 de 32 bits, con 128 KB de memoria *Flash* y 20 KB de SRAM [5]. En el proyecto se configuró el reloj a 64 MHz a partir del oscilador interno HSI y el PLL. SysTick genera la referencia de tiempo de 1 ms utilizada por el ejecutivo.

### 2.3.2 Módulo Bluetooth BLE BT05 / AT-09

Para la comunicación inalámbrica se utilizó un módulo identificado por el grupo como BT05/AT-09, compatible con el perfil de comunicación utilizado por módulos tipo HM-10. El módulo está montado sobre un *carrier* ZS-040 y se identificó como basado en el SoC CC2541 de Texas Instruments. El *firmware* utiliza el servicio GATT `FFE0` y la característica `FFE1`, mientras que el enlace con el STM32 se realiza por USART3 a 9600 bps, 8 bits de datos, sin paridad y un bit de parada.

Durante las pruebas se observó que la salida TXD del módulo tenía poca capacidad para mantener el nivel alto. Por ese motivo se agregó una resistencia de *pull-up* de 1 kΩ a 3,3 V. 

### 2.3.3 Memoria EEPROM externa

Los precios, el inventario de los tres canales, la cantidad de ventas y la recaudación se guardan en una EEPROM AT24C256C de Microchip. Tiene una capacidad de 32 KB y páginas de 64 bytes. Se conecta al bus I2C1, configurado a 100 kHz. En el *firmware* la dirección del dispositivo se expresa como `0xA0` y se utiliza direccionamiento interno de 16 bits.

La máquina de estados del módulo de memoria contempla una espera de 5 ms (`DEL_MEMORIA`) después de iniciar una escritura. Ese tiempo coincide con el máximo `t_WR` indicado para el componente. En el montaje, el integrado se instala en un zócalo DIP-8 y los pines A0, A1, A2 y WP se conectan a masa.

### 2.3.4 Display LCD 20×4

La interfaz local utiliza un LCD de cuatro filas y veinte columnas con controlador compatible con HD44780. Se conecta en modo paralelo de 4 bits mediante GPIO. Esta configuración reduce la cantidad de pines necesarios respecto del modo de 8 bits y permite mostrar los menús, precios, crédito, inventario y mensajes de falla.

### 2.3.5 Actuadores y sensores

Para accionar los tres canales se utilizaron servomotores SG90, conectados a TIM3_CH1, TIM3_CH2 y TIM3_CH3. El temporizador genera una señal PWM de 50 Hz, con un período de 20 ms. Se configuró un pulso de 1000 µs para la posición de reposo y uno de 2000 µs para el movimiento de despacho.

La entrega se detecta mediante una barrera infrarroja FC-51, cuya salida digital es activa en bajo. La temperatura se mide con un módulo basado en LM35 conectado a `ADC1_IN1`. La conversión utilizada considera una sensibilidad de 10 mV/°C y desplazamiento nulo:

$$
T\,[^\circ\mathrm{C}] = \frac{N \cdot 3300 / 4096}{10}
$$

La conversión se verificó en banco mediante una lectura a temperatura ambiente y comprobaciones con el pin conectado a GND y a 3,3 V, como se presentará en la sección 4.1.

# Capítulo 3: Diseño e implementación

## 3.1 Hardware

### 3.1.1 Organización del montaje

El montaje final se armó como una torre de tres niveles, unidos mediante separadores M3. En el nivel inferior se encuentra la NUCLEO-F103RB. El nivel intermedio contiene la placa experimental donde se ubican la alimentación externa de 5 V, la EEPROM en zócalo DIP-8, el módulo BLE, el potenciómetro de contraste y las resistencias correspondientes al LED y al *backlight* del LCD.

En el nivel superior se encuentra la placa de usuario. Allí se montaron el LCD 20×4, los pulsadores NEXT, ENTER, ESC y MONEDA, los indicadores LED, el *buzzer* y los conectores para los tres servomotores, la barrera infrarroja, el sensor de temperatura y la llave de modo. Las placas se conectan entre sí mediante *stackable headers*. Para el cableado se utilizaron hilos de cable UTP categoría 5e soldados, agrupados por tipo de señal para facilitar el seguimiento de las conexiones.

La NUCLEO recibe alimentación desde una fuente externa de 5 V conectada a la entrada E5V, con JP5 configurado en esa posición. El USB queda destinado a programación y depuración.

El esquema completo se muestra en la figura 3.1.

![](docs/esquematico_completo.png)

<p align="center"><em>Figura 3.1: Esquema eléctrico de la máquina expendedora y sus conexiones con la NUCLEO-F103RB.</em></p>

### 3.1.2 Asignación de pines

La tabla 3.1 resume la asignación de pines utilizada en el proyecto de STM32CubeIDE.


| **Pin** | **Etiqueta en el código** | **Periférico / modo** | **Función** |
|---|---|---|---|
| PA1 | `ADC_TEMP` | `ADC1_IN1` analógico | Lectura del sensor de temperatura. |
| PA5 | `LD2` | GPIO salida | LED verde integrado en la NUCLEO. |
| PA6 | `TIM3_CH1` | PWM | Servomotor del canal 1. |
| PA7 | `TIM3_CH2` | PWM | Servomotor del canal 2. |
| PA8 | `D7` | GPIO salida | Línea D7 del LCD. |
| PA9 | `D8` | GPIO salida | Señal RS del LCD. |
| PB0 | `TIM3_CH3` | PWM | Servomotor del canal 3. |
| PB4 | `D5` | GPIO salida | Línea D5 del LCD. |
| PB5 | `D4` | GPIO salida | Línea D4 del LCD. |
| PB6 | `I2C1_SCL` | I2C1, *open-drain* | Reloj hacia la EEPROM. |
| PB7 | `I2C1_SDA` | I2C1, *open-drain* | Datos hacia la EEPROM. |
| PB10 | `D6` | GPIO salida | Línea D6 del LCD. |
| PB12 | `BTN_ENTER` | GPIO entrada, *pull-up* | Confirmación e ingreso a menús. |
| PB13 | `BTN_NEXT` | GPIO entrada, *pull-up* | Avance de canal e incremento de valores. |
| PB14 | `BTN_ESC` | GPIO entrada, *pull-up* | Cancelación y retroceso. |
| PB15 | `SW_SETUP` | GPIO entrada, *pull-up* | Selección entre modo NORMAL y SETUP. |
| PC5 | `BUZZER` | GPIO salida | Control del *buzzer*. |
| PC6 | `BARRERA_IR` | GPIO entrada | Detección de entrega mediante barrera infrarroja. |
| PC7 | `D9` | GPIO salida | Señal EN del LCD. |
| PC8 | `BTN_MONEDA` | GPIO entrada, *pull-up* | Pulsador simulador de ingreso de crédito ($500 por pulso). |
| PC9 | `LED_STATUS` | GPIO salida | LED indicador de estado. |
| PC10 | `USART3_TX` | USART3 remapeado | Transmisión hacia RXD del módulo BLE. |
| PC11 | `USART3_RX` | USART3 remapeado | Recepción desde TXD del módulo BLE. |

<p align="center"><em>Tabla 3.1: Conexiones entre el STM32F103RBT6 y los periféricos del prototipo.</em></p>

### 3.1.3 Problemas encontrados durante el armado

Durante el armado aparecieron varios problemas que obligaron a revisar tanto las conexiones como la asignación de pines. Se resumen a continuación porque explican algunas decisiones que quedaron reflejadas en el diseño final:

1. **Conflicto de pines en USART3.** La configuración habitual de USART3 utiliza PB10 y PB11, pero PB10 ya estaba conectado a la línea D6 del LCD. Se activó el remapeo parcial del periférico para utilizar PC10 y PC11.
2. **Recuperación del bus I2C.** Después de algunos reinicios, la línea SDA podía quedar retenida en nivel bajo si el microcontrolador se reiniciaba durante una transferencia. Para recuperar el bus, antes de inicializar I2C1 se configuraron PB6 y PB7 como salidas *open-drain* y se implementó una secuencia de hasta nueve pulsos de reloj seguida de una condición STOP.
3. **LCD con adaptador I2C.** El primer display tenía un expansor PCF8574 soldado en paralelo con las señales del controlador. Al intentar manejarlo directamente por GPIO, las líneas quedaban cargadas y el LCD mostraba bloques en lugar de inicializar correctamente. Se reemplazó por un LCD 20×4 sin adaptador.
4. **Contactos del conector.** Se detectó un pin recortado en el conector *stackable header* y un puente de estaño entre D4 y D5. Esto dejaba una de las líneas flotante y alteraba la inicialización del display. Para localizar el problema se forzaron los niveles de las líneas desde el *firmware* y se midieron en el zócalo del LCD.
5. **Iluminación del LCD.** La resistencia de 1 kΩ prevista inicialmente no proporcionaba iluminación suficiente para el *backlight* del display 20×4. Se reemplazó por una de 100 Ω.
6. **Conflicto con USART1.** PA9, utilizado normalmente por USART1, estaba asignado a la señal RS del LCD. Por este motivo se decidió utilizar USART3 con remapeo para la comunicación BLE.
7. **Componentes defectuosos.** Durante la puesta en marcha se comprobó que el LM35 original entregaba aproximadamente 120 mV fijos y que el cursor del potenciómetro estaba abierto. Ambos componentes se reemplazaron.

En la figura 3.2 se muestran el conjunto armado y la placa de usuario.

![](docs/torre_completa.jpg)

![](docs/placa_usuario.jpg)

<p align="center"><em>Figura 3.2: Prototipo montado en torre de tres niveles (arriba) y vista superior de la placa de usuario en la pantalla de espera (abajo).</em></p>

## 3.2 Firmware

### 3.2.1 Organización general y ejecutivo cíclico

El programa se desarrolló en C, sin sistema operativo, siguiendo una organización *Bare Metal* basada en un ejecutivo cíclico. La interrupción de SysTick se produce cada 1 ms y actualiza `g_app_tick_cnt` desde `HAL_SYSTICK_Callback()`. El lazo principal, implementado en `app_update()`, utiliza ese contador para ejecutar las ocho tareas de aplicación en un orden fijo.

Para conocer el tiempo que requiere cada tarea se utiliza el contador de ciclos DWT (`DWT->CYCCNT`), configurado con el reloj del sistema a 64 MHz. El código registra los tiempos de mejor y peor caso (BCET y WCET) en `task_dta_list[]`. Esta medición se realiza por tarea.

Las tareas de aplicación no utilizan esperas largas. Hay una excepción en la inicialización del LCD: `displayInit()` realiza retardos de entre 1 ms y 50 ms, pero se ejecuta una sola vez, antes de entrar al lazo principal. Durante la operación normal, el envío de cada carácter requiere esperas activas breves de 5 µs y 50 µs para respetar los tiempos del controlador HD44780. Para limitar su efecto sobre el ciclo, `task_actuator_display` envía un carácter por *tick*. Como la pantalla tiene 80 posiciones, el refresco completo de las cuatro filas demora aproximadamente 80 ms.

La tabla 3.2 muestra las tareas que forman parte del ejecutivo.

| **Orden** | **Tarea** | **Etapa** | **Función** |
|---:|---|---|---|
| 1 | `task_sensor_btn` | Escrutar | Lee los cuatro pulsadores, la llave `SW_SETUP` y la barrera infrarroja. Aplica antirrebote de 50 ms. |
| 2 | `task_sensor_adc` | Escrutar | Inicia la conversión de ADC1 por interrupción cada 100 ms para medir temperatura. |
| 3 | `task_comm` | Escrutar / Actuar | Recibe datos y transmite respuestas por USART3 mediante interrupciones. |
| 4 | `task_system` | Procesar | Ejecuta la máquina de estados principal y administra los modos NORMAL, SETUP y FALLA. |
| 5 | `task_actuator_gpio` | Actuar | Controla el LED de estado y el *buzzer*. |
| 6 | `task_actuator_pwm` | Actuar | Controla los tres servomotores mediante PWM en TIM3. |
| 7 | `task_actuator_display` | Actuar | Actualiza el LCD 20×4, enviando un carácter por *tick*. |
| 8 | `task_actuator_memoria` | Actuar | Gestiona las lecturas y escrituras de la EEPROM por I2C1. |

<p align="center"><em>Tabla 3.2: Tareas del ejecutivo cíclico y función principal de cada módulo.</em></p>

La relación entre las tareas y sus interfaces se resume en el diagrama de la figura 3.3.

```mermaid
flowchart LR
    subgraph Sensores
        BTN["task_sensor_btn<br/>NEXT · ENTER · ESC · MONEDA<br/>SW_SETUP · BARRERA"]
        ADC["task_sensor_adc<br/>LM35 (ADC1_IN1, IT)"]
        COMM["task_comm<br/>USART3 ↔ módulo BLE (IT)"]
    end
    SYS["task_system<br/>NORMAL · SETUP · FALLA"]
    subgraph Actuadores
        GPIO["task_actuator_gpio<br/>LED · buzzer"]
        PWM["task_actuator_pwm<br/>TIM3 CH1-3 → servos"]
        DSP["task_actuator_display<br/>LCD 20×4"]
        MEM["task_actuator_memoria<br/>AT24C256C (I2C1, IT)"]
    end
    BTN -- "eventos" --> SYS
    ADC -- "temperatura y estado" --> SYS
    COMM -- "comandos recibidos" --> SYS
    SYS -- "respuestas" --> COMM
    SYS -- "eventos ON/OFF/BLINK" --> GPIO
    SYS -- "eventos PWM y canal" --> PWM
    SYS -- "pantalla y valores" --> DSP
    SYS -- "leer / guardar configuración" --> MEM
```

<p align="center"><em>Figura 3.3: Organización del firmware y comunicación entre las tareas del ejecutivo.</em></p>

### 3.2.2 Máquina de estados principal

La lógica de funcionamiento se concentra en `task_system.c`. Está organizada en tres modos —NORMAL, SETUP y FALLA— que contienen once estados en total.

- **NORMAL:** al encender, el sistema ingresa en `ST_SYS_CARGANDO` y solicita leer la estructura `cfg_memoria_t` desde la EEPROM. Si la firma almacenada coincide con `0xC0DE0002`, se recuperan los precios, el *stock*, la cantidad de ventas y la recaudación. Si no coincide, se cargan los valores por defecto. Luego se pasa a `ST_SYS_ESPERA`, salvo que la llave `SW_SETUP` ya se encuentre en posición de configuración. Desde espera se puede cargar crédito con `EV_SYS_MONEDA`, recorrer los productos con `EV_SYS_NEXT` o ingresar a SETUP con `EV_SYS_SETUP`. En `ST_SYS_SELECCION`, al presionar ENTER se comprueban el crédito y el *stock*. Si ambos alcanzan, se activa el servo y se espera la confirmación de entrega durante un máximo de 15 s. Si no alcanzan, se muestra el mensaje correspondiente durante 5 s.
- **SETUP:** el operador recorre `ST_SYS_MAIN`, `ST_SYS_MENU1`, `ST_SYS_MENU2` y `ST_SYS_MENU3`. Estos estados permiten elegir el canal, seleccionar si se modifica el precio o el *stock* y cambiar el valor. Cuando la llave vuelve a NORMAL, el sistema solicita guardar la configuración.
- **FALLA:** se ingresa en `ST_SYS_ATASCO` si se cumple el tiempo máximo de despacho sin detectar el producto, o en `ST_SYS_TEMPERATURA` si la temperatura supera los 30 °C. En ambos casos se detiene el servo y se activa el *buzzer* de manera intermitente. La falla térmica se libera cuando la temperatura baja de 28 °C; la falla por atasco requiere que el operador presione ESC.

El diagrama de estados de `Task_System` se muestra en la figura 3.4.

![](docs/statecharts/System_Statechart.png)

<p align="center"><em>Figura 3.4: Diagrama de estados de la máquina principal, con los modos NORMAL, SETUP y FALLA.</em></p>

Además de la máquina principal, algunos módulos tienen su propia lógica de estados:

- `task_sensor_btn` aplica antirrebote mediante los estados `ST_BTN_UP`, `ST_BTN_FALLING`, `ST_BTN_DOWN` y `ST_BTN_RAISING`. El evento se genera cuando el cambio de entrada se mantiene estable durante 50 ms.
- `task_comm` acumula los caracteres recibidos desde `HAL_UART_RxCpltCallback()` hasta encontrar `\n`. Descarta `\r` y `\0`, y luego encola el evento `EV_SYS_CMD` para que lo procese `task_system`. Las respuestas se transmiten desde una cola circular de cuatro mensajes mediante `HAL_UART_Transmit_IT()`. Si pasan más de 100 ms sin recibir caracteres, se descarta la línea incompleta; esto permite procesar mensajes del módulo que no terminan en \n, como OK+CONN.
- `task_actuator_memoria` distingue entre los estados `ST_MEM_IDLE`, `ST_MEM_LEYENDO`, `ST_MEM_ESCRIBIENDO` y `ST_MEM_GRABANDO`. La espera de escritura se temporiza durante 5 ms. Actualmente `guardar_config()` devuelve `false` cuando `flag_ocupado` está activo y `persistir_config()` no vuelve a intentar la operación en ese caso. Por eso todavía puede quedar sin iniciar una solicitud de guardado si la EEPROM está ocupada.

### 3.2.3 Pantallas de la interfaz local

La máquina utiliza un LCD de 20 columnas por cuatro filas. Para no mezclar la lógica de compra con el manejo del display, `task_system` solicita el cambio de pantalla mediante `set_display(pantalla, valores)`. El módulo de visualización prepara un *buffer* DDRAM y actualiza el contenido carácter por carácter.

La tabla 3.3 reúne las once pantallas definidas en `task_actuator_display.c`. Los valores que aparecen como ejemplos —por ejemplo, canal 1 o precio $500— cambian de acuerdo con el canal y la información almacenada.

<p align="center"><em>Tabla 3.3: Pantallas definidas para el LCD 20×4.</em></p>

| **Pantalla** | **Fila 0** | **Fila 1** | **Fila 2** | **Fila 3** |
|---|---|---|---|---|
| `PANTALLA_CARGANDO` | `Cargando datos...` | `Por favor espere` | *(en blanco)* | `Leyendo memoria` |
| `PANTALLA_ESPERA` | `Elija producto` | `Credito $ 0,00` | `Inserte monedas` | `NEXT: ver canales` |
| `PANTALLA_SELECCION` | `Canal 1 $ 500,00` | `Credito $ 500,00` | `Stock: 5 unid.` | `ENTER:ok NEXT:sig.` |
| `PANTALLA_ENTREGANDO` | `Entregando...` | `Retire Canal 1` | `Credito $ 0,00` | `Espere por favor` |
| `PANTALLA_SIN_STOCK_SIN_CREDITO` | `Sin Stock` / `Falta Credito` | `Canal 1 vacio` / `Faltan $...` | `Elija otro canal` / `Inserte monedas` | `Volviendo al menu...` |
| `PANTALLA_FALLA_TEMPERATURA` | `FALLA Temperatura` | `31 grados` | `Maquina detenida` | `Espere enfriamiento` |
| `PANTALLA_FALLA_ATASCO` | `FALLA Atasco C1` | `Motor detenido` | `Retire obstruccion` | `ESC: continuar` |
| `PANTALLA_SETUP_MAIN` | `MODO SETUP` | `ENTER: Config.` | `ESC: salir` | `Llave para operar` |
| `PANTALLA_SETUP_MENU1` | `SETUP - Canal 1` | `$ 500 Stock: 5` | `ENTER: editar canal` | `NEXT:sig. ESC:atras` |
| `PANTALLA_SETUP_MENU2` | `SETUP Canal 1` | `>Precio $ 500,00` | `Stock: 5 unid.` | `ENTER:edit ESC:atras` |
| `PANTALLA_SETUP_MENU3` | `C1 Edit Precio` | `Precio: $ 500,00` | `NEXT: + ENTER: ok` | `ESC: cancelar` |

### 3.2.4 Comunicación Bluetooth

La comunicación entre la aplicación y el STM32 se realiza mediante líneas de texto ASCII terminadas en `\n`. Cada comando puede contener campos separados por comas. Las consultas disponibles son `STOCK?`, `PRECIO?` y `VENTAS?`; se pueden realizar en cualquier estado de la máquina.

Para modificar información se utilizan los comandos `STOCK,n,v` y `PRECIO,n,v`, donde `n` identifica el canal y `v` es el nuevo valor. Estas operaciones solo se aceptan cuando la máquina está en `ST_SYS_MAIN`, dentro del modo SETUP. Si llega una orden de modificación en otro estado, se responde `BUSY`. Si el comando reconocido tiene un formato o un valor fuera de rango, se responde `ERR`.

Cuando el comando es válido, el STM32 actualiza primero el dato en RAM, solicita la persistencia mediante `persistir_config()` y responde `OK`. Además, después de cada venta confirmada se envía una notificación espontánea con el formato `VENTAS,q,recaudado`. 

### 3.2.5 Fragmento de código: procesamiento de comandos

A continuación se muestra la función `atender_comando()` de `app/src/task_system.c`. Allí se reconocen las consultas, se validan los comandos de modificación y se prepara la respuesta que luego transmite `task_comm`.

```c
static void atender_comando(task_system_dta_t *p, bool permitir_modificar)
{
    char cmd[COMM_LINEA_MAX];
    char resp[COMM_LINEA_MAX];
    int n, v;

    if (!get_comando(cmd, sizeof cmd)) return;

    if (strcmp(cmd, "STOCK?") == 0) {
        snprintf(resp, sizeof resp, "STOCK,%lu,%lu,%lu\n",
            (unsigned long)p->canales[0].stock,
            (unsigned long)p->canales[1].stock,
            (unsigned long)p->canales[2].stock);
    }
    else if (strcmp(cmd, "PRECIO?") == 0) {
        snprintf(resp, sizeof resp, "PRECIO,%lu,%lu,%lu\n",
            (unsigned long)(p->canales[0].precio_cv / 100),
            (unsigned long)(p->canales[1].precio_cv / 100),
            (unsigned long)(p->canales[2].precio_cv / 100));
    }
    else if (strcmp(cmd, "VENTAS?") == 0) {
        snprintf(resp, sizeof resp, "VENTAS,%lu,%lu\n",
            (unsigned long)p->q_ventas,
            (unsigned long)(p->recaudado / 100));
    }
    else if (sscanf(cmd, "STOCK,%d,%d", &n, &v) == 2 &&
             n >= 1 && n <= Q_CANALES && v >= 0 && v <= MAX_STOCK) {
        if (!permitir_modificar) {
            strcpy(resp, "BUSY\n");
        } else {
            p->canales[n - 1].stock = v;
            persistir_config(p);
            strcpy(resp, "OK\n");
        }
    }
    else if (sscanf(cmd, "PRECIO,%d,%d", &n, &v) == 2 &&
             n >= 1 && n <= Q_CANALES && v > 0 &&
             (uint32_t)v * 100 <= TOPE_PRECIO) {
        if (!permitir_modificar) {
            strcpy(resp, "BUSY\n");
        } else {
            p->canales[n - 1].precio_cv = (uint32_t)v * 100;
            persistir_config(p);
            strcpy(resp, "OK\n");
        }
    }
    else if (es_comando(cmd)) {
        strcpy(resp, "ERR\n");
    }
    else {
        return;
    }

    enviar(resp);
}
```

<p align="center"><em>Código 3.1: Función `atender_comando()` utilizada para procesar los comandos recibidos por BLE.</em></p>

En las consultas se arma una respuesta con los valores de los tres canales o con las estadísticas de venta. Para las escrituras se comprueba que el número de canal esté entre 1 y 3, que el *stock* no supere `MAX_STOCK` y que el precio no exceda `TOPE_PRECIO`. La variable `permitir_modificar` impide cambiar esos datos fuera del estado de configuración.

El proyecto de STM32CubeIDE se encuentra en `firmware/tf_tdse_2026-2c/`, dentro del *branch* de la memoria: <https://github.com/alanpomato/tdse-tf_2026-2doC_3-02/tree/Memoria_Video_Codigo/firmware/tf_tdse_2026-2c>.

# Capítulo 4: Ensayos y resultados

En este capítulo se reúnen las pruebas que permiten comprobar el funcionamiento del prototipo. Se incluyen ensayos de hardware, compilación y memoria, tiempos de ejecución, consumo e integración de los módulos.

**Estado de esta versión:** las secciones siguientes conservan el plan de pruebas y las tablas de registro. Los campos indicados como pendientes se completarán con los registros de los ensayos realizados.

## 4.1 Pruebas de hardware y consumo

### 4.1.1 Verificación por bloques

Las pruebas de hardware se organizaron por bloques para poder revisar cada parte del montaje antes de realizar una compra completa. Se deben registrar los resultados y acompañarlos con fotografías del prototipo energizado y de los instrumentos utilizados.

- **Alimentación:** medir los rieles de 3,3 V y 5 V. El primero alimenta el microcontrolador y los módulos correspondientes; el segundo se utiliza para los servomotores y los periféricos que lo requieran.
- **Entradas digitales:** comprobar el funcionamiento de los pulsadores, la llave de modo y la salida de la barrera infrarroja.
- **PWM:** verificar con osciloscopio la frecuencia de 50 Hz y los pulsos de 1000 µs y 2000 µs en PA6, PA7 y PB0.
- **I2C y EEPROM:** observar las tramas dirigidas a la dirección configurada y probar la recuperación del bus después de un reinicio durante una transferencia.

*Pendiente para la versión final: agregar fotos de la placa energizada y de las mediciones de PWM e I2C.*

<p align="center"><em>Figura 4.1: Registro fotográfico de los ensayos de hardware.</em></p>

### 4.1.2 Medición de consumo

La pauta solicita medir el consumo de las líneas de 3,3 V y 5 V, tanto con el lazo activo como con el modo de bajo consumo habilitado. En el momento de esta revisión, `WFI` continúa comentado en `app.c`, por lo que primero hay que implementar y probar esa función. Después se podrán completar las mediciones con miliamperímetro y osciloscopio sobre una resistencia *shunt*.

<p align="center"><em>Tabla 4.1: Consumo de corriente y potencia en las distintas condiciones de operación.</em></p>

| **Condición** | **Corriente en 3,3 V (mA)** | **Corriente en 5 V en reposo (mA)** | **Corriente en 5 V con servo activo (mA)** | **Potencia en reposo (mW)** |
|---|---:|---:|---:|---:|
| Sin bajo consumo, lazo activo | Pendiente de medición | Pendiente de medición | Pendiente de medición | Pendiente de medición |
| Con bajo consumo, `WFI` | Pendiente de medición | Pendiente de medición | Pendiente de medición | Pendiente de medición |

## 4.2 Pruebas de firmware y tiempos de ejecución

### 4.2.1 Compilación y uso de memoria

La versión definitiva del *firmware* debe compilarse en STM32CubeIDE 1.19.0, con el paquete STM32Cube FW_F1 V1.8.6. Para documentar el resultado se debe guardar una captura de las vistas *Console* y *Build Analyzer* y completar los tamaños de las secciones principales.

*Pendiente para la versión final: incorporar la captura de compilación y uso de memoria de STM32CubeIDE.*

<p align="center"><em>Figura 4.2: Resultado de compilación y asignación de memoria del firmware.</em></p>

<p align="center"><em>Tabla 4.2: Uso de memoria del firmware compilado.</em></p>

| **Sección / región** | **Tamaño (bytes)** | **Capacidad (bytes)** | **Uso** | **Descripción** |
|---|---:|---:|---:|---|
| `.text` | Pendiente de medición | — | — | Código ejecutable y constantes ubicadas en Flash. |
| `.data` | Pendiente de medición | — | — | Variables inicializadas. |
| `.bss` | Pendiente de medición | — | — | Variables no inicializadas. |
| Flash total | Pendiente de medición | 131 072 | Pendiente de medición | Memoria no volátil ocupada. |
| RAM total | Pendiente de medición | 20 480 | Pendiente de medición | Memoria RAM estática ocupada. |

### 4.2.2 BCET, WCET y factor de uso de CPU

El código ya cuenta con instrumentación DWT para medir los tiempos de las ocho tareas. Al probar la máquina en sus distintos estados se deben registrar el BCET y el WCET de cada una. También es necesario medir una vuelta completa del ejecutivo, porque la suma de las mediciones individuales no incluye necesariamente todo el costo de planificación y de atención de interrupciones.

<p align="center"><em>Tabla 4.3: Tiempos de ejecución de las tareas del ejecutivo cíclico.</em></p>

| **Índice** | **Tarea** | **Período (µs)** | **BCET (µs)** | **WCET (µs)** |
|---:|---|---:|---:|---:|
| 0 | `task_sensor_btn` | 1000 | Pendiente de medición | Pendiente de medición |
| 1 | `task_sensor_adc` | 1000 | Pendiente de medición | Pendiente de medición |
| 2 | `task_comm` | 1000 | Pendiente de medición | Pendiente de medición |
| 3 | `task_system` | 1000 | Pendiente de medición | Pendiente de medición |
| 4 | `task_actuator_gpio` | 1000 | Pendiente de medición | Pendiente de medición |
| 5 | `task_actuator_pwm` | 1000 | Pendiente de medición | Pendiente de medición |
| 6 | `task_actuator_display` | 1000 | Pendiente de medición | Pendiente de medición |
| 7 | `task_actuator_memoria` | 1000 | Pendiente de medición | Pendiente de medición |
| — | Vuelta completa del ejecutivo | 1000 | Pendiente de medición | Pendiente de medición |

Con los tiempos medidos se calcula el factor de uso de CPU mediante la expresión (4.1):

$$
U = \sum_{i=1}^{N} \frac{WCET_i}{T_i} \tag{4.1}
$$

donde `WCET_i` es el peor tiempo medido para la tarea `i` y `T_i` es su período. Para este ejecutivo, el período nominal es de 1000 µs. El resultado debe calcularse una vez obtenidas las mediciones; todavía no corresponde afirmar que `U < 1` ni que la vuelta completa cumple el límite de 1 ms.

**Resultado del factor de uso:** pendiente de medición.

## 4.3 Pruebas de integración

Las pruebas de integración deben verificar que los módulos funcionen juntos y no solamente por separado. La tabla 4.4 reúne los escenarios ensayados con la máquina completa.

| **Caso** | **Prueba** | **Resultado esperado** | **Resultado obtenido** |
|---|---|---|---|
| PI-01 | Compra con crédito y *stock* suficientes. | Se acciona el servo, la barrera detecta el producto, se actualizan los datos y se solicita guardar la información. | Verificado en banco. Funcionamiento correcto. |
| PI-02 | Compra sin *stock* o sin crédito suficiente. | Se informa el motivo en el LCD y se vuelve a espera después de 5 s. | Verificado en banco. Funcionamiento correcto. |
| PI-03 | Atasco durante el despacho. | A los 15 s se detiene el servo, se activa la alarma y la falla se libera con ESC. | Verificado en banco. Funcionamiento correcto. |
| PI-04 | Temperatura superior a 30 °C. | La máquina entra en falla térmica y se recupera al bajar de 28 °C. | Verificado en banco. Funcionamiento correcto. |
| PI-05 | Cambio de configuración y reinicio de alimentación. | Se recuperan desde EEPROM los precios, el *stock* y las estadísticas guardadas. | Verificado en banco. Funcionamiento correcto. |
| PI-06 | Consulta y modificación desde la aplicación BLE. | La aplicación consulta los valores y las modificaciones se aceptan solo en SETUP. | Implementado y validado con la aplicación móvil mediante Bluetooth BLE. |

<p align="center"><em>Tabla 4.4: Escenarios para las pruebas de integración.</em></p>

Las pruebas de integración PI-01 a PI-05 fueron verificadas en banco, obteniéndose un funcionamiento correcto en los escenarios previstos. La prueba PI-06 fue implementada y validada mediante la comunicación Bluetooth BLE con la aplicación móvil.

Queda pendiente incorporar el video breve del funcionamiento general como evidencia complementaria del proyecto.

- **Video de integración:** pendiente de incorporar el enlace público.

## 4.4 Estado de cumplimiento de requisitos

La tabla 4.5 relaciona los grupos de requisitos con las pruebas que permiten verificarlos. El estado refleja los ensayos de la tabla 4.4; el video de evidencia se incorpora en la entrega final.


| **ID** | **Requisito** | **Prueba asociada** | **Estado** |
|---|---|---|---|
| 1.1–1.4 | Selección, validación y compra simulada. | PI-01 y PI-02. | Verificado en banco. Evidencia en video pendiente. |
| 2.1–2.4 | Despacho PWM, barrera IR y detección de atasco. | PI-01 y PI-03. | Verificado en banco. Evidencia en video pendiente. |
| 3.1–3.4 | Botonera, llave, LCD 20×4, LED y *buzzer*. | PI-01 a PI-05. | Verificado en banco. Evidencia en video pendiente. |
| 4.1–4.3 | Modo SETUP y persistencia en EEPROM. | PI-05. | Verificado en banco. Evidencia en video pendiente. |
| 5.1–5.4 | Comunicación BLE y aplicación móvil. | PI-06. | Verificado con la aplicación móvil (PI-06). Evidencia en video pendiente. |
| 6.1 | Medición de temperatura e histéresis. | PI-04. | Verificado en banco. Evidencia en video pendiente. |

<p align="center"><em>Tabla 4.5: Matriz de verificación de requisitos del trabajo.</em></p>

## 4.5 Comparación con sistemas comerciales

La tabla 4.6 retoma los sistemas mencionados en el capítulo 1 y los compara con el prototipo. La información de los proveedores sigue siendo general, por lo que no se incluyen cifras de costo que no estén respaldadas por una fuente concreta.

| **Aspecto** | **Vendify [3]** | **Smart Vending [4]** | **Prototipo del trabajo** |
|---|---|---|---|
| Capacidad | Varias bandejas, según el equipo. | Varios canales, según el equipo. | Tres canales de despacho. |
| Control | Plataforma comercial propietaria. | Plataforma comercial propietaria. | STM32F103RB con arquitectura *Bare Metal*. |
| Conectividad | Servicios remotos según el modelo. | Gestión remota según el servicio. | BLE local con aplicación móvil. |
| Almacenamiento | No especificado en las páginas generales consultadas. | No especificado en las páginas generales consultadas. | EEPROM serial externa por I2C. |
| Costo | No cuantificado en la fuente consultada. | No cuantificado en la fuente consultada. | Pendiente de calcular el costo de materiales. |
| Flexibilidad | Equipo comercial cerrado. | Equipo comercial cerrado. | *Hardware* y *firmware* modificables. |

<p align="center"><em>Tabla 4.6: Comparación general entre las soluciones comerciales y el prototipo.</em></p>

## 4.6 Archivos del proyecto

El código y los documentos del trabajo se organizan dentro del repositorio del grupo. La tabla 4.7 indica las rutas previstas para cada entrega.

| **Archivo o carpeta** | **Ubicación** | **Contenido** |
|---|---|---|
| Bitácora | `README.md` | Registro de las entregas. |
| Propuesta | `Propuesta.md` | Alternativa elegida, requisitos y casos de uso iniciales. |
| Informe de avance | `Informe_de_Avance.md` | Estado del proyecto durante la cursada. |
| Firmware | `firmware/tf_tdse_2026-2c/` | Proyecto STM32CubeIDE con las ocho tareas del ejecutivo. |
| Aplicación móvil | `app_mobile/MaquinaExpendedora.aia` | Proyecto MIT App Inventor para comunicación BLE. |
| Memoria técnica | `Memoria_Video_Codigo.md` | Descripción del diseño, implementación y ensayos. |
| Imágenes | `docs/` | Esquema eléctrico, fotografías y diagramas utilizados en la memoria. |

<p align="center"><em>Tabla 4.7: Archivos que forman parte del trabajo final.</em></p>


# Capítulo 5: Conclusiones

El trabajo permitió desarrollar un prototipo de máquina expendedora de tres canales sobre una NUCLEO-F103RB. Se implementó la lógica de compra, el accionamiento de los servomotores, la detección óptica de entrega, la interfaz LCD y la administración de los modos NORMAL, SETUP y FALLA.

También se organizaron las funciones del microcontrolador en ocho tareas dentro de un ejecutivo cíclico con referencia de 1 ms. Para la comunicación con los periféricos se utilizaron ADC, I2C, USART e interrupciones. La EEPROM externa permite conservar la configuración y las estadísticas entre reinicios, aunque todavía debe reforzarse el mecanismo de reintento cuando la memoria está ocupada.

El protocolo de comunicación BLE del lado del STM32 permite consultar información y aceptar modificaciones en el modo de configuración. La aplicación móvil se incorporó al proyecto; el resultado de las pruebas integradas debe quedar registrado en la tabla PI-06 y acompañado por el video solicitado por la cátedra.

Antes de cerrar la entrega quedan por resolver o documentar los puntos señalados en el capítulo 4: completar las mediciones de tiempo y consumo, incorporar las capturas de memoria, registrar las pruebas de integración, verificar el requisito de *DIP switches* y habilitar y medir el modo de bajo consumo. Estos resultados son necesarios para evaluar el comportamiento del prototipo más allá de la implementación del código.

Como posibles mejoras para una versión posterior se consideran el uso de un validador real de monedas o billetes, la incorporación de pagos digitales, un mecanismo de protección adicional para los datos de EEPROM y un gabinete mecánico con mayor capacidad.

# Capítulo 6: Uso de herramientas de inteligencia artificial

Durante el desarrollo se utilizaron herramientas de inteligencia artificial como apoyo para consultar documentación, revisar fragmentos de código y resolver problemas que aparecieron durante la integración.

Gemini se utilizó para resumir recomendaciones de la nota de aplicación AN2014 sobre memorias EEPROM y para organizar el contenido de las pantallas del LCD 20×4. También se recurrió a herramientas de IA para revisar el manejo de *buffers* en USART3 y contrastar la descripción del *firmware* con el código fuente.

Claude (Anthropic) se utilizó como apoyo durante el diseño de la torre de placas y la organización del cableado punto a punto. También se consultó para analizar problemas de hardware y de *firmware* detectados durante la puesta en marcha, como contactos de conectores, funcionamiento del display y alimentación.

ChatGPT se utilizó como apoyo durante el desarrollo de la aplicación móvil en MIT App Inventor, principalmente para resolver dudas sobre la programación de bloques, la comunicación Bluetooth BLE y la interacción entre la aplicación y el firmware del microcontrolador.

También se utilizaron herramientas de IA (Gemini y Claude) como apoyo en la redacción de esta memoria: estructura del documento, conversión del borrador de LaTeX a Markdown y corrección de estilo.

Las propuestas recibidas se revisaron antes de aplicarlas. Las decisiones finales sobre el circuito, el código y las pruebas quedaron a cargo del grupo.

# Capítulo 7: Bibliografía y referencias

[1] Universidad de Buenos Aires, Facultad de Ingeniería, *TA134 — Taller de Sistemas Embebidos: Trabajo Final — Pautas y Requisitos*, revisión 05, 2026.

[2] A. Lutenberg, P. Gomez y E. Pernia, *A Beginner's Guide to Designing Embedded System Applications on Arm Cortex-M Microcontrollers*, Arm Education Media, 2022. [En línea]. Disponible en: <https://www.arm.com/resources/education/books/designing-embedded-systems>.

[3] Vendify Argentina, *Máquinas expendedoras inteligentes*. [En línea]. Disponible en: <https://www.vendify.com.ar/>. 

[4] Smart Vending Argentina, *Soluciones de vending inteligente*. [En línea]. Disponible en: <https://www.smartvending.com.ar/>. 

[5] STMicroelectronics, *UM1724 User Manual: STM32 Nucleo-64 boards (MB1136)*, 2024. [En línea]. Disponible en: <https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf>.

[6] STMicroelectronics, *AN2014 Application Note: How to best use STMicroelectronics serial EEPROMs*, Rev. 11, octubre de 2024. [En línea]. Disponible en: <https://www.st.com/resource/en/application_note/an2014-how-to-best-use-stmicroelectronics-serial-eeproms-stmicroelectronics.pdf>.

[7] MIT App Inventor, *BluetoothLE Extension Documentation*. [En línea]. Disponible en: <https://iot.appinventor.mit.edu/#/bluetoothle/bluetoothleintro>.

[8] Microchip Technology, *AT24C256C — 256-Kbit I2C Serial EEPROM*. [En línea]. Disponible en: <https://ww1.microchip.com/downloads/aemDocuments/documents/OTH/ProductDocuments/DataSheets/AT24C256C-I%C2%B2C-Compatible-%28Two-Wire%29-Serial-EEPROM-256-Kbit-%2832768x8%29.pdf>

[9] Texas Instruments, *LM35 Precision Centigrade Temperature Sensors*, Datasheet SNIS159H, revisión de diciembre de 2017. [En línea]. Disponible en: <https://www.ti.com/lit/ds/symlink/lm35.pdf>

[10] Fabricante del módulo BLE instalado, *BT05/AT-09 basado en CC2541*. [En línea]. Disponible en: <https://device.report/m/3c99d573d25452b73e6cb11d258e9e5a9e03c94cdecf5180403124518539922b.pdf>
