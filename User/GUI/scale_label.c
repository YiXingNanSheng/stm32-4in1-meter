/*
 * scale_label.c
 *
 *  Created on: Oct 24, 2026
 *      Author: liuyu
 */
#include "lcd.h"
#include "ui_theme.h"
#include "scale_panel.h"

void ScaleLabel_Repaint(void)
{
	// #1. 绘制暗黄色的背景
	lcd_set_brush(UI_COLOR_SCALE_LABEL);
	lcd_set_cursor(187, 6);
	lcd_fill_rect(60, 25);

	// #2. 绘制x轴向缩放比
	float xScale = GetXScale();

	lcd_set_pen(0x000000);
	lcd_set_cursor(195, 18);
	lcd_print_float_si(xScale, 5, "S");

	// #3. 绘制y轴向的缩放比
	float yScale = GetYScale();

	lcd_set_pen(0x000000);
	lcd_set_cursor(195, 29);
	lcd_print_float_si(yScale, 5, "V");
}
