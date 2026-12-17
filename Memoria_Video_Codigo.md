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

También se incorporaron otras funciones complementarias: La temperatura se mide con un sensor analógico, los precios y el inventario se guardan en una EEPROM externa y se implementó una comunicación Bluetooth para consultar y modificar información desde una aplicación móvil. La aplicación se desarrolló con MIT App Inventor y permite la consulta de *stock*, precios, ventas y recaudación, además de la modificación remota de precios y cantidades cuando la máquina se encuentra en modo de configuración. El estado de las pruebas de integración se detalla en el capítulo 4.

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
- **Arquitectura de ejecución:** el programa funciona sin sistema operativo, con un *Super-Loop* y un *tick* de 1 ms generado por SysTick. El lazo ejecuta ocho tareas en un orden fijo; los tiempos de ejecución medidos y el factor de uso se presentan en la sección 4.2.
- **Tareas no bloqueantes:** durante el funcionamiento normal, las tareas periféricas trabajan con máquinas de estado y operaciones temporizadas o por interrupciones. La inicialización del LCD contiene retardos de arranque, pero se ejecuta una sola vez antes de comenzar el lazo principal.
- **Bajo consumo:** al final de cada vuelta del ejecutivo, si no hay un *tick* pendiente, el procesador ingresa al modo *Sleep* mediante `WFI` y queda detenido hasta la próxima interrupción. Los periféricos siguen funcionando. El efecto sobre el consumo se midió en la sección 4.1.2.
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

![](docs/modulos.png)

<p align="center"><em>Figura 2.1: Módulos y componentes utilizados en el prototipo: (a) placa NUCLEO-F103RB [5]; (b) módulo Bluetooth BLE BT05 basado en CC2541; (c) memoria EEPROM AT24C256 en encapsulado DIP-8; (d) display LCD 20×4 con controlador HD44780; (e) servomotor SG90; (f) barrera infrarroja FC-51; (g) módulo de temperatura LM35.</em></p>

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

La conversión se verificó en banco mediante una lectura a temperatura ambiente y comprobaciones con el pin conectado a GND y a 3,3 V, como se presenta en la sección 4.1.

# Capítulo 3: Diseño e implementación

## 3.1 Hardware

### 3.1.1 Organización del montaje

El montaje final se armó como una torre de tres niveles, unidos mediante separadores M3. En el nivel inferior se encuentra la NUCLEO-F103RB. El nivel intermedio contiene la placa experimental donde se ubican la alimentación externa de 5 V, la EEPROM en zócalo DIP-8, el módulo BLE, el potenciómetro de contraste y las resistencias correspondientes al LED y al *backlight* del LCD.

En el nivel superior se encuentra la placa de usuario. Allí se montaron el LCD 20×4, los pulsadores NEXT, ENTER, ESC y MONEDA, los indicadores LED, el *buzzer* y los conectores para los tres servomotores, la barrera infrarroja, el sensor de temperatura y la llave de modo. Las placas se conectan entre sí mediante *stackable headers*. Para el cableado se utilizaron hilos de cable UTP categoría 5e soldados, agrupados por tipo de señal para facilitar el seguimiento de las conexiones.

La NUCLEO recibe alimentación desde una fuente externa de 5 V conectada a la entrada E5V, con JP5 configurado en esa posición. El USB queda destinado a programación y depuración. La figura 3.1 muestra el conjunto armado.

![](docs/torre_completa.jpg)

<p align="center"><em>Figura 3.1: Prototipo montado en torre de tres niveles: NUCLEO-F103RB (abajo), placa intermedia con alimentación, EEPROM, módulo BLE y pasivos (centro) y placa de usuario con el LCD 20×4, pulsadores, LED y buzzer (arriba).</em></p>

El esquema completo se muestra en la figura 3.2.

![](docs/esquematico_completo.png)

<p align="center"><em>Figura 3.2: Esquema eléctrico de la máquina expendedora y sus conexiones con la NUCLEO-F103RB.</em></p>

### 3.1.2 Asignación de pines

![](docs/pinout_cubemx.png)

<p align="center"><em>Figura 3.3: Asignación de pines del STM32F103RBT6 en la vista Pinout de STM32CubeMX. En verde, los pines configurados; las etiquetas coinciden con la columna "Etiqueta en el código" de la tabla 3.1. USART2 (PA2/PA3) queda habilitada por defecto para el puerto serie del ST-LINK, pero no se utiliza en la aplicación.</em></p>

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

En la figura 3.4 se muestra la placa de usuario en funcionamiento.

![](docs/placa_usuario.jpg)

<p align="center"><em>Figura 3.4: Vista superior de la placa de usuario en la pantalla de espera: LCD 20×4, pulsadores NEXT, ENTER, ESC y MONEDA, LED de estado, buzzer y conectores de servos, barrera y sensor de temperatura.</em></p>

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

La relación entre las tareas y sus interfaces se resume en el diagrama de la figura 3.5.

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

<p align="center"><em>Figura 3.5: Organización del firmware y comunicación entre las tareas del ejecutivo.</em></p>

### 3.2.2 Máquina de estados principal

La lógica de funcionamiento se concentra en `task_system.c`. Está organizada en tres modos —NORMAL, SETUP y FALLA— que contienen once estados en total.

- **NORMAL:** al encender, el sistema ingresa en `ST_SYS_CARGANDO` y solicita leer la estructura `cfg_memoria_t` desde la EEPROM. Si la firma almacenada coincide con `0xC0DE0002`, se recuperan los precios, el *stock*, la cantidad de ventas y la recaudación. Si no coincide, se cargan los valores por defecto. Luego se pasa a `ST_SYS_ESPERA`, salvo que la llave `SW_SETUP` ya se encuentre en posición de configuración. Desde espera se puede cargar crédito con `EV_SYS_MONEDA`, recorrer los productos con `EV_SYS_NEXT` o ingresar a SETUP con `EV_SYS_SETUP`. En `ST_SYS_SELECCION`, al presionar ENTER se comprueban el crédito y el *stock*. Si ambos alcanzan, se activa el servo y se espera la confirmación de entrega durante un máximo de 15 s. Si no alcanzan, se muestra el mensaje correspondiente durante 5 s.
- **SETUP:** el operador recorre `ST_SYS_MAIN`, `ST_SYS_MENU1`, `ST_SYS_MENU2` y `ST_SYS_MENU3`. Estos estados permiten elegir el canal, seleccionar si se modifica el precio o el *stock* y cambiar el valor. Cuando la llave vuelve a NORMAL, el sistema solicita guardar la configuración.
- **FALLA:** se ingresa en `ST_SYS_ATASCO` si se cumple el tiempo máximo de despacho sin detectar el producto, o en `ST_SYS_TEMPERATURA` si la temperatura supera los 30 °C. En ambos casos se detiene el servo y se activa el *buzzer* de manera intermitente. La falla térmica se libera cuando la temperatura baja de 28 °C; la falla por atasco requiere que el operador presione ESC. La supervisión térmica actúa únicamente en modo NORMAL: en SETUP la máquina no despacha productos, por lo que no se evalúa la temperatura.

El diagrama de estados de `Task_System` se muestra en la figura 3.6.

![](docs/statecharts/System_Statechart.png)

<p align="center"><em>Figura 3.6: Diagrama de estados de la máquina principal, con los modos NORMAL, SETUP y FALLA.</em></p>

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

En este capítulo se describen los ensayos realizados sobre el prototipo y se analizan los resultados obtenidos. Se incluyen la verificación del *hardware* con instrumentos, la compilación y el uso de memoria, los tiempos de ejecución de las tareas, el consumo con y sin bajo consumo y las pruebas de integración. Las mediciones se realizaron el 12/12/2026 sobre la torre completa, alimentada con la fuente externa de 5 V por E5V.

## 4.1 Pruebas de hardware y consumo

### 4.1.1 Verificación por bloques

Las pruebas de *hardware* se organizaron por bloques, de modo de revisar cada parte del montaje antes de realizar una compra completa. Se utilizaron un multímetro Hamilton TST10 y un osciloscopio Rigol DHO804 (70 MHz, 4 canales, 12 bits).

- **Alimentación:** la fuente externa entregó 4,92 V bajo carga en la entrada E5V. El riel de 3,3 V lo genera el regulador de la NUCLEO.
- **Entradas digitales:** los pulsadores NEXT, ENTER, ESC y MONEDA, la llave `SW_SETUP` y la barrera infrarroja se verificaron en funcionamiento durante las pruebas de integración de la sección 4.3. La sensibilidad de la barrera FC-51 se ajustó con su preajuste hasta obtener nivel alto sin obstáculo y nivel bajo con el producto frente al sensor.
- **PWM:** se midió con el osciloscopio la señal de control de los servomotores en los conectores J19, J20 y J21. En los tres canales se obtuvo un período de 20,0 ms (50 Hz) con un pulso de 1,00 ms en reposo y de 2,00 ms durante el despacho, coincidente con la configuración `PSC = 63`, `ARR = 19999`, `CCR = 1000 / 2000` del TIM3 (figura 4.1).
- **I2C y EEPROM:** se capturó con el osciloscopio una escritura completa de la configuración, utilizando la decodificación I2C del instrumento (figura 4.2). Se observó la dirección del dispositivo (`0xA0`, escritura), la dirección interna de 16 bits `0x0000` y, a continuación, los datos de la estructura `cfg_memoria_t`: los primeros cuatro bytes `02 00 DE C0` corresponden a la firma `0xC0DE0002` almacenada en *little-endian*. La rutina de recuperación del bus (nueve pulsos de reloj y condición STOP antes de inicializar I2C1) quedó implementada; la condición de bus retenido no se forzó en banco.

![](docs/pwm_reposo.png)

![](docs/pwm_entrega.png)

<p align="center"><em>Figura 4.1: Señal PWM del canal 1 medida en J19 con el osciloscopio: pulso de 1,00 ms en reposo (arriba) y de 2,00 ms durante el despacho (abajo); base de tiempo 500 µs/div, 1 V/div.</em></p>

![](docs/i2c_escritura.png)

<p align="center"><em>Figura 4.2: Escritura de la configuración en la EEPROM capturada en SCL (CH1) y SDA (CH2) con decodificación I2C: dirección del dispositivo, dirección interna 0x0000 y primeros bytes de datos (firma 0xC0DE0002 en little-endian).</em></p>

![](docs/torre_encendida.jpg)

![](docs/medicion_osci_i2c.jpg)

<p align="center"><em>Figura 4.3: Registro fotográfico de los ensayos de hardware: prototipo energizado en la pantalla de espera (arriba) y osciloscopio conectado a las líneas SCL y SDA durante la captura de la trama I2C (abajo).</em></p>

### 4.1.2 Medición de consumo

Se midió la corriente consumida en las líneas de 3,3 V y de 5 V, con el lazo activo y con el modo de bajo consumo habilitado. Para la línea de 3,3 V se retiró el *jumper* JP6 (IDD) de la NUCLEO, que queda en serie con la alimentación del microcontrolador, y se intercaló el miliamperímetro. Para la línea de 5 V se intercaló el multímetro en serie con el positivo de la fuente externa, antes de E5V. En ambos casos la máquina se encontraba en la pantalla de espera, con el USB del depurador desconectado.

El modo de bajo consumo se implementó con la instrucción `WFI` (`HAL_PWR_EnterSLEEPMode()`), que se ejecuta en `app_update()` únicamente cuando no hay un *tick* pendiente, dentro de la sección con interrupciones deshabilitadas. De este modo el núcleo se detiene al terminar las tareas de cada *tick* y se despierta con la siguiente interrupción de SysTick o de algún periférico, sin atrasar nunca una vuelta del ejecutivo. Los periféricos (TIM3, USART3, I2C1, ADC1) siguen funcionando durante el modo *Sleep*.

| **Condición** | **Corriente en 3,3 V (mA)** | **Corriente en 5 V en reposo (mA)** | **Corriente en 5 V con servo activo (mA)** | **Potencia en reposo (mW)** |
|---|---:|---:|---:|---:|
| Sin bajo consumo, lazo activo | 33 | 92 | — | 453 |
| Con bajo consumo, `WFI` | 18 | 78 | ≈ 210 | 384 |

<p align="center"><em>Tabla 4.1: Consumo de corriente y potencia medidos en las distintas condiciones de operación. Potencia calculada sobre la línea de 5 V con 4,92 V medidos en la fuente. La corriente con servo activo es la lectura del multímetro durante el despacho; el pico de arranque del SG90 es mayor y no queda registrado por el instrumento.</em></p>

El bajo consumo redujo la corriente del microcontrolador de 33 mA a 18 mA (−45 %). La misma diferencia se observó en la línea de 5 V (92 mA a 78 mA), ya que el regulador de 3,3 V es lineal. El ahorro relativo sobre el total es menor (−15 %) porque el consumo de la línea de 5 V está dominado por la retroiluminación del LCD (100 Ω, aproximadamente 30 mA) y por el resto de los módulos, que no dependen del estado del núcleo. La corriente medida en JP6 incluye además lo que el microcontrolador alimenta desde sus pines, en particular el LED de estado encendido durante la espera.

Para observar el comportamiento temporal se intercaló una resistencia de 4,7 Ω en JP6 y se midió la caída de tensión con el osciloscopio (CH1 − CH2). Con `WFI` habilitado se observa un pulso de consumo cada 1 ms, correspondiente a la ejecución de las ocho tareas, seguido de un valle mientras el núcleo permanece dormido (figura 4.4). Sin bajo consumo la corriente es constante, porque el lazo principal consulta el contador de *ticks* en forma continua.

![](docs/consumo_con_wfi.png)

![](docs/consumo_sin_wfi.png)

<p align="center"><em>Figura 4.4: Caída de tensión sobre una resistencia de 4,7 Ω en serie con la alimentación del microcontrolador (JP6), 4,7 Ω ≈ 4,7 mV/mA. Arriba: con WFI, se observa el pulso de actividad cada 1 ms y el núcleo dormido entre ticks (1 ms/div). Abajo: sin bajo consumo, consumo constante (500 µs/div). El signo negativo se debe a la posición de las puntas (CH1 del lado del microcontrolador).</em></p>

## 4.2 Pruebas de firmware y tiempos de ejecución

### 4.2.1 Compilación y uso de memoria

La versión definitiva del *firmware* se compiló en STM32CubeIDE 1.19.0 con el paquete STM32Cube FW_F1 V1.8.6, en la configuración *Debug* (`-O0`) utilizada durante todo el desarrollo, ya que la consola de registro de la cátedra funciona por *semihosting*. La tabla 4.2 resume la salida de `arm-none-eabi-size` mostrada en la *Console* al finalizar la compilación (figura 4.5).

![](docs/build_console.png)

<p align="center"><em>Figura 4.5: Salida de la consola de compilación de STM32CubeIDE con los tamaños de las secciones del firmware definitivo.</em></p>

| **Sección / región** | **Tamaño (bytes)** | **Capacidad (bytes)** | **Uso** | **Descripción** |
|---|---:|---:|---:|---|
| `.text` | 49 164 | — | — | Código ejecutable y constantes ubicadas en Flash. |
| `.data` | 164 | — | — | Variables inicializadas (en Flash y copiadas a RAM). |
| `.bss` | 3 252 | — | — | Variables no inicializadas. |
| Flash total (`.text` + `.data`) | 49 328 | 131 072 | 37,6 % | Memoria no volátil ocupada. |
| RAM estática (`.data` + `.bss`) | 3 416 | 20 480 | 16,7 % | Memoria RAM ocupada por variables; no incluye *stack* ni *heap*. |

<p align="center"><em>Tabla 4.2: Uso de memoria del firmware compilado en configuración Debug.</em></p>

### 4.2.2 BCET, WCET y factor de uso de CPU

El ejecutivo mide el tiempo de ejecución de cada tarea con el contador de ciclos DWT y registra el mejor y el peor caso en `task_dta_list[]`. Para obtener los valores de la tabla 4.3 se recorrieron todos los estados de la máquina con el depurador conectado: compra con entrega, compra sin crédito y sin *stock*, atasco con salida por ESC, falla por temperatura, edición de precio y *stock* en SETUP, y consultas y modificación desde la aplicación móvil por BLE. Los valores se leyeron en *Live Expressions* al finalizar el recorrido (figura 4.6).

![](docs/wcet_live_expressions.png)

<p align="center"><em>Figura 4.6: Valores de NOE, LET, BCET y WCET de las ocho tareas en la vista Live Expressions de STM32CubeIDE, luego de recorrer todos los estados de la máquina.</em></p>

| **Índice** | **Tarea** | **Período (µs)** | **BCET (µs)** | **WCET (µs)** |
|---:|---|---:|---:|---:|
| 0 | `task_sensor_btn` | 1000 | 18 | 27 |
| 1 | `task_sensor_adc` | 1000 | 1 | 19 |
| 2 | `task_comm` | 1000 | 3 | 18 |
| 3 | `task_system` | 1000 | 3 | 239 |
| 4 | `task_actuator_gpio` | 1000 | 5 | 14 |
| 5 | `task_actuator_pwm` | 1000 | 5 | 14 |
| 6 | `task_actuator_display` | 1000 | 2 | 123 |
| 7 | `task_actuator_memoria` | 1000 | 3 | 9 |
| | **Suma de WCET** | | | **463** |

<p align="center"><em>Tabla 4.3: Tiempos de ejecución de las tareas del ejecutivo cíclico, medidos con DWT a 64 MHz en configuración Debug.</em></p>

Los dos peores casos corresponden a `task_system` (239 µs), por el armado de las cadenas de texto con `snprintf()` al cambiar de pantalla, y a `task_actuator_display` (123 µs), por las esperas activas que requiere el controlador HD44780 al enviar un carácter. El resto de las tareas se mantiene por debajo de 30 µs.

Con los tiempos medidos se calcula el factor de uso de CPU mediante la expresión (4.1):

$$
U = \sum_{i=1}^{N} \frac{WCET_i}{T_i} \tag{4.1}
$$

donde `WCET_i` es el peor tiempo medido para la tarea `i` y `T_i` es su período, de 1000 µs para todas las tareas. Resulta:

$$
U = \frac{463\ \mu s}{1000\ \mu s} \approx 0{,}46
$$

Este valor es una cota superior, ya que supone que las ocho tareas presentan su peor caso en el mismo *tick*. En un *tick* típico la suma de los tiempos de ejecución es de 40 µs a 60 µs, lo que coincide con el ancho del pulso de actividad observado en la figura 4.4. Se verifica que la vuelta completa del ejecutivo entra en el período de 1 ms con margen, y que el núcleo permanece dormido más del 90 % del tiempo en operación normal.

## 4.3 Pruebas de integración

Las pruebas de integración deben verificar que los módulos funcionen juntos y no solamente por separado. La tabla 4.4 reúne los escenarios ensayados con la máquina completa (5 al 7 de diciembre de 2026, en la torre definitiva).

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

El funcionamiento completo del prototipo se muestra en el video indicado en la tabla 4.5, que recorre las pruebas PI-01 a PI-06 sobre la torre definitiva.

| **Video** | **Contenido** | **Enlace** |
|---|---|---|
| Máquina expendedora: pruebas de integración (6 min) | 0:00 presentación del prototipo · 0:52 compra con entrega (PI-01) · 1:06 consulta y modificación desde la aplicación móvil por BLE (PI-06) · 2:52 configuración local y persistencia en EEPROM tras un reinicio (PI-05) · 4:36 compra sin crédito y sin *stock* (PI-02) · 5:06 atasco y salida con ESC (PI-03) · 5:37 falla por temperatura (PI-04). | <https://youtu.be/IOdeJszrxo8> |

<p align="center"><em>Tabla 4.5: Video de las pruebas de integración.</em></p>

## 4.4 Estado de cumplimiento de requisitos

La tabla 4.6 relaciona los grupos de requisitos con las pruebas que permiten verificarlos. El estado refleja los ensayos de la tabla 4.4 y el video de la tabla 4.5.


| **ID** | **Requisito** | **Prueba asociada** | **Estado** |
|---|---|---|---|
| 1.1–1.4 | Selección, validación y compra simulada. | PI-01 y PI-02. | Verificado en banco y en video. |
| 2.1–2.4 | Despacho PWM, barrera IR y detección de atasco. | PI-01 y PI-03. | Verificado en banco y en video. |
| 3.1–3.4 | Botonera, llave, LCD 20×4, LED y *buzzer*. | PI-01 a PI-05. | Verificado en banco y en video. |
| 4.1–4.3 | Modo SETUP y persistencia en EEPROM. | PI-05. | Verificado en banco y en video. |
| 5.1–5.4 | Comunicación BLE y aplicación móvil. | PI-06. | Verificado con la aplicación móvil y en video (PI-06). |
| 6.1 | Medición de temperatura e histéresis. | PI-04. | Verificado en banco y en video. |

<p align="center"><em>Tabla 4.6: Matriz de verificación de requisitos del trabajo.</em></p>

## 4.5 Comparación con sistemas comerciales

La tabla 4.7 retoma los sistemas mencionados en el capítulo 1 y los compara con el prototipo. La información de los proveedores sigue siendo general, por lo que no se incluyen cifras de costo que no estén respaldadas por una fuente concreta.

| **Aspecto** | **Vendify [3]** | **Smart Vending [4]** | **Prototipo del trabajo** |
|---|---|---|---|
| Capacidad | Varias bandejas, según el equipo. | Varios canales, según el equipo. | Tres canales de despacho. |
| Control | Plataforma comercial propietaria. | Plataforma comercial propietaria. | STM32F103RB con arquitectura *Bare Metal*. |
| Conectividad | Servicios remotos según el modelo. | Gestión remota según el servicio. | BLE local con aplicación móvil. |
| Almacenamiento | No especificado en las páginas generales consultadas. | No especificado en las páginas generales consultadas. | EEPROM serial externa por I2C. |
| Costo | No cuantificado en la fuente consultada. | No cuantificado en la fuente consultada. | ≈ $ 54 000 en componentes (NUCLEO-F103RB ≈ $ 24 000; módulos, LCD, servos, placas y pasivos ≈ $ 30 000), a diciembre de 2026, sin mano de obra. |
| Flexibilidad | Equipo comercial cerrado. | Equipo comercial cerrado. | *Hardware* y *firmware* modificables. |

<p align="center"><em>Tabla 4.7: Comparación general entre las soluciones comerciales y el prototipo.</em></p>

## 4.6 Archivos del proyecto

El código y los documentos del trabajo se organizan dentro del repositorio del grupo. La tabla 4.8 indica la ubicación de cada archivo.

| **Archivo o carpeta** | **Ubicación** | **Contenido** |
|---|---|---|
| Bitácora | `README.md` | Registro de las entregas. |
| Propuesta | `Propuesta.md` | Alternativa elegida, requisitos y casos de uso iniciales. |
| Informe de avance | `Informe_de_Avance.md` | Estado del proyecto durante la cursada. |
| Firmware | `firmware/tf_tdse_2026-2c/` | Proyecto STM32CubeIDE con las ocho tareas del ejecutivo. |
| Aplicación móvil | `app_mobile/MaquinaExpendedora.aia` | Proyecto MIT App Inventor para comunicación BLE. |
| Memoria técnica | `Memoria_Video_Codigo.md` | Descripción del diseño, implementación y ensayos. |
| Imágenes | `docs/` | Esquema eléctrico, fotografías y diagramas utilizados en la memoria. |

<p align="center"><em>Tabla 4.8: Archivos que forman parte del trabajo final.</em></p>


# Capítulo 5: Conclusiones

El trabajo permitió desarrollar un prototipo de máquina expendedora de tres canales sobre una NUCLEO-F103RB. Se implementó la lógica de compra, el accionamiento de los servomotores, la detección óptica de entrega, la interfaz LCD y la administración de los modos NORMAL, SETUP y FALLA.

También se organizaron las funciones del microcontrolador en ocho tareas dentro de un ejecutivo cíclico con referencia de 1 ms. Para la comunicación con los periféricos se utilizaron ADC, I2C, USART e interrupciones. La EEPROM externa permite conservar la configuración y las estadísticas entre reinicios, aunque todavía debe reforzarse el mecanismo de reintento cuando la memoria está ocupada.

La comunicación BLE con la aplicación móvil permite consultar *stock*, precios, ventas y recaudación, y modificar precios y *stock* en el modo de configuración; se verificó de punta a punta con la aplicación (PI-06).

Las mediciones del capítulo 4 muestran que el *firmware* ocupa el 37,6 % de la Flash y el 16,7 % de la RAM, que la suma de los peores tiempos de ejecución de las ocho tareas es de 463 µs (U ≈ 0,46) y que el modo de bajo consumo reduce la corriente del microcontrolador de 33 mA a 18 mA. El video de la sección 4.3 documenta el funcionamiento integrado del prototipo.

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
