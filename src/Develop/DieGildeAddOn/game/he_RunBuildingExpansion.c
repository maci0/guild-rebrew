#include "Develop/DieGildeAddOn/game/spiel.h"
/* SIZE 0xe */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);
void gm_AddTime(pos14_7f4c00*, int, int, int);

unsigned char* gm_StartFilteredEntitySearch(int, ...);

void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
char* gm_FindBuildingOwner(unsigned char*);
char* gm_FindBuildingPrimarySlot(unsigned char*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x0055fd10 */
/* ADDRESS: GOLDDETL 0x00545ee0 */
/* ADDRESS: GOLDDE 0x005578a0 */
void he_RunBuildingExpansion(char* u)
{
	OBJECT_INSTANCE* h;
	int v;
	char text[0x400];
	unsigned char* p;
	BUILDING_PROTOTYPE* t;
	char* r;
	char* w;
	int a;
	int b;
	int off;
	int msg;

	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) u)->action_state += 1;
		return;
	case 1:
		if (gm_CompareGameTime((pos14_7f4c00*) (u + 0x52), &gm_GameTime) >= 0) {
			return;
		}
		gm_ResolveEntityById(0, (void**) (&h), 0, ((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0) {
			goto kill;
		}
		v = 1;
		p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
		if (p == 0) {
			goto kill;
		}
		t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*p];
		if (h->type.s16 != 0x116) {
			a = t->dimension_240;
			b = t->dimension_241;
		}
		else {
			a = b = t->dimension_242;
		}
		if (((HE_ACTION_RECORD*) u)->f_b0 > 0) {
			((HE_ACTION_RECORD*) u)->f_b0 -= 1;
			if (h->f_1c.u8[0] < a) {
				cm_BeginPacketFieldDelta((char*) h, h->entity_id.s32);
				off = ((char*) h) - cm_PacketDeltaBase + 0x1c;
				cm_AppendPacketFieldValue(1, 1, off, &v);
				cm_RequestChangeAttribute();
			}
		}
		else if (((HE_ACTION_RECORD*) u)->f_b4.s32 > 0) {
			((HE_ACTION_RECORD*) u)->f_b4.s32 -= 1;
			if (h->f_1c.u8[1] < b) {
				cm_BeginPacketFieldDelta((char*) h, h->entity_id.s32);
				off = ((char*) h) - cm_PacketDeltaBase + 0x1d;
				cm_AppendPacketFieldValue(1, 1, off, &v);
				cm_RequestChangeAttribute();
			}
		}
		if (((HE_ACTION_RECORD*) u)->f_b4.s32 != 0 || ((HE_ACTION_RECORD*) u)->f_b0 != 0) {
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0xf, 0);
			return;
		}
		msg = 0x5f6;
		p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
		if (p == 0) {
			goto kill;
		}
		r = gm_FindBuildingOwner(p);
		if (r != 0 && (((ENTITY_SLOT*) r)->f_1b4.u8 & 1)) {
			msg = 0x60b;
		}
		w = gm_FindBuildingPrimarySlot(p);
		io_FormatTextBuffer(text, 0x1bba, p);
		if (w != 0) {
			he_MessageBoxQuickjump(
				((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
				-1,
				text,
				0,
				msg,
				((BUILDING_RECORD*) p)->entity_id.s32,
				((OBJECT_INSTANCE*) w)->entity_id.s32,
				0,
				0
			);
		}
		else {
			he_MessageBoxQuickjump(
				((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id,
				-1,
				text,
				0,
				msg,
				((BUILDING_RECORD*) p)->entity_id.s32,
				-1,
				0,
				0
			);
		}
		he_FreeAction(u);
		break;
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}
