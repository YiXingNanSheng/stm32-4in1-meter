/*
 * dmm_label.h
 *
 *  Created on: Sep 5, 2026
 *      Author: liuyu
 */

#ifndef GUI_DMM_LABEL_H_
#define GUI_DMM_LABEL_H_

#include "dmm.h"

/* 数据由调用者传入（任务里取一次快照），不要在这里再读邮箱 */
void DMMLabel_Repaint(DMMData_t data);

#endif /* GUI_DMM_LABEL_H_ */
