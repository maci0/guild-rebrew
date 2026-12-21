#include "Develop/DieGildeAddOn/game/building_prototype.h"

#include <string.h>

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_header.h"
typedef struct Ent {
	int id;
	int handle;
	char pad8[0x21c - 8];
} Ent;

/* SIZE 0x24d */
typedef struct Race {
	char pad0[0x240];
	unsigned char cap_x;
	unsigned char cap_y;
	char pad242[0x24d - 0x242];
} Race;

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_AI_Slots[];

unsigned short gm_RandomMod(int n);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c, int d, int e);
HE_ACTION_RECORD* he_fn_Handlung(void);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_SendCopyEntityData(char* msg);
void cm_RequestMoveCredits(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void io_FormatTextBuffer(void* out, int id, ...);
void he_MessageBoxQuickjump(int a, int b, char* text, int c, int d, int e, int f, int g, int h);

/* ADDRESS: GOLD 0x4884a0 */
/* ADDRESS: GOLDDETL 0x00476920 */
/* ADDRESS: GOLD 0x004884a0 */
/* ADDRESS: GOLDDE 0x004884b0 */
void gm_TryAutoUpgradeBuildingSlots(char* building, ENTITY_SLOT* owner, int chance)
{
	char msg[0xf8];
	char buf[0x400];
	BUILDING_RECORD* h;
	HE_ACTION_RECORD* it;
	BUILDING_PROTOTYPE* r;
	int x;
	int y;
	int dx;
	int dy;
	int n;

	if (building == 0) {
		return;
	}
	if (owner->f_1c8.s32 & 8) {
		return;
	}
	if (gm_RandomMod(100) < chance) {
		return;
	}
	x = *(unsigned char*) (building + 0x1c);
	y = *(unsigned char*) (building + 0x1d);
	for (it = he_StartHandlungSearch(2, 0, 0x12, 3, *(int*) (owner->home_building.p + 1)); it != 0;
		 it = he_fn_Handlung()) {
		x += it->f_b0;
		y += it->f_b4.s32;
	}
	h = (BUILDING_RECORD*) owner->home_building.p;
	r = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[h->type.u8];
	dy = r->dimension_241 - y;
	dx = r->dimension_240 - x;
	if (dx <= 0 && dy <= 0) {
		return;
	}
	if (owner->ai_spending_budget < 24000) {
		return;
	}
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x12;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((Ent*) gm_EntitySlotTable)[h->slot_index.u16].handle;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = h->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	msg[0x36] = 1;
	*(int*) (msg + 0x64) = 1;
	*(int*) (msg + 0x58) = *(int*) (building + 2);
	*(int*) (msg + 0x5c) = dx != 0;
	*(int*) (msg + 0x60) = dy != 0;
	n = *(int*) (msg + 0x5c) + *(int*) (msg + 0x60);
	cm_SendLogAction(str_AI_Slots);
	cm_SendCopyEntityData(msg);
	cm_RequestMoveCredits(
		-1,
		((Ent*) gm_EntitySlotTable)[*(unsigned short*) (owner->home_building.p + 0x27)].handle,
		(*(char*) &gm_ActiveTownIndex),
		0x1f40
	);
	switch (main_GetLanguage()) {
	case 0:
		if (n == 1) {
			io_FormatTextBuffer(buf, 0x1bbc, owner->entity_index.u16, owner->home_building.p);
		}
		else {
			io_FormatTextBuffer(buf, 0x1bbd, owner->entity_index.u16, owner->home_building.p, n);
		}
		break;
	case 1:
		if (n == 1) {
			io_FormatTextBuffer(buf, 0x1bbc, owner->entity_index.u16, owner->home_building.p);
		}
		else {
			io_FormatTextBuffer(buf, 0x1bbd, owner->entity_index.u16, owner->home_building.p, n);
		}
		break;
	}
	h = (BUILDING_RECORD*) owner->home_building.p;
	he_MessageBoxQuickjump(
		((Ent*) gm_EntitySlotTable)[h->slot_index.u16].handle,
		((Ent*) gm_EntitySlotTable)[h->slot_index.u16].handle,
		buf,
		0,
		0x60b,
		h->entity_id.s32,
		-1,
		0,
		0
	);
	owner->ai_spending_budget -= n * 8000;
	cm_SendTraceEnd(str_AI_Slots);
	owner->f_1c8.s32 |= 8;
}
