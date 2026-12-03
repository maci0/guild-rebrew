extern char gm_EntitySlotTable[];
extern char gm_CityDisplayNames[];
extern char gm_GameTime[];
extern char g_6a5e78[];
extern char g_6a5e60[];
extern char g_6a5e40[];
extern char g_6a5e24[];
extern char g_6a5e10[];
extern char g_6a5e00[];
extern char g_6a438c[];
extern char g_6a5de0[];
extern char g_6a5dcc[];
extern char g_6a5da8[];
extern char g_6a5d3c[];
extern char g_6a5d20[];
extern char g_6a5d04[];
extern char g_6a5ce8[];
extern char g_6a5ccc[];
extern char g_67d908[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char gm_InWorldHud;
extern char g_7749e8;
extern int tp_d2_ActiveHudSlot;
extern unsigned char gm_ActiveTownIndex;
extern int g_100f884;
extern int d2_DialogButtonAction;
#include "Develop/DieGildeAddOn/game/entity_record.h"
int __cdecl gm_CompareGameTime(char*, char*);
char* __cdecl gm_LookupEntityRecordById(int);
void __cdecl d2_CreateActionPopupSlot(char*, int, int, char*, int);
void __cdecl d2_CloseActionPopup(char*);
void __cdecl he_FreeAction(char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, char*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl d3snd_QueueSound(int, int, char*, int, int);
int __cdecl io_AppendText(char*, ...);

/* ADDRESS: GOLDTL 0x00554f00 */
/* ADDRESS: GOLDDE 0x0053b2b0 */
void __cdecl he_RunTitleGrantEvent(char* obj)
{
	ENTITY_RECORD_VIEW* rec;
	char* h;
	ENTITY_RECORD_VIEW* p;
	char* name;

	rec = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 8)];
	if (gm_LocalPlayerSlot != *(unsigned short*) (obj + 8)) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	name = obj + 0x52;
	if (gm_CompareGameTime(name, gm_GameTime) == 1) {
		return;
	}
	p = (ENTITY_RECORD_VIEW*) gm_LookupEntityRecordById(*(int*) (obj + 0xb0));
	if (*(int*) (obj + 0x70) == -2 || *(int*) (obj + 0x70) == -1 || rec->entity_index == 0xffff || p == 0) {
		if (*(int*) (obj + 0x74) != 0) {
			d2_CloseActionPopup(obj);
		}
		he_FreeAction(obj);
		return;
	}
	switch (*(int*) (obj + 0x70)) {
	case 0:
		if (*(char**) (obj + 0x74) == 0) {
			if (p == rec) {
				d2_CreateActionPopupSlot(obj, 0, 0, g_6a5e78, 0x5fd);
			} else {
				d2_CreateActionPopupSlot(obj, 0, 0, g_6a5e60, 0x5fe);
			}
		}

		h = *(char**) (obj + 0x74);
		if (h == 0) {
			he_FreeAction(obj);
			return;
		}
		d2_CenterDialogWindows(*(int*) (h + 8));
		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 1);
		if (p == rec) {
			if (*(int*) (obj + 0xb4) == 0) {
				cm_BeginPacketFieldDelta((char*) p, p->entity_id);
				cm_AppendPacketFieldDelta(1, 1, 0xd, obj + 0xac);
				cm_RequestChangeAttribute();
				*(int*) (obj + 0xb4) = 1;
			}
			if (*(unsigned char*) (obj + 0xac) == 9) {
				io_AppendText((char*) (0x42a3), name);
			} else if (*(unsigned char*) (obj + 0xac) == 8) {
				io_AppendText((char*) (0x42a1), name);
			} else if (*(unsigned char*) (obj + 0xac) == 7) {
				io_AppendText((char*) (0x429f), name);
			} else if (*(unsigned char*) (obj + 0xac) != 2) {
				io_AppendText((char*) (0x1617),
					((char (*)[0x2f4]) gm_CityDisplayNames)[gm_ActiveTownIndex],
					name, p->entity_index,
					(p->gender == 0)
						? (*(unsigned char*) (obj + 0xac) + 0x114)
						: (*(unsigned char*) (obj + 0xac) + 0x11e));
			} else {
				io_AppendText((char*) (0x1618),
					((char (*)[0x2f4]) gm_CityDisplayNames)[gm_ActiveTownIndex],
					name, p->entity_index,
					(p->gender != 0) ? 0x120 : 0x116);
			}
			if (*(unsigned char*) (obj + 0xac) == 2) {
				d3snd_QueueSound(-7, 0, g_6a5e40, 0, 0x64);
				d3snd_QueueSound(-8, 0, g_6a5e24, 0, 0xfa);
				d3snd_QueueSound(-8, 0, (p->gender == 0) ? g_6a5e10 : g_6a5e00, *(unsigned char*) (obj + 0xac), 0x64);
				d3snd_QueueSound(-7, 0, g_67d908, -1, 0);
			} else {
				if (*(unsigned char*) (obj + 0xac) <= 3) {
					d3snd_QueueSound(-7, 0, g_6a5e40, 0, 0x64);
				} else if (*(unsigned char*) (obj + 0xac) < 6) {
					d3snd_QueueSound(-7, 0, g_6a5de0, 0, 0x64);
				} else {
					d3snd_QueueSound(-7, 0, g_6a438c, 0, 0x64);
				}
				if (*(unsigned char*) (obj + 0xac) < 7) {
					d3snd_QueueSound(-8, 0, g_6a5dcc, 0, 0xfa);
					d3snd_QueueSound(-8, 0, (p->gender == 0) ? g_6a5e10 : g_6a5e00, *(unsigned char*) (obj + 0xac), 0x64);
				} else if (*(unsigned char*) (obj + 0xac) == 7) {
					d3snd_QueueSound(-7, 0, g_6a5da8, -1, 0x64);
				} else if (*(unsigned char*) (obj + 0xac) == 8) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_03", -1, 0x64);
				} else if (*(unsigned char*) (obj + 0xac) == 9) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_04", -1, 0x64);
				}
				d3snd_QueueSound(-7, 0, g_67d908, -1, 0);
			}
		} else {
			if (*(unsigned char*) (obj + 0xac) == 9) {
				io_AppendText((char*) (0x42a4), p->entity_index, (p->gender != 0) ? 0x127 : 0x11d, p->entity_index);
			} else if (*(unsigned char*) (obj + 0xac) == 8) {
				io_AppendText((char*) (0x42a2), p->entity_index, (p->gender != 0) ? 0x126 : 0x11c, p->entity_index);
			} else if (*(unsigned char*) (obj + 0xac) == 7) {
				io_AppendText((char*) (0x42a0), p->entity_index, (p->gender != 0) ? 0x125 : 0x11b, p->entity_index);
			} else if (*(unsigned char*) (obj + 0xac) != 2) {
				io_AppendText((char*) (0x161a), p->entity_index, p->entity_index,
					(p->gender == 0)
						? (*(unsigned char*) (obj + 0xac) + 0x114)
						: (*(unsigned char*) (obj + 0xac) + 0x11e),
					p->entity_index);
			} else {
				io_AppendText((char*) (0x161b), p->entity_index);
			}
			if (*(unsigned char*) (obj + 0xac) == 2) {
				d3snd_QueueSound(-8, 0, g_6a5d3c, 0, 0x64);
			} else if (*(unsigned char*) (obj + 0xac) < 7) {
				d3snd_QueueSound(-8, 0, g_6a5d20, 0, 0x64);
				d3snd_QueueSound(-8, 0, (p->gender == 0) ? g_6a5e10 : g_6a5e00, *(unsigned char*) (obj + 0xac), 0x64);
			} else if (*(unsigned char*) (obj + 0xac) == 7) {
				d3snd_QueueSound(-7, 0, g_6a5d04, -1, 0x64);
			} else if (*(unsigned char*) (obj + 0xac) == 8) {
				d3snd_QueueSound(-7, 0, g_6a5ce8, -1, 0x64);
			} else if (*(unsigned char*) (obj + 0xac) == 9) {
				d3snd_QueueSound(-7, 0, g_6a5ccc, -1, 0x64);
			}
		}

		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 2);
		io_AppendText((char*) (0x161c));
		*(int*) (obj + 0x70) = 1;
		break;
	case 1:
		h = *(char**) (obj + 0x74);
		if (h == 0) {
			*(int*) (obj + 0x70) = 0;
			return;
		}
		if (g_100f884 != *(int*) (h + 8) && g_7749e8 == 0) {
			return;
		}
		if (d2_DialogButtonAction == 2) {
			d2_CloseActionPopup(obj);
			he_FreeAction(obj);
			return;
		}
		if (g_7749e8 == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != (int) h) {
			return;
		}
		g_7749e8 = 0;
		d2_CloseActionPopup(obj);
		he_FreeAction(obj);
		break;
	}
}
