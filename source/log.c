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

volatile BaseType_t xInTickISR = pdFALSE;

void vLogWrite( TickType_t timestamp,
                uint8_t info,
                UBaseType_t from,
                UBaseType_t to )
{
    UBaseType_t uxNextWriteIdx;

    log_buf[log_write_idx].timestamp = timestamp;
    log_buf[log_write_idx].info = info;
    log_buf[log_write_idx].from = ( uint8_t ) from;
    log_buf[log_write_idx].to = ( uint8_t ) to;

    uxNextWriteIdx = ( log_write_idx + 1 ) % LOG_SIZE;
    if( uxNextWriteIdx == log_read_idx )
    {
        log_read_idx = ( log_read_idx + 1 ) % LOG_SIZE;
    }

    log_write_idx = uxNextWriteIdx;
}

void vLogEnterTickISR( void )
{
    xInTickISR = pdTRUE;
}

void vLogExitTickISR( void )
{
    xInTickISR = pdFALSE;
}
