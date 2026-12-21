#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>

ENTITY_SLOT* gm_LookupEntityRecordById(int);

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void gm_ResolveEntityById(void*, void*, void*, int);
int gm_CheckEntityType(char*);
unsigned short gm_RandomMod(int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004b9320 */
/* ADDRESS: GOLD 0x004b8f70 */
/* ADDRESS: GOLDDETL 0x004a73d0 */
/* ADDRESS: GOLDDE 0x004b8f70 */
int gm_HandleMsg24PostHandlungNews(char* request)
{
	ENTITY_SLOT* e;
	HE_ACTION_RECORD* it;
	char* obj;
	char* o1;
	char* o2;

	char buf[0x800];
	int ids[8];
	char* cand[8];
	int resolved_first_participant;
	int resolved_second_participant;
	int resolvedObject;
	int n;
	int r;
	int k;
	int len;

	n = 0;
	e = gm_LookupEntityRecordById(*(int*) request);
	if (e == 0) {
		return 1;
	}

	it = he_StartHandlungSearch(1, 0, 0xf);
	while (it != 0) {
		if (n >= 8) {
			break;
		}
		gm_ResolveEntityById(0, &resolvedObject, 0, it->f_ac.s32);
		obj = (char*) resolvedObject;
		if (obj != 0 && *(int*) (obj + 0xa) == e->entity_index.u16) {
			gm_ResolveEntityById(&resolved_second_participant, 0, 0, it->f_b4.s32);
			gm_ResolveEntityById(&resolved_first_participant, 0, 0, it->f_b0);
			if ((resolved_second_participant != 0 && gm_CheckEntityType((char*) resolved_second_participant) != 0) ||
				(resolved_first_participant != 0 && gm_CheckEntityType((char*) resolved_first_participant) != 0)) {
				if ((*(char*) resolved_first_participant == 0x47) || *(char*) resolved_second_participant == 0x47) {
					cand[n] = (char*) it;
					ids[n] = resolvedObject;
					n++;
				}
			}
		}
		it = he_fn_Handlung();
	}
	if (n == 0) {
		return 0x400;
	}
	r = (int) gm_RandomMod(n) & 0xffff;
	obj = cand[r];
	resolvedObject = ids[r];
	gm_ResolveEntityById(&resolved_first_participant, 0, 0, *(int*) (obj + 0xb0));
	gm_ResolveEntityById(&resolved_second_participant, 0, 0, *(int*) (obj + 0xb4));
	o1 = (char*) resolved_first_participant;
	o2 = (char*) resolved_second_participant;
	if (*o1 == 0x47) {
		k = *(int*) (o1 + 0x65);
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (request + 4) + 0x12e7,
			gm_TownTable + ((k << 6) - k) * 3 * 4,
			gm_TownTable,
			gm_TownTable
		);
	}
	else {
		k = *(int*) (o2 + 0x65);
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (request + 4) + 0x12e7,
			gm_TownTable,
			gm_TownTable + ((k << 6) - k) * 3 * 4,
			gm_TownTable + ((k << 6) - k) * 3 * 4
		);
	}
	len = strlen(buf);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, (unsigned int) len > 0x100 ? 1 : 0, 0x5ef, 0);
	return 0;
}
