/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct {
	int a;
	int b;
	int c;
	char flag;
	char pad[0x1f];
} CUT_ENTITY_SLOT_MSG;
/* SIZE 0x2c */

CUT_ENTITY_SLOT_MSG* gm_FindOrCreateEntitySlot(char*, char*);
void cm_SendUpdateCutsceneEntitySlot(int, CUT_ENTITY_SLOT_MSG*);

/* ADDRESS: GOLDDETL 0x004be860 */
/* ADDRESS: GOLDDE 0x004d0520 */
void cut_SendExitSlotCommand(char* ctx, char* entity)
{
	CUT_ENTITY_SLOT_MSG* s;
	CUT_ENTITY_SLOT_MSG r;

	s = gm_FindOrCreateEntitySlot(ctx, entity);
	s->flag = 0;
	r = *s;
	r.a = ((ENTITY_SLOT*) entity)->entity_id.s32;
	r.b = 8;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (ctx + 0x10), &r);
}
