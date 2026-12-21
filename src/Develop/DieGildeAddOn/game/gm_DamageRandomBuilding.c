#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

unsigned short* gm_LookupEntityRecordById(int);
unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_FindNextFilteredEntity(void);
int gm_GetBuildingTypeCategory(int);
unsigned short gm_RandomMod(int);
void cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(void*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);

extern unsigned char g_773d75;
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004ba620 */
/* ADDRESS: GOLDDE 0x004ba630 */
int gm_DamageRandomBuilding(int* noticeRequest)
{
	char buf[0x100];
	char* ents[16];
	ENTITY_SLOT* entity;
	char* chosen;
	char* found;
	unsigned char* it;
	unsigned char* rp;
	int n;
	int k;
	int i;
	int end;
	int step;
	int stride;
	int cat;

	n = 0;
	found = 0;
	k = 0;
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(noticeRequest[0]);
	if (entity == 0) {
		return 1;
	}

	for (it = gm_StartFilteredEntitySearch(1, 3, entity->entity_index.u16); it != 0; it = gm_FindNextFilteredEntity()) {
		if (n >= 8) {
			break;
		}
		cat = gm_GetBuildingTypeCategory(it[0]);
		if (cat == 1 || cat == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n != 0) {
		chosen = ents[gm_RandomMod(n)];
		if (gm_RandomMod(2) != 0) {
			i = 0;
			end = 0x180;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}
		else {
			i = 0x180;
			end = 0x300;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}

		for (stride = i; stride < end; stride += step) {
			rp = &((ENTITY_RECORD*) gm_EntitySlotTable)[stride].entity_state;
			if (rp[0] == 6 || rp[0] == 7 || rp[0] >= 0xa) {
				continue;
			}
			if (*(unsigned short*) (rp - 2) == 0xffff) {
				continue;
			}
			ents[k++] = (char*) (rp - 2);
			if (k == 0x10) {
				break;
			}
		}
		if (k != 0) {
			found = ents[gm_RandomMod(k)];
		}
		if (chosen == 0 || found == 0) {
			return 0x400;
		}
		cm_SendSellObjekt(*(int*) (chosen + 1), -1, gm_RandomMod(2) + 0x134, 1, g_773d75, 0);
		io_FormatTextBuffer(buf, *(unsigned short*) (noticeRequest + 1) + 0x12e7, *(unsigned short*) found);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			entity->entity_id.s32,
			buf,
			strlen(buf) > 0x100,
			0x603,
			*(int*) (chosen + 1),
			-1,
			0,
			0
		);
		return 0;
	}
	return 0x400;
}
#else
/* ADDRESS: GOLDTL 0x004ba9f0 */
/* ADDRESS: GOLDDETL 0x004a8a90 */
int gm_DamageRandomBuilding(int* noticeRequest)
{
	char buf[0x100];
	char* ents[16];
	ENTITY_SLOT* entity;
	char* chosen;
	char* found;
	unsigned char* it;
	unsigned char* rp;
	int n;
	int k;
	int i;
	int end;
	int step;
	int stride;
	int cat;

	n = 0;
	found = 0;
	k = 0;
	entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(noticeRequest[0]);
	if (entity == 0) {
		return 1;
	}

	for (it = gm_StartFilteredEntitySearch(1, 3, entity->entity_index.u16); it != 0; it = gm_FindNextFilteredEntity()) {
		if (n >= 8) {
			break;
		}
		cat = gm_GetBuildingTypeCategory(it[0]);
		if (cat == 1 || cat == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n != 0) {
		chosen = ents[gm_RandomMod(n)];
		if (gm_RandomMod(2) != 0) {
			i = 0;
			end = 0x180;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}
		else {
			i = 0x180;
			end = 0x300;
			step = 1;
			if (gm_RandomMod(2) != 0) {
				end = 0;
				i = 0x180;
				step = -1;
			}
		}

		for (stride = i; stride < end; stride += step) {
			rp = &((ENTITY_RECORD*) gm_EntitySlotTable)[stride].entity_state;
			if (rp[0] == 6 || rp[0] == 7 || rp[0] >= 0xa) {
				continue;
			}
			if (*(unsigned short*) (rp - 2) == 0xffff) {
				continue;
			}
			ents[k++] = (char*) (rp - 2);
			if (k == 0x10) {
				break;
			}
		}
		if (k != 0) {
			found = ents[gm_RandomMod(k)];
		}
		if (chosen == 0 || found == 0) {
			return 0x400;
		}
		cm_SendSellObjekt(*(int*) (chosen + 1), -1, gm_RandomMod(2) + 0x134, 1, g_773d75, 0);
		io_FormatTextBuffer(buf, *(unsigned short*) (noticeRequest + 1) + 0x12e7, *(unsigned short*) found);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			entity->entity_id.s32,
			buf,
			strlen(buf) > 0x100,
			0x603,
			*(int*) (chosen + 1),
			-1,
			0,
			0
		);
		return 0;
	}
	return 0x400;
}
#endif
