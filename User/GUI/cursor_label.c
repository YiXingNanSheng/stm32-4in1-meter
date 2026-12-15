/*
 * cursor_label.c
 *
 *  Created on: Oct 31, 2026
 *      Author: liuyu
 */
#include "lcd.h"
#include "cursor_panel.h"
#include "scale_panel.h"

void CursorLabel_Repaint(void)
{
	// #1. 绘制天蓝色背景
	lcd_set_brush(0x7bffff);
	lcd_set_cursor(8, 6);
	lcd_fill_rect(174, 10);

	// #2. 绘制粉红色背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(8, 21);
	lcd_fill_rect(174, 10);

	// #3. 绘制纯白色背景
	lcd_set_brush(0xffffff);
	lcd_set_cursor(8, 32);
	lcd_fill_rect(174, 10);

	//
	float x1 = GetXScale() * 8 * GetCursorX1() / 100.0f;
	float x2 = GetXScale() * 8 * GetCursorX2() / 100.0f;
	float y1 = GetYScale() * 3 * GetCursorY1() / 100.0f;
	float y2 = GetYScale() * 3 * GetCursorY2() / 100.0f;

	// #4. 绘制游标x1的数值
	lcd_set_brush(0x7bffff);
	lcd_set_cursor(13, 15);
	lcd_print_string("x1:");
	lcd_print_float_si(x1, 5, "S");

	// #5. 绘制游标x2的数值
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(13, 30);
	lcd_print_string("x2:");
	lcd_print_float_si(x2, 5, "S");

	// #6. 绘制游标y1的数值
	lcd_set_brush(0x7bffff);
	lcd_set_cursor(99, 15);
	lcd_print_string("y1:");
	lcd_print_float_si(y1, 5, "V");

	// #7. 绘制游标y2的数值
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(99, 30);
	lcd_print_string("y2:");
	lcd_print_float_si(y2, 5, "V");

	// #8. 绘制Δx的数值
	lcd_set_brush(0xffffff);
	lcd_set_cursor(34, 42);
	lcd_print_float_si(x2-x1, 5, "S");

	// #9. 绘制Δy的数值
	lcd_set_brush(0xffffff);
	lcd_set_cursor(120, 42);
	lcd_print_float_si(y2-y1, 5, "V");
}
