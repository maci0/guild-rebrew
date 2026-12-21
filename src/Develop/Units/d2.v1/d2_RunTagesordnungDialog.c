#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/dynamic_entity_save.h"
#include "Develop/Units/d2.v1/d2_gui.h"

int amt_FindOfficeSlotsByKind(int, int, char*);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x005c1f60 */
/* ADDRESS: GOLDDE 0x005c1e10 */
void d2_RunTagesordnungDialog(int officeKind, int unused, int level)
{
	char rec[0x90];
	ENTITY_SLOT* s;
	ENTITY_SLOT* otherEntity;
	unsigned short* h;
	unsigned short* pick[4];
	int dialog;
	int officeTextId;
	int officeMask;
	int n;
	int i;
	int any;
	int j;
	int k;
	int found;
	int w;

	n = amt_FindOfficeSlotsByKind(officeKind, 6, rec);
	if (n <= 0) {
		return;
	}
	dialog = d2_LoadForm(0, 0, "special\\tagesordnung");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 4);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 3);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 5);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (officeKind + 0x13a3));
	d2_SetForm(dialog, 2);
	io_AppendText((char*) (0x139e));
	found = 0;
	for (i = 0; i < n; i++) {
		if (rec[i * 0x18 + 0x10] == 2) {
			s = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 4));
			otherEntity = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 0x14));
			if (s != 0 && otherEntity != 0) {
				found |= 1;
				if (s->gender.c == 0) {
					officeTextId = *(unsigned char*) (rec + i * 0x18 + 8) + 0x253;
				}
				else {
					officeTextId = *(unsigned char*) (rec + i * 0x18 + 8) + 0x27b;
				}
				io_AppendText((char*) (0x139f), otherEntity->entity_index.u16, s->entity_index.u16, officeTextId);
			}
		}
	}
	if (found == 0) {
		io_AppendText((char*) (0x139d));
	}
	d2_SetForm(dialog, 3);
	if (officeKind < 8) {
		io_AppendText((char*) (0x13a0));
		any = 0;
		for (j = 0; j < n; j++) {
			if (rec[j * 0x18 + 0x10] == 3) {
				found = 0;
				any |= 1;
				io_AppendText((char*) (0x13a1), *(unsigned char*) (rec + j * 0x18 + 8) + 0x253);
				k = 0;
				h = (unsigned short*) gm_EntitySlotTable;
				do {
					if (k >= 4) {
						break;
					}
					if (*(unsigned char*) ((char*) h + 0x168) == *(unsigned char*) (rec + j * 0x18 + 8)) {
						found |= 1;
						io_AppendText((char*) ((int) "$A$Z%1N2"), *h);
						k += 1;
					}
					h = (unsigned short*) ((char*) h + 0x21c);
				} while ((int) h < (int) &ls_DynamicEntitySaveEntries);
				if (found == 0) {
					io_AppendText((char*) (0x139d));
				}
			}
		}
	}
	else {
		k = amt_GetSpecialOfficeId();
		officeMask = 0;
		pick[0] = 0;
		pick[1] = 0;
		pick[2] = 0;
		pick[3] = 0;
		if (k != 0) {
			if (k == 0x24) {
				officeMask = 0x8000;
			}
			else if (k != 0x25) {
				officeMask = 0x4000;
			}
			else {
				officeMask = 0x10000;
			}
		}
		i = 0;
		h = (unsigned short*) gm_EntitySlotTable;
		do {
			if ((int) h >= (int) &ls_DynamicEntitySaveEntries) {
				break;
			}
			if ((*(unsigned int*) ((char*) h + 0x1cc) & officeMask) != 0) {
				pick[i] = h;
				i += 1;
			}
			h = (unsigned short*) ((char*) h + 0x21c);
		} while (i < 4);
		any = i;
		io_AppendText((char*) (0x13a2));
		if (k != 0) {
			io_AppendText((char*) (0x13a3), k + 0x253);
			for (j = 0; j < i; j++) {
				if (j == 0) {
					io_AppendText((char*) ((int) "$2A$Z%1N2"), *pick[0]);
				}
				else {
					io_AppendText((char*) ((int) "$A$Z%1N2"), *pick[j]);
				}
			}
		}
	}
	if (any == 0) {
		io_AppendText((char*) (0x139d));
	}
	do {
		if (*&io_RightButtonReleased != 0) {
			*&d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_OpenTagesordnungDialog, 0x657c7) != 0);
	d2_DestroyForm(dialog);
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/loadsave/dynamic_entity_save.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int amt_FindOfficeSlotsByKind(int, int, char*);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005ce110 */
/* ADDRESS: GOLDDETL 0x005afba0 */
void d2_RunTagesordnungDialog(int a0, int a1, int level)
{
	char rec[0x90];
	ENTITY_SLOT* s;
	ENTITY_SLOT* otherEntity;
	unsigned short* h;
	unsigned short* pick[4];
	int dialog;
	int v9;
	int n;
	int i;
	int any;
	int j;
	int k;
	int found;
	int w;

	n = amt_FindOfficeSlotsByKind(a0, 6, rec);
	if (n <= 0) {
		return;
	}
	dialog = d2_LoadForm(0, 0, "special\\tagesordnung");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 4);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 3);
	w = d2_CurrentWindowId;
	d2_SetForm(dialog, 5);
	d2_AddWindowScrollButtons(0xffffffff, 0xffffffff, d2_CurrentWindowId, w, 0x767);
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (a0 + 0x13a3));
	d2_SetForm(dialog, 2);
	io_AppendText((char*) (0x139e));
	found = 0;
	for (i = 0; i < n; i++) {
		if (rec[i * 0x18 + 0x10] == 2) {
			s = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 4));
			otherEntity = gm_LookupEntityRecordById(*(int*) (rec + i * 0x18 + 0x14));
			if (s != 0 && otherEntity != 0) {
				found |= 1;
				if (s->gender.c == 0) {
					v9 = *(unsigned char*) (rec + i * 0x18 + 8) + 0x253;
				}
				else {
					v9 = *(unsigned char*) (rec + i * 0x18 + 8) + 0x27b;
				}
				io_AppendText((char*) (0x139f), otherEntity->entity_index.u16, s->entity_index.u16, v9);
			}
		}
	}
	if (found == 0) {
		io_AppendText((char*) (0x139d));
	}
	d2_SetForm(dialog, 3);
	if (a0 < 8) {
		io_AppendText((char*) (0x13a0));
		any = 0;
		for (j = 0; j < n; j++) {
			if (rec[j * 0x18 + 0x10] == 3) {
				found = 0;
				any |= 1;
				io_AppendText((char*) (0x13a1), *(unsigned char*) (rec + j * 0x18 + 8) + 0x253);
				k = 0;
				h = (unsigned short*) gm_EntitySlotTable;
				do {
					if (k >= 4) {
						break;
					}
					if (*(unsigned char*) ((char*) h + 0x168) == *(unsigned char*) (rec + j * 0x18 + 8)) {
						found |= 1;
						io_AppendText((char*) ((int) "$A$Z%1N2"), *h);
						k += 1;
					}
					h = (unsigned short*) ((char*) h + 0x21c);
				} while ((int) h < (int) &ls_DynamicEntitySaveEntries);
				if (found == 0) {
					io_AppendText((char*) (0x139d));
				}
			}
		}
	}
	else {
		k = amt_GetSpecialOfficeId();
		v9 = 0;
		pick[0] = 0;
		pick[1] = 0;
		pick[2] = 0;
		pick[3] = 0;
		if (k != 0) {
			if (k == 0x24) {
				v9 = 0x8000;
			}
			else if (k != 0x25) {
				v9 = 0x4000;
			}
			else {
				v9 = 0x10000;
			}
		}
		i = 0;
		h = (unsigned short*) gm_EntitySlotTable;
		do {
			if ((int) h >= (int) &ls_DynamicEntitySaveEntries) {
				break;
			}
			if ((*(unsigned int*) ((char*) h + 0x1cc) & v9) != 0) {
				pick[i] = h;
				i += 1;
			}
			h = (unsigned short*) ((char*) h + 0x21c);
		} while (i < 4);
		any = i;
		io_AppendText((char*) (0x13a2));
		if (k != 0) {
			io_AppendText((char*) (0x13a3), k + 0x253);
			for (j = 0; j < i; j++) {
				if (j == 0) {
					io_AppendText((char*) ((int) "$2A$Z%1N2"), *pick[0]);
				}
				else {
					io_AppendText((char*) ((int) "$A$Z%1N2"), *pick[j]);
				}
			}
		}
	}
	if (any == 0) {
		io_AppendText((char*) (0x139d));
	}
	do {
		if (*&io_RightButtonReleased != 0) {
			*&d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_OpenTagesordnungDialog, 0x657c7) != 0);
	d2_DestroyForm(dialog);
}
#endif
