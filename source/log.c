/*
 * log.c
 *
 *  Created on: May 21, 2026
 *      Author: rtos
 */

#include "log.h"

struct log_entry log_buf[LOG_SIZE] =  {{0}};
volatile UBaseType_t log_write_idx = 0;
volatile UBaseType_t log_read_idx = 0;
volatile UBaseType_t stop_all_tasks = 0;
volatile BaseType_t log_has_pending_complete = pdFALSE;

volatile BaseType_t xInTickISR = pdFALSE;

void vLogEnterTickISR( void )
{
    xInTickISR = pdTRUE;
}

void vLogExitTickISR( void )
{
    xInTickISR = pdFALSE;
}
