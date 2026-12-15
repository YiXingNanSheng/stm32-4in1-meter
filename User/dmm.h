/*
 * dmm.h
 *
 *  Created on: Sep 5, 2026
 *      Author: liuyu
 */

#ifndef DMM_H_
#define DMM_H_

#include <stdint.h>

typedef struct
{
	uint8_t Range; // 0 - 50V电压挡，1-10V电压挡，2-2V电压挡，3-1k电阻挡，4-10k电阻挡，5-100k电阻挡，6-1M电阻挡
	float Value; // 具体测量结果
	float Vdda; // 供电电压
	float Vpwr; // 稳压电源的当前电压值
	float Trigger; // 触发电压
} DMMData_t;

void DMM_Init(void);
DMMData_t DMM_GetData(void);
DMMData_t DMM_GetDataFromISR(void);

#endif /* DMM_H_ */
