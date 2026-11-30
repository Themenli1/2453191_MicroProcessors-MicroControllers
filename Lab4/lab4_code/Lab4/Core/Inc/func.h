/*
 * func.h
 *
 *  Các task mẫu cho Lab 4 - mỗi task nháy 1 LED và in timestamp.
 */

#ifndef INC_FUNC_H_
#define INC_FUNC_H_

#include "main.h"
#include "sched.h"

/* In timestamp ra USART1, định nghĩa trong main.c */
void task_log(const char *name, uint32_t period);

/* Timestamp (ms) lấy từ đồng hồ tick của scheduler (mỗi tick 10 ms).
 * Dùng cùng nguồn thời gian với việc định thời nên số in ra luôn tròn số chẵn đẹp:
 * 100, 200, 300… ms, không bị lệch 92, 182, 272... do sai số SysTick của Proteus. */
static inline uint32_t get_time(void)
{
    return SCH_Get_Time();
}

static inline void toggle_led_and_report(GPIO_TypeDef *port, uint16_t pin,
                                         const char *name, uint32_t period)
{
    HAL_GPIO_TogglePin(port, pin);
    task_log(name, period);
}

/* 5 task chu kỳ 0.5 / 1 / 1.5 / 2 / 2.5 giây */
static inline void task_red_500(void)
{
    toggle_led_and_report(GPIOA, red_led_Pin, "red LED PA1", 500);
}

static inline void task_yellow_1000(void)
{
    toggle_led_and_report(GPIOA, yellow_led_Pin, "yellow LED PA2", 1000);
}

static inline void task_green_1500(void)
{
    toggle_led_and_report(GPIOA, green_led_Pin, "green LED PA3", 1500);
}

static inline void task_red2_2000(void)
{
    toggle_led_and_report(GPIOA, red2_led_Pin, "red2 LED PA4", 2000);
}

static inline void task_green2_2500(void)
{
    toggle_led_and_report(GPIOA, green2_led_Pin, "green2 LED PA5", 2500);
}

#endif /* INC_FUNC_H_ */
