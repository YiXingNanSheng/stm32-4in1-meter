/*
 * dmm.c
 *
 *  Created on: Sep 5, 2026
 *      Author: liuyu
 */

#include "FreeRTOS.h"
#include "queue.h"
#include "dmm.h"
#include "main.h"
#include "event_groups.h"
#include "lcd_task.h"

static QueueHandle_t xMailboxForDMM;
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;

static uint8_t DMM_GetRange(void);
static float DMM_GetValue(uint8_t Range, float Vadc);

//
// @作用：对DMM模块进行初始化
//
void DMM_Init(void)
{
	xMailboxForDMM = xQueueCreate(1, sizeof(DMMData_t));

	HAL_ADCEx_Calibration_Start(&hadc1);
	HAL_ADCEx_InjectedStart_IT(&hadc1);
	HAL_TIM_Base_Start(&htim2);
}

//
// @作用：获取DMM模块的测量结果
//
DMMData_t DMM_GetData(void)
{
	DMMData_t data = {0};

	xQueuePeek(xMailboxForDMM, &data, 0);

	return data;
}

DMMData_t DMM_GetDataFromISR(void)
{
	DMMData_t data = {0};

	xQueuePeekFromISR(xMailboxForDMM, &data);

	return data;
}

void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == ADC1)
	{
		DMMData_t data;
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		float Vdda = 4095.0f / HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_2) * 1.20f;

		float Vdmm = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_1) / 4095.0f * Vdda;

		float Vpwr = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_3) / 4095.0f * Vdda * 13.0f;

		float Trigger = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_4) / 4095.0f * Vdda * 2.0f - 2.5f;

		data.Range = DMM_GetRange();
		data.Value = DMM_GetValue(data.Range, Vdmm);
		data.Vdda = Vdda;
		data.Vpwr = Vpwr;
		data.Trigger = Trigger;

		xQueueOverwriteFromISR(xMailboxForDMM, &data, &xHigherPriorityTaskWoken);

		extern EventGroupHandle_t xEventGroupForLCD;

		xEventGroupSetBitsFromISR(xEventGroupForLCD, DMM_LABEL_REPAINT_BIT | PWR_LABEL_REPAINT_BIT | WAVEFORM_PANEL_REPAINT_BIT, &xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}

//
// @作用：获取数字万用表的挡位信息
// @返回：0 - 50V电压挡， 1 - 10V电压挡， 2 - 2V电压挡， 3-1k电阻挡， 4-10k电阻挡，5-100k电阻挡， 6-1M电阻挡
//
static uint8_t DMM_GetRange(void)
{
	if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET)
	{
		return 0; // 50V
	}
	else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET)
	{
		return 1; // 10V
	}
	else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET)
	{
		return 2; // 2V
	}
	else if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_SET)
	{
		return 6; // 1MR
	}
	else if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_SET)
	{
		return 5; // 100kR
	}
	else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_SET)
	{
		return 4; // 10kR
	}
	else
	{
		return 3; // 1kR
	}
}

static float DMM_GetValue(uint8_t Range, float Vadc)
{
	if(Range <= 2) // 电压挡
	{
		const float R1[] = {960.0e3f, 800.0e3f, 0.0f};
		const float R2[] = {40.0e3f, 200.0e3f, 1.0e6f};

		float Vin = (2.0f *Vadc - 2.0f) * (R1[Range] + R2[Range]) / R2[Range];

		return Vin;
	}
	else
	{
		/* 表笔悬空时分母 (4.5 - 2*Vadc) 趋近 0，
		 * 除法会算出 inf，写进屏就是乱码。开路判断放在除法之前 */
		if(Vadc > 2.2f) { return -1.0f; }

		const float R3[] = {200.0f, 2.0e3f, 20.0e3f, 200.0e3f};

		float R4 = (2.0f * Vadc - 2.0f) / (4.5f - 2.0f * Vadc) * R3[Range - 3];

		float Rin = R4 * 1.0e6f / (1.0e6f - R4);

		return Rin;
	}
}
