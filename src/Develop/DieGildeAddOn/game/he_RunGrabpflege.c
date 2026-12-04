#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/gv_slot_entry.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float g_662a3c;
extern float g_6628bc;
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"








typedef struct Place579 {
	char pad0[8];
	unsigned short idx;      /* 0x08 */
	char padA[2];
	int xc;                  /* 0x0c */
	int x10;                 /* 0x10 */
	char pad14[0x52 - 0x14];
	pos14_7f4c00 pos52;             /* 0x52 */
	char pad60[0x70 - 0x60];
	int status;              /* 0x70 */
	char pad74[0x8c - 0x74];
	int x8c;                 /* 0x8c */
	char pad90[0xac - 0x90];
	float add;               /* 0xac */
	int xb0;                 /* 0xb0 */
	unsigned char xb4;       /* 0xb4 */
	char padb5[0xb8 - 0xb5];
	int xb8;                 /* 0xb8 */
	pos14_7f4c00 posBC;             /* 0xbc */
} Place579;

extern pos14_7f4c00 gm_GameTime;
extern char gm_EntitySlotTable[];
extern float g_696540[];
extern float g_696550[];

int __cdecl gm_GetSeason(int* pos);
void __cdecl gm_AddTime(pos14_7f4c00* pos, int a, int b, int c);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
void __cdecl he_AssignActionSlot(int a, int b, int id, int d);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);
GV_SLOT_ENTRY* __cdecl gv_GetSlotEntry(int a, int b, unsigned char c);
int __cdecl gm_GetElapsedMinutes(pos14_7f4c00* a, pos14_7f4c00* b);

ENTITY_SLOT* __cdecl gm_FindBuildingOwner(char* p);
void __cdecl io_FormatTextBuffer(char* buf, int a, int b, int c, char* p);
void __cdecl he_MessageBoxQuickjump(int a, int b, char* text, int c, int d, int e,
	int f, int g, char* fmt);
void __cdecl he_FreeAction(char* a0);

/* Placement step for the transport/warehouse action: validates the current
   map cell, advances the hauled amount along the way, places the icon and
   reports the action text. */
/* ADDRESS: GOLD 0x00571940 */
/* ADDRESS: GOLDTL 0x00579de0 */
/* ADDRESS: GOLDDE 0x0055fc40 */
void __cdecl he_RunGrabpflege(char* a0)
{
	Place579* place;
	char text[1024];
	ENTITY_SLOT* entity;
	GV_SLOT_ENTRY* slot;
	char* fig;
	char* rec;
	int win;
	int value;
	int v;
	int row;
	float f;

	win = gm_GetSeason((int*) &gm_GameTime);
	value = *&gm_GameTime.b & 0xffff;
	if (((float) value >= g_696550[win] || (float) value < g_696540[win])
		&& ((Place579*) a0)->status != -1
		&& ((Place579*) a0)->status != -2) {
		((Place579*) a0)->posBC = gm_GameTime;
		gm_AddTime(&((Place579*) a0)->pos52, 0, 5, 0);
		return;
	}
	place = (Place579*) a0;
	if (place->idx == 0xffff || place->xc == -1) {
		goto end;
	}
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(place->x8c);
	if (entity) {
		he_AssignActionSlot(0, 0, entity->entity_index.u16, (int) place);
	} else {
		place->status = -1;
	}
	rec = gm_StartFilteredEntitySearch(1, 1, place->x10);
	if (!rec) {
		place->status = -1;
	}
	slot = (GV_SLOT_ENTRY*) gv_GetSlotEntry(((BUILDING_RECORD*) rec)->f_65.s32, place->xb0, place->xb4);
	if (!slot) {
		place->status = -1;
	}
	if (place->status == 0) {
		v = gm_GetElapsedMinutes(&place->posBC, &gm_GameTime);
		f = (float) (4 - slot->f_0) * v * *&g_662a3c;
		if ((entity->active.c == 0x1b || entity->active.c == 0x1c)
			&& (entity->f_1b4.u8 & 1)) {
			f *= *&g_6628bc;
		}
		place->add += f;
		place->pos52 = gm_GameTime;
		gm_AddTime(&place->pos52, 0, 5, 0);
		place->xb8 -= v;

		place->posBC = gm_GameTime;
		if (place->xb8 <= 0) {
			place->status = -1;
		}
		if ((int) (slot->f_c) + (int) place->add >= 0xff) {
			place->status = -1;
		}
	}
	if (place->status < -2) {
		return;
	}
	if (place->status >= 0) {
		return;
	}
	v = place->add;
	if (slot != 0 && v > 0) {
		gv_RequestUpdateProductionProgress(rec, place->xb0, place->xb4, v);
		if (!entity) {
			he_FreeAction(a0);
			return;
		}
		fig = gm_FindBuildingOwner(rec);
		io_FormatTextBuffer(text, 0x4126, 0x411e, entity->entity_index.u16, rec);
		row = (int) (((HE_ACTION_RECORD*) a0)->house) * 0x21c;
		if ((gm_EntitySlotTable[row + 2] == 6 || gm_EntitySlotTable[row + 2] == 7)
			&& (!fig || !(((ENTITY_SLOT*) fig)->f_1b4.u8 & 1))) {
			he_MessageBoxQuickjump(*(int*) (gm_EntitySlotTable + row + 4), -1, text, 0, 0x5ec,
				((BUILDING_RECORD*) rec)->entity_id.s32, -1, 0, "_NACHRICHTEN_FRIEDHOF_02");
		}
	}
	if (entity) {
		he_AssignActionSlot(0, 0, entity->entity_index.u16, 0);
	}
end:
	he_FreeAction(a0);
}
