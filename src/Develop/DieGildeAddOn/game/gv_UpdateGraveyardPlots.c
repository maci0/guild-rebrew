#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>
extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

extern float flt_0_44;
extern int gm_PowerOfTwoMasks[];
#if defined(REBREW_GOLD)
extern void* gv_FindSlotEntryFiltered(void* a, void* b, int c, void* d, int e);
extern int gv_GetEntryIndexByKind(char* a, void* e);
#define FindSlotEntryFiltered gv_FindSlotEntryFiltered
#define gm_GetEntitySlotIndex gv_GetEntryIndexByKind
#define flt_inv_255 (*(float*) 0x5eba6c)
#define gv_GravePlotProgressDecayByType ((float*) 0x5ee044)
#else
extern float flt_inv_255;
extern float gv_GravePlotProgressDecayByType[];
extern void* FindSlotEntryFiltered(void* a, void* b, int c, void* d, int e);
extern int gm_GetEntitySlotIndex(char* a, void* e);
#endif

extern unsigned short gm_RandomMod(int a);
extern float gm_RandomFloat01(void);
extern int gv_SendExtendProductionTime(int slot, int record, int item, int value, int a, int b);
extern int gv_SendSetGraveOwner(int a, int record, int item, int value);
extern void gv_SendSpawnEntities(char* record, int value);
extern void* gm_LookupEntityRecordById(int id);
extern int gm_GetSeasonTreasury(char* slot, char mode);
extern void cm_PollCommandQueue(void);
extern int cm_ExecCommand(void);
extern int cm_RequestCopyEntityData(unsigned int targetId, unsigned int sourceId, int value, int mode);

extern int gm_IsSlotEntryValid();
extern int cm_SendCopyEntityData(void* msg);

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
	unsigned int block[0x3e];
	ENTITY_SLOT* slot;
	int* entry;
	int handle;
	int k;
	int i;
	float a;

	home = 0;
	n = 0;
	total = 0;
	count = 0;
	hits = 0;
	handle = -1;
	if (*(unsigned short*) (entity + 0x27) != 0xffff &&
		*(unsigned short*) (entity + 0x27) != *(unsigned short*) gm_CityEntity) {
		home = (ENTITY_SLOT*) ((ENTITY_RECORD*) gm_EntitySlotTable + *(unsigned short*) (entity + 0x27));
	}
	entry = (int*) FindSlotEntryFiltered(0, entity, 0, (void*) gm_IsSlotEntryValid, 0xff);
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
			slot = gm_LookupEntityRecordById(entry[1]);
			if (slot == 0) {
				result = entry[0];
				k = gm_PowerOfTwoMasks[result];

				for (i = 0; i < k; i++) {
					if (((int*) entry[4])[i * 0x11] != -1) {
						a = (gm_RandomFloat01() + 1.0f) * 0.5f;
						value =
							((flt_inv_255 * *(unsigned char*) ((char*) entry + 0xc)) *
							 gv_GravePlotProgressDecayByType[entry[0]] * a);
						if (value > 0 &&
							((gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry) ^ gm_GameTime) & 1) == 0) {
							handle = gv_RequestUpdateProductionProgress(
								(int) entity,
								entry[0],
								gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry),
								-value
							);
							n++;
						}
						goto next_entry;
					}
				}
				list = (char*) *(int*) (entity + 0x65);
				handle = gv_SendSetGraveOwner(0, (int) entity, result, gm_GetEntitySlotIndex(list, entry));
				n++;
				continue;
			}
			a = (gm_RandomFloat01() + 1.0f) * 0.5f;
			result = entry[0];
			value =
				((flt_inv_255 * *(unsigned char*) ((char*) entry + 0xc)) * gv_GravePlotProgressDecayByType[entry[0]] *
				 a);
			if (value > 0) {
				list = (char*) *(int*) (entity + 0x65);
				if (((gm_GetEntitySlotIndex(list, entry) ^ gm_GameTime) & 1) == 0) {
					handle = gv_RequestUpdateProductionProgress(
						(int) entity,
						result,
						gm_GetEntitySlotIndex(list, entry),
						-value
					);
					n++;
				}
			}
			if (home == 0) {
				continue;
			}
			if (slot != home && gm_GameTime % 4 == slot->entity_id.u32 % 4 &&
				*(unsigned char*) ((char*) entry + 0xc) * flt_inv_255 < 0.66f) {
				handle = cm_RequestCopyEntityData(home->entity_id.u32, slot->entity_id.u32, -5 - gm_RandomMod(0x10), 1);
				n++;
				hits++;
			}
			if (*(unsigned short*) ((char*) entry + 0xa) != gm_GameTime) {
				continue;
			}
			result = gv_CalcGravePrice((int) slot, *(unsigned char*) ((char*) entry + 0xc), entry[0], 0, &out);
			if (slot == home) {
				handle = gv_SendExtendProductionTime(
					(int) slot,
					(int) entity,
					entry[0],
					gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry),
					10,
					0
				);
			}
			else if (slot->entity_state.c != 6 && slot->entity_state.c != 7) {
				value = gm_GetSeasonTreasury((char*) slot, gm_ActiveTownIndex);
				if ((int) (value * flt_0_44) > result) {
					handle = gv_SendExtendProductionTime(
						(int) slot,
						(int) entity,
						entry[0],
						gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry),
						10,
						result
					);
					n++;
					total += out;
					count++;
					continue;
				}
				handle = gv_SendSetGraveOwner(
					0,
					(int) entity,
					entry[0],
					gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry)
				);
			}
			else {
				list = (char*) *(int*) (entity + 0x65);
				memset(block, 0, sizeof(block));
				((HE_MESSAGE_HEADER*) block)->f_8.s32 = slot->entity_id.s32;
				((HE_MESSAGE_HEADER*) block)->game_time = gm_GameTime;
				((HE_MESSAGE_HEADER*) block)->game_time_slice = gm_GameTimeSliceDword;
				((HE_MESSAGE_HEADER*) block)->f_c.s32 = *(int*) (entity + 1);
				((HE_MESSAGE_HEADER*) block)->game_time_hour.s32 = gm_GameTimeHour;
				*(int*) ((char*) block + 0x58) = *(int*) (entity + 1);
				((HE_MESSAGE_HEADER*) block)->f_4.u8 = 0x92;
				((HE_MESSAGE_HEADER*) block)->game_time_tail.u16 = gm_GameTimeTailWord;
				((HE_MESSAGE_HEADER*) block)->f_36.u8 = 9;
				*(int*) ((char*) block + 0x5c) = entry[0];
				*((char*) block + 0x60) = (char) gm_GetEntitySlotIndex(list, entry);
				*(int*) ((char*) block + 0x64) = result;
				*(int*) ((char*) block + 0x68) = 10;
				handle = cm_SendCopyEntityData(block);
			}
			n++;
		next_entry:;
		} while ((entry = (int*) FindSlotEntryFiltered(0, entity, entry, (void*) gm_IsSlotEntryValid, 0xff)) != 0);
	}
	if (cm_CountOccupiedBuildingStats(entity) < 4) {
		gv_SendSpawnEntities(entity, gm_RandomMod(2) + 1);
	}
	if (home != 0 && (home->entity_state.c == 6 || home->entity_state.c == 7)) {
		if (count > 0) {
			he_NotifyContractBatch((int) home, (int) entity, count, total);
		}
		if (hits != 0) {
			he_NotifyContractDefault((int) home, (int) entity);
		}
	}
}
