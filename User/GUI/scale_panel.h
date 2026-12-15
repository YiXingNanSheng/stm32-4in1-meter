/*
 * scale_panel.h
 *
 *  Created on: Oct 23, 2026
 *      Author: liuyu
 */

#ifndef GUI_SCALE_PANEL_H_
#define GUI_SCALE_PANEL_H_

void ScalePanel_Repaint(void);
void ScalePanel_Select(void);
void ScalePanel_Deselect(void);
void ScalePanel_Adjust(int Direction);
float GetXScale(void);
float GetYScale(void);

#endif /* GUI_SCALE_PANEL_H_ */
