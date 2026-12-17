#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_Ueberfall[9];
#if defined(REBREW_GOLDDETL)
#define UEBERFALL_DOOR_TAG (0x64c290)
#elif defined(REBREW_GOLD)
#define UEBERFALL_DOOR_TAG (0x622fe0)
#else
#define UEBERFALL_DOOR_TAG (0x6a1d10)
#endif

#include "Develop/client_types.h"

#include <string.h>

typedef struct {
	int slot_limit;
	int item_count;
	int capacities[16];
	unsigned short goods_ids[16];
	int quantities[16];
	int total_capacity;
	int total_quantity;
	int total_value;
	char* inventory;
} Stats;

/* The decoded record and the wire packet share one stack buffer. */
typedef union {
	Stats stats;
	unsigned char msg[0x114];
} MsgBuf;
#include "Develop/DieGildeAddOn/game/client_data.h"
extern float flt_inv_42;
extern char* gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern int ch_StartMovement(int, int, int, char*, int, char*);
extern int cm_SendSetHE(int, char*);
extern int cm_GetCommandStatus(int);
extern char* cm_GetCommandResult(int);
extern int cut_FindCutsceneById(int);
extern void gm_AddTime(pos14_7f4c00*, int, int, int);
extern int gm_CompareGameTime(pos14_7f4c00*, pos14_7f4c00*);
extern void he_FreeAction(char*);
extern void d3_SelectSceneContext(int, int);
extern char* d3_FindSceneObject(int, int, int, char*);
extern void d3_TransformPoint(char*, char*, float*);
extern char* he_StartHandlungSearch(int, int, int);
extern char* he_fn_Handlung(void);
extern char* gm_FindRecordById(int);
extern int gm_CalcEntityInventoryStats(char*, Stats*);
extern char* gm_QueryEntities(int, ...);
extern char* gm_StartFilteredEntitySearch(int, int, int);
extern void* cut_FindCutscene(int, int);
extern int gm_RandomMod(unsigned short);
extern int cm_EnqueueStagedPacket(void*);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
#if defined(REBREW_GOLD)
#endif
/* ADDRESS: GOLDTL 0x0056b700 */
/* ADDRESS: GOLDDETL 0x00551700 */
/* ADDRESS: GOLD 0x005633d0 */
void he_RunUeberfall(char* obj)
{
#if defined(REBREW_GOLD)
#define gm_GameTime (*(pos14_7f4c00*) 0x770ae0)
#define flt_inv_42 (*(float*) 0x5ecedc)
#endif
	int count;
	int i;
	int prev;
	int nearby;
	char* door;
	int saved;
	char* list[4];
	pos14_7f4c00 pos;
	MsgBuf buf;
	char* sel[3];
	ENTITY_SLOT* rec;
	BUILDING_RECORD* slot;
	char* cur;
	char* iter;
	char* ent;
	int code;
	int limit;
	int r;
	int v11;
	unsigned char mode;

	code = ((HE_ACTION_RECORD*) obj)->pending_command_id;
	if (code != -1 && !cm_GetCommandStatus(code)) {
		return;
	}
	((HE_ACTION_RECORD*) obj)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			count = 0;
			iter = obj + 0x8c;
			((HE_ACTION_RECORD*) obj)->f_e4 = 0;
			for (i = 8; i != 0; i--) {
				if (*(int*) iter != -1) {
					rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) iter);
					if (rec != 0) {
						((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, rec->entity_index.u16, obj);
						ch_StartMovement(*(int*) iter, -1, -1, obj + 0xac, 1, str_Ueberfall);
						((HE_ACTION_RECORD*) obj)->f_e4 += rec->slot_name.u8[2];
						count++;
					}
				}
				iter += 4;
			}
			if (count != 0) {
				*(unsigned int*) (obj + 0xe4) /= count;
			}
			else {
				((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
				((HE_ACTION_RECORD*) obj)->f_e4 = 0;
				return;
			}
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) obj)->action_state = ((HE_ACTION_RECORD*) obj)->action_state + 1;
		return;
	case 1:
		goto check_raid_proximity;
	case 2:
		if (!cm_GetCommandStatus(((HE_ACTION_RECORD*) obj)->f_dc.s32)) {
			return;
		}
		cur = cm_GetCommandResult(((HE_ACTION_RECORD*) obj)->f_dc.s32);
		if (cur == 0) {
			((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(1, obj);
			return;
		}
		((HE_ACTION_RECORD*) obj)->f_e0 = *(int*) cur;
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) obj)->action_state = 3;
		return;
	case 3:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) obj)->f_e0)) {
			*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 5, 0);
			return;
		}
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) obj)->action_state = -1;
		return;
	case -2:
	case -1:
		if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
			ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_10);
			iter = obj + 0x8c;
			for (i = 8; i != 0; i--) {
				if (*(int*) iter != -1) {
					rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) iter);
					if (rec != 0) {
						if (ent != 0) {
							ch_StartMovement(rec->entity_id.s32, *(int*) (ent + 1), -1, 0, 0, str_Ueberfall);
						}
						((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, rec->entity_index.u16, 0);
					}
				}
				iter += 4;
			}
		}
		he_FreeAction(obj);
		return;
	default:
		return;
	}
check_raid_proximity:
	if (((HE_ACTION_RECORD*) obj)->flags.u8 & 2) {
		saved = *(int*) &d3_CurrentContextIndex;
		nearby = 1;
		door = 0;
		list[0] = 0;
		list[1] = 0;
		list[2] = 0;
		count = 0;
		prev = -1;
		d3_SelectSceneContext(0, 1);
		door = d3_FindSceneObject(0, 0x100, 0, obj + 0xac);
		if (door != 0) {
			d3_TransformPoint(door, door + 0x4c, (float*) &pos);
		}
		i = 0;
		iter = obj + 0x8c;
	loop_nearby:
		if (*(int*) iter != -1) {
			cur = gm_LookupEntityRecordById(*(int*) iter);
			if (cur != 0) {
				cur = *(char**) (*(int*) (cur + 0x184) + 0x34);
				if (!CompareVector3WithinTolerance((float*) (cur + 0x4c), (float*) &pos, 25000.0f)) {
					nearby = 0;
					goto nearby_done;
				}
			}
		}
		i++;
		iter += 4;
		if (i < 8) {
			goto loop_nearby;
		}
	nearby_done:
		he_CharacterBehavior(obj, (int) &pos);
		list[3] = he_StartHandlungSearch(1, 0, 0x51);
		ent = he_StartHandlungSearch(1, 0, 0xf);
		if (nearby) {
			while (door != 0 && ent != 0 && count < 3) {
				if (ent[0xf0] == 0 && *(unsigned short*) (ent + 8) != ((HE_ACTION_RECORD*) obj)->house &&
					(prev == -1 || prev == *(int*) ((unsigned int) *(unsigned short*) (ent + 8) * 0x21c +
													(unsigned long) &gm_EntityIdField))) {
					cur = gm_FindRecordById(*(int*) (ent + 0xac));
					if (cur == 0) {
						goto next;
					}
					r = 0;
					if (CompareVector3WithinTolerance(
							(float*) (*(int*) (*(int*) (cur + 0x3b) + 0x34) + 0x4c),
							(float*) &pos,
							1500.0f
						)) {
						r = 1;
					}
					gm_CalcEntityInventoryStats(cur, &buf.stats);
					code = buf.stats.total_value;
					if (code <= 0) {
						goto next;
					}
					v11 = (int) ((double) *(unsigned int*) (obj + 0xe4) * flt_inv_42);
					if (v11 == 0) {
						if (code <= 100) {
							goto check_r;
						}
						if (code < 500) {
							goto accept;
						}
						goto check_r;
					}
					if (v11 == 1) {
						if (code <= 200) {
							goto check_r;
						}
						if (code >= 750) {
							goto check_r;
						}
						goto accept;
					}
					if (v11 == 2) {
						if (code <= 300) {
							goto check_r;
						}
						if (code >= 1000) {
							goto check_r;
						}
						goto accept;
					}
					if (v11 == 3) {
						if (code <= 500) {
							goto check_r;
						}
						if (code >= 1500) {
							goto check_r;
						}
						goto accept;
					}
					if (v11 == 4) {
						if (code <= 600) {
							goto check_r;
						}
						if (code >= 1750) {
							goto check_r;
						}
						goto accept;
					}
					if (v11 == 5 && code > 700) {
						goto accept;
					}
				check_r:
					if (!r) {
						goto next;
					}
				accept:
					code = *(int*) (ent + 0xac);
					sel[count] = ent;
					prev = *(int*) ((unsigned int) *(unsigned short*) (ent + 8) * 0x21c +
									(unsigned long) &gm_EntityIdField);
					ent[0xf0] = 1;
					list[count] = gm_QueryEntities(0, 2, 7, 1, code);
					count++;
				}
			next:
				ent = he_fn_Handlung();
			}
		}
		limit = list[3] != 0 ? 0x1e : 0x50;
		if (*&gm_AllEntitiesControllable) {
			limit = 0;
		}
		d3_SelectSceneContext(saved, 1);
		if (door != 0 && cut_FindCutscene(3, -1) == 0 && (gm_RandomMod(100) & 0xffff) > limit) {
			slot = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_10);
			if (slot != 0) {
				memset(buf.msg, 0, sizeof(buf.msg));
				buf.msg[8] = 3;
				buf.msg[0x26] = 0xa2;
				*(int*) (buf.msg + 0xc) =
					*(int*) ((unsigned int) *&gm_LocalPlayerSlot * 0x21c + (unsigned long) &gm_EntityIdField);
				*(int*) (buf.msg + 0x14) = -1;
				buf.msg[0x30] = 2;
				buf.msg[0x7c] = 1;
				*(int*) (buf.msg + 0x38) = prev;
				*(int*) (buf.msg + 0x34) =
					*(int*) ((unsigned int) slot->slot_index.u16 * 0x21c + (unsigned long) &gm_EntityIdField);
				if (door != 0 && strstr(door, (char*) UEBERFALL_DOOR_TAG) != 0) {
					buf.msg[0x7c] |= 8;
				}
				for (i = 0; i < 0x10; i++) {
					*(int*) (buf.msg + 0xc0 + i * 4) = -1;
					*(int*) (buf.msg + 0x80 + i * 4) = -1;
				}
				for (i = 0; i < 3; i++) {
					if (list[i] != 0) {
						*(int*) (buf.msg + 0x100 + i * 4) = *(int*) (list[i] + 2);
					}
					else {
						*(int*) (buf.msg + 0x100 + i * 4) = -1;
					}
				}
				for (i = 0; i < count; i++) {
					if (*(unsigned char*) (list[i] + 0x28) == 2 && count == 1) {
						gm_EquipDuelist((char*) buf.msg, *(unsigned char*) (list[i] + 0x28));
						gm_EquipDuelist((char*) buf.msg, 1);
					}
					else {
						gm_EquipDuelist((char*) buf.msg, *(unsigned char*) (list[i] + 0x28));
					}
				}
				*(int*) (buf.msg + 0x10c) = slot->entity_id.s32;
				memcpy(buf.msg + 0xc0, obj + 0x8c, 0x20);
				*(pos14_7f4c00*) (buf.msg + 0x18) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (buf.msg + 0x18), 0xf, 0, 0);
				((HE_ACTION_RECORD*) obj)->f_dc.s32 = cm_EnqueueStagedPacket(buf.msg);
				*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
				((HE_ACTION_RECORD*) obj)->action_state = 2;
				return;
			}
			he_FreeAction(obj);
			return;
		}
	}
	if (gm_CompareGameTime((pos14_7f4c00*) &gm_GameTime, (pos14_7f4c00*) (obj + 0xcc)) < 0) {
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		limit = (gm_RandomMod(5) & 0xffff) + 10;
		gm_AddTime((pos14_7f4c00*) (obj + 0x52), 0, limit, 0);
		return;
	}
	((HE_ACTION_RECORD*) obj)->pending_command_id = cm_SendSetHE(-1, obj);
	return;
#if defined(REBREW_GOLD)
#undef gm_GameTime
#undef d3_CurrentContextIndex
#undef flt_inv_42
#endif
}
