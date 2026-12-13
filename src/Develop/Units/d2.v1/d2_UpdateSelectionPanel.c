#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#ifdef REBREW_GOLD
typedef GuiWin D2_WIN;
typedef D2_CONTROL_GOLD D2_CONTROL_TL;
#include "Develop/Units/d2.v1/gold_window.h"
#define SELECTION_WINDOWS d2_Windows
#define SELECTION_CONTROLS d2_Controls
#define SELECTION_PROGRESS value_1e4
#define SELECTION_VALUE_A value_04c
#define SELECTION_VALUE_B value_05c
#else
#define SELECTION_WINDOWS d2_Windows
#define SELECTION_CONTROLS d2_Controls
#define SELECTION_PROGRESS value_1f4
#define SELECTION_VALUE_A value_05c
#define SELECTION_VALUE_B value_06c
#endif
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern int d2_InfoPanelBuildingIconId;
extern int d2_InfoPanelSlotIconIds[4];
extern int d2_TransporterPanelWinId;
extern int d2_PersonPanelPortraitId;
extern int d2_InfoPanelTradeRouteBtnId;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char* d2_SelectedBuilding;
extern int* d2_SelectedItem;
extern char* lpObjektePROT;
#ifndef REBREW_GOLD
#endif



extern char str_Z_s_A_s[];
extern char str_Z_s_A_s_A_s[];
extern char str_C_s_i[];
extern char str_Y_Z_s[];

int gm_GetEntityMood(char* a);
void d2_SetForm(int h, int mode);
int io_AppendText(char*, ...);
void io_FormatEntityNameMarkup(int id, int a, int b, char* out);
char* he_StartHandlungSearch(int a, int b, int c, int d, int e);
int gm_GetElapsedMinutes(void* a, void* b);
void gm_AddTime(void* p, int a, int b, int c);
int d2_AddElementToWindow(int x, int y, int kind, int owner);
int d2_ClearWindowChildren(int win, int keep);
void d2_RunTradeRouteEditor(char* e);
char* gm_StartFilteredEntitySearch(int a, int b, int c);
char* gm_QueryEntities(int a, int b, int c, ...);
char* gm_NextEntityQueryMatch(void);
int gm_GetMsgField(int a, int b);
int sprintf(char* buf, char* fmt, ...);
#include "Develop/DieGildeAddOn/game/client_data.h"
/* ADDRESS: GOLDTL 0x0052ea30 */
/* ADDRESS: GOLDDE 0x005173c0 */
void d2_UpdateSelectionPanel(void)
{
	char name[256];
	char buf[0x40];
	int kinds[8];
	pos14_7f4c00 pos;
	int pct;
	int i;
	int k;
	int x;
	int y;
	unsigned short flags;
	char* e;
	char* s;
	char* p;
	unsigned char c;
	int n;
	float ratio;

	ratio = 0.0f;
	if (d2_InfoPanelFormId == -1) {
		return;
	}
	if (d2_SelectedBuilding != 0 && d2_CurrentValueBar != -1 && d2_InfoPanelBuildingIconId != -1) {
		pct = gm_GetEntityMood(d2_SelectedBuilding);
		d2_SetForm(d2_InfoPanelFormId, 1);
		io_AppendText(str_dollar_C);
		if (*d2_SelectedBuilding != 0x47) {
			io_FormatEntityNameMarkup(*(unsigned short*) (d2_SelectedBuilding + 0x27), 2, 1, name);
			if (d2_SelectedBuilding[5] != 0) {
				io_AppendText(str_Z_s_A_s_A_s, name, *d2_SelectedBuilding * 0xe + 0x48e, d2_SelectedBuilding + 5);
			}
			else {
				io_AppendText(str_Z_s_A_s, name, *d2_SelectedBuilding * 0xe + 0x48e);
			}
		}
		else {
			io_AppendText(str_Z_s_A_s, (char*) 0x870, gm_TownTable + *(int*) (d2_SelectedBuilding + 0x65) * 0x2f4);
		}
		d2_SetElementValue(d2_CurrentValueBar, 0, 100, pct);
		flags = *(unsigned short*) (d2_SelectedBuilding + 0x5a);
		if (flags & 4) {
			e = he_StartHandlungSearch(2, 0, 0x1c, 3, *(int*) (d2_SelectedBuilding + 1));
			if (e == 0) {
				return;
			}
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, e + 0xb8);
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime) / ratio;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			if (d2_InfoPanelSlotIconIds[0] == -1) {
				d2_SetForm(d2_InfoPanelFormId, 0);
				d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
					((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
					0x4c,
					0x4ff,
					d2_CurrentWindowId
				);
			}
			return;
		}
		if (flags & 1) {
			e = he_StartHandlungSearch(2, 0, 0xd, 3, *(int*) (d2_SelectedBuilding + 1));
			ratio = 0.05f;
			if (e != 0) {
				if (*(int*) (e + 0x70) >= 4) {
					ratio = (float) *(int*) (e + 0xc8) / (float) *(int*) (e + 0xc4);
				}
				ratio = (ratio < dbl_0_01) ? dbl_0_01 : ratio;
				if (d2_InfoPanelSlotIconIds[0] == -1) {
					d2_SetForm(d2_InfoPanelFormId, 0);
					d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
						((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
						0x4c,
						0x4ff,
						d2_CurrentWindowId
					);
				}
			}
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			return;
		}
		if (flags & 0x40) {
			e = he_StartHandlungSearch(2, 0, 0x1e, 3, *(int*) (d2_SelectedBuilding + 1));
			if (e == 0) {
				return;
			}
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, e + 0x52);
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime) / ratio;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			if (d2_InfoPanelSlotIconIds[0] == -1) {
				d2_SetForm(d2_InfoPanelFormId, 0);
				d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
					((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
					0x4c,
					0x4ff,
					d2_CurrentWindowId
				);
			}
			return;
		}
		if (flags & 0x80) {
			e = he_StartHandlungSearch(2, 0, 0x1f, 3, *(int*) (d2_SelectedBuilding + 1));
			if (e == 0) {
				return;
			}
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, e + 0x52);
			ratio = (float) gm_GetElapsedMinutes(e + 0x44, (char*) &gm_GameTime) / ratio;
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_InfoPanelBuildingIconId].SELECTION_PROGRESS.real = ratio;
			if (d2_InfoPanelSlotIconIds[0] == -1) {
				d2_SetForm(d2_InfoPanelFormId, 0);
				d2_InfoPanelSlotIconIds[0] = d2_AddElementToWindow(
					((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1) + 0x2f,
					0x4c,
					0x4ff,
					d2_CurrentWindowId
				);
			}
			return;
		}
		if (d2_InfoPanelSlotIconIds[0] != -1) {
			d2_DestroyElement(d2_InfoPanelSlotIconIds[0]);
			d2_InfoPanelSlotIconIds[0] = -1;
		}
		return;
	}

	if (d2_SelectedPerson != 0) {
		s = (char*) d2_SelectedPerson;
		if (sv_SelectedPersonCount < 2 && s != 0) {
			d2_SetForm(d2_InfoPanelFormId, 1);
			pct = (gm_GetEntityHealthRatio(s) * dbl_100_0);
			io_FormatEntityNameMarkup(*(unsigned short*) s, 1, 4, name);
			io_AppendText(str_C_s_i, name, pct);
		}
		if (*(int*) (s + 0x16c) != 0 && *(unsigned short*) (*(int*) (s + 0x16c) + 0x27) == gm_LocalPlayerSlot &&
			sv_SelectedPersonCount < 2) {
			for (p = (char*) d2_InfoPanelSlotIconIds; (int) p < (int) &d2_TransporterPanelWinId; p += 4) {
				if (*(int*) p != -1) {
					d2_DestroyElement(*(int*) p);
					*(int*) p = -1;
				}
			}
			d2_SetForm(d2_InfoPanelFormId, 0);
			x = ((((D2_WIN*) SELECTION_WINDOWS)[d2_CurrentWindowId].width - 0x30) >> 1);
			n = d2_GetEntityGearIcons(s, kinds);
			i = 0;
			if (n > 0) {
				x += 0x32;
				y = 0x38;
				do {
					if (kinds[i] >= 0xdf && kinds[i] < 0x3bb) {
						d2_InfoPanelSlotIconIds[i] = d2_AddWindowImage(x, y, kinds[i], d2_CurrentWindowId, -2);
					}
					else {
						d2_InfoPanelSlotIconIds[i] = d2_AddElementToWindow(x, y, kinds[i], d2_CurrentWindowId);
					}
					i++;
					y += 0x1a;
				} while (i < n);
			}
			p = *(char**) (s + 0x17c);
			if (p == 0) {
				if (d2_PersonPanelPortraitId == -1) {
					return;
				}
				((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_PersonPanelPortraitId].SELECTION_PROGRESS.bits = 0;
				return;
			}
			if (d2_PersonPanelPortraitId == -1) {
				return;
			}
			c = *p;
			if (c == 0x8f) {
				n = gm_GetElapsedMinutes(p + 0x44, p + 0xb8);
				if ((float) n != 0.0f) {
					ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
				}
				else {
					ratio = (float) n;
				}
			}
			else if (c == 0x16) {
				n = gm_GetElapsedMinutes(p + 0x44, p + 0xb8);
				if ((float) n != 0.0f) {
					ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
				}
				else {
					ratio = (float) n;
				}
			}
			else if (c == 0x40) {
				if (*(int*) (p + 0x70) < 2) {
					ratio = 0.01f;
				}
				else if (*(int*) (p + 0x70) == 2) {
					n = gm_GetElapsedMinutes(p + 0x44, p + 0x52);
					if ((float) n != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
					}
					else {
						ratio = (float) n;
					}
				}
			}
			else if (c == 0x61) {
				pos = *(pos14_7f4c00*) (p + 0xc4);
				gm_AddTime(&pos, 8, 0, 0);
				n = gm_GetElapsedMinutes(p + 0xc4, &pos);
				if ((float) n != 0.0f) {
					ratio = (float) gm_GetElapsedMinutes(p + 0xc4, (char*) &gm_GameTime) / (float) n;
				}
				else {
					ratio = (float) n;
				}
			}
			else if (c == 0x43) {
				pos = *(pos14_7f4c00*) (p + 0x44);
				gm_AddTime(&pos, 0x18, 0, 0);
				n = gm_GetElapsedMinutes(p + 0x44, &pos);
				if ((float) n != 0.0f) {
					ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
				}
				else {
					ratio = (float) n;
				}
			}
			else if (c == 0x62) {
				if (*(int*) (p + 0x70) < 4) {
					ratio = 0.01f;
				}
				else if (*(int*) (p + 0x70) == 4) {
					pos = *(pos14_7f4c00*) (p + 0x44);
					gm_AddTime(&pos, 0x60, 0, 0);
					n = gm_GetElapsedMinutes(p + 0x44, &pos);
					if ((float) n != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
					}
					else {
						ratio = (float) n;
					}
				}
			}
			else if (c == 0x65) {
				if (*(int*) (p + 0x70) < 2) {
					ratio = 0.01f;
				}
				else {
					pos = *(pos14_7f4c00*) (p + 0x44);
					gm_AddTime(&pos, 0x18, 0, 0);
					n = gm_GetElapsedMinutes(p + 0x44, &pos);
					if ((float) n != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
					}
					else {
						ratio = (float) n;
					}
				}
			}
			else if (c == 0x48) {
				if (*(int*) (p + 0x70) < 1) {
					ratio = 0.01f;
				}
				else if (*(int*) (p + 0x70) == 1) {
					n = gm_GetElapsedMinutes(p + 0x44, p + 0xcc);
					if ((float) n != 0.0f) {
						ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
					}
					else {
						ratio = (float) n;
					}
				}
			}
			else if (c == 0x6c) {
				n = gm_GetElapsedMinutes(p + 0x44, p + 0xb4);
				if ((float) n != 0.0f) {
					ratio = (float) gm_GetElapsedMinutes(p + 0x44, (char*) &gm_GameTime) / (float) n;
				}
				else {
					ratio = (float) n;
				}
			}
			((D2_CONTROL_TL*) (SELECTION_CONTROLS))[d2_PersonPanelPortraitId].SELECTION_PROGRESS.real = ratio;
			return;
		}
		for (p = (char*) d2_InfoPanelSlotIconIds; (int) p < (int) &d2_TransporterPanelWinId; p += 4) {
			if (*(int*) p != -1) {
				d2_DestroyElement(*(int*) p);
				*(int*) p = -1;
			}
		}
		return;
	}

	if (d2_TransporterPanelWinId == -1 || d2_SelectedItem == 0) {
		for (p = (char*) d2_InfoPanelSlotIconIds; (int) p < (int) &d2_TransporterPanelWinId; p += 4) {
			if (*(int*) p != -1) {
				d2_DestroyElement(*(int*) p);
				*(int*) p = -1;
			}
		}
		return;
	}
	for (p = (char*) d2_InfoPanelSlotIconIds; (int) p < (int) &d2_TransporterPanelWinId; p += 4) {
		if (*(int*) p != -1) {
			d2_DestroyElement(*(int*) p);
			*(int*) p = -1;
		}
	}
	if (d2_SelectedItem == 0) {
		return;
	}
	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) d2_SelectedItem].kind) != 0x1d) {
		return;
	}
	if (d2_InfoPanelTradeRouteBtnId != -1 && d2_DialogButtonAction != -1 &&
		d2_CurrentElementId == d2_InfoPanelTradeRouteBtnId && (main_LoopFlags & 0x2000)) {
		d2_RunTradeRouteEditor((char*) d2_SelectedItem);
	}
	if (d2_CurrentValueBar != -1) {
		d2_SetElementValue(d2_CurrentValueBar, 0, 100, *((unsigned char*) d2_SelectedItem + 0x12));
	}
	d2_SetForm(d2_InfoPanelFormId, 2);
	for (p = (char*) d2_InfoPanelSlotIconIds; (int) p < (int) &d2_TransporterPanelWinId; p += 4) {
		if (*(int*) p != -1) {
			d2_DestroyElement(*(int*) p);
			*(int*) p = -1;
		}
	}
	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	e = *(char**) ((char*) d2_SelectedItem + 0x24);
	if (e != 0) {
		s = gm_StartFilteredEntitySearch(1, 1, *(int*) (e + 0xb4));
		if (s != 0) {
			io_AppendText(str_Y_Z_s, (unsigned char) *s * 0xe + 0x48e);
		}
	}
	e = gm_QueryEntities(*(int*) ((char*) d2_SelectedItem + 0x14), 1, 0, 0x1dd);
	if (e == 0) {
		return;
	}
	s = gm_QueryEntities(*(int*) (e + 0x14), 1, 5);
	if (s == 0) {
		return;
	}
	p = (char*) d2_InfoPanelSlotIconIds;
	i = 3;
	while (s != 0 && i < 0x83) {
		*(int*) p = d2_AddWindowImage(i, 0x28, *(unsigned short*) s + 0xdf, d2_CurrentWindowId, -2);
		sprintf(buf, "%i", gm_GetMsgField((int) e, (int) s));
		n = d2_ShowTxt(i - 2, 0x1c, buf, d2_CurrentWindowId);
		((D2_CONTROL_TL*) (SELECTION_CONTROLS))[n].SELECTION_VALUE_A = 1;
		((D2_CONTROL_TL*) (SELECTION_CONTROLS))[n].SELECTION_VALUE_B = 1;
		((D2_CONTROL_TL*) (SELECTION_CONTROLS))[n].width = 0x20;
		s = gm_NextEntityQueryMatch();
		i += 0x20;
		p += 4;
	}
	return;
}
unsigned char _dpad_7e2760[828];
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7e2aa0[2848];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7e2aa4[28];
unsigned char _dpad_7e2b80[1344];
unsigned char _dpad_7e3140[1152];
#endif
