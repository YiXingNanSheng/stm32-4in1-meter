/*
 * waveform_generator.c
 *
 *  Created on: Dec 13, 2026
 *      Author: Hao
 */
#include "main.h"
#include "waveform_generator.h"
#include  <math.h>
#include "dmm.h"

static uint16_t waveform[1000];
extern TIM_HandleTypeDef htim5;
extern DAC_HandleTypeDef hdac;

static void SetDACSampleRate(uint32_t SampleRate);
static void PrepareWaveformData(int Shape, uint32_t NumOfPoints);

/*
 * @作用：上电初始化。默认关闭输出、频率 1 kHz
 * @注意：必须在 DMM_Init 之后调用（要用到 Vdda），
 *        但此时 ADC 还没采到第一帧，所以 PrepareWaveformData 里有保底值
 */
void WaveformGenerator_Init(void)
{
	WaveformGenerator_Reload(0, 1000.0f);   // 0 = OFF
}

void WaveformGenerator_Reload(int Shape, float Frequency)
{
	HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);

	// 声明两个变量,一个代表采样率,一个代表单周期点数
	uint32_t sampleRate, numberOfPoints = 1000;

	// #1. 按照第一种情形(低频)计算采样率大小
	sampleRate = Frequency * numberOfPoints;

	// #2. 如果采样率超过500kHz,再调整单周期的波形点数
	if(sampleRate > 500e3)
	{
		sampleRate = 500e3;
		numberOfPoints = sampleRate / Frequency;
	}

	// #3. 设置采样率到硬件
	SetDACSampleRate(sampleRate);

	// #4. 重新填充waveform数组
	PrepareWaveformData(Shape, numberOfPoints);

	HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t *)waveform, numberOfPoints, DAC_ALIGN_12B_R);
}

static void SetDACSampleRate(uint32_t SampleRate)
{
	if(SampleRate > 500e3) { SampleRate = 500e3; } // ADE硬件最高支持约500kHz采样

	uint32_t psc = 0; // 假定PSC=0
	uint32_t arr = (uint32_t)roundf(72.0e6f / SampleRate / (psc+1)) - 1;
	while(arr > 65535) // 定时器的ARR最大不能超过65535
	{
		psc++; // 增大PSC再重新算一遍
		arr = (uint32_t)roundf(72.0e6f / SampleRate / (psc+1)) - 1;
	}
	HAL_TIM_Base_Stop(&htim5); // 先关定时器,防止定时器运行出错
	__HAL_TIM_SET_PRESCALER(&htim5, psc); // 设置PSC的值
	__HAL_TIM_SET_AUTORELOAD(&htim5, arr); // 设置ARR的值
	HAL_TIM_Base_Start(&htim5); // 恢复定时器
}

#define PI 3.1415926535897932384626433832795

static void PrepareWaveformData(int Shape, uint32_t NumOfPoints)
{
	float Vdda = DMM_GetData().Vdda;

	/* 上电初期邮箱里还没有测量结果，Vdda 会是 0，
	 * 直接拿去做除数会得到 inf，写进 12 位 DAC 码就是乱值 */
	if(Vdda < 2.0f || Vdda > 4.0f) { Vdda = 3.3f; }

	if(Shape == 0) // OFF
	{
		for(int i=0;i<NumOfPoints; i++)
		{
			waveform[i] = (0.0f / 2.0f + 1.0f) / Vdda * 4095.0f;
		}
	}
	else if(Shape == 1) // Sin
	{
		for(int i=0;i<NumOfPoints; i++)
		{
			waveform[i] = (2.0f * sinf(2*PI*i/NumOfPoints) / 2.0f + 1.0f) /Vdda * 4095.0f;
		}
	}
	else if(Shape == 2) // Triangle
	{
		for(int i=0;i<NumOfPoints; i++)
		{
			waveform[i] = ((((float)i / NumOfPoints - 0.5f) * 4.0f) / 2.0f + 1.0f) / Vdda * 4095.0f;
		}
	}
	else // Square
	{
		for(int i=0;i<NumOfPoints; i++)
		{
			if(i<NumOfPoints/2) // 前半周期,输出2V电压
			{
				waveform[i] = (2.0f / 2.0f + 1.0f) / Vdda * 4095.0f;
			}
			else // 后半周期,输出-2V电压
			{
				waveform[i] = (-2.0f / 2.0f + 1.0f) / Vdda * 4095.0f;
			}
		}
	}
}
