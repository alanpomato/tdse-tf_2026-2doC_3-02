#ifndef TASK_INC_TASK_COMM_INTERFACE_H_
#define TASK_INC_TASK_COMM_INTERFACE_H_

#include <stdint.h>
#include <stdbool.h>

/* Copia la última línea recibida (sin el '\n') en dst y la marca como leída.
 * Devuelve false si no hay línea nueva. */
bool get_comando(char *dst, uint16_t n);

/* Encola una línea para enviar (s ya debe traer el '\n').
 * Devuelve false si la task está ocupada enviando la anterior. */
bool enviar(const char *s);

#endif /* TASK_INC_TASK_COMM_INTERFACE_H_ */
