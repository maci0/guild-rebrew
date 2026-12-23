#include "Develop/client_types.h"
/* Location record: 0x21c-byte entries in the g_7f4ca0 table. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Rec {
	unsigned short id;  /* 0x000 */
	unsigned char type; /* 0x002 */
	char pad3;
	int owner; /* 0x004 */
	char pad8[0x16c - 8];
	char* home; /* 0x16c */
	char pad170[0x21c - 0x170];
} Rec;
/* SIZE 0x21c */

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int gm_GameTime;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int id);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
void he_FreeAction(char* e);
#include "Develop/DieGildeAddOn/game/he_action.h"
void ch_StartMovement(int a, int b, int c, int d, int e, char* tag);
void gm_AddTime(int* pos, int a, int b, int c);
int gm_GetEntityMood(char* e);
OBJECT_INSTANCE* gm_QueryEntities(
	int container_id,
	int arg_count,
	int filter_kind,
	int filter_word_2,
	int filter_word_3
);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_CalculateGebaeudeValue(char* e, int n);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, int slot_kind, int amount);
void he_PostEntityMessage(int a, int b, char* text, int c, int d, char* tag);
void he_MessageBoxQuickjump(int a, int b, char* text, int c, int d, int e, int f, int g, char* tag);
void io_FormatTextBuffer(char* buf, int id, ...);

/* ADDRESS: GOLDTL 0x00553cd0 */
/* ADDRESS: GOLDDETL 0x0053a080 */
/* ADDRESS: GOLDDE 0x0054ba20 */
/* ADDRESS: GOLD 0x0054bc70 */
void he_RunBetriebsPruefung(char* event)
{
	char buf[1024];
	BUILDING_RECORD* e;
	OBJECT_INSTANCE* q;
	ENTITY_SLOT* record;
	char* p;
	unsigned char type;
	float f;
	int state;
	int x;
	int found;
	int a;
	int b;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_b0);
	record = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
	state = ((HE_ACTION_RECORD*) event)->action_state;
	if (state == -2 || record == 0 || e == 0 || e->slot_index.u16 == 0xffff) {
		he_FreeAction(event);
		return;
	}
	switch (state) {
	case 0:
		((void (*)(char* e, int a, int id, char* rec))
			 he_AssignActionSlot)((char*) e, 0, record->entity_index.u16, event);
		cm_SendCancelCharacterActions(record->entity_id.s32);
		ch_StartMovement(
			record->entity_id.s32,
			e->entity_id.s32,
			-1,
			0,
			1,
			"BetriebsPr\xfc"
			"fung"
		);
		*(pos14_7f4c00*) (event + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		gm_AddTime((int*) (event + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) event)->action_state = 1;
		return;
	case 1:
		*(pos14_7f4c00*) (event + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		gm_AddTime((int*) (event + 0x52), 0, 4, 0);
		p = record->character_instance.p;
		if (*(int*) (p + 0x128)) {
			((HE_ACTION_RECORD*) event)->action_state = 1;
			return;
		}
		f = (flt_100_0 - (float) gm_GetEntityMood((char*) e)) * 0.01f;
		found = 0;
		for (q = gm_QueryEntities(0, 2, 7, 4, 0x1d); q != 0; q = gm_NextEntityQueryMatch()) {
			if (q->f_1c.s32 == e->entity_id.s32 && q->f_12.u8 < 0x50) {
				found = 1;
				break;
			}
		}
		if (!(f > 0.2) && found == 0) {
			io_FormatTextBuffer(buf, 0x1a76, e->slot_index.u16, e);
			a = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_id);
			he_PostEntityMessage(a, a, buf, 0, 0x5f0, "_NACHRICHTEN_HS_88");
			io_FormatTextBuffer(buf, 0x1a78, ((HE_ACTION_RECORD*) event)->house, e);
			b = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_id);
			he_MessageBoxQuickjump(b, b, buf, 0, 0x5f0, e->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_86");
			((HE_ACTION_RECORD*) event)->action_state = 2;
			return;
		}
		x = (gm_CalculateGebaeudeValue((char*) e, 100) * f * 0.07f);
		cm_RequestTransferCurrencyNoKill(
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_id),
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_id),
			0,
			x
		);
		type = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_type);
		if (type == 6 || type == 7) {
			io_FormatTextBuffer(buf, 0x1a75, x, e->slot_index.u16, e);
			a = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house].entity_id);
			he_PostEntityMessage(a, a, buf, 0, 0x5f0, "_NACHRICHTEN_HS_87");
		}
		type = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_type);
		if (type == 6 || type == 7) {
			io_FormatTextBuffer(buf, 0x1a77, ((HE_ACTION_RECORD*) event)->house, e, x);
			b = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16].entity_id);
			he_MessageBoxQuickjump(b, b, buf, 0, 0x5f0, e->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_86");
		}
		((HE_ACTION_RECORD*) event)->action_state = 2;
		return;
	case 2:
		((void (*)(char* e, int a, int id, char* rec)) he_AssignActionSlot)((char*) e, 0, record->entity_index.u16, 0);
		cm_SendCancelCharacterActions(record->entity_id.s32);
		ch_StartMovement(
			record->entity_id.s32,
			((HE_ACTION_RECORD*) event)->f_b4.s32,
			((HE_ACTION_RECORD*) event)->f_b8,
			0,
			0,
			"BetriebsPr\xfc"
			"fung"
		);
		he_FreeAction(event);
		return;
	}
}
