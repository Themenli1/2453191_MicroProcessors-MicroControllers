/*
 * sched.h
 *
 *  Cooperative scheduler - Lab 4 (VXL/VDK - HCMUT)
 */

#ifndef INC_SCHED_H_
#define INC_SCHED_H_

#include "main.h"

#define SCH_MAX_TASKS 40
#define NO_TASK_ID 0
#define SCH_TICK_MS 10       /* chu kỳ gọi SCH_Update: 10 ms */

typedef enum {
    ERROR_SCH_NO_ERROR = 0,                  /* Không có lỗi */
    ERROR_SCH_TOO_MANY_TASKS = 1,            /* Quá nhiều task trong hàng đợi */
    ERROR_SCH_CANNOT_DELETE_TASK = 2,        /* Không tìm thấy task để xóa */
    ERROR_SCH_WAITING_FOR_SLAVE_TO_ACK = 3,
    ERROR_SCH_WAITING_FOR_START_COMMAND_FROM_MASTER = 4,
    ERROR_SCH_ONE_OR_MORE_SLAVES_DID_NOT_START = 5,
    ERROR_SCH_LOST_SLAVE = 6,
    ERROR_SCH_CAN_BUS_ERROR = 7,
    ERROR_I2C_WRITE_BYTE_AT24C64 = 8,
    ERROR_SCH_INVALID_TASK = 9               /* Con trỏ hàm không hợp lệ */
} SCH_Error_Code_t;

typedef struct sTask {
    void (*pTask)(void);
    uint32_t Delay;      /* Thời gian còn lại tương đối so với task trước */
    uint32_t Period;
    uint8_t RunMe;
    uint32_t TaskID;
    struct sTask *next;
    struct sTask *prev;
} sTask;

extern sTask *head;
extern sTask *tail;
extern uint32_t count;
extern SCH_Error_Code_t Error_code_G;

void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
void SCH_Dispatch_Tasks(void);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Update(void);
uint32_t SCH_Get_Time(void);   /* thời gian của scheduler, tính bằng ms */

#endif /* INC_SCHED_H_ */
