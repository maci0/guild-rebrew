#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

int gm_RandomMod(int n);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int gm_HasActiveSpecialObject(char* rec, int mode);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
int gm_GetBuildingTypeCategory(int type);
char* gm_FindNextFilteredEntity(void);
void io_FormatTextBuffer(char* buf, int fmt, int a, int b, int c, int d);
void he_PostEntityMessage(int a, int b, char* buf, int overflow, int msg, int zero);

/* ADDRESS: GOLDTL 0x004ba830 */
/* ADDRESS: GOLDDETL 0x004a88d0 */
/* ADDRESS: GOLDDE 0x004ba470 */
/* ADDRESS: GOLD 0x004ba460 */
int gm_HandleMsg30DamageWorker(unsigned short* request)
{
	char buf[0x100];
	int list[8];
	ENTITY_SLOT* rec;
	ENTITY_SLOT* slot;
	char* p;
	char* e;
	int pick;
	int count;
	int i;
	int n;
	int t;
	int v;

	count = 0;
	slot = 0;
	rec = gm_LookupEntityRecordById(*(int*) request);
	if (rec == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) rec, 0x290) == 0) {
		e = (char*) gm_StartFilteredEntitySearch(1, 3, rec->entity_index.u16);
		if (e != 0) {
			do {
				if (count >= 8) {
					break;
				}
				if (gm_GetBuildingTypeCategory((unsigned char) *e) == 1) {
					list[count] = (int) e;
					count++;
				}
				e = gm_FindNextFilteredEntity();
			} while (e != 0);
			if (count != 0) {
				pick = list[gm_RandomMod(count) & 0xffff];
				i = 0;
				for (p = (char*) ((int) &gm_EntitySlotTable + 0x16c); (int) p < ((int) &gm_EntitySlotTable + 0x6556c);
					 p += 0x21c, i++) {
					if (*(unsigned char*) (p - 0x16a) == 1 && *(int*) p == pick) {
						slot = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + i * 0x21c);
						break;
					}
				}
				if (pick != 0 && slot != 0) {
					n = slot->slot_name.u8[1];
					if (n > 0) {
						t = (gm_RandomMod(10) & 0xffff) + 5;
						if (n < t) {
							v = n;
						}
						else {
							v = (gm_RandomMod(10) & 0xffff) + 5;
						}
						cm_RequestModifyEntityLevel(slot->entity_id.s32, 1, -(int) (signed char) v);
						io_FormatTextBuffer(
							buf,
							*(unsigned short*) ((char*) request + 4) + 0x12e7,
							slot->entity_index.u16,
							pick,
							slot->entity_index.u16,
							0x16b8
						);
						he_PostEntityMessage(
							rec->entity_id.s32,
							rec->entity_id.s32,
							buf,
							0x100 < strlen(buf),
							0x603,
							0
						);
						return 0;
					}
				}
			}
		}
	}
	return 0x400;
}
