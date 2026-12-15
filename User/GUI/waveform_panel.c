/*
 * waveform_panel.c
 *
 *  Created on: Oct 29, 2026
 *      Author: liuyu
 */

#include "lcd.h"
#include "scale_panel.h"
#include "cursor_panel.h"
#include "dmm.h"
#include "waveform_capture.h"

void WaveformPanel_Repaint(void)
{
	WaveformParamTypeDef waveformParam = {0};

	waveformParam.XScale = GetXScale();
	waveformParam.YScale = GetYScale();
	waveformParam.CursorX1Pct = GetCursorX1();
	waveformParam.CursorX2Pct = GetCursorX2();
	waveformParam.CursorY1Pct = GetCursorY1();
	waveformParam.CursorY2Pct = GetCursorY2();
	waveformParam.Trigger = DMM_GetData().Trigger;
	waveformParam.Waveform = WaveformCapture_GetWaveform();
	waveformParam.WaveLength = WaveformCapture_GetWaveformLength();
	waveformParam.SampleRate = WaveformCapture_GetSampleRate();

	lcd_draw_waveform(&waveformParam);
}
