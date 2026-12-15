/*
 * pwr_label.c
 *
 *  Created on: Oct 10, 2026
 *      Author: liuyu
 */

#include "lcd.h"
#include "ui_theme.h"
#include "dmm.h"

void PwrLabel_Repaint(DMMData_t data)
{
	lcd_set_brush(UI_COLOR_LABEL_BG);
	lcd_set_cursor(6, 215);
	lcd_fill_rect(90, 15);

	lcd_set_cursor(15, 227);
	lcd_set_pen(0x000000);
	lcd_print_string("Pwr:");

	lcd_print_float_si(data.Vpwr, 5, "V");
}
