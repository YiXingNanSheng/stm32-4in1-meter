/*
 * waveform_capture.h
 *
 *  Created on: Dec 9, 2026
 *      Author: Hao
 */

#ifndef WAVEFORM_CAPTURE_H_
#define WAVEFORM_CAPTURE_H_

void WaveformCapture_Init(void);
float *WaveformCapture_GetWaveform(void);
int WaveformCapture_GetWaveformLength(void);
void WaveformCapture_SetSampleRate(uint32_t SampleRate);
void WaveformCapture_TriggerOnce(void);
void WaveformCapture_Resume(void);
uint32_t WaveformCapture_GetSampleRate(void);

#endif /* WAVEFORM_CAPTURE_H_ */
