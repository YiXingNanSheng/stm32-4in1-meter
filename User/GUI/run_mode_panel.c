/*
 * run_mode_panel.c
 *
 *  Created on: Oct 20, 2026
 *      Author: liuyu
 */

#include "lcd.h"
#include "ui_theme.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "run_mode_panel.h"
#include "waveform_capture.h"

static int cursorPos = -1; // <0 - 光标没有选中， =0 - 选中了参数1
static int runMode = 0; // 0 - Auto Run， 1 - One-Shot
extern EventGroupHandle_t xEventGroupForLCD;

void RunModePanel_Repaint(void)
{
	// #1. 绘制标题背景
	lcd_set_brush(UI_COLOR_TITLE);
	lcd_set_cursor(260, 8);
	lcd_fill_rect(60, 15);

	// #2. 绘制标题文字
	lcd_set_pen(UI_COLOR_TITLE_TEXT);
	lcd_set_cursor(262,	21);
	lcd_print_string("Run Mode");

	// #3. 绘制面板背景
	lcd_set_brush(UI_COLOR_PANEL);
	lcd_set_cursor(260, 23);
	lcd_fill_rect(60, 35);

	// #4. 绘制参数1
	// 绘制光标
	if(cursorPos == 0)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(260, 34);
		lcd_fill_rect(60, 11);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	// 绘制参数本身
	lcd_set_cursor(263, 43);
	lcd_set_pen(0x000000);
	if(runMode == 0)
	{
		lcd_print_string("Auto-Run");
	}
	else
	{
		lcd_print_string("One-Shot");
	}
}

void RunModePanel_Select(void)
{
	cursorPos = 0;

	runMode = (runMode + 1) % 2;

	if(runMode == RUN_MODE_ONE_SHOT)
	{
		WaveformCapture_TriggerOnce();   /* 立刻采一帧，然后冻结 */
	}
	else
	{
		WaveformCapture_Resume();        /* 恢复连续采集 */
	}

	xEventGroupSetBits(xEventGroupForLCD, RUN_MODE_PANEL_REPAINT_BIT);
}

void RunModePanel_Deselect(void)
{
	if(cursorPos < 0) return;

	cursorPos = -1;

	xEventGroupSetBits(xEventGroupForLCD, RUN_MODE_PANEL_REPAINT_BIT);
}

int RunModePanel_GetRunMode(void)
{
	return runMode;
}
