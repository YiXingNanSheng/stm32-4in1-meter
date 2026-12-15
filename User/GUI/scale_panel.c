/*
 * scale_panel.c
 *
 *  Created on: Oct 23, 2026
 *      Author: liuyu
 */

#include "lcd.h"
#include "ui_theme.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "waveform_capture.h"
#include "run_mode_panel.h"

static int cursorPos = -1;
extern EventGroupHandle_t xEventGroupForLCD;

// x轴缩放比列表
static const float xScaleList[] = {10.0e-6f, 20.0e-6f, 50.0e-6f, 100.0e-6f, 200.0e-6f, 500.0e-6f, 1.0e-3f, 2.0e-3f, 5.0e-3f, 10.0e-3f, 20.0e-3f, 50.0e-3f, 100.0e-3f, 200.0e-3f, 500.0e-3f};
// 列表长度
static const int xScaleListLen = sizeof(xScaleList) / sizeof(float);
// 当前挡位在列表当中的位置
static int xScaleIndex = 5;


// y轴缩放比列表
static const float yScaleList[] = {1.0e-3f, 2.0e-3f, 5.0e-3f, 10.0e-3f, 20.0e-3f, 50.0e-3f, 100.0e-3f, 200.0e-3f, 500.0e-3f, 1.0f};
// 列表长度
static const int yScaleListLen = sizeof(yScaleList) / sizeof(float);
// 当前挡位在列表当中的位置
static int yScaleIndex = 9;


void ScalePanel_Repaint(void)
{
	// #1. 绘制标题背景
	lcd_set_brush(UI_COLOR_TITLE);
	lcd_set_cursor(260, 67);
	lcd_fill_rect(60, 35);

	// #2. 绘制标题文字
	lcd_set_pen(UI_COLOR_TITLE_TEXT);
	lcd_set_cursor(275, 80);
	lcd_print_string("Scale");

	// #3. 绘制面板背景
	lcd_set_brush(UI_COLOR_PANEL);
	lcd_set_cursor(260, 82);
	lcd_fill_rect(60, 35);

	// #4. 绘制参数1 - 横向缩放比x
	// 光标
	if(cursorPos == 0)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(274, 89);
		lcd_fill_rect(9, 11);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}
	// 参数文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(275, 98);
	lcd_print_string("x");

	// #5. 绘制参数2 - 纵向缩放比y
	// 光标
	if(cursorPos == 1)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(294, 89);
		lcd_fill_rect(9, 11);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}
	// 参数文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(295, 98);
	lcd_print_string("y");
}

void ScalePanel_Select(void)
{
	if(cursorPos < 0)
	{
		cursorPos = 0;
	}
	else
	{
		cursorPos = (cursorPos + 1) % 2;
	}

	xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_REPAINT_BIT);
}

void ScalePanel_Deselect(void)
{
	if(cursorPos < 0 ) return;

	cursorPos = -1;

	xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_REPAINT_BIT);
}

void ScalePanel_Adjust(int Direction)
{
	if(cursorPos < 0) return;

	if(cursorPos == 0) // 调整第一个参数，x轴缩放比
	{
		xScaleIndex = xScaleIndex + Direction;

		if(xScaleIndex < 0){xScaleIndex = 0;}
		if(xScaleIndex >= xScaleListLen) { xScaleIndex = xScaleListLen - 1; }

		uint32_t bestSampleRate = 1024.0f / (xScaleList[xScaleIndex] * 8);

		WaveformCapture_SetSampleRate(bestSampleRate);

		/* One-Shot 冻结期间改时间挡位：采样率变了但不会重采，
		 * 画面上的时间轴会和新参数对不上 → 顺手再触发一帧 */
		if(RunModePanel_GetRunMode() == RUN_MODE_ONE_SHOT)
		{
			WaveformCapture_TriggerOnce();
		}
	}
	else // 调整第二个参数，y轴缩放比
	{
		yScaleIndex = yScaleIndex + Direction;

		if(yScaleIndex < 0){yScaleIndex = 0;}
		if(yScaleIndex >= yScaleListLen) { yScaleIndex = yScaleListLen - 1; }


	}

	xEventGroupSetBits(xEventGroupForLCD, SCALE_LABEL_REPAINT_BIT | CURSOR_LABEL_REPAINT_BIT);
}

float GetXScale(void)
{
	return xScaleList[xScaleIndex];
}

float GetYScale(void)
{
	return yScaleList[yScaleIndex];
}
