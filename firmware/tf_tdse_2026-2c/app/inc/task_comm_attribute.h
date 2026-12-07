#ifndef TASK_INC_TASK_COMM_ATTRIBUTE_H_
#define TASK_INC_TASK_COMM_ATTRIBUTE_H_

#include <stdint.h>
#include <stdbool.h>
#include "main.h"

#define COMM_LINEA_MAX 32
#define COMM_TX_QTY 4

/* Events */
typedef enum task_comm_ev {EV_COMM_NONE, EV_COMM_ENVIAR} task_comm_ev_t;

/* States */
typedef enum task_comm_st {ST_COMM_IDLE, ST_COMM_ENVIANDO} task_comm_st_t;

typedef struct {
	UART_HandleTypeDef *huart;        /* &huart3 */
} task_comm_cfg_t;

typedef struct {
	uint32_t        tick;
	task_comm_st_t  state;
	task_comm_ev_t  event;
	bool            flag;

	bool avisado;

	/* recepción (la llena el callback de RX) */
	uint8_t         byte;                    /* buffer de 1 byte para Receive_IT */
	char            linea[COMM_LINEA_MAX];   /* línea en construcción / lista */
	uint8_t         idx;
	volatile bool   flag_linea;              /* true = hay una línea completa sin leer */

	/* transmisión */
	char            tx_cola[COMM_TX_QTY][COMM_LINEA_MAX];
	uint8_t         tx_in;                   /* próximo lugar libre */
	uint8_t         tx_out;                  /* próximo a transmitir */
	uint8_t         tx_cant;                 /* mensajes encolados */
	volatile bool   tx_done;                 /* lo pone el callback de TX */
	bool            tx_ocupado;
} task_comm_dta_t;

extern task_comm_dta_t task_comm_dta_list[];

#endif /* TASK_INC_TASK_COMM_ATTRIBUTE_H_ */
