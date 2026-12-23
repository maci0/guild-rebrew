#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float flt_0_065;
extern char str_NACHRICHTEN_HS_84[19];
extern char str_NACHRICHTEN_HS_85[19];
extern char str_Schutzgeld[11];
#define SCHUTZGELD_SLOT_KIND ((unsigned long) &gm_SlotTableKindView)
#define SCHUTZGELD_SLOT_CLASS (SCHUTZGELD_SLOT_KIND + 0x12e)
#define SCHUTZGELD_SLOT_CHANCE (SCHUTZGELD_SLOT_KIND + 0x112)
#define SCHUTZGELD_OWNER_FIELD ((unsigned long) &gm_EntityIdField)

#include "Develop/client_types.h"

/* 0xf8-byte action packet sent through cm_SendCopyEntityData. */
typedef struct Msg553490 {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	pos14_7f4c00 pos;
	unsigned char code;
	char pad37[0x58 - 0x37];
	int value;
	char pad5c[0xf8 - 0x5c];
} Msg553490;

#include "Develop/DieGildeAddOn/game/client_data.h"
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_RandomMod(int);
float gm_RandomFloat01(void);
int cm_GetCommandStatus(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void cm_SendCancelCharacterActions(int);
int ch_StartMovement(int, int, int, char*, int, char*);
void cm_SendCopyEntityData(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int gm_CalculateGebaeudeValue(char*, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x00553490 */
/* ADDRESS: GOLDDETL 0x00539840 */
/* ADDRESS: GOLDDE 0x0054b1e0 */
/* ADDRESS: GOLD 0x0054b430 */
void he_RunSchutzgeld(char* self)
{
	char buf[0x200];
	BUILDING_RECORD* p;
	ENTITY_SLOT* ent;
	BUILDING_RECORD* q;
	unsigned char kind;
	int state;
	int slotofs;
	int i;
	int step;

	p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_b0);
	ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) self)->f_ac.s32);
	state = ((HE_ACTION_RECORD*) self)->action_state;
	if (state == -1 || state == -2) {
		if (p != 0 && (((HE_ACTION_RECORD*) self)->flags.u8 & 2)) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 0x100);
		}
		he_FreeAction(self);
		return;
	}
	step = 4;
	if (((HE_ACTION_RECORD*) self)->flags.u8 & step) {
		return;
	}
	if (((HE_ACTION_RECORD*) self)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) self)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) self)->pending_command_id = -1;
	if (ent == 0 || p == 0 || p->slot_index.u16 == 0xffff) {
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->action_state = -1;
		((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(-1, self);
		return;
	}
	switch (((HE_ACTION_RECORD*) self)->action_state) {
	case 1:
		((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) p, 0, ent->entity_index.u16, (int) self);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(ent->entity_id.s32, p->entity_id.s32, -1, 0, 1, str_Schutzgeld);
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) self)->action_state = 2;
		((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(2, self);
		return;
	case 2:
		if (*(int*) (ent->character_instance.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, step, 0);
			((HE_ACTION_RECORD*) self)->action_state = 2;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(2, self);
			return;
		}
		((HE_ACTION_RECORD*) self)->f_b4.s32 = (gm_CalculateGebaeudeValue((char*) p, 100) * flt_0_065);
		slotofs = p->slot_index.u16 * 0x21c;
		kind = *(unsigned char*) (slotofs + SCHUTZGELD_SLOT_KIND);
		if (kind != 6 && kind != 7) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, (gm_RandomMod(0x10) & 0xffff) + 2, 0);
			((HE_ACTION_RECORD*) self)->action_state = 3;
			if (p->state_flags.u16 & 0x100) {
				((HE_ACTION_RECORD*) self)->f_b8 = 2;
			}
			else {
				slotofs = p->slot_index.u16 * 0x21c;
				if (*(unsigned char*) (slotofs + SCHUTZGELD_SLOT_CLASS) == 11 ||
					*(float*) (slotofs + SCHUTZGELD_SLOT_CHANCE) * 0.001f > gm_RandomFloat01()) {
					((HE_ACTION_RECORD*) self)->f_b8 = 1;
				}
				else {
					((HE_ACTION_RECORD*) self)->f_b8 = gm_RandomMod(2) & 0xffff;
				}
			}
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(3, self);
			return;
		}
		else {
			Msg553490 msg;

			memset(&msg, 0, sizeof(msg));
			msg.seed = *(int*) (slotofs + SCHUTZGELD_OWNER_FIELD);
			msg.id = p->entity_id.s32;
			msg.type = 0x63;
			msg.code = 9;
			msg.value = ((HE_ACTION_RECORD*) self)->serial;
			msg.pos = (*&gm_GameTime);
			cm_SendCopyEntityData((char*) &msg);
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 3, 0, 0);
			((HE_ACTION_RECORD*) self)->action_state = 3;
			((HE_ACTION_RECORD*) self)->f_b8 = 2;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(3, self);
			return;
		}
	case 3:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD),
				*(int*) (p->slot_index.u16 * 0x21c + SCHUTZGELD_OWNER_FIELD),
				0,
				((HE_ACTION_RECORD*) self)->f_b4.s32
			);
			if (((HE_ACTION_RECORD*) self)->f_bc != -1) {
				q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_bc);
				q->round_activity_value = q->round_activity_value + ((HE_ACTION_RECORD*) self)->f_b4.s32;
			}
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			*(pos14_7f4c00*) (self + 0x44) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0x30, 0, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(step, self);
			io_FormatTextBuffer(buf, 0x1a8d, p->slot_index.u16, p, ((HE_ACTION_RECORD*) self)->f_b4.s32);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, str_NACHRICHTEN_HS_84);
			return;
		}
		if (((HE_ACTION_RECORD*) self)->f_b8 == 0) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(step, self);
			io_FormatTextBuffer(buf, 0x1a8e, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, str_NACHRICHTEN_HS_85);
			return;
		}
		else {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->action_state = step;
			((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(step, self);
			io_FormatTextBuffer(buf, 0x1a8f, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, str_NACHRICHTEN_HS_85);
			return;
		}
	case 4:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			io_FormatTextBuffer(buf, 0x1a90, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, 0);
			i = *(int*) (p->slot_index.u16 * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, 0);
		}
		((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) p, 0, ent->entity_index.u16, 0);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(
			ent->entity_id.s32,
			((HE_ACTION_RECORD*) self)->f_bc,
			((HE_ACTION_RECORD*) self)->f_c0,
			0,
			0,
			str_Schutzgeld
		);
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->action_state = -1;
		((HE_ACTION_RECORD*) self)->pending_command_id = cm_SendSetHE(-1, self);
		return;
	}
}
