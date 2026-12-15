/*
 * cursor_panel.c
 *
 *  Created on: Oct 26, 2026
 *      Author: liuyu
 */
#include "lcd.h"
#include "ui_theme.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"

static int cursorPos = -1;
extern EventGroupHandle_t xEventGroupForLCD;

static int cursorX1 = 25;
static int cursorX2 = 75;
static int cursorY1 = -50;
static int cursorY2 = +50;

void CursorPanel_Repaint(void)
{
	// #1. 绘制粉红色的标题背景
	lcd_set_brush(UI_COLOR_TITLE);
	lcd_set_cursor(260, 127);
	lcd_fill_rect(60, 15);

	// #2. 绘制标题文字
	lcd_set_pen(UI_COLOR_TITLE_TEXT);
	lcd_set_cursor(272, 140);
	lcd_print_string("Cursor");

	// #3. 绘制浅灰色的面板背景
	lcd_set_brush(UI_COLOR_PANEL);
	lcd_set_cursor(260, 142);
	lcd_fill_rect(60, 35);

	// #4. 绘制参数1
	// 光标
	if(cursorPos == 0)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(271, 148);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	// 文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(272, 158);
	lcd_print_string("x1");

	// #5. 绘制参数2, X2
	// 光标
	if(cursorPos == 1)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(292, 148);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	// 文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(293, 158);
	lcd_print_string("x2");

	// #6. 绘制参数y1
	// 光标
	if(cursorPos == 2)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(271, 161);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	// 文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(272, 171);
	lcd_print_string("y1");

	// #7. 绘制参数y2
	// 光标
	if(cursorPos == 3)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(292, 161);
		lcd_fill_rect(16, 10);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	// 文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(293, 171);
	lcd_print_string("y2");
}

void CursorPanel_Select(void)
{
	if(cursorPos < 0)
	{
		cursorPos = 0;
	}
	else
	{
		cursorPos = (cursorPos + 1) % 4;
	}

	xEventGroupSetBits(xEventGroupForLCD, CURSOR_PANEL_REPAINT_BIT);
}

void CursorPanel_Deselect(void)
{
	if(cursorPos < 0) return;

	cursorPos = -1;

	xEventGroupSetBits(xEventGroupForLCD, CURSOR_PANEL_REPAINT_BIT);
}

void CursorPanel_Adjust(int Direction)
{
	if(cursorPos < 0) return;

	if(cursorPos == 0)
	{
		cursorX1 += Direction;

		if(cursorX1 < 0) cursorX1 = 0;
		if(cursorX1 > 100) cursorX1 = 100;
	}
	else if(cursorPos == 1)
	{
		cursorX2 += Direction;

		if(cursorX2 < 0) cursorX2 = 0;
		if(cursorX2 > 100) cursorX2 = 100;
	}
	else if(cursorPos == 2)
	{
		cursorY1 += Direction;

		if(cursorY1 < -100) cursorY1 = -100;
		if(cursorY1 > 100) cursorY1 = 100;
	}
	else if(cursorPos == 3)
	{
		cursorY2 += Direction;

		if(cursorY2 < -100) cursorY2 = -100;
		if(cursorY2 > 100) cursorY2 = 100;
	}

	xEventGroupSetBits(xEventGroupForLCD, WAVEFORM_PANEL_REPAINT_BIT | CURSOR_LABEL_REPAINT_BIT);
}

int GetCursorX1(void) {return cursorX1;}
int GetCursorX2(void) {return cursorX2;}
int GetCursorY1(void) {return cursorY1;}
int GetCursorY2(void) {return cursorY2;}
