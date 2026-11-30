/*
 * sched.c
 *
 *  Cooperative scheduler - Lab 4 (VXL/VDK - HCMUT)
 *
 *
 */

#include <stdlib.h>

#include "main.h"
#include "sched.h"

sTask *head = NULL;
sTask *tail = NULL;
uint32_t count = 0;
SCH_Error_Code_t Error_code_G = ERROR_SCH_NO_ERROR;

/* ID bat dau tu 1 vi 0 la NO_TASK_ID */
static uint32_t next_task_id = 1;

/* Thời gian của scheduler: mỗi lần SCH_Update chạy (10 ms) cộng thêm 10.
 * Đây là đồng hồ dùng chung với việc định thời task, nên timestamp in ra
 * luôn là bội số đúng của 10 ms, tròn số cả trên Proteus lẫn board thật. */
static volatile uint32_t sched_time_ms = 0;

/* ------------------------------------------------------------------------- */
/* Noi bo                                                                    */
/* ------------------------------------------------------------------------- */

static uint32_t sched_lock(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static void sched_unlock(uint32_t primask)
{
    __set_PRIMASK(primask);
}

static void clear_sched(void)
{
    while (head != NULL)
    {
        sTask *temp = head;
        head = head->next;
        free(temp);
    }

    head = NULL;
    tail = NULL;
    count = 0;
}


static void insert_sorted(sTask *task)
{
    task->next = NULL;
    task->prev = NULL;

    if (head == NULL)
    {
        head = task;
        tail = task;
        return;
    }

    sTask *cur = head;
    while (cur != NULL && cur->Delay <= task->Delay)
    {
        task->Delay -= cur->Delay;
        cur = cur->next;
    }

    if (cur != NULL)
    {
        /* Insert before cur */
        task->next = cur;
        task->prev = cur->prev;

        if (cur->prev != NULL)
        {
            cur->prev->next = task;
        }
        else
        {
            head = task;
        }
        cur->prev = task;

        /* cur delays equal the amount of time of new task */
        cur->Delay -= task->Delay;
    }
    else
    {
        /* Insert to last list */
        task->prev = tail;
        tail->next = task;
        tail = task;
    }
}


static void unlink_node(sTask *task)
{
    if (task->next != NULL)
    {
        task->next->Delay += task->Delay;
    }

    if (task->prev != NULL)
    {
        task->prev->next = task->next;
    }
    else
    {
        head = task->next;
    }

    if (task->next != NULL)
    {
        task->next->prev = task->prev;
    }
    else
    {
        tail = task->prev;
    }

    task->next = NULL;
    task->prev = NULL;
}

/* ------------------------------------------------------------------------- */
/* API                                                                       */
/* ------------------------------------------------------------------------- */

void SCH_Init(void)
{
    clear_sched();
    next_task_id = 1;
    sched_time_ms = 0;
    Error_code_G = ERROR_SCH_NO_ERROR;
}

uint32_t SCH_Get_Time(void)
{
    return sched_time_ms;
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD)
{
    if (pFunction == NULL)
    {
        Error_code_G = ERROR_SCH_INVALID_TASK;
        return NO_TASK_ID;
    }

    if (count >= SCH_MAX_TASKS)
    {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return NO_TASK_ID;
    }

    sTask *task = (sTask *)malloc(sizeof(sTask));
    if (task == NULL)
    {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return NO_TASK_ID;
    }

    task->pTask  = pFunction;
    task->Delay  = DELAY;
    task->Period = PERIOD;
    task->RunMe  = 0;
    task->TaskID = next_task_id++;

    uint32_t primask = sched_lock();
    insert_sorted(task);
    count++;
    sched_unlock(primask);

    return task->TaskID;
}


void SCH_Update(void)
{
    sched_time_ms += SCH_TICK_MS;

    if (head == NULL)
    {
        return;
    }

    if (head->Delay > 0)
    {
        head->Delay--;
    }

    if (head->Delay == 0)
    {
        head->RunMe = 1;
    }
}

void SCH_Dispatch_Tasks(void)
{
    while (head != NULL && head->RunMe > 0)
    {
        sTask *task = head;
        uint32_t primask;

        task->RunMe = 0;
        task->pTask();

        if (task->Period == 0)
        {
            primask = sched_lock();
            unlink_node(task);   /* Delay == 0 doesn't affect next task */
            count--;
            sched_unlock(primask);

            free(task);
        }
        else
        {
            /* Period Task */
            primask = sched_lock();
            unlink_node(task);
            task->Delay = task->Period;
            insert_sorted(task);
            sched_unlock(primask);
        }
    }
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    sTask *task = head;

    while (task != NULL && task->TaskID != taskID)
    {
        task = task->next;
    }

    if (task == NULL)
    {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return 1;   /* 0: thành công, 1: không tìm thấy */
    }

    uint32_t primask = sched_lock();
    unlink_node(task);
    count--;
    sched_unlock(primask);

    free(task);

    return 0;
}
