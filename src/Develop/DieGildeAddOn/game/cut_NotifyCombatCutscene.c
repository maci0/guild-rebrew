#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"

#include <string.h>
typedef struct Stats {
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
/* SIZE 0xb8 */

#include "Develop/Units/vfs/txt_text_ids.h"
extern char str_empty[];

char* gm_LookupEntityRecordById(int);
char* gm_FindRecordById(int);
int gm_CalcEntityInventoryStats(char* e, Stats* s);
int gm_SearchTable67(int);
int gm_StartFilteredEntitySearch(int, ...);
int cut_GetBuildingCombatType(int);
void io_FormatTextBuffer(char*, int, ...);
void he_SendCmdMessage(char*, char*, char*, char*);

/* Sends the two parties of a transfer (+0x34, +0x38) their message pair, */
/* chosen by the flag byte at +0x7c (1, 2 or 4). With flag 1 set, every */
/* listed record (+0x100, -1 = none) must exist and hold a positive total. */

/* ADDRESS: GOLDTL 0x004d74b0 */
/* ADDRESS: GOLDDETL 0x004c4400 */
/* ADDRESS: GOLDDE 0x004d60b0 */
int cut_NotifyCombatCutscene(char* event)
{
	int _t770;
	int next;
	int type;
	volatile int i;
	volatile int combatType;
	char* partyB;
	int targetObj;
	char buf[0x400];
	Stats st;
	volatile char* partyA;
	char* entry;
	int* targetIds;
	signed char flags;

	partyA = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	partyB = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (partyA == 0 || partyB == 0 || partyA == partyB) {
		goto ret_false;
	}
	if (0x7c [event] & 1) {
		i = 0;
		targetIds = (int*) (event + 0x100);
		do {
			int id = *targetIds;
			if (id == -1) {
				targetIds++;
			}
			else {
				entry = gm_FindRecordById(id);
				if (entry == 0) {
				ret_false:
					return 0;
				}
				gm_CalcEntityInventoryStats(entry, &st);
				if (st.total_value <= 0) {
					return 0;
				}
				targetIds++;
			}
			next = i + 1;
			i = next;
		} while (next < 3);
	}
	targetObj = gm_SearchTable67(*(int*) (event + 0x14));
	if (!gm_StartFilteredEntitySearch(1, 1, *(int*) (event + 0x10c))) {
		return 0;
	}
	flags = event[0x7c];
	if (flags & 1) {
		io_FormatTextBuffer(buf, 0x11e0, ((ENTITY_SLOT*) partyB)->entity_index.u16);
		{
			strcat(buf, txt_TextEntries[4578]);
			he_SendCmdMessage(partyA, event, buf, str_empty);
		}
		io_FormatTextBuffer(buf, 0x11e1, ((ENTITY_SLOT*) partyA)->entity_index.u16);
		strcat(buf, txt_TextEntries[4578]);
		he_SendCmdMessage(partyB, event, buf, str_empty);
	}
	else if (flags & 2) {
		_t770 = gm_SearchTable67(*(int*) (event + 0x10c));
		type = cut_GetBuildingCombatType(_t770) + 0x1125;
		combatType = type;
		io_FormatTextBuffer(
			buf,
			0x11e3,
			type,
			((ENTITY_SLOT*) partyB)->entity_index.u16,
			targetObj
		);
		strcat(buf, txt_TextEntries[4581]);
		he_SendCmdMessage(partyA, event, buf, str_empty);
		io_FormatTextBuffer(buf, 0x11e4, ((ENTITY_SLOT*) partyA)->entity_index.u16, combatType, targetObj);
		strcat(buf, txt_TextEntries[4581]);
		he_SendCmdMessage(partyB, event, buf, str_empty);
		return 1;
	}
	else if (flags & 4) {
		io_FormatTextBuffer(buf, 0x11e6, ((ENTITY_SLOT*) partyB)->entity_index.u16);
		strcat(buf, txt_TextEntries[4584]);
		he_SendCmdMessage(partyA, event, buf, str_empty);
		io_FormatTextBuffer(buf, 0x11e7, ((ENTITY_SLOT*) partyA)->entity_index.u16);
		strcat(buf, txt_TextEntries[4584]);
		he_SendCmdMessage(partyB, event, buf, str_empty);
	}
	return 1;
}
