/*
 * run_mode_panel.h
 *
 *  Created on: Oct 20, 2026
 *      Author: liuyu
 */

#ifndef GUI_RUN_MODE_PANEL_H_
#define GUI_RUN_MODE_PANEL_H_

#define RUN_MODE_AUTO       0
#define RUN_MODE_ONE_SHOT   1

void RunModePanel_Repaint(void);
void RunModePanel_Select(void);
void RunModePanel_Deselect(void);

int RunModePanel_GetRunMode(void);

#endif /* GUI_RUN_MODE_PANEL_H_ */
