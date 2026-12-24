#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/cutscene_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_LookupEntityRecordById(int);
char* gm_QueryEntities(int, int, ...);
char* gm_NextEntityQueryMatch(void);
char* gm_SetupEntityQuery(char*);
CUTSCENE_RECORD* cut_FindCutsceneById(int);
int gm_GetBuildingTechEffect(char*, int, int);
int gm_RandomMod(int);
int cut_GetBuildingCombatType(char*);
int cm_GetCommandStatus(int);
int cm_GetCommandResult(int);
void cm_SendCancelCharacterActions(int);
int ch_StartMovement(int, int, int, char*, int, char*);
int cm_SendSetHE(char, char*);
int cm_EnqueueStagedPacket(void*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*, char*);
void he_AssignActionSlot(char*, char*, unsigned int, char*);
void he_FreeAction(char*);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x534830: addresses read from its body (D18) */
#define ADDR_6A5AD8 ((int) "Razzia")
#define ADDR_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define ADDR_85A20C ((int) gm_EntitySlotTable + 0x6556c)
#elif defined(                                                                                                         \
	REBREW_GOLD                                                                                                        \
) /* Gold twin GOLD 0x546410: pushes at 0x5464fd/0x546636/0x546e1b, mov 0x54691b, cmp 0x54694b */
#define ADDR_6A5AD8 ((int) "Razzia")
#define ADDR_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define ADDR_85A20C ((int) gm_EntitySlotTable + 0x6556c)
#else
#define ADDR_6A5AD8 ((int) "Razzia")
#define ADDR_7F4E0C ((int) gm_EntitySlotTable + 0x16c)
#define ADDR_85A20C ((int) gm_EntitySlotTable + 0x6556c)
#endif
/* ADDRESS: GOLDTL 0x0054e390 */
/* ADDRESS: GOLDDETL 0x00534830 */
/* ADDRESS: GOLDDE 0x005461c0 */
void he_RunRazzia(char* e)
{
	int n;
	float f = 1.0f;
	char* slot;
	char pkt[0x114];
	char text[0x800];

	n = 0;
	if (((HE_ACTION_RECORD*) e)->action_state == -2) {
		if (!(e[0x78] & 2)) {
			he_FreeAction(e);
			return;
		}
		n = 1;
		((HE_ACTION_RECORD*) e)->action_state = 1;
	}
	if (((HE_ACTION_RECORD*) e)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id)) {
		return;
	}
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		if (!e[0x78] & 2) {
			return;
		}
		{
			char* own;
			char* u;
			char* p;
			int i;

			own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			if (own == 0 || ((BUILDING_RECORD*) own)->slot_index.u16 == 0xffff) {
				goto schedule_one_minute_update;
			}
			p = e + 0x8c;
			i = 8;
			do {
				if (*(int*) p != -1) {
					u = gm_LookupEntityRecordById(*(int*) p);
					if (u != 0) {
						he_AssignActionSlot(own, 0, ((ENTITY_SLOT*) u)->entity_index.u16, e);
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							-1,
							0,
							0,
							(char*) ADDR_6A5AD8
						);
					}
					else {
						*(int*) p = -1;
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(2, e);
			return;
		}
	case 1:
		if (!(e[0x78] & 2)) {
			return;
		}
		{
			char* own;
			ENTITY_SLOT* u;
			char* p;
			int i;

			own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			if (own == 0) {
				goto schedule_one_minute_update;
			}
			slot = gm_QueryEntities(((BUILDING_RECORD*) own)->object_list_head.s32, 1, 0, 0x146);
			p = e + 0x8c;
			i = 8;
			do {
				if (*(int*) p != -1) {
					u = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) p);
					if (u != 0 && u->health.u8 > 0) {
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							*(int*) (slot + 2),
							0,
							0,
							(char*) ADDR_6A5AD8
						);
						he_AssignActionSlot(own, 0, u->entity_index.u16, e);
					}
					else {
						*(int*) p = -1;
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			if (n) {
				he_FreeAction(e);
				return;
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			return;
		}
	case 2:
		if (!e[0x78] & 2) {
			return;
		}
		{
			char* u;
			char* p;
			int s;
			int i;

			s = 1;
			i = 0;
			p = e + 0x8c;
			do {
				if (*(int*) p != -1) {
					u = gm_LookupEntityRecordById(*(int*) p);
					if (u != 0 && *(int*) (((ENTITY_SLOT*) u)->character_instance.s32 + 0x128) != 0) {
						break;
					}
				}
				i++;
				p += 4;
				if (i >= 8) {
					goto schedule_two_minute_update;
				}
			} while (1);
			s = 0;
		schedule_two_minute_update:
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			if (s) {
				((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(3, e);
				return;
			}
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(2, e);
			return;
		}
	case 3:
		if (!(e[0x78] & 2)) {
			return;
		}
		{
			BUILDING_RECORD* own;
			char* other;
			char* rec;
			char* p;
			ENTITY_SLOT* ownrow;
			int i;
			int m;
			int k;
			float limit;

			own = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
			ownrow = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16];
			p = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house];
			limit = (gm_GetBuildingTechEffect((char*) own, 5, 1) * 0.01 + 1.0);
			other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			rec = gm_QueryEntities(((BUILDING_RECORD*) other)->object_list_head.s32, 1, 0, 0xca);
			while (rec != 0) {
				if (*(int*) (rec + 0x2a) == own->entity_id.s32) {
					f = ((((OBJECT_INSTANCE*) rec)->f_37 + 100.0) * 0.01);
					break;
				}
				rec = gm_NextEntityQueryMatch();
			}
			if (gm_AllEntitiesControllable) {
				f = 5.0f;
			}
			if (f * 100.0f + (float) (gm_RandomMod(0x4b) & 0xffff) > limit * 125.0f) {
				memset(pkt, 0, sizeof(pkt));
				pkt[8] = 3;
				pkt[0x26] = 0xa2;
				*(int*) (pkt + 0x14) = own->entity_id.s32;
				pkt[0x30] = 2;
				pkt[0x7c] = 2;
				*(int*) (pkt + 0x0c) = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				*(int*) (pkt + 0x34) = *(int*) (p + 4);
				*(int*) (pkt + 0x38) = ownrow->entity_id.s32;
				i = 0;
				do {
					*(int*) (pkt + 0xc0 + i * 4) = -1;
					*(int*) (pkt + 0x80 + i * 4) = -1;
					i++;
				} while (i < 16);
				i = 0;
				for (p = (char*) ADDR_7F4E0C; (int) p < ADDR_85A20C; p += sizeof(ENTITY_RECORD)) {
					if (i >= 0x10 || i >= 6) {
						break;
					}
					if (*(p - 0x164) != 0 && *(char**) p == ((char*) own)) {
						*(int*) (pkt + 0x80 + i * 4) = *(int*) (p - 0x168);
						i++;
					}
				}
				memset(pkt + 0x100, 0xff, 12);
				other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
				m = 0;
				*(int*) (pkt + 0x10c) = *(int*) (other + 1);
				k = 0;
				p = e + 0x8c;
				do {
					if (m >= 6) {
						break;
					}
					if (*(int*) p != -1) {
						*(int*) (pkt + 0xc0 + m * 4) = *(int*) p;
						m++;
					}
					k++;
					p += 4;
				} while (k < 8);
				if (m != 0 && i != 0) {
					*(pos14_7f4c00*) (pkt + 0x18) = gm_GameTime;
					gm_AddTime((pos14_7f4c00*) (pkt + 0x18), 0, 0x1e, 0);
					((HE_ACTION_RECORD*) e)->f_b4.s32 = cm_EnqueueStagedPacket(pkt);
					*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
					gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
					((HE_ACTION_RECORD*) e)->action_state = 4;
					return;
				}
				other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
				own = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
				m = gm_TransferAndSellAssets(
					(char*) own,
					other,
					(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house],
					(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16]
				);
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 6 ||
					((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 7) {
					io_FormatTextBuffer(text, 0x1c54, own, m);
					he_MessageBoxQuickjump(
						((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_id,
						-1,
						text,
						0,
						0x5f0,
						own->entity_id.s32,
						-1,
						0,
						0
					);
				}
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_state == 6 ||
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_state == 7) {
					io_FormatTextBuffer(text, 0x1c55, own->slot_index.u16, own, m);
					he_PostEntityMessage(
						((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
						-1,
						text,
						0,
						0x5f0,
						0
					);
				}
				*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
				((HE_ACTION_RECORD*) e)->action_state = 1;
				return;
			}
			other = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			m = cut_GetBuildingCombatType(other) + 0x1125;
			io_FormatTextBuffer(text, 0x114b, m, own->slot_index.u16, own, m);
			he_PostEntityMessage(
				((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
				-1,
				text,
				0,
				0x5f0,
				0
			);
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 6 ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_state == 7) {
				io_FormatTextBuffer(text, 0x1c56, own);
				he_MessageBoxQuickjump(
					((ENTITY_RECORD*) gm_EntitySlotTable)[own->slot_index.u16].entity_id,
					-1,
					text,
					0,
					0x5f0,
					own->entity_id.s32,
					-1,
					0,
					0
				);
			}
			((HE_ACTION_RECORD*) e)->action_state = -1;
			return;
		}
	case 4:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->f_b4.s32)) {
			((HE_ACTION_RECORD*) e)->f_b8 = *(int*) cm_GetCommandResult(((HE_ACTION_RECORD*) e)->f_b4.s32);
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
			((HE_ACTION_RECORD*) e)->action_state = 5;
		}
		return;
	case 5:
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8)) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
			return;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
		((HE_ACTION_RECORD*) e)->action_state = 1;
		return;
	case -1:
		if (!(e[0x78] & 2)) {
			break;
		}
		{
			char* own;
			char* u;
			char* p;
			int i;

			own = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
			slot = gm_SetupEntityQuery(own);
			p = e + 0x8c;
			i = 8;
			do {
				if (*(int*) p != -1) {
					u = gm_LookupEntityRecordById(*(int*) p);
					if (u != 0) {
						cm_SendCancelCharacterActions(*(int*) p);
						ch_StartMovement(
							*(int*) p,
							((BUILDING_RECORD*) own)->entity_id.s32,
							*(int*) (slot + 2),
							0,
							0,
							(char*) ADDR_6A5AD8
						);
						he_AssignActionSlot(own, 0, ((ENTITY_SLOT*) u)->entity_index.u16, 0);
					}
				}
				p += 4;
				i--;
			} while (i != 0);
			break;
		}
	default:
		return;
	}
	he_FreeAction(e);
	return;
schedule_one_minute_update:
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}
