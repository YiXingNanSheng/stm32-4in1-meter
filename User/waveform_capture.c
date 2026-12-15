/*
 * waveform_capture.c
 *
 *  Created on: Dec 9, 2026
 *      Author: Hao
 */

#include "main.h"
#include "waveform_capture.h"
#include "dmm.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "timers.h"
#include "math.h"
#include "run_mode_panel.h"

extern TIM_HandleTypeDef htim3;
static uint16_t rawData[1024]; // ADC每启动一次,采集1024个点
extern ADC_HandleTypeDef hadc1;
static float waveform[1024];
extern EventGroupHandle_t xEventGroupForLCD;
TimerHandle_t xForceTriggerTimer;

static void vForceTriggerTimerCallback (TimerHandle_t xTimer);

void WaveformCapture_Init(void)
{
	/* 先按初始挡位（500 µs/格）把 TIM3 配好。
	 * 否则上电后到第一次调 x 挡位之前，采样率还是 CubeMX 的默认值（128 kHz），
	 * 屏幕刻度写 500 µs/格，实际时间轴却慢一倍 */
	WaveformCapture_SetSampleRate(1024.0f / (500.0e-6f * 8));

	HAL_TIM_Base_Start(&htim3);

	xForceTriggerTimer = xTimerCreate("Force Trigger Timer", pdMS_TO_TICKS(100), pdTRUE, NULL, vForceTriggerTimerCallback);

	xTimerStart(xForceTriggerTimer, portMAX_DELAY);
}

void HAL_GPIO_EXTI_Callback (uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_3)
	{
		// 关掉 EXTI3 中断,防止重复触发
		HAL_NVIC_DisableIRQ(EXTI3_IRQn);
		// 开启ADC,采集到的数据会由DMA自动搬运到rawData数组中
		HAL_ADC_Start_DMA(&hadc1, (uint32_t *)rawData, 1024);

		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		xTimerResetFromISR(xForceTriggerTimer, &xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}

void HAL_ADC_ConvCpltCallback (ADC_HandleTypeDef *hadc)
{
	if(hadc->Instance == ADC1)
	{
		float Vdda = DMM_GetDataFromISR().Vdda;

		for(int i=0;i<1024;i++)
		{
			waveform[i]  = rawData[i] / 4095.0f * Vdda *2.0f - 2.5f;
		}

		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		xEventGroupSetBitsFromISR(xEventGroupForLCD,WAVEFORM_PANEL_REPAINT_BIT,&xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

		// 清除旧的标志位
		__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
		HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

		if(RunModePanel_GetRunMode() == RUN_MODE_ONE_SHOT)
		{
			/* 单次模式：这一帧采完就冻结，不再接受触发 */
			xTimerStopFromISR(xForceTriggerTimer, &xHigherPriorityTaskWoken);
			portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
		}
		else
		{
			HAL_NVIC_EnableIRQ(EXTI3_IRQn);
		}
	}
}

float *WaveformCapture_GetWaveform(void)
{
	return waveform;
}

int WaveformCapture_GetWaveformLength(void)
{
	return 1024;
}

static void vForceTriggerTimerCallback (TimerHandle_t xTimer)
{
	HAL_NVIC_DisableIRQ(EXTI3_IRQn); // 关闭 EXTI3 中断,防止代码执行期间被打断

	// 清除旧的中断标志
	__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
	HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

	__HAL_GPIO_EXTI_GENERATE_SWIT(GPIO_PIN_3); // 使用软件方式产生EXTI中断

	HAL_NVIC_EnableIRQ(EXTI3_IRQn); // 恢复 EXTI3 中断
}

void WaveformCapture_SetSampleRate(uint32_t SampleRate)
{
	if(SampleRate > 500e3) { SampleRate = 500e3; } // ADE硬件最高支持约500kHz采样

	uint32_t psc = 0; // 假定PSC=0
	uint32_t arr = (uint32_t)roundf(72.0e6f / SampleRate / (psc+1)) - 1;
	while(arr > 65535) // 定时器的ARR最大不能超过65535
	{
		psc++; // 增大PSC再重新算一遍
		arr = (uint32_t)roundf(72.0e6f / SampleRate / (psc+1)) - 1;
	}
	HAL_TIM_Base_Stop(&htim3); // 先关定时器,防止定时器运行出错
	__HAL_TIM_SET_PRESCALER(&htim3, psc); // 设置PSC的值
	__HAL_TIM_SET_AUTORELOAD(&htim3, arr); // 设置ARR的值
	HAL_TIM_Base_Start(&htim3); // 恢复定时器
}

uint32_t WaveformCapture_GetSampleRate(void)
{
	uint32_t psc = htim3. Instance->PSC;
	uint32_t arr = htim3. Instance->ARR;

	return (uint32_t)roundf(72.0e6f / (psc+1) / (arr+1));
}

/* 软件触发一次采集：用来在切到 One-Shot 时立刻抓一帧 */
void WaveformCapture_TriggerOnce(void)
{
	__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
	HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

	HAL_NVIC_EnableIRQ(EXTI3_IRQn);       /* 先确保 EXTI 是开的 */

	__HAL_GPIO_EXTI_GENERATE_SWIT(GPIO_PIN_3);   /* 软件产生一次 EXTI3 */
}

/* 恢复连续采集：切回 Auto 时调用 */
void WaveformCapture_Resume(void)
{
	__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
	HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

	HAL_NVIC_EnableIRQ(EXTI3_IRQn);

	xTimerStart(xForceTriggerTimer, 0);   /* 第二个参数用 0，不要 portMAX_DELAY */
}
