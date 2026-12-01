#include "Develop/Units/d2.v1/g_100f200.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_win.h"
extern int io_PolledCursorState[]; extern short io_PolledCursorY; extern char g_67d908[];
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern D2_RADIO_GROUP g_102cbc4[8];
extern Slot100f200 g_100f200[];
/* Refreshes the current selection/building view state. */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_100f890;
extern int g_100f800;
extern int g_67d388;
extern int g_6b5c8c;
extern int g_772578;
extern int g_100f84c;
extern int g_100f1d0;
extern int tp_d2_HoveredControl;
extern int g_67d8d0;

int __cdecl d2_HitTestGui(int x, int y);
void __cdecl d2_UpdateSelectedControl(void);
void __cdecl d2_UpdateMouseHoverAndScroll(void);
void __cdecl sb_PlayVoice(int handle, char* text, int a, int b, int c, int d, int e);
void __cdecl d2_CreateGuiWindow(int object, int selected);
void __cdecl d2_WindowScrollChangedNoop(int index);

/* ADDRESS: GOLDTL 0x00474e80 */
/* ADDRESS: GOLDDE 0x00467b80 */
void __cdecl d2_ProcessMouseInput(void)
{
	int v4;
	int v7;
	int v6;
	int v8;
	int v2;
	int found;
	unsigned int* v1;
	int* v5;
	Slot100f200* rect;

	if (g_6772c4 != 0) {
		d2_MouseX = *(short*) io_PolledCursorState;
		d2_MouseY = io_PolledCursorY;
	}
	g_100f890 = d2_HitTestGui(d2_MouseX, d2_MouseY);
	d2_UpdateSelectedControl();
	if (g_67d388 != -1) {
		d2_HoveredWindow = g_67d388;
		g_100f800 = -1;
		v4 = 0;
		v7 = ((D2_WIN*) d2_Windows)[g_67d388].count;
		if (v7 > 0) {
			v5 = ((D2_WIN*) d2_Windows)[g_67d388].children;
			do {
				if (*v5 == d2_CurrentElementId) {
					g_100f800 = v4;
					break;
				}
				v4 += 1;
				v5 = v5 + 1;
			} while (v4 < v7);
		}
	} else {
		d2_HoveredWindow = -1;
	}
	d2_UpdateMouseHoverAndScroll();
	if (g_14ce8d8 != 0) {
		v7 = d2_CurrentElementId;
		if (g_100f890 != -1) {
			v4 = (int) &((D2_CONTROL_TL*) d2_Controls)[d2_CurrentElementId];
			if ((*(int*) (v4 + 0x58) != 0 || *(int*) (v4 + 0x5c) != 0) &&
			    *(int*) (v4 + 0x20) != 0x45) {
				d2_DialogButtonAction = g_100f890;
				g_6b5c8c = 1;
				v1 = *(unsigned int**) (v4 + 0x50);
				if (v1 != 0) {
					if (v1[0x67] != 0 && v1[0x66] == 0) {
						g_100f884 = *v1;
					}
				} else {
					g_100f884 = -1;
				}
				if (*(int*) (v4 + 0x58) != 0) {
					*(int*) (v4 + 0x38) = *(int*) (v4 + 0x38) ^ 1;
					((D2_CONTROL_TL*) ((int) d2_Controls))[d2_CurrentElementId].value_03c =
						((D2_CONTROL_TL*) ((int) d2_Controls))[d2_CurrentElementId].value_038;
					sb_PlayVoice(g_772578, g_67d908, 1, 0x3f, 0x7f, 0, 0);
				} else if (g_100f890 != 1) {
					sb_PlayVoice(g_772578, g_67d908, 1, 0x3f, 0x7f, 0, 0);
				} else {
					sb_PlayVoice(g_772578, (char*) 0x67d8f0, 1, 0x3f, 0x7f, 0, 0);
				}
				v7 = d2_CurrentElementId;
				found = 0;
				for (v4 = 0; found == 0 && v4 < 8; v4++) {
					for (v6 = 0; v6 < g_102cbc4[v4].count; v6++) {
						if (g_102cbc4[v4].ids[v6] == v7) {
							for (v8 = 0; v8 < g_102cbc4[v4].count; v8++) {
								v2 = g_102cbc4[v4].ids[v8];
								if (v2 != v7) {
									d2_CreateGuiWindow(v2, 0);
								} else {
									d2_CreateGuiWindow(v2, 1);
									g_102cbc4[v4].sel = v8;
								}
								v7 = d2_CurrentElementId;
							}
							found = 1;
						}
					}
				}
				if (d2_DialogButtonAction != g_100f84c) {
					g_100f84c = d2_DialogButtonAction;
				}
				g_100f1d0 = g_100f800;
			}
		}
		if (v7 != -1) {
			tp_d2_HoveredControl = (int) &((D2_CONTROL_TL*) d2_Controls)[v7];
		}
	} else {
		d2_DialogButtonAction = -1;
		tp_d2_HoveredControl = 0;
		g_100f1d0 = -1;
	}
	g_67d8d0 = -1;
	g_67d8d4 = -1;
	v7 = 0;
	rect = g_100f200;
	do {
		if (d2_MouseX >= rect->a &&
		    d2_MouseX <= rect->a + rect->c &&
		    d2_MouseY >= rect->b &&
		    d2_MouseY <= rect->b + rect->d &&
		    rect->used != 0) {
			g_67d8d4 = v7;
			if (g_14ce8d8 != 0) {
				g_67d8d0 = v7;
			}
			break;
		}
		rect++;
		v7 += 1;
	} while (rect < g_100f200 + 32);
	v8 = d2_HoveredWindow;
	if (v8 != -1) {
		v4 = (int) &d2_Windows[v8];
		if (g_14ce8d0 != 0 &&
		    (*(unsigned char*) (v4 + 0x14) & 0x20) != 0 &&
		    d2_MouseX > *(int*) (v4 + 0xc) + *(int*) (v4 + 4) - 0xc) {
			v2 = *(int*) (v4 + 8);
			if (d2_MouseY > v2 + 0xa) {
				v6 = *(int*) (v4 + 0x10);
				if (d2_MouseY < v6 + v2 - 0xa) {
					v6 -= 0x18;
					*(int*) (v4 + 0x258) = v7 = ((d2_MouseY - v2 - 0xc) * *(int*) (v4 + 0x254)) / v6 + 4;
					v2 = v7 / d2_FontHeight;
					*(int*) (v4 + 0x248) = v2;
					*(int*) (v4 + 0x44) = *(int*) (v4 + 0x48 + v2 * 4);
					if (v7 != *(int*) (v4 + 0x25c)) {
						d2_WindowScrollChangedNoop(v8);
					}
				}
			}
		}
	}
}
