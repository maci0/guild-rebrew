#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char* gm_LookupEntityRecordById(int);
extern char* gm_StartFilteredEntitySearch(int, int, int);
extern void ch_StartMovement(int, int, int, int, int, char*);
extern int gm_FindFilteredEntity(char*, int, int, char*, int, int, unsigned int*);
extern int gm_CalcScaledWealthValue(char*);
extern int gm_CalcPersonWealth(int);
extern int gm_AmountToUnits(int, unsigned char);
extern int gm_RandomMod(int);
extern void he_AcceptDeathPactPayment(char*, char*);
extern void he_DeclineDeathPactPayment(char*, char*);
extern void cm_SendCopyEntityData(char*);
extern void he_FreeAction(char*);
extern void gm_AddTime(char*, int, int, int);

typedef struct Req578 {
	int a;
	int b;
	int c;
	int d;
} Req578;
#include "Develop/DieGildeAddOn/game/client_data.h"
typedef struct Msg578 {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int f08;
	int f0c;
	int f10;
	int f14;
	char pad18[0x10];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	unsigned char f36;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	int f64;
	char pad68[0xf8 - 0x68];
} Msg578;
/* SIZE 0xf8 */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_PAKT_MIT_DEM_TOD[17];
/* Death-pact action state machine; resolves the target entity and reports the
 * chosen announcement to the message queue. */
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x55eda0: addresses read from its body (D18) */
#define ADDR_7F4E6C ((int) gm_EntitySlotTable + 0x1cc)
#else
#define ADDR_7F4E6C ((int) gm_EntitySlotTable + 0x1cc)
#endif
/* ADDRESS: GOLDTL 0x00578ed0 */
/* ADDRESS: GOLDDETL 0x0055eda0 */
/* ADDRESS: GOLDDE 0x005707a0 */
void he_RunDeathPact(char* event)
{
	Msg578 msg;
	Req578 req;
	ENTITY_SLOT* ent;
	char* e;
	unsigned int found;
	int state;
	int k;
	int ref;
	int idx;

	ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
	state = ((HE_ACTION_RECORD*) event)->action_state;
	if (state != -1 && state != -2) {
		if (ent == 0) {
			he_FreeAction(event);
			return;
		}
		if (ent->health.u8 != 0) {
			switch (state) {
			case 0:
				he_AssignActionSlot(0, 0, ent->entity_index.u16, (unsigned char*) event);
				((HE_ACTION_RECORD*) event)->pending_command_id = -1;
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 1:
				e = gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0xb4 + ((HE_ACTION_RECORD*) event)->f_b0 * 4));
				if (e == 0) {
					((HE_ACTION_RECORD*) event)->action_state = -1;
					return;
				}
				ch_StartMovement(
					((HE_ACTION_RECORD*) event)->f_ac.s32,
					*(int*) (e + 1),
					-1,
					0,
					1,
					str_PAKT_MIT_DEM_TOD
				);
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 2:
				e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
				if (e == 0) {
					((HE_ACTION_RECORD*) event)->action_state = -1;
					return;
				}
				if (*(int*) (*(int*) (e + 0x184) + 0x128) != 0) {
					*(pos14_7f4c00*) (event + 0x52) = gm_GameTime;

					gm_AddTime(event + 0x52, 0, 10, 0);
					return;
				}
				if (gm_FindFilteredEntity(
						(char*) ((((HE_ACTION_RECORD*) event)->house) * 0x21c + (unsigned long) &gm_EntitySlotTable),
						0x700408,
						4,
						event + 0xc8,
						0,
						0x42c80000,
						&found
					) != 0) {
					goto found_one;
				}
				((HE_ACTION_RECORD*) event)->action_state = -1;
				return;
			found_one:
				ref =
					gm_CalcScaledWealthValue((char*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_EntitySlotTable));
				k = gm_AmountToUnits(gm_CalcPersonWealth(found), gm_ActiveTownIndex);
				*(unsigned short*) (event + 0xc8 + ((HE_ACTION_RECORD*) event)->f_b0 * 2) = found;
				if (k > ref && (*(unsigned char*) ((found & 0xffff) * 0x21c + ADDR_7F4E6C) & 1) == 0) {
					if (*(unsigned char*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_SlotTableKindView) == 6 ||
						*(unsigned char*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_SlotTableKindView) == 7) {
						msg.f08 = *(int*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_EntityIdField);
						msg.f0c = msg.f08;
						msg.f60 = msg.f08;
						msg.kind = 0x8b;
						*(pos14_7f4c00*) &msg.f28 = gm_GameTime;

						msg.f10 = 0;
						msg.f14 = 0;
						msg.f36 = 9;
						msg.f5c = ((HE_ACTION_RECORD*) event)->f_ac.s32;
						msg.f64 = ref;
						msg.f58 = ((HE_ACTION_RECORD*) event)->owner;
						cm_SendCopyEntityData((char*) &msg);
					}
					else {
						req.a = ((HE_ACTION_RECORD*) event)->owner;
						req.b = ((HE_ACTION_RECORD*) event)->f_ac.s32;
						req.c = *(int*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_EntityIdField);
						req.d = ref;
						if ((unsigned short) gm_RandomMod(2) != 0) {
							he_AcceptDeathPactPayment(
								(char*) &req,
								(char*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_EntitySlotTable)
							);
						}
						else {
							he_DeclineDeathPactPayment(
								(char*) &req,
								(char*) ((found & 0xffff) * 0x21c + (unsigned long) &gm_EntitySlotTable)
							);
						}
					}
				}
				idx = ++((HE_ACTION_RECORD*) event)->f_b0;
				if (idx < 5 && *(int*) (event + 0xb4 + idx * 4) != 0) {
					((HE_ACTION_RECORD*) event)->action_state -= 1;
					return;
				}
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 3:
				e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
				if (e == 0 || *(int*) (e + 0x16c) == 0) {
					((HE_ACTION_RECORD*) event)->action_state = -1;
					return;
				}
				ch_StartMovement(
					((HE_ACTION_RECORD*) event)->f_ac.s32,
					*(int*) (*(int*) (e + 0x16c) + 1),
					-1,
					0,
					0,
					str_PAKT_MIT_DEM_TOD
				);
				((HE_ACTION_RECORD*) event)->action_state += 1;
				return;
			case 4:
				e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_ac.s32);
				if (e == 0 || *(int*) (e + 0x16c) == 0 || *(int*) (*(int*) (e + 0x184) + 0x128) == 0) {
					((HE_ACTION_RECORD*) event)->action_state = -1;
					return;
				}
				*(pos14_7f4c00*) (event + 0x52) = gm_GameTime;

				gm_AddTime(event + 0x52, 0, 4, 0);
				return;
			default:
				return;
			}
		}
	}
	if (ent != 0) {
		he_AssignActionSlot(0, 0, ent->entity_index.u16, 0);
	}
	he_FreeAction(event);
}
