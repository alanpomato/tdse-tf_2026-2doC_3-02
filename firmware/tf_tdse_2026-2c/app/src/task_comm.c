/********************** inclusions *******************************************/
#include "main.h"
#include <string.h>

#include "logger.h"
#include "dwt.h"

#include "board.h"
#include "app.h"
#include "task_comm_attribute.h"
#include "task_comm.h"

#include "task_system_attribute.h"
#include "task_system_interface.h"

/********************** macros and definitions *******************************/
#define COMM_DTA_QTY 1

/********************** internal data declaration ****************************/
extern UART_HandleTypeDef huart3;

const task_comm_cfg_t task_comm_cfg_list[] = {
	{&huart3},
};

task_comm_dta_t task_comm_dta_list[COMM_DTA_QTY];

/********************** internal functions declaration ***********************/
void task_comm_statechart(uint32_t index);

/********************** internal data definition *****************************/
const char *p_task_comm 	= "Task Comm (BLE HM-10, Comm Statechart)";

/********************** external functions definition ************************/
void task_comm_init(void *parameters)
{
	uint32_t index;
	const task_comm_cfg_t *p_cfg;
	task_comm_dta_t *p_dta;

	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - Tick [mS] = %lu", GET_NAME(task_comm_init), HAL_GetTick());
	LOGGER_INFO("   %s is a %s", GET_NAME(task_comm), p_task_comm);

	for (index = 0; COMM_DTA_QTY > index; index++)
	{
		p_cfg = &task_comm_cfg_list[index];
		p_dta = &task_comm_dta_list[index];

		p_dta->state      = ST_COMM_IDLE;
		p_dta->event      = EV_COMM_NONE;
		p_dta->flag       = false;
		p_dta->tick       = 0;
		p_dta->idx        = 0;
		p_dta->flag_linea = false;
		p_dta->tx_done    = false;
		p_dta->tx_ocupado = false;

		/* arranca la recepción byte a byte por interrupción */
		HAL_UART_Receive_IT(p_cfg->huart, &p_dta->byte, 1);
	}
	p_dta->tx_in = 0;
	p_dta->tx_out = 0;
	p_dta->tx_cant = 0;
}

void task_comm_update(void *parameters)
{
	uint32_t index;

	for (index = 0; COMM_DTA_QTY > index; index++)
	{
		task_comm_statechart(index);
	}
}

void task_comm_statechart(uint32_t index)
{
	const task_comm_cfg_t *p_cfg = &task_comm_cfg_list[index];
	task_comm_dta_t *p_dta = &task_comm_dta_list[index];

	/* llegó una línea completa → avisar a System (dato con flag + evento) */
	if (p_dta->flag_linea && !p_dta->avisado)
	{
		put_event_task_system(EV_SYS_CMD);
		p_dta->avisado = true;
	}
	if (!p_dta->flag_linea) p_dta->avisado = false;

	if (p_dta->idx > 0)
	{
		if (++p_dta->tick > 100) { p_dta->idx = 0; p_dta->tick = 0; }
	}

	switch (p_dta->state)
	{

		case ST_COMM_IDLE:
			if (p_dta->tx_cant > 0)
			{
				p_dta->tx_done = false;
				HAL_UART_Transmit_IT(p_cfg->huart,
									 (uint8_t *)p_dta->tx_cola[p_dta->tx_out],
									 strlen(p_dta->tx_cola[p_dta->tx_out]));
				p_dta->state = ST_COMM_ENVIANDO;
			}
			break;

		case ST_COMM_ENVIANDO:
			if (p_dta->tx_done)
			{
				p_dta->tx_out = (p_dta->tx_out + 1) % COMM_TX_QTY;
				p_dta->tx_cant--;
				p_dta->state = ST_COMM_IDLE;
			}
			break;

		default:
			p_dta->state = ST_COMM_IDLE;
			break;
	}
	p_dta->flag = false;
}

/********************** callbacks HAL (contexto de interrupción) *************/
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	task_comm_dta_t *p_dta = &task_comm_dta_list[0];
	p_dta->tick = 0;                       /* hubo actividad */
	if (huart->Instance == USART3)
	{
		uint8_t c = p_dta->byte;

		if (c == '\n')
		{
			p_dta->linea[p_dta->idx] = '\0';
			p_dta->idx = 0;
			p_dta->flag_linea = true;          /* línea lista; si había una sin leer, se pisa */
		}
		else if (c != '\r' && c != '\0')       /* la app manda "\n\0"; el clon mete "\r" */
		{
			if (p_dta->idx < COMM_LINEA_MAX - 1) p_dta->linea[p_dta->idx++] = (char)c;
			else p_dta->idx = 0;               /* línea demasiado larga: descartar */
		}

		HAL_UART_Receive_IT(huart, &p_dta->byte, 1);   /* rearmar */
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART3)
	{
		task_comm_dta_list[0].tx_done = true;
	}
}
/********************** end of file ******************************************/
