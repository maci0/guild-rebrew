#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/client_types.h"

typedef struct {
	short a;
	short b;
	short c;
	short d;
	int pad8;
	int used;
} MouseRect;

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_HoveredControlId;
extern int d2_MouseChildIndex;
extern int d2_HitWindowResult;
extern char* d2_MouseSoundBank;
extern int d2_MousePreviousButton;
extern int d2_MousePressedChildId;
extern int tp_d2_HoveredControl;
extern int d2_MousePressedRectId;
extern int d2_MouseHoveredRectId;
extern int d2_ActiveFormId;
void d2_NoOp(int);
int d2_HitTestGui(short x, short y);
int d2_UpdateSelectedControl(void);
SOUND_VOICE* sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int a, int b);

#define MOUSE_RECT_TABLE ((MouseRect*) 0xf8a680)
extern D2_RADIO_GROUP g_00fa5aa4[8];
#define MOUSE_RADIO g_00fa5aa4
#define MOUSE_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define MOUSE_WINDOW(i) (((GOLD_GUI_WINDOW*) d2_Windows)[i])
#define MOUSE_CHILDREN(w) ((w).list)
#define MOUSE_CONTROL_TOGGLE(s) ((s).value_028)
#define MOUSE_CONTROL_STATE(s) ((s).value_02c)
#define MOUSE_FIELD(v, gold, tl) (*(int*) ((v) + (gold)))
#define MOUSE_DIMENSION(v, gold, tl) (*(short*) ((v) + (gold)))
#define MOUSE_SET_RADIO d2_SetElementValue
#define MOUSE_SCROLL_CHANGED d2_NoOp
extern short g_f8a674;
extern short g_f8a676;
#define MOUSE_X g_f8a674
#define MOUSE_Y g_f8a676
#define MOUSE_ACTION d2_HoveredControlId
#define MOUSE_HIT_WINDOW d2_HitWindowResult
#define MOUSE_WINDOW_ID d2_HoveredWindow
#define MOUSE_CHILD_INDEX d2_MouseChildIndex
#define MOUSE_CONTROL_ID d2_CurrentElementId
#define MOUSE_CLICK io_LeftButtonPressed
#define MOUSE_DOWN io_LeftButtonHeld
#define MOUSE_BUTTON d2_DialogButtonAction
#define MOUSE_HANDLED io_MessageBoxClickPending
#define MOUSE_FORM_ID d2_ActiveFormId
#define MOUSE_SOUND_BANK d2_MouseSoundBank
extern const char str_MausclickLinks_s_01[];
#define MOUSE_CLICK_SOUND str_MausclickLinks_s_01
#define MOUSE_ALTERNATE_SOUND ((const char*) 0x5febd0)
#define MOUSE_PREVIOUS_BUTTON d2_MousePreviousButton
#define MOUSE_PRESSED_CHILD d2_MousePressedChildId
#define MOUSE_HOVERED_CONTROL tp_d2_HoveredControl
#define MOUSE_PRESSED_RECT d2_MousePressedRectId
#define MOUSE_HOVERED_RECT d2_MouseHoveredRectId
#define MOUSE_FONT_HEIGHT d2_FontHeight
#else
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_hud_rect_slot.h"
#include "Develop/Units/d2.v1/d2_win.h"
extern int io_PolledCursorState[];
extern short io_PolledCursorY;
extern char str_MausclickLinks_s_01[];
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern D2_RADIO_GROUP g_102cbc4[8];
extern D2_HUD_RECT_SLOT d2_HudRectSlots[];
/* Refreshes the current selection/building view state. */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_HoveredControlId;
extern int d2_MouseChildIndex;
extern int d2_HitWindowResult;
extern int io_MessageBoxClickPending;
extern int d2_MouseSoundBank;
extern int d2_MousePreviousButton;
extern int d2_MousePressedChildId;
extern int tp_d2_HoveredControl;
extern int d2_MousePressedRectId;

void d2_UpdateSelectedControl(void);
void sb_PlayVoice(int handle, char* text, int a, int b, int c, int d, int e);
void d2_WindowScrollChangedNoop(int index);

typedef D2_HUD_RECT_SLOT MouseRect;

#define MOUSE_RECT_TABLE d2_HudRectSlots
#define MOUSE_RADIO g_102cbc4
#define MOUSE_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define MOUSE_WINDOW(i) (((D2_WIN*) d2_Windows)[i])
#define MOUSE_CHILDREN(w) ((w).children)
#define MOUSE_CONTROL_TOGGLE(s) ((s).value_038)
#define MOUSE_CONTROL_STATE(s) ((s).value_03c)
#define MOUSE_FIELD(v, gold, tl) (*(int*) ((v) + (tl)))
#define MOUSE_DIMENSION(v, gold, tl) (*(int*) ((v) + (tl)))
#define MOUSE_SET_RADIO d2_SetElementValue
#define MOUSE_SCROLL_CHANGED d2_WindowScrollChangedNoop
#define MOUSE_X (d2_MouseX)
#define MOUSE_Y (d2_MouseY)
#define MOUSE_ACTION (d2_HoveredControlId)
#define MOUSE_HIT_WINDOW (d2_HitWindowResult)
#define MOUSE_WINDOW_ID (d2_HoveredWindow)
#define MOUSE_CHILD_INDEX (d2_MouseChildIndex)
#define MOUSE_CONTROL_ID (d2_CurrentElementId)
#define MOUSE_CLICK (io_LeftButtonPressed)
#define MOUSE_DOWN (io_LeftButtonHeld)
#define MOUSE_BUTTON (d2_DialogButtonAction)
#define MOUSE_HANDLED (io_MessageBoxClickPending)
#define MOUSE_FORM_ID (he_ActivePromptActorId)
#define MOUSE_SOUND_BANK (d2_MouseSoundBank)
#define MOUSE_CLICK_SOUND (str_MausclickLinks_s_01)
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x467b80 pushes 0x6280a4 (D18) */
#define MOUSE_ALTERNATE_SOUND ((char*) 0x6280a4)
#else
#define MOUSE_ALTERNATE_SOUND ((char*) 0x67d8f0)
#endif
#define MOUSE_PREVIOUS_BUTTON (d2_MousePreviousButton)
#define MOUSE_PRESSED_CHILD (d2_MousePressedChildId)
#define MOUSE_HOVERED_CONTROL (tp_d2_HoveredControl)
#define MOUSE_PRESSED_RECT (d2_MousePressedRectId)
#define MOUSE_HOVERED_RECT (sv_ActiveSceneDialogId)
#define MOUSE_FONT_HEIGHT (d2_FontHeight)
#endif

/* ADDRESS: GOLDTL 0x00474e80 */
/* ADDRESS: GOLDDETL 0x00467b80 */
/* ADDRESS: GOLD 0x004784b0 */
void d2_ProcessMouseInput(void)
{
	int v4;
	int v7;
	int v6;
	int v8;
	int v2;
	int radio_group_matched;
	unsigned int* form_record;
	int* v5;
	MouseRect* rect;

#if !defined(REBREW_GOLD)
	if (CursorOsBypass != 0) {
		MOUSE_X = *(short*) io_PolledCursorState;
		MOUSE_Y = io_PolledCursorY;
	}
#endif
	MOUSE_ACTION = d2_HitTestGui(MOUSE_X, MOUSE_Y);
	d2_UpdateSelectedControl();
	if (MOUSE_HIT_WINDOW != -1) {
		MOUSE_WINDOW_ID = MOUSE_HIT_WINDOW;
		MOUSE_CHILD_INDEX = -1;
		v5 = (int*) &MOUSE_WINDOW(MOUSE_HIT_WINDOW);
		for (v4 = 0; v4 < MOUSE_DIMENSION((int) v5, 0x1c, 0x2c); v4++) {
			if (((int*) MOUSE_FIELD((int) v5, 0x18, 0x28))[v4] == MOUSE_CONTROL_ID) {
				MOUSE_CHILD_INDEX = v4;
				break;
			}
		}
	}
	else {
		MOUSE_WINDOW_ID = -1;
	}
	d2_UpdateMouseHoverAndScroll();
	if (MOUSE_CLICK != 0) {
		v7 = MOUSE_CONTROL_ID;
		if (MOUSE_ACTION != -1) {
			v4 = (int) &MOUSE_CONTROL(MOUSE_CONTROL_ID);
			if ((MOUSE_FIELD(v4, 0x48, 0x58) != 0 || MOUSE_FIELD(v4, 0x4c, 0x5c) != 0) &&
				MOUSE_FIELD(v4, 0x18, 0x20) != 0x45) {
				MOUSE_BUTTON = MOUSE_ACTION;
				MOUSE_HANDLED = 1;
				form_record = (unsigned int*) MOUSE_FIELD(v4, 0x40, 0x50);
				if (form_record != 0) {
					if (form_record[0x67] != 0 && form_record[0x66] == 0) {
						MOUSE_FORM_ID = *form_record;
					}
				}
				else {
					MOUSE_FORM_ID = -1;
				}
				if (MOUSE_FIELD(v4, 0x48, 0x58) != 0) {
					MOUSE_FIELD(v4, 0x28, 0x38) = MOUSE_FIELD(v4, 0x28, 0x38) ^ 1;
					MOUSE_CONTROL_STATE(MOUSE_CONTROL(MOUSE_CONTROL_ID)) =
						MOUSE_CONTROL_TOGGLE(MOUSE_CONTROL(MOUSE_CONTROL_ID));
					sb_PlayVoice(MOUSE_SOUND_BANK, MOUSE_CLICK_SOUND, 1, 0x3f, 0x7f, 0, 0);
				}
				else if (MOUSE_ACTION == 1) {
					sb_PlayVoice(MOUSE_SOUND_BANK, MOUSE_ALTERNATE_SOUND, 1, 0x3f, 0x7f, 0, 0);
				}
				else {
					sb_PlayVoice(MOUSE_SOUND_BANK, MOUSE_CLICK_SOUND, 1, 0x3f, 0x7f, 0, 0);
				}
				v7 = MOUSE_CONTROL_ID;
				radio_group_matched = 0;
				v4 = 0;
				do {
					if (radio_group_matched != 0) {
						break;
					}
					for (v6 = 0; v6 < MOUSE_RADIO[v4].count; v6++) {
						if (MOUSE_RADIO[v4].ids[v6] == v7) {
							for (v8 = 0; v8 < MOUSE_RADIO[v4].count; v8++) {
								v2 = MOUSE_RADIO[v4].ids[v8];
								if (v2 != v7) {
									MOUSE_SET_RADIO(v2, 0);
								}
								else {
									MOUSE_SET_RADIO(v2, 1);
									MOUSE_RADIO[v4].sel = v8;
								}
								v7 = MOUSE_CONTROL_ID;
							}
							radio_group_matched = 1;
						}
					}
					v4 += 1;
				} while (v4 < 8);
				if (MOUSE_BUTTON != MOUSE_PREVIOUS_BUTTON) {
					MOUSE_PREVIOUS_BUTTON = MOUSE_BUTTON;
				}
				MOUSE_PRESSED_CHILD = MOUSE_CHILD_INDEX;
			}
		}
		if (v7 != -1) {
			MOUSE_HOVERED_CONTROL = (int) &MOUSE_CONTROL(v7);
		}
	}
	else {
		MOUSE_BUTTON = -1;
		MOUSE_HOVERED_CONTROL = 0;
		MOUSE_PRESSED_CHILD = -1;
	}
	MOUSE_PRESSED_RECT = -1;
	MOUSE_HOVERED_RECT = -1;
	for (v7 = 0; v7 < 32; v7++) {
		rect = &MOUSE_RECT_TABLE[v7];
		if (MOUSE_X >= rect->a && MOUSE_X <= rect->a + rect->c && MOUSE_Y >= rect->b && MOUSE_Y <= rect->b + rect->d &&
			rect->used != 0) {
			MOUSE_HOVERED_RECT = v7;
			if (MOUSE_CLICK != 0) {
				MOUSE_PRESSED_RECT = v7;
			}
			break;
		}
	}
	v8 = MOUSE_WINDOW_ID;
	if (v8 != -1) {
		v4 = (int) &MOUSE_WINDOW(v8);
		if (MOUSE_DOWN != 0 && (((unsigned char) MOUSE_FIELD(v4, 0xc, 0x14)) & 0x20) != 0 &&
			MOUSE_X > MOUSE_DIMENSION(v4, 8, 0xc) + MOUSE_DIMENSION(v4, 4, 4) - 0xc) {
			v2 = MOUSE_DIMENSION(v4, 6, 8);
			if (MOUSE_Y > v2 + 0xa) {
				if (MOUSE_Y < v2 + MOUSE_DIMENSION(v4, 0xa, 0x10) - 0xa) {
					v6 = MOUSE_DIMENSION(v4, 0xa, 0x10) - 0x18;
					v7 = ((MOUSE_Y - v2 - 0xc) * MOUSE_FIELD(v4, 0x244, 0x254)) / v6;
					MOUSE_FIELD(v4, 0x248, 0x258) = v7 + 4;
					v7 += 4;
					v2 = v7 / MOUSE_FONT_HEIGHT;
					MOUSE_FIELD(v4, 0x238, 0x248) = v2;
					MOUSE_FIELD(v4, 0x34, 0x44) = MOUSE_FIELD(v4, 0x38 + v2 * 4, 0x48 + v2 * 4);
					if (v7 != MOUSE_FIELD(v4, 0x24c, 0x25c)) {
						MOUSE_SCROLL_CHANGED(v8);
					}
				}
			}
		}
	}
}
