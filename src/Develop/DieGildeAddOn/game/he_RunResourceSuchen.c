#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char gm_GameTime[];
extern char* lpObjektePROT;
extern unsigned short gm_CollectedTradeItemCount;
extern int gm_CollectedTradeItemIds[];
#include "Develop/DieGildeAddOn/game/object_prototype.h"
unsigned short gm_RandomMod(unsigned short);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void he_FreeAction(char*);
int gm_CompareGameTime(char* first_time, int second_time);
int gm_ResolveEntityById(void**, void**, void**, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
char* gm_QueryEntities(int, int, int, int);
void gm_CollectTradeItemsByKind(int);
void io_FormatTextBuffer(char*, int, int, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
#include "Develop/DieGildeAddOn/game/entity_record.h"

/* Advances a message action through its states, resolves the sender entity
 * and updates the message-table entry it belongs to. */
/* ADDRESS: GOLDTL 0x00572a50 */
/* ADDRESS: GOLDDETL 0x005589e0 */
void he_RunResourceSuchen(char* obj)
{
	BUILDING_RECORD* ref1;
	OBJECT_INSTANCE* ref2;
	int count;
	char msg[0x200];
	OBJECT_INSTANCE* ent;
	char* rec;
	unsigned short* p;
	int off;
	int more;
	int n;
	int total;

	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) obj)->action_state = ((HE_ACTION_RECORD*) obj)->action_state + 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) obj)->f_14 != 0 || ((HE_ACTION_RECORD*) obj)->f_18 != 0) {
			if (gm_CompareGameTime(obj + 0x52, (int) &gm_GameTime) >= 0) {
				return;
			}
			gm_ResolveEntityById((void**) &ref1, 0, 0, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
			if (ref1 == 0) {
				((HE_ACTION_RECORD*) obj)->action_state = -1;
				return;
			}
			gm_ResolveEntityById(0, (void**) &ref2, 0, ((HE_ACTION_RECORD*) obj)->f_b0);
			ent = (OBJECT_INSTANCE*) gm_QueryEntities(ref2->children, 1, 4, 0x17);
			while (ent != 0) {
				if (ent->quantity == 1) {
					break;
				}
				ent = gm_NextEntityQueryMatch();
			}
			if (ent != 0) {
				cm_SendSellObjekt(ref2->entity_id.s32, -1, ent->type.u16, 1, gm_ActiveTownIndex, 0);
				gm_CollectTradeItemsByKind((int) ref1);
				for (count = 0; count < (int) gm_CollectedTradeItemCount; count++) {
					n = gm_CollectedTradeItemIds[count];
					rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[n]);
					if (*rec == 0x17) {
						continue;
					}
					more = 1;
					off = 0;
					p = ((OBJECT_PROTOTYPE*) rec)->ingredient_ids;
					do {
						if (off >= 4) {
							if (more) {
								cm_SendSellObjekt(
									ref2->entity_id.s32,
									-1,
									gm_CollectedTradeItemIds[count],
									3,
									gm_ActiveTownIndex,
									0
								);
							}
							break;
						}
						if (*p != 0 && *p != ent->type.u16) {
							rec = gm_QueryEntities(ref2->children, 1, 0, *p);
							if (rec == 0 || *(int*) (rec + 0xe) < 2) {
								more = 0;
							}
						}
						off++;
						p++;
					} while (more);
				}
				rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16]);
				total = (gm_RandomMod(((OBJECT_PROTOTYPE*) rec)->value_036 * 0x1e) +
						 ((OBJECT_PROTOTYPE*) rec)->value_036 * 0x1e) *
						(((HE_ACTION_RECORD*) obj)->f_18 + ((HE_ACTION_RECORD*) obj)->f_14);
				cm_SendSellObjekt(((HE_ACTION_RECORD*) obj)->f_b4.s32, -1, ent->type.u16, total, gm_ActiveTownIndex, 0);
				io_FormatTextBuffer(msg, 0x1bb8, ent->type.u16 * 2 + 0x9a8, (int) ref1, total);
				he_MessageBoxQuickjump(
					*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[ref1->slot_index.u16]) + 4),
					-1,
					msg,
					0,
					0x5f1,
					ref1->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_08"
				);
			}
			for (p = (unsigned short*) ((int) &gm_GameTime + 0xa0); (int) p < ((int) &gm_GameTime + 0x654a0);
				 p += 0x10e) {
				if (*(int*) ((char*) p + 0x17c) == (int) obj) {
					((void (*)(int, int, int, int)) he_AssignActionSlot)((int) ref1, 0, *p, 0);
				}
			}
			he_FreeAction(obj);
			return;
		}
		break;
	case -2:
	case -1:
		for (p = (unsigned short*) ((int) &gm_GameTime + 0xa0); (int) p < ((int) &gm_GameTime + 0x654a0); p += 0x10e) {
			if (*(int*) ((char*) p + 0x17c) == (int) obj) {
				((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, *p, 0);
			}
		}
		break;
	default:
		return;
	}
	he_FreeAction(obj);
}
