#include "main.h"
#include <string.h>
#include "task_comm_attribute.h"
#include "task_comm_interface.h"

bool get_comando(char *dst, uint16_t n)
{
	task_comm_dta_t *p = &task_comm_dta_list[0];

	if (!p->flag_linea) return false;

	strncpy(dst, p->linea, n - 1);
	dst[n - 1] = '\0';
	p->flag_linea = false;
	return true;
}

bool enviar(const char *s)
{
	task_comm_dta_t *p = &task_comm_dta_list[0];

	if (p->tx_cant >= COMM_TX_QTY) return false;        /* cola llena */

	strncpy(p->tx_cola[p->tx_in], s, COMM_LINEA_MAX - 1);
	p->tx_cola[p->tx_in][COMM_LINEA_MAX - 1] = '\0';
	p->tx_in = (p->tx_in + 1) % COMM_TX_QTY;
	p->tx_cant++;
	return true;
}
