/*
 * key4.c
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

static KeyHandle_TypeDef hkey4;
static void KEY4_ClickedCallback(void);

void Key4_Init(void)
{
	hkey4.GPIO_Port = KEY4_GPIO_Port;
	hkey4.GPIO_Pin = KEY4_Pin;
	hkey4.ClickedCallback = KEY4_ClickedCallback;
	Key_Init(&hkey4);
}

void Key4_Scan(void)
{
	Key_Scan(&hkey4);
}

static void KEY4_ClickedCallback(void)
{
	Buzzer_Beep();

	RunModePanel_Deselect();
	ScalePanel_Deselect();
	CursorPanel_Deselect();
	GeneratorPanel_Select();
}
