/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"
#include <string.h>
#include <stdio.h>

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_actuator_display_attribute.h"
#include "task_actuator_display_interface.h"
#include "display.h"

/********************** macros and definitions *******************************/
#define DEL_DSP_MIN				0ul
#define DEL_DSP_MED				50ul
#define DEL_DSP_MAX				500ul
#define DSP_PARAM_PRECIO		0ul
#define DSP_PARAM_STOCK			1ul
/********************** internal data declaration ****************************/
task_actuator_display_dta_t task_actuator_display_dta;

/********************** internal functions declaration ***********************/
void task_actuator_display_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_actuator_display		= "Task Display (Display Statechart)";

/********************** external data declaration ****************************/

/********************** external functions definition ************************/
void task_actuator_display_init(void *parameters)
{
	task_actuator_display_dta_t 	*p_task_actuator_display_dta;
	task_actuator_display_st_t	state;
	task_actuator_display_ev_t	event;
	bool b_event;
	uint32_t r;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - Tick [mS] = %lu", GET_NAME(task_actuator_display_init), HAL_GetTick());
	LOGGER_INFO("   %s is a %s", GET_NAME(task_actuator_display), p_task_actuator_display);

	/* Update Task Display Data Pointer */
	p_task_actuator_display_dta = &task_actuator_display_dta;

	/* Init & Print out: Task execution FSM */
	state = ST_DSP_IDLE;
	p_task_actuator_display_dta->state = state;

	event = EV_DSP_IDLE;
	p_task_actuator_display_dta->event = event;

	b_event = false;
	p_task_actuator_display_dta->flag = b_event;

	/* ddram: todas las filas en blanco (espacios + '\0') */
	for (r = 0; ROWS > r; r++)
	{
		memset(p_task_actuator_display_dta->ddram[r], ' ', COLUMNS);
		p_task_actuator_display_dta->ddram[r][COLUMNS] = '\0';
	}



	/* Init & Print out: LCD Display */
	displayInit( DISPLAY_CONNECTION_GPIO_4BITS );

	for (r = 0; ROWS > r; r++)
	{
		displayCharPositionWrite(0, r);
		p_task_actuator_display_dta->row = r;
		displayStringWrite(p_task_actuator_display_dta->ddram[r]);
	}
}

void task_actuator_display_update(void *parameters)
{
	/* Run Task Statechart */
	task_actuator_display_statechart();
}

void task_actuator_display_statechart(void)
{
	task_actuator_display_dta_t *p_task_actuator_display_dta;

	/* Update Task Display Data Pointer */
	p_task_actuator_display_dta = &task_actuator_display_dta;

	switch (p_task_actuator_display_dta->state)
	{
		case ST_DSP_IDLE:

			if ((true == p_task_actuator_display_dta->flag) && (EV_DSP_UPDATE == p_task_actuator_display_dta->event))
			{
				p_task_actuator_display_dta->state = ST_DSP_UPDATE;
				p_task_actuator_display_dta->row = 0;
				p_task_actuator_display_dta->column = 0;
			}

			break;

		case ST_DSP_UPDATE:

			if ((true == p_task_actuator_display_dta->flag) && (EV_DSP_UPDATE == p_task_actuator_display_dta->event))
			{
				p_task_actuator_display_dta->flag = false;
				p_task_actuator_display_dta->state = ST_DSP_UPDATE;
				p_task_actuator_display_dta->row = 0;
				p_task_actuator_display_dta->column = 0;

				displayCharPositionWrite(p_task_actuator_display_dta->column, p_task_actuator_display_dta->row);
			}
			else
			{
				if (COLUMNS > p_task_actuator_display_dta->column)
				{
					p_task_actuator_display_dta->character = p_task_actuator_display_dta->ddram[p_task_actuator_display_dta->row][p_task_actuator_display_dta->column++];
					displayDataWrite(p_task_actuator_display_dta->character);
				}
				else
				{
					p_task_actuator_display_dta->row++;
					if (ROWS > p_task_actuator_display_dta->row)
					{
						p_task_actuator_display_dta->column = 0;
						displayCharPositionWrite(p_task_actuator_display_dta->column, p_task_actuator_display_dta->row);
					}
					else
						p_task_actuator_display_dta->state = ST_DSP_IDLE;
				}
			}

			break;

		default:

			p_task_actuator_display_dta->tick  = DEL_DSP_MIN;
			p_task_actuator_display_dta->state = ST_DSP_IDLE;
			p_task_actuator_display_dta->event = EV_DSP_IDLE;
			p_task_actuator_display_dta->flag = false;

			break;
	}
}

static void task_actuator_display_pad_line(char *line)
{
	size_t len = strlen(line);

	/* Completa con espacios hasta COLUMNS para borrar restos del texto anterior */
	while (COLUMNS > len)
		line[len++] = ' ';
	line[COLUMNS] = '\0';
}

void task_actuator_display_setup(task_actuator_display_dta_t *p_dta)
{
	/* Las 4 arrancan vacías: lo que una pantalla no escriba queda en blanco */
	char line0[COLUMNS + 1] = "";
	char line1[COLUMNS + 1] = "";
	char line2[COLUMNS + 1] = "";
	char line3[COLUMNS + 1] = "";

	switch (p_dta->pantalla)
	{
		case PANTALLA_ESPERA:
			snprintf(line0, sizeof(line0), "Elija producto");
			snprintf(line1, sizeof(line1), "Credito $%4lu,%02lu",
			         (unsigned long)(p_dta->valores.credito_cv / 100),
			         (unsigned long)(p_dta->valores.credito_cv % 100));
			snprintf(line2, sizeof(line2), "Inserte monedas");
			snprintf(line3, sizeof(line3), "NEXT: ver canales");
			break;

		case PANTALLA_SELECCION:
			snprintf(line0, sizeof(line0), "Canal %u $%4lu,%02lu",
			         (unsigned)(p_dta->valores.seleccion + 1),
			         (unsigned long)(p_dta->valores.precio_cv / 100),
			         (unsigned long)(p_dta->valores.precio_cv % 100));
			snprintf(line1, sizeof(line1), "Credito $%4lu,%02lu",
			         (unsigned long)(p_dta->valores.credito_cv / 100),
			         (unsigned long)(p_dta->valores.credito_cv % 100));
			snprintf(line2, sizeof(line2), "Stock: %2lu unid.",
			         (unsigned long)(p_dta->valores.stock));
			snprintf(line3, sizeof(line3), "ENTER:ok  NEXT:sig.");
			break;

		case PANTALLA_ENTREGANDO:
			snprintf(line0, sizeof(line0), "Entregando...");
			snprintf(line1, sizeof(line1), "Retire Canal %u",
			         (unsigned)(p_dta->valores.seleccion + 1));
			snprintf(line2, sizeof(line2), "Credito $%4lu,%02lu",
			         (unsigned long)(p_dta->valores.credito_cv / 100),
			         (unsigned long)(p_dta->valores.credito_cv % 100));
			snprintf(line3, sizeof(line3), "Espere por favor");
			break;

		case PANTALLA_SIN_STOCK_SIN_CREDITO:
			if (p_dta->valores.stock == 0)
			{
				snprintf(line0, sizeof(line0), "Sin Stock");
				snprintf(line1, sizeof(line1), "Canal %u vacio",
				         (unsigned)(p_dta->valores.seleccion + 1));
				snprintf(line2, sizeof(line2), "Elija otro canal");
				snprintf(line3, sizeof(line3), "Volviendo al menu...");
			}
			else
			{
				uint32_t falta_cv = (p_dta->valores.precio_cv > p_dta->valores.credito_cv)
				                    ? (p_dta->valores.precio_cv - p_dta->valores.credito_cv)
				                    : 0;
				snprintf(line0, sizeof(line0), "Falta Credito");
				snprintf(line1, sizeof(line1), "Faltan  $%4lu,%02lu",
				         (unsigned long)(falta_cv / 100),
				         (unsigned long)(falta_cv % 100));
				snprintf(line2, sizeof(line2), "Inserte monedas");
				snprintf(line3, sizeof(line3), "Volviendo al menu...");
			}
			break;

		case PANTALLA_FALLA_TEMPERATURA:
			snprintf(line0, sizeof(line0), "FALLA Temperatura");
			snprintf(line1, sizeof(line1), "%lu grados",
			         (unsigned long)(p_dta->valores.temperatura));
			snprintf(line2, sizeof(line2), "Maquina detenida");
			snprintf(line3, sizeof(line3), "Espere enfriamiento");
			break;

		case PANTALLA_FALLA_ATASCO:
			snprintf(line0, sizeof(line0), "FALLA Atasco C%u",
			         (unsigned)(p_dta->valores.seleccion + 1));
			snprintf(line1, sizeof(line1), "Motor detenido");
			snprintf(line2, sizeof(line2), "Retire obstruccion");
			snprintf(line3, sizeof(line3), "ESC: continuar");
			break;

		case PANTALLA_SETUP_MAIN:
			snprintf(line0, sizeof(line0), "MODO SETUP");
			snprintf(line1, sizeof(line1), "ENTER: Config.");
			snprintf(line2, sizeof(line2), "ESC: salir");
			snprintf(line3, sizeof(line3), "Llave para operar");
			break;

		case PANTALLA_SETUP_MENU1:
			snprintf(line0, sizeof(line0), "SETUP - Canal %u",
			         (unsigned)(p_dta->valores.seleccion + 1));
			snprintf(line1, sizeof(line1), "$%4lu  Stock:%2lu",
			         (unsigned long)(p_dta->valores.precio_cv / 100),
			         (unsigned long)(p_dta->valores.stock));
			snprintf(line2, sizeof(line2), "ENTER: editar canal");
			snprintf(line3, sizeof(line3), "NEXT:sig.  ESC:atras");
			break;

		case PANTALLA_SETUP_MENU2:
			snprintf(line0, sizeof(line0), "SETUP Canal %u",
			         (unsigned)(p_dta->valores.seleccion + 1));
			if (p_dta->valores.parametro == DSP_PARAM_PRECIO)
			{
				snprintf(line1, sizeof(line1), ">Precio $%4lu,%02lu",
				         (unsigned long)(p_dta->valores.precio_cv / 100),
				         (unsigned long)(p_dta->valores.precio_cv % 100));
				snprintf(line2, sizeof(line2), " Stock: %2lu unid.",
				         (unsigned long)(p_dta->valores.stock));
			}
			else
			{
				snprintf(line1, sizeof(line1), " Precio $%4lu,%02lu",
				         (unsigned long)(p_dta->valores.precio_cv / 100),
				         (unsigned long)(p_dta->valores.precio_cv % 100));
				snprintf(line2, sizeof(line2), ">Stock: %2lu unid.",
				         (unsigned long)(p_dta->valores.stock));
			}
			snprintf(line3, sizeof(line3), "ENTER:edit ESC:atras");
			break;

		case PANTALLA_SETUP_MENU3:
			if (p_dta->valores.parametro == DSP_PARAM_PRECIO)
			{
				snprintf(line0, sizeof(line0), "C%u Edit Precio",
				         (unsigned)(p_dta->valores.seleccion + 1));
				snprintf(line1, sizeof(line1), "Precio: $%4lu,%02lu",
				         (unsigned long)(p_dta->valores.precio_cv / 100),
				         (unsigned long)(p_dta->valores.precio_cv % 100));
			}
			else
			{
				snprintf(line0, sizeof(line0), "C%u Edit Stock",
				         (unsigned)(p_dta->valores.seleccion + 1));
				snprintf(line1, sizeof(line1), "Stock:  %2lu / 10",
				         (unsigned long)(p_dta->valores.stock));
			}
			snprintf(line2, sizeof(line2), "NEXT: +   ENTER: ok");
			snprintf(line3, sizeof(line3), "ESC: cancelar");
			break;

		case PANTALLA_CARGANDO:
			snprintf(line0, sizeof(line0), "Cargando datos...");
			snprintf(line1, sizeof(line1), "Por favor espere");
			snprintf(line3, sizeof(line3), "Leyendo memoria");
			break;

		default:
			return;
	}

	task_actuator_display_pad_line(line0);
	task_actuator_display_pad_line(line1);
	task_actuator_display_pad_line(line2);
	task_actuator_display_pad_line(line3);

	put_event_task_actuator_display(0, 0, line0);
	put_event_task_actuator_display(0, 1, line1);
	put_event_task_actuator_display(0, 2, line2);
	put_event_task_actuator_display(0, 3, line3);
}

/********************** end of file ******************************************/
