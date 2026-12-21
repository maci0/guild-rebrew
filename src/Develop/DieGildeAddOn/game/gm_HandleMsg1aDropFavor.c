/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

typedef struct {
	char pad_000[0x4];
	int f4;
} GM_MSG1A_ENTITY;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(char*, int);
int gm_FindEntityCandidatesInRange(char*, int, int*, int, float, int*);
int gm_RandomMod(unsigned short);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004b82f0 */
/* ADDRESS: GOLD 0x004b7f40 */
/* ADDRESS: GOLDDETL 0x004a63a0 */
/* ADDRESS: GOLDDE 0x004b7f40 */
int gm_HandleMsg1aDropFavor(int* obj)
{
	int a;
	int b;
	char buf[0x400];
	GM_MSG1A_ENTITY* h;
	ENTITY_SLOT* t;
	char* s;
	int type;
	int r;
	int neg;
	int clamp;

	h = (GM_MSG1A_ENTITY*) gm_LookupEntityRecordById(obj[0]);
	if (h == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) h, 0x290) != 0) {
		return 0x400;
	}
	b = 0x600c00;
	if (gm_FindEntityCandidatesInRange((char*) h, 1, &b, 0, 100.0f, &a) == 0) {
		return 0x400;
	}
	type = a & 0xffff;
	t = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + type * 0x21c);
	r = gm_RandomMod(5) & 0xffff;
	neg = r * 2 + 6;
	cm_RequestCopyEntityData(h->f4, t->entity_id.s32, -neg, 1);
	s = buf;
	io_FormatTextBuffer(
		s,
		*(unsigned short*) ((char*) obj + 4) + 0x12e7,
		t->entity_index.u16,
		t->entity_index.u16,
		t->entity_index.u16
	);
	clamp = strlen(s) > 0x100;
	he_PostEntityMessage(h->f4, h->f4, s, clamp, 0x603, 0);
	return 0;
}
