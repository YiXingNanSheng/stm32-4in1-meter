/*
 * generator_panel.c
 *
 *  Created on: Oct 16, 2026
 *      Author: liuyu
 */

#include "lcd.h"
#include "ui_theme.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "waveform_generator.h"

static int cursorPos = -1; // <0  - 没有被选中， 0 - 第一个参数， 1 - 第二个参数
static int shape = 0; // 0 - OFF， 1 - SIN， 2-Triangle， 3-Square
static float freq = 1.0e3f; // 频率
extern EventGroupHandle_t xEventGroupForLCD;

void GeneratorPanel_Repaint(void)
{
	// 1. 绘制洋红色的标题背景
	lcd_set_brush(UI_COLOR_TITLE);
	lcd_set_cursor(260, 184);
	lcd_fill_rect(60, 15);

	// 2. 绘制标题文字
	lcd_set_pen(UI_COLOR_TITLE_TEXT);
	lcd_set_cursor(272, 197);
	lcd_print_string("Signal");

	// 3. 绘制面板背景
	lcd_set_brush(UI_COLOR_PANEL);
	lcd_set_cursor(260, 199);
	lcd_fill_rect(60, 35);

	// 4. 绘制第一个参数
	if(cursorPos == 0)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(262, 202);
		lcd_fill_rect(58, 10);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	lcd_set_cursor(262, 212);
	lcd_set_pen(0x000000);
	if(shape == 0)
	{
		lcd_print_string("OFF");
	}
	else if(shape == 1)
	{
		lcd_print_string("Sin");
	}
	else if(shape == 2)
	{
		lcd_print_string("Triangle");
	}
	else
	{
		lcd_print_string("Square");
	}

	// 5. 绘制第二个参数
	if(cursorPos == 1)
	{
		lcd_set_brush(UI_COLOR_HIGHLIGHT);
		lcd_set_cursor(262, 212);
		lcd_fill_rect(58, 10);
	}
	else
	{
		lcd_set_brush(UI_COLOR_PANEL);
	}

	lcd_set_cursor(263, 222);
	lcd_set_pen(0x000000);
	lcd_print_float_si(freq,6, "Hz");
}

void GeneratorPanel_Select(void)
{
	if(cursorPos < 0)
	{
		cursorPos = 0;
	}
	else
	{
		cursorPos = (cursorPos + 1) % 2;
	}

	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}

void GeneratorPanel_Deselect(void)
{
	if(cursorPos < 0) return;

	cursorPos = -1;

	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}

void GeneratorPanel_Adjust(int Direction)
{
	if(cursorPos < 0) return;

	if(cursorPos == 0) // 选中的是参数1， 调整波形的形状
	{
		shape = (shape - Direction + 4) % 4;

		WaveformGenerator_Reload(shape, freq);
	}
	else if(cursorPos == 1) // 选中的是第2个参数，调整波形的频率
	{
		const float freqList[] = {50, 100, 200, 500, 1000, 2000, 5000, 10000, 50000};

		size_t len = sizeof(freqList) / sizeof(float);

		int i;

		for(i=0; i<len; i++)
		{
			if(freqList[i] == freq)
			{
				break;
			}
		}

		i = (i+Direction+len) % len;

		freq = freqList[i];

		WaveformGenerator_Reload(shape, freq);
	}

	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}
