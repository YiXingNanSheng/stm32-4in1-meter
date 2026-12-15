/*
 * key_down.c
 *
 *  Created on: Jun 27, 2026
 *      Author: liuyu
 */

#include <string.h>
#include "key.h"
#include "buzzer_task.h"
#include "generator_panel.h"
#include "scale_panel.h"
#include "cursor_panel.h"

static KeyHandle_TypeDef hkeyDown;

static void KEY_DOWN_ClickedCallback(void);

void KeyDown_Init(void)
{
	hkeyDown.GPIO_Port = KEY_DOWN_GPIO_Port;
	hkeyDown.GPIO_Pin = KEY_DOWN_Pin;
	hkeyDown.ClickedCallback = KEY_DOWN_ClickedCallback;
	Key_Init(&hkeyDown);
}

void KeyDown_Scan(void)
{
	Key_Scan(&hkeyDown);
}

static void KEY_DOWN_ClickedCallback(void)
{
	Buzzer_Beep();

	ScalePanel_Adjust(-1);
	CursorPanel_Adjust(-1);
	GeneratorPanel_Adjust(-1);
}
