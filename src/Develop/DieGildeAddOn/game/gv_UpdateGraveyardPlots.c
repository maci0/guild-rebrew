#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>

extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
extern int gm_PowerOfTwoMasks[];
static const float flt_1 = 1.0f;
static const float flt_0_5 = 0.5f;
static const float flt_inv_255 = 0.003921569f;
static const float flt_0_66 = 0.66f;
extern float flt_0_44;
extern const float gv_GravePlotProgressDecayByType[4];

extern void* gv_FindSlotEntryFiltered(
	void* predicate_context,
	void* building_record,
	void* slot_cursor,
	void* filter,
	int kind
);
extern int cm_GetCommandStatus(int command_handle);
extern int cm_FlushCommandQueue(void);
extern int cm_PollCommandQueue(void);
extern int cm_ExecCommand(void);
extern int gm_LookupEntityRecordById(int id);
extern int gm_GetEntitySlotIndex(int owner, void* item);
extern int gv_SendSetGraveOwner(int* a, char* b, int c, int d);
extern float gm_RandomFloat01(void);
extern int gv_RequestUpdateProductionProgress(int building, int slot_type, int slot_index, int delta);
extern unsigned short gm_RandomMod(int a);
extern int cm_RequestCopyEntityData(unsigned int targetId, unsigned int sourceId, int value, int mode);
extern int gv_CalcGravePrice(int handle, unsigned char value, int mode, int flag, int* out);
extern int gv_SendExtendProductionTime(
	ENTITY_SLOT* slot,
	int building,
	int worktype,
	int slotIndex,
	short duration,
	int cost
);
extern int gm_GetSeasonTreasury(char* entity, char season);
extern int cm_SendCopyEntityData(void* msg);
extern int cm_CountOccupiedBuildingStats(char* building);
extern int gv_SendSpawnEntities(int building, int count);
extern void he_NotifyContractBatch(void* recipient, int sourceName, int count, int total);
extern void he_NotifyContractDefault(void* recipient, int entryName);
extern int gm_IsSlotEntryValid();
/* ADDRESS: GOLD 0x004f1de0 */
/* ADDRESS: GOLDTL 0x004f3ef0 */
/* ADDRESS: GOLDDETL 0x004dffb0 */
/* ADDRESS: GOLDDE 0x004f1de0 */
void gv_UpdateGraveyardPlots(char* entity)
{
	int n;
	int result;
	ENTITY_SLOT* home;
	int value;
	int hits;
	int count;
	int total;
	int out;
	char* list;
	ENTITY_SLOT* slot;
	int* entry;
	int handle;
	int k;
	int i;
	int* worker;
	float a;
	int found;

	home = 0;
	n = 0;
	hits = 0;
	count = 0;
	total = 0;
	handle = -1;
	if (*(unsigned short*) (entity + 0x27) != 0xffff &&
		*(unsigned short*) (entity + 0x27) != *(unsigned short*) gm_CityEntity) {
		home = (ENTITY_SLOT*) ((ENTITY_RECORD*) gm_EntitySlotTable + *(unsigned short*) (entity + 0x27));
	}
	entry = (int*) gv_FindSlotEntryFiltered(0, entity, 0, (void*) gm_IsSlotEntryValid, 0xff);
	if (entry != 0) {
		do {
			if (n >= 0x40 && handle != -1) {
				while (1) {
					if (cm_GetCommandStatus(handle) != 0) {
						break;
					}
					cm_FlushCommandQueue();
					cm_PollCommandQueue();
					cm_ExecCommand();
				}
				n = 0;
				handle = -1;
			}
			slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(entry[1]);
			if (slot == 0) {
				result = entry[0];
				found = 0;
				for (i = 0; i < gm_PowerOfTwoMasks[result]; i++) {
					if (((int*) entry[4])[i * 0x11] != -1) {
						a = (gm_RandomFloat01() + flt_1) * flt_0_5;
						do {
							i = entry[0];
						} while (0);
						value = ((float) *(unsigned char*) ((char*) entry + 0xc) * flt_inv_255) *
								gv_GravePlotProgressDecayByType[i] * a;
						found = 1;
						break;
					}
				}
				if (!found) {
					handle = gv_SendSetGraveOwner(
						0,
						entity,
						result,
						gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry)
					);
					n++;
				}
				else if (value > 0) {
					list = (char*) *(int*) (entity + 0x65);
					if (((gm_GetEntitySlotIndex((int) list, entry) ^ *(int*) &gm_GameTime) & 1) == 0) {
						list = (char*) *(int*) (entity + 0x65);
						handle = gv_RequestUpdateProductionProgress(
							(int) entity,
							entry[0],
							gm_GetEntitySlotIndex((int) list, entry),
							-value
						);
						n++;
					}
				}
				continue;
			}
			a = (gm_RandomFloat01() + flt_1) * flt_0_5;
			result = entry[0];
			value = ((float) *(unsigned char*) ((char*) entry + 0xc) * flt_inv_255) *
					gv_GravePlotProgressDecayByType[entry[0]] * a;
			if (value > 0) {
				list = (char*) *(int*) (entity + 0x65);
				if (((gm_GetEntitySlotIndex((int) list, entry) ^ *(int*) &gm_GameTime) & 1) == 0) {
					handle = gv_RequestUpdateProductionProgress(
						(int) entity,
						result,
						gm_GetEntitySlotIndex((int) list, entry),
						-value
					);
					n++;
				}
			}
			if (home == 0) {
				continue;
			}
			if (slot != home && (*(int*) &gm_GameTime) % 4 == slot->entity_id.u32 % 4 &&
				(float) *(unsigned char*) ((char*) entry + 0xc) * flt_inv_255 < flt_0_66) {
				handle = cm_RequestCopyEntityData(home->entity_id.u32, slot->entity_id.u32, -5 - gm_RandomMod(0x10), 1);
				n++;
				hits++;
			}
			if (*(unsigned short*) ((char*) entry + 0xa) != *(int*) &gm_GameTime) {
				continue;
			}
			result = gv_CalcGravePrice((int) slot, *(unsigned char*) ((char*) entry + 0xc), entry[0], 0, &out);
			if (slot == home) {
				handle = gv_SendExtendProductionTime(
					slot,
					(int) entity,
					entry[0],
					gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry),
					10,
					0
				);
			}
			else if (slot->entity_state.c != 6 && slot->entity_state.c != 7) {
				if ((int) (gm_GetSeasonTreasury((char*) slot, gm_ActiveTownIndex) * flt_0_44) > result) {
					handle = gv_SendExtendProductionTime(
						slot,
						(int) entity,
						entry[0],
						gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry),
						10,
						result
					);
					n++;
					count++;
					total += out;
					continue;
				}
				handle = gv_SendSetGraveOwner(
					0,
					entity,
					entry[0],
					gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry)
				);
			}
			else {
				char block[0xf8];

				memset(block, 0, sizeof(block));
				((HE_MESSAGE_HEADER*) block)->f_8.s32 = slot->entity_id.s32;
				((HE_MESSAGE_HEADER*) block)->f_c.s32 = *(int*) (entity + 1);
				((HE_MESSAGE_HEADER*) block)->game_time = *(int*) &gm_GameTime;
				((HE_MESSAGE_HEADER*) block)->game_time_hour.s32 = *(int*) ((char*) &gm_GameTime + 4);
				((HE_MESSAGE_HEADER*) block)->game_time_slice = *(int*) ((char*) &gm_GameTime + 8);
				((HE_MESSAGE_HEADER*) block)->f_4.u8 = 0x92;
				((HE_MESSAGE_HEADER*) block)->game_time_tail.u16 = *(unsigned short*) ((char*) &gm_GameTime + 0xc);
				((HE_MESSAGE_HEADER*) block)->f_36.u8 = 9;
				*(int*) ((char*) block + 0x58) = *(int*) (entity + 1);
				*(int*) ((char*) block + 0x5c) = entry[0];
				*((char*) block + 0x60) = (char) gm_GetEntitySlotIndex((int) *(int*) (entity + 0x65), entry);
				*(int*) ((char*) block + 0x64) = result;
				*(int*) ((char*) block + 0x68) = 10;
				handle = cm_SendCopyEntityData(block);
			}
			n++;
		next_entry:;
		} while ((entry = (int*) gv_FindSlotEntryFiltered(0, entity, entry, (void*) gm_IsSlotEntryValid, 0xff)) != 0);
	}
	if (cm_CountOccupiedBuildingStats(entity) < 4) {
		gv_SendSpawnEntities((int) entity, gm_RandomMod(2) + 1);
	}
	if (home != 0 && (home->entity_state.c == 6 || home->entity_state.c == 7)) {
		if (count > 0) {
			he_NotifyContractBatch(home, (int) entity, count, total);
		}
		if (hits != 0) {
			he_NotifyContractDefault(home, (int) entity);
		}
	}
}
