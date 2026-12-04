#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/bard_event.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_SlotTableKindView[];
extern char g_6b8010[];
extern char str_empty[];
extern char g_67d444[];

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

unsigned short __cdecl gm_RandomMod(int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl he_FreeAction(char*);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, void*);
void __cdecl gm_AddTime(char*, int, int, int);
int __cdecl gm_PickRandomGedicht(short);
BARD_EVENT* __cdecl gm_GetBardEventEntry(short);
EVT_SCRIPT_RECORD* __cdecl evt_FindScriptById(int);
EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(char*);
void __cdecl evt_CallScriptFunction(char*, int, int);
void __cdecl evt_RequestScriptExit(char*);
void __cdecl d3_SelectSceneContext(int, int);
int __cdecl sprintf(char*, const char*, ...);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl d3_FreeEventGfxSlot(int);

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x00555d30 */
/* ADDRESS: GOLDDE 0x0053c0e0 */
void __cdecl he_RunBardeEvent(char* obj)
{
	char buf[0x200];
	char* p;
	EVT_SCRIPT_RECORD* e;
	EVT_SCRIPT_RECORD* q;
	BARD_EVENT* x;
	int t;
	int id;
	int* base;
	int j;

	if (((HE_ACTION_RECORD*) obj)->f_70 == -1 || ((HE_ACTION_RECORD*) obj)->f_70 == -2) {
		he_FreeAction(obj);
		return;
	}
	if (((HE_ACTION_RECORD*) obj)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->f_84) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) obj)->f_84 = -1;
	switch (((HE_ACTION_RECORD*) obj)->f_70) {
	case 0:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			return;
		}
		id = gm_PickRandomGedicht(*(short*) (obj + 0xac));
		*(short*) (obj + 0xac) = id;
		*(short*) (obj + 0xae) = gm_PickRandomGedichtVariant(id);
		base = (int*) (obj + 0x52);
		*(pos14_7f4c00*) base = gm_GameTime;
		base[0] += gm_RandomMod(4) + 3;
		((HE_ACTION_RECORD*) obj)->f_56.u16 = 10;
		((HE_ACTION_RECORD*) obj)->f_58 = 0;
		cm_SendSetHE(1, obj);
		((HE_ACTION_RECORD*) obj)->f_84 = -1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 4) {
			return;
		}
		io_FormatTextBuffer(buf, 0x1e29);
		for (j = (int) &gm_SlotTableKindView; j < ((int) &gm_SlotTableKindView + 0x65400); j += 0x21c) {
			if (*(unsigned short*) (j - 2) == 0xffff) {
				continue;
			}
			if (*(char*) j != 6 && *(char*) j != 7) {
				continue;
			}
			he_PostEntityMessage(*(int*) (j + 2), ((HE_ACTION_RECORD*) obj)->serial, buf, 0,
				     0x601, (void*) &str_empty);
		}
		gm_AddTime(obj + 0x52, 0, 5, 0);
		((HE_ACTION_RECORD*) obj)->f_84 = cm_SendSetHE(2, obj);
		return;
	case 2:
		base = (int*) (obj + 0x52);
		*(pos14_7f4c00*) base = gm_GameTime;
		gm_AddTime((char*) base, 0, 5, 0);
		e = evt_FindScriptById(((HE_ACTION_RECORD*) obj)->f_b4.s32);
		if (((HE_ACTION_RECORD*) obj)->f_56.u16 < 0x14) {
			if (e == 0 || e->f_0 != 0x68427244) {
				((HE_ACTION_RECORD*) obj)->f_b4.s32 = -1;
				x = gm_GetBardEventEntry(((HE_ACTION_RECORD*) obj)->f_ac.u16);
				sprintf(buf, (char*) &g_67d444, x->f_8);
				t = *(int*) &g_6b8010;
				d3_SelectSceneContext(0, 1);
				q = evt_LoadGfxScript("SpecialEvents\\barde\\barde_create.esc");
				if (q != 0) {
					q->f_0 = 0x68427244;
					((HE_ACTION_RECORD*) obj)->f_b4.s32 = q->f_100;
					evt_CallScriptFunction((char *) q, 1, x->f_8);
					q->f_104 = 0;
				}
				d3_SelectSceneContext(t, 1);
			}
		} else {
			if (e != 0 && e->f_0 == 0x68427244) {
				evt_RequestScriptExit((char *) e);
			}
			gm_AddTime((char*) base, 0, 5, 0);
			((HE_ACTION_RECORD*) obj)->f_70 = 3;
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_70 = 2;
		if (((HE_ACTION_RECORD*) obj)->f_88.s32 != 0 &&
		    (*(int*) (gm_LocalPlayerSlot * 0x21c + ((int) &gm_SlotTableKindView + 0x1c6)) & 0x20000) != 0) {
			d3_FreeEventGfxSlot(((HE_ACTION_RECORD*) obj)->f_88.s32);
			((HE_ACTION_RECORD*) obj)->f_88.s32 = 0;
		}
		return;
	case 3:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			for (j = ((int) &gm_SlotTableKindView + 0x1c6); j < ((int) &gm_SlotTableKindView + 0x655c6); j += 0x21c) {
				if (*(unsigned short*) (j - 0x1c8) == 0xffff) {
					continue;
				}
				if ((*(int*) j & 0x20000) == 0) {
					continue;
				}
				cm_RequestChangeBits(*(int*) (j - 0x1c4), 0x1c8, 4, 0, 0x20000);
			}
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		id = ((HE_ACTION_RECORD*) obj)->f_52 + 1;
		((HE_ACTION_RECORD*) obj)->f_56.u16 = 6;
		((HE_ACTION_RECORD*) obj)->f_52 = id;
		((HE_ACTION_RECORD*) obj)->f_58 = 0;
		if (((HE_ACTION_RECORD*) obj)->f_88.s32 != 0) {
			d3_FreeEventGfxSlot(((HE_ACTION_RECORD*) obj)->f_88.s32);
			((HE_ACTION_RECORD*) obj)->f_88.s32 = 0;
		}
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			((HE_ACTION_RECORD*) obj)->f_84 = cm_SendSetHE(0, obj);
		}
		((HE_ACTION_RECORD*) obj)->f_84 = -1;
		return;
	}
}
