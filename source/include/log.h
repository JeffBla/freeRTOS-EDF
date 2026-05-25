/*
 * log.h
 *
 *  Created on: May 21, 2026
 *      Author: rtos
 */

#ifndef FREERTOS_SOURCE_INCLUDE_LOG_H_
#define FREERTOS_SOURCE_INCLUDE_LOG_H_

#include "FreeRTOS.h"

#define LOG_SIZE 240

#define LOG_EVENT_COMPLETE    ( ( uint8_t ) 1 )
#define LOG_EVENT_PREEMPT     ( ( uint8_t ) 2 )

struct log_entry {
    TickType_t timestamp;
    uint8_t info;
    uint8_t from;
    uint8_t to;
};

extern volatile UBaseType_t stop_all_tasks;
extern struct log_entry log_buf[LOG_SIZE];
extern volatile UBaseType_t log_write_idx;
extern volatile UBaseType_t log_read_idx;

extern volatile BaseType_t xInTickISR;

void vLogWrite( TickType_t timestamp,
                uint8_t info,
                UBaseType_t from,
                UBaseType_t to );
void vLogEnterTickISR( void );
void vLogExitTickISR( void );

#endif /* FREERTOS_SOURCE_INCLUDE_LOG_H_ */
