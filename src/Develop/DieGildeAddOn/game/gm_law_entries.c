#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"


#include <string.h>

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDTL 0x004f4830 */
/* ADDRESS: GOLDDE 0x004e08f0 */
int gm_GetLawEntry(int idx, void* dst)
{
	if (idx >= 0x1d) {
		return 0;
	}
	memcpy(dst, &((GM_LAW_ENTRY*)gm_LawEntries)[idx], sizeof(GM_LAW_ENTRY));
	return 1;
}

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

char* gm_LookupEntityRecordById(int id);
void gm_FormatLawName(char* buf, int k);
void he_NotifyLawChange(char* o, char* buf);

/* ADDRESS: GOLD 0x004f27d0 */
/* ADDRESS: GOLDTL 0x004f48e0 */
/* ADDRESS: GOLDDE 0x004e09a0 */
int gm_ApplyLawChange(char* msg)
{
	int rec[9];
	char buf[0x100];
	char* entity;

	if (gm_GetLawEntry(*(unsigned char*) (msg + 4), rec) == 0) {
		return 0;
	}
	((GM_LAW_ENTRY*)gm_LawEntries)[*(unsigned char*) (msg + 4)].value = *(int*) (msg + 5);
	if (((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id != *(int*) msg) {
		entity = gm_LookupEntityRecordById(*(int*) msg);
		if (entity != 0) {
			gm_FormatLawName(buf, *(unsigned char*) (msg + 4));
			he_NotifyLawChange(entity, buf);
		}
	}
	return 1;
}

extern char g_9a3825[];


/* ADDRESS: GOLD 0x004f39e0 */
/* ADDRESS: GOLDTL 0x004f5dd0 */
/* ADDRESS: GOLDDE 0x004e1bb0 */
int gm_SumStraftatSeverity(int entityId)
{
	GM_LAW_ENTRY buf;
	int sum;
	int cursor;

	sum = 0;
	for (cursor = (int) g_9a3825; cursor < (int) (g_9a3825 + 0x5a00); cursor += 0x2d) {
		if (*(int*) (cursor - 0xf) == entityId && *(int*) cursor == 1) {
			gm_GetLawEntry(*(unsigned char*) (cursor - 9), &buf);
			sum += buf.unknown0c;
		}
	}
	return sum;
}
