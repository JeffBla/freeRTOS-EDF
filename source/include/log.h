/*
 * log.h
 *
 *  Created on: May 21, 2026
 *      Author: rtos
 */

#ifndef FREERTOS_SOURCE_INCLUDE_LOG_H_
#define FREERTOS_SOURCE_INCLUDE_LOG_H_

#include "FreeRTOS.h"

#define LOG_SIZE 80

struct log_entry {
    TickType_t timestamp;
    char info[15];
    UBaseType_t from;
//    int type;
    UBaseType_t to;
};

extern volatile UBaseType_t stop_all_tasks;
extern struct log_entry log_buf[LOG_SIZE];
extern volatile UBaseType_t log_write_idx;
extern volatile UBaseType_t log_read_idx;
extern volatile BaseType_t log_has_pending_complete;

extern volatile BaseType_t xInTickISR;

void vLogEnterTickISR( void );
void vLogExitTickISR( void );

#endif /* FREERTOS_SOURCE_INCLUDE_LOG_H_ */
