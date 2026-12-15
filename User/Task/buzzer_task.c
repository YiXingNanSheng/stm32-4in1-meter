/*
 * buzzer_task.c
 *
 *  Created on: Jul 29, 2026
 *      Author: liuyu
 */

#include "FreeRTOS.h"
#include "semphr.h"
#include "main.h"

/*
 * ★ 蜂鸣器静音开关 ★
 *   1 = 静音（当前）
 *   0 = 恢复正常蜂鸣
 * 改完重新编译烧录即可，其它代码一行都不用动。
 */
#define BUZZER_MUTE   1

static SemaphoreHandle_t xBuzzerSemphr;

void Buzzer_Init(void)
{
//	xBuzzerSemphr = xSemaphoreCreateBinary();
	xBuzzerSemphr = xSemaphoreCreateCounting(10, 0);
}

void vBuzzerTask(void *pvParameters)
{
	for(;;)
	{
		xSemaphoreTake(xBuzzerSemphr, portMAX_DELAY);

		HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
		vTaskDelay(pdMS_TO_TICKS(100));
		HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);
	}
}

void Buzzer_Beep(void)
{
#if (BUZZER_MUTE == 1)
	/* 静音：请求直接丢掉，不给信号量。
	 * 这样计数不会累积，恢复后也不会补响一串 */
	return;
#else
	xSemaphoreGive(xBuzzerSemphr);
#endif
}
