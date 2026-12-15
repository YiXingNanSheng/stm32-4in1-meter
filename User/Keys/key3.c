/*
 * key3.c
 *
 *  Created on: Jun 27, 2026
 *      Author: liuyu
 */

#include <string.h>
#include "key.h"
#include "buzzer_task.h"
#include "generator_panel.h"
#include "run_mode_panel.h"
#include "scale_panel.h"
#include "cursor_panel.h"

static KeyHandle_TypeDef hkey3;
static void KEY3_ClickedCallback(void);

void Key3_Init(void)
{
	hkey3.GPIO_Port = KEY3_GPIO_Port;
	hkey3.GPIO_Pin = KEY3_Pin;
	hkey3.ClickedCallback = KEY3_ClickedCallback;
	Key_Init(&hkey3);
}

void Key3_Scan(void)
{
	Key_Scan(&hkey3);
}

static void KEY3_ClickedCallback(void)
{
	Buzzer_Beep();

	RunModePanel_Deselect();
	ScalePanel_Deselect();
	CursorPanel_Select();
	GeneratorPanel_Deselect();
}
