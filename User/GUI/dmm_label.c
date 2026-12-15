/*
 * dmm_label.c
 *
 *  Created on: Sep 5, 2026
 *      Author: liuyu
 */

#include "dmm.h"
#include "lcd.h"
#include "ui_theme.h"

void DMMLabel_Repaint(DMMData_t data)
{
	// #1. 绘制浅灰色的背景
	lcd_set_brush(UI_COLOR_LABEL_BG);
	lcd_set_cursor(110, 215);
	lcd_fill_rect(120, 15);

	// #2. 绘制挡位信息
	const char *rangeNames[] = {"DMM-50V:", "DMM-10V:", "DMM--2V:", "DMM--1k:", "DMM-10k:", "DMM100k:", "DMM--1M:"};
	lcd_set_cursor(116, 226);
	lcd_set_pen(0x000000);
	lcd_print_string(rangeNames[data.Range]);

	// #3. 显示具体的测量结果
	const char *unitNames[] = {"V", "V", "V", "R", "R", "R", "R"};

	/* 电阻挡表笔悬空时 DMM_GetValue 返回 -1 作为开路标记；
	 * 电压挡允许负值，所以只在电阻挡上判 */
	if(data.Range >= 3 && data.Value < 0.0f)
	{
		lcd_print_string("OL");
	}
	else
	{
		lcd_print_float_si(data.Value, 5, unitNames[data.Range]);
	}
}
