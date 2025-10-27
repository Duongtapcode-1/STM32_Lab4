/*
 * scheduler.h
 *
 *  Created on: Oct 26, 2025
 *      Author: Duong Nguyen
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#define SCH_MAX_TASKS 10
#define NO_TASK_ID 0
#include<stdint.h>
#include "main.h"
/* Constants*/
typedef enum{
	RETURN_NORMAL,
	RETURN_ERROR,
	ERROR_SCH_TOO_MANY_TASKS,
	ERROR_SCH_CANNOT_DELETE_TASKS,
	ERROR_SCH_WAITING_FOR_SLAVE_TO_ACK,
	ERROR_SCH_WAITING_FOR_START_COMMAND_FROM_MASTER,
	ERROR_SCH_ONE_OR_MORE_SLAVES_DID_NOT_START,
	ERROR_SCH_LOST_SLAVE,
	ERROR_SCH_CAN_BUS_ERROR,
	ERROR_I2C_WRITE_BYTE_AT24C64
}Error_code_G;

typedef uint8_t tByte;
typedef struct sTask_t{
void (*pTask)(void) ;
uint32_t Delay ;
uint32_t Period ;
uint8_t RunMe;
uint32_t TaskID;

//struct sTask_t *next;
//struct sTask_t *prev;
}sTask;

//extern sTask *head;
//extern sTask *tail;
//extern int count;
//extern int id;

extern  Error_code_G SCH_Error_Code;
extern sTask SCH_tasks_G[SCH_MAX_TASKS];

void SCH_Init(void);
uint32_t SCH_Add_Task(void(*pFunction)(), uint32_t DELAY, uint32_t PERIOD );
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint8_t SCH_Delete_Task(const tByte TASK_INDEX);
void SCH_Report_Status(void);
void clear();
#endif /* INC_SCHEDULER_H_ */
