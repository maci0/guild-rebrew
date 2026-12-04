#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
 
extern float g_66417c;
extern int g_6652f8[];
#if defined(REBREW_GOLD)
extern void* __cdecl gv_FindSlotEntryFilteredGold(void* a, void* b, int c, void* d, int e);
extern int __cdecl gv_GetEntryIndexByKind(char* a, void* e);
#define FindSlotEntryFiltered gv_FindSlotEntryFilteredGold
#define gm_GetEntitySlotIndex gv_GetEntryIndexByKind
#define g_662c30 (*(float*) 0x5eba6c)
#define g_6652e8 ((float*) 0x5ee044)
#else
extern float g_662c30;
extern float g_6652e8[];
extern void* __cdecl FindSlotEntryFiltered(void* a, void* b, int c, void* d, int e);
extern int __cdecl gm_GetEntitySlotIndex(char* a, void* e);
#endif

extern unsigned short __cdecl gm_RandomMod(int a);
extern float __cdecl gm_RandomFloat01(void);
extern int __cdecl gv_SendExtendProductionTime(int slot, int record, int item, int value, int a, int b);
extern int __cdecl gv_SendSetGraveOwner(int a, int record, int item, int value);
extern int __cdecl cm_CountOccupiedBuildingStats(char* record);
extern void __cdecl gv_SendSpawnEntities(char* record, int value);
extern void* __cdecl gm_LookupEntityRecordById(int id);
extern int __cdecl gm_GetSeasonTreasury(char* slot, char mode);
extern int __cdecl cm_GetCommandStatus(int handle);
extern void __cdecl cm_PollCommandQueue(void);
extern int __cdecl cm_ExecCommand(void);
extern int __cdecl cm_RequestCopyEntityData(unsigned int a, unsigned int b, int value, int d);

extern char gm_EntitySlotTable[];
extern int __cdecl gm_IsSlotEntryValid();
extern int __cdecl cm_SendCopyEntityData(void* msg);

/* ADDRESS: GOLD 0x004f1de0 */
/* ADDRESS: GOLDTL 0x004f3ef0 */
/* ADDRESS: GOLDDE 0x004dffb0 */
void __cdecl gv_UpdateGraveyardPlots(char* entity)
{
	int n;
	int result;
	ENTITY_SLOT* home;
	int value;
	int hits;
	int count;
	int total;
	char* list;
	int out;
	unsigned int block[0x3e];
	ENTITY_SLOT* slot;
	int* entry;
	int handle;
	int k;
	int i;
	float a;

	home = 0;
	n = 0;
	hits = 0;
	count = 0;
	total = 0;
	handle = -1;
	if (*(unsigned short*) (entity + 0x27) != 0xffff
	    && *(unsigned short*) (entity + 0x27) != *(unsigned short*) gm_CityEntity) {
		home = ((ENTITY_SLOT*) &((ENTITY_RECORD*)gm_EntitySlotTable)[*(unsigned short*) (entity + 0x27)]);
	}
	entry = (int*) FindSlotEntryFiltered(0, entity, 0, (void*) gm_IsSlotEntryValid, 0xff);
	if (entry != 0) {
		do {
			if (n >= 0x40 && handle != -1) {
				while (1) {
					if (cm_GetCommandStatus(handle) != 0)
						break;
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
				k = g_6652f8[result];

				for (i = 0; i < k; i++) {
					if (((int*) entry[4])[i * 0x11] != -1) {
						a = (gm_RandomFloat01() + 1.0f) * 0.5f;
						value = (int) ((g_662c30 * *(unsigned char*) ((char*) entry + 0xc))
							* g_6652e8[entry[0]] * a);
						if (value > 0
						    && ((gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry) ^ gm_GameTime) & 1) == 0) {
							handle = gv_RequestUpdateProductionProgress((int) entity, entry[0],
								gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry), -value);
							n++;
						}
						goto next_entry;
					}
				}
				handle = gv_SendSetGraveOwner(0, (int) entity, result,
					gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry));
				n++;
				continue;
			}
			a = (gm_RandomFloat01() + 1.0f) * 0.5f;
			result = entry[0];
			value = (int) ((g_662c30 * *(unsigned char*) ((char*) entry + 0xc))
				* g_6652e8[result] * a);
			if (value > 0) {
				list = (char*) *(int*) (entity + 0x65);
				if (((gm_GetEntitySlotIndex(list, entry) ^ gm_GameTime) & 1) == 0) {
					handle = gv_RequestUpdateProductionProgress((int) entity, result, gm_GetEntitySlotIndex(list, entry), -value);
					n++;
				}
			}
			if (home == 0)
				continue;
			if (slot != home && gm_GameTime % 4 == slot->entity_id.u32 % 4
			    && *(unsigned char*) ((char*) entry + 0xc) * g_662c30 < 0.66f) {
				handle = cm_RequestCopyEntityData(home->entity_id.u32, slot->entity_id.u32,
					-5 - gm_RandomMod(0x10), 1);
				n++;
				hits++;
			}
			if (*(unsigned short*) ((char*) entry + 0xa) != gm_GameTime)
				continue;
			result = gv_CalcGravePrice((int) slot, *(unsigned char*) ((char*) entry + 0xc), entry[0], 0, &out);
			if (slot == home) {
				handle = gv_SendExtendProductionTime((int) slot, (int) entity, entry[0],
					gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry), 10, 0);
			} else if (slot->entity_state.c != 6 && slot->entity_state.c != 7) {
				value = gm_GetSeasonTreasury((char *) slot, (char) gm_ActiveTownIndex);
				if ((int) (value * g_66417c) > result) {
					handle = gv_SendExtendProductionTime((int) slot, (int) entity, entry[0],
						gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry), 10, result);
					n++;
					count++;
					total += out;
					continue;
				}
				handle = gv_SendSetGraveOwner(0, (int) entity, entry[0],
					gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry));
			} else {
				memset(block, 0, sizeof(block));
				*(int*) ((char*) block + 8) = slot->entity_id.s32;
				*(int*) ((char*) block + 0x28) = gm_GameTime;
				*(int*) ((char*) block + 0x30) = gm_GameTimeSliceDword;
				*(int*) ((char*) block + 0xc) = *(int*) (entity + 1);
				*(int*) ((char*) block + 0x2c) = gm_GameTimeHour;
				*(int*) ((char*) block + 0x58) = *(int*) (entity + 1);
				*(unsigned char*) ((char*) block + 4) = 0x92;
				*(unsigned short*) ((char*) block + 0x34) = (unsigned short) gm_GameTimeTailWord;
				*(unsigned char*) ((char*) block + 0x36) = 9;
				*(int*) ((char*) block + 0x5c) = entry[0];
				*(char*) ((char*) block + 0x60) = (char) gm_GetEntitySlotIndex((char*) *(int*) (entity + 0x65), entry);
				*(int*) ((char*) block + 0x64) = result;
				*(int*) ((char*) block + 0x68) = 10;
				handle = cm_SendCopyEntityData(block);
			}
			n++;
next_entry:
			;
		} while ((entry = (int*) FindSlotEntryFiltered(0, entity, entry, (void*) gm_IsSlotEntryValid, 0xff)) != 0);
	}
	if (cm_CountOccupiedBuildingStats(entity) < 4)
		gv_SendSpawnEntities(entity, gm_RandomMod(2) + 1);
	if (home != 0 && (home->entity_state.c == 6 || home->entity_state.c == 7)) {
		if (count > 0)
			he_NotifyContractBatch((int) home, (int) entity, count, total);
		if (hits != 0)
			he_NotifyContractDefault((int) home, (int) entity);
	}
}
