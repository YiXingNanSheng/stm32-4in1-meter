/*
 * key_up.c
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

static KeyHandle_TypeDef hkeyUp;

static void KEY_UP_ClickedCallback(void);

void KeyUp_Init(void)
{
	hkeyUp.GPIO_Port = KEY_UP_GPIO_Port;
	hkeyUp.GPIO_Pin = KEY_UP_Pin;
	hkeyUp.ClickedCallback = KEY_UP_ClickedCallback;
	Key_Init(&hkeyUp);
}

void KeyUp_Scan(void)
{
	Key_Scan(&hkeyUp);
}

static void KEY_UP_ClickedCallback(void)
{
	Buzzer_Beep();

	ScalePanel_Adjust(+1);
	CursorPanel_Adjust(+1);
	GeneratorPanel_Adjust(+1);
}
