/*
 * cursor_panel.h
 *
 *  Created on: Oct 26, 2026
 *      Author: liuyu
 */

#ifndef GUI_CURSOR_PANEL_H_
#define GUI_CURSOR_PANEL_H_

void CursorPanel_Repaint(void);
void CursorPanel_Select(void);
void CursorPanel_Deselect(void);
void CursorPanel_Adjust(int Direction);
int GetCursorX1(void); // 游标x1的值，单位：百分比，0~100%
int GetCursorX2(void); // 游标x2的值，单位：百分比，0~100%
int GetCursorY1(void); // 游标y1的值，单位：百分比，-100%~100%
int GetCursorY2(void); // 游标y2的值，单位：百分比，-100%~100%

#endif /* GUI_CURSOR_PANEL_H_ */
