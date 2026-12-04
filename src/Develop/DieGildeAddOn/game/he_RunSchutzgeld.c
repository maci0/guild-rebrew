#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float flt_0_001;
extern float flt_0_065;
extern char str_NACHRICHTEN_HS_84[19];
extern char str_NACHRICHTEN_HS_85[19];
extern char str_Schutzgeld[11];
#if defined(REBREW_GOLDDE)
#define SCHUTZGELD_SLOT_CLASS (0x79ce70)
#define SCHUTZGELD_SLOT_CHANCE (0x79ce54)
#define SCHUTZGELD_SLOT_KIND (0x79cd42)
#define SCHUTZGELD_OWNER_FIELD (0x79cd44)
#else
#define SCHUTZGELD_SLOT_CLASS (0x7f4dd0)
#define SCHUTZGELD_SLOT_CHANCE (0x7f4db4)
#define SCHUTZGELD_SLOT_KIND ((unsigned long)&gm_SlotTableKindView)
#define SCHUTZGELD_OWNER_FIELD ((unsigned long)&gm_EntityIdField)
#endif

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

extern pos14_7f4c00 gm_GameTime;
extern char gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/client_data.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, ...);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_RandomMod(int);
double __cdecl gm_RandomFloat01(void);
int __cdecl cm_GetCommandStatus(int);
void __cdecl he_AssignActionSlot(char*, int, int, int);
void __cdecl cm_SendCancelCharacterActions(int);
int __cdecl ch_StartMovement(int, int, int, char*, int, char*);
void __cdecl cm_SendCopyEntityData(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
int __cdecl gm_CalculateGebaeudeValue(char*, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
void __cdecl he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x00553490 */
/* ADDRESS: GOLDDE 0x00539840 */
void __cdecl he_RunSchutzgeld(char* self)
{
	Msg553490 msg;
	char buf[0x200];
	BUILDING_RECORD* p;
	ENTITY_SLOT* ent;
	BUILDING_RECORD* q;
	unsigned char kind;
	int state;
	int slotofs;
	int i;
	int step;
	float threshold;

	p = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_b0);
	ent = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) self)->f_ac.s32);
	state = ((HE_ACTION_RECORD*) self)->f_70;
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
	if (((HE_ACTION_RECORD*) self)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) self)->f_84) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) self)->f_84 = -1;
	if (ent == 0 || p == 0 || p->slot_index.u16 == 0xffff) {
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->f_70 = -1;
		((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(-1, self);
		return;
	}
	switch (((HE_ACTION_RECORD*) self)->f_70) {
	case 1:
		he_AssignActionSlot((char *) p, 0, ent->entity_index.u16, self);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(ent->entity_id.s32, p->entity_id.s32, -1, 0, 1, str_Schutzgeld);
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 10, 0);
		((HE_ACTION_RECORD*) self)->f_70 = 2;
		((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(2, self);
		return;
	case 2:
		if (*(int*) (ent->f_184.s32 + 0x128) != 0) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, step, 0);
			((HE_ACTION_RECORD*) self)->f_70 = 2;
			((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(2, self);
			return;
		}
		((HE_ACTION_RECORD*) self)->f_b4.s32 = (gm_CalculateGebaeudeValue((char *) p, 100) * flt_0_065);
		slotofs = p->slot_index.u16 * 0x21c;
		kind = *(unsigned char*) (slotofs + SCHUTZGELD_SLOT_KIND);
		if (kind != 6 && kind != 7) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, (gm_RandomMod(0x10) & 0xffff) + 2, 0);
			((HE_ACTION_RECORD*) self)->f_70 = 3;
			if (p->f_5a.u8[1] & 1) {
				((HE_ACTION_RECORD*) self)->f_b8 = 2;
			} else {
				slotofs = p->slot_index.u16 * 0x21c;
				if (*(unsigned char*) (slotofs + SCHUTZGELD_SLOT_CLASS) == 11 ||
				    (threshold = *(float*) (slotofs + SCHUTZGELD_SLOT_CHANCE) * flt_0_001,
				     threshold > gm_RandomFloat01())) {
					((HE_ACTION_RECORD*) self)->f_b8 = 1;
				} else {
					((HE_ACTION_RECORD*) self)->f_b8 = gm_RandomMod(2) & 0xffff;
				}
			}
			((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(3, self);
			return;
		}
		memset(&msg, 0, sizeof(msg));
		msg.id = p->entity_id.s32;
		msg.seed = *(int*) (slotofs + SCHUTZGELD_OWNER_FIELD);
		msg.value = ((HE_ACTION_RECORD*) self)->serial;
		msg.pos = (*&gm_GameTime);
		msg.type = 0x63;
		msg.code = 9;
		cm_SendCopyEntityData((char*) &msg);
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 3, 0, 0);
		((HE_ACTION_RECORD*) self)->f_70 = 3;
		((HE_ACTION_RECORD*) self)->f_b8 = 2;
		((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(3, self);
		return;
	case 3:
		if (((HE_ACTION_RECORD*) self)->f_b8 == 1) {
			cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0x100, 0);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD),
				*(int*) (p->slot_index.u16 * 0x21c + SCHUTZGELD_OWNER_FIELD),
				0, ((HE_ACTION_RECORD*) self)->f_b4.s32);
			if (((HE_ACTION_RECORD*) self)->f_bc != -1) {
				q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_bc);
				q->f_4d = q->f_4d + ((HE_ACTION_RECORD*) self)->f_b4.s32;
			}
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			*(pos14_7f4c00*) (self + 0x44) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0x30, 0, 0);
			((HE_ACTION_RECORD*) self)->f_70 = step;
			((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(step, self);
			io_FormatTextBuffer(buf, 0x1a8d, p->slot_index.u16, p, ((HE_ACTION_RECORD*) self)->f_b4.s32);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, str_NACHRICHTEN_HS_84);
			return;
		}
		if (((HE_ACTION_RECORD*) self)->f_b8 != 0) {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->f_70 = step;
			((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(step, self);
			io_FormatTextBuffer(buf, 0x1a8f, p->slot_index.u16, p);
			i = *(int*) (((HE_ACTION_RECORD*) self)->house * 0x21c + SCHUTZGELD_OWNER_FIELD);
			he_PostEntityMessage(i, i, buf, 0, 0x5f3, str_NACHRICHTEN_HS_85);
			return;
		} else {
			*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 5, 0);
			((HE_ACTION_RECORD*) self)->f_70 = step;
			((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(step, self);
			io_FormatTextBuffer(buf, 0x1a8e, p->slot_index.u16, p);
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
		he_AssignActionSlot((char *) p, 0, ent->entity_index.u16, 0);
		cm_SendCancelCharacterActions(ent->entity_id.s32);
		ch_StartMovement(ent->entity_id.s32, ((HE_ACTION_RECORD*) self)->f_bc, ((HE_ACTION_RECORD*) self)->f_c0, 0, 0, str_Schutzgeld);
		*(pos14_7f4c00*) (self + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (self + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) self)->f_70 = -1;
		((HE_ACTION_RECORD*) self)->f_84 = cm_SendSetHE(-1, self);
		return;
	}
}
