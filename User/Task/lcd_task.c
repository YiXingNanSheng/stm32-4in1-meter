/*
 * lcd_task.c
 *
 *  Created on: Aug 7, 2026
 *      Author: liuyu
 */

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "lcd.h"
#include "ui_theme.h"
#include "dmm.h"
#include "dmm_label.h"
#include "pwr_label.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "generator_panel.h"
#include "run_mode_panel.h"
#include "scale_panel.h"
#include "scale_label.h"
#include "cursor_panel.h"
#include "waveform_panel.h"
#include "cursor_label.h"

static SemaphoreHandle_t xSemaphrForDMA;
EventGroupHandle_t xEventGroupForLCD;

static void BacklightControl(uint8_t on);
static void Reset(void);
static void SendCommand(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);

void LCDTask_Init(void)
{
	xSemaphrForDMA = xSemaphoreCreateBinary();

	LCD_InitTypeDef LCD_InitStruct = {0};

	LCD_InitStruct.back_light_control_callback = BacklightControl;
	LCD_InitStruct.reset_callback = Reset;
	LCD_InitStruct.send_command_callback = SendCommand;
	LCD_InitStruct.send_data_callback = SendData;

	lcd_init(&LCD_InitStruct);

	xEventGroupForLCD = xEventGroupCreate();
}

// @作用：LCD任务的任务代码
void vLCDTask(void *pvParameters)
{
	lcd_set_brush(UI_COLOR_BG);
	lcd_clear();

	xEventGroupSetBits(xEventGroupForLCD, ALL_REPAINT_BITS);

	for(;;)
	{
		EventBits_t bits = xEventGroupWaitBits(xEventGroupForLCD, ALL_REPAINT_BITS, pdTRUE, pdFALSE, portMAX_DELAY);

		/* 本轮只从邮箱取一次快照，两个标签共用同一份。
		 * 否则它们各自 peek，中间被 ADC 中断刷新就会显示成不同帧 */
		DMMData_t dmmData = DMM_GetData();

		if(bits & DMM_LABEL_REPAINT_BIT)
		{
			DMMLabel_Repaint(dmmData);
		}

		if(bits & PWR_LABEL_REPAINT_BIT)
		{
			PwrLabel_Repaint(dmmData);
		}

		if(bits & GEN_PANEL_REPAINT_BIT)
		{
			GeneratorPanel_Repaint();
		}

		if(bits & RUN_MODE_PANEL_REPAINT_BIT)
		{
			RunModePanel_Repaint();
		}

		if(bits & SCALE_PANEL_REPAINT_BIT)
		{
			ScalePanel_Repaint();
		}

		if(bits & SCALE_LABEL_REPAINT_BIT)
		{
			ScaleLabel_Repaint();
		}

		if(bits & CURSOR_PANEL_REPAINT_BIT)
		{
			CursorPanel_Repaint();
		}

		if(bits & WAVEFORM_PANEL_REPAINT_BIT)
		{
			WaveformPanel_Repaint();
		}

		if(bits & CURSOR_LABEL_REPAINT_BIT)
		{
			CursorLabel_Repaint();
		}
	}
}

//
// @作用：控制LCD屏幕的背光
// @参数：On 0-熄灭背光 1-点亮背光
//
static void BacklightControl(uint8_t on)
{
	if(on == 0)
	{
		HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET);
	}
}

//
// @作用：对LCD屏进行复位
//
static void Reset(void)
{
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
	HAL_Delay(5);
}

//
// @作用：发送命令
// @参数：Cmd - 要发送的命令字节
//
static void SendCommand(uint8_t Cmd)
{
	extern SPI_HandleTypeDef hspi1;

	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, &Cmd, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

//
// @作用：发送数据
// @参数：pData - 要发送的数据的数组
// @参数：Size - 数组的长度
//
static void SendData(uint8_t *pData, uint16_t Size)
{
	extern SPI_HandleTypeDef hspi1;

	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
//	HAL_SPI_Transmit(&hspi1, pData, Size, HAL_MAX_DELAY);
	HAL_SPI_Transmit_DMA(&hspi1, pData, Size);
	xSemaphoreTake(xSemaphrForDMA, portMAX_DELAY);

	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI1)
	{
		BaseType_t xHigherPirorityTaskWoken = pdFALSE;

		xSemaphoreGiveFromISR(xSemaphrForDMA, &xHigherPirorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPirorityTaskWoken);
	}
}
