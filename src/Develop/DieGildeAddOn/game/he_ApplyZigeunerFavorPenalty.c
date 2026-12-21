/* SIZE 0x18 */
typedef struct {
	unsigned char c0;
	char pad1[3];
	int id;
	char pad8[0x10];
} rec18;

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

int amt_GetRoleTemplate(int, rec18*);
unsigned short gm_RandomMod(int);
void amt_AdjustOfficeHoldersFavor(ENTITY_RECORD*, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);

/* ADDRESS: GOLDDETL 0x00561e50 */
/* ADDRESS: GOLDDE 0x00573820 */
void he_ApplyZigeunerFavorPenalty(ENTITY_RECORD* a, ENTITY_RECORD* b)
{
	rec18 r;
	char text1[0x400];
	char text2[0x400];
	int i;
	int d;
	int p;
	int id;

	if (amt_GetRoleTemplate(b->role_flags[1], &r) != 0 && (p = r.id) != 0) {
		amt_AdjustOfficeHoldersFavor(b, p, -20 - gm_RandomMod(0x10));
	}
	else if (b->entity_state != 6 && b->entity_state != 7 && b->entity_state != 5) {
		amt_AdjustOfficeHoldersFavor(b, gm_RandomMod(3) + 1, gm_RandomMod(0x10) + 0x14);
	}
	else {
		d = -20 - gm_RandomMod(0x10);
		for (i = 0; i < 768; i++) {
			if (i != b->entity_index && (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 6 ||
										 ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 7 ||
										 ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 5)) {
				cm_RequestCopyEntityData(b->entity_id, ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id, d, 1);
			}
		}
	}
	if (b == a) {
		id = 0x41dd;
	}
	else {
		id = 0x41dc;
	}
	io_FormatTextBuffer(text1, 0x41df);
	io_FormatTextBuffer(text2, id, text1);
	he_PostEntityMessage(b->entity_id, -1, text2, 1, 0x5fb, 0);
}
