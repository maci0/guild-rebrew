/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern int he_StreifeTargetGroup;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

/* SIZE 0xf8: stack message sent through cm_SendCopyEntityData */
typedef struct {
	int h0;
	unsigned char kind;
	char p5[3];
	int owner;
	char pc[0x2a];
	unsigned char flag36;
	char p37[0x21];
	int v58;
	int v5c;
	char p60[0x10];
	int ids[4];
	char p80[0x78];
} STREIFE_REDIRECT_MSG;

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void cm_SendCancelCharacterActions(int);
void ch_StartMovement(int, int, int, int, int, int);
int cm_SendSetHE(int, char*);
void cm_SendCopyEntityData(STREIFE_REDIRECT_MSG*);

#if defined(REBREW_GOLD)
#define STREIFE_SELECTION_BEGIN 0x770cec
#define STREIFE_SELECTION_END 0x7d60ec
#elif defined(REBREW_GOLDDETL)
#define STREIFE_SELECTION_BEGIN 0x79ceac
#define STREIFE_SELECTION_END 0x8022ac
#else
#define STREIFE_SELECTION_BEGIN 0x7f4e0c
#define STREIFE_SELECTION_END 0x85a20c
#endif
/* ADDRESS: GOLDTL 0x00531320 */
/* ADDRESS: GOLDDETL 0x00519ca0 */
void he_RedirectStreifeSelection(void)
{
	STREIFE_REDIRECT_MSG msg;
	int done;
	int state;
	int first;
	register int g;
	register char* hit;
	register char* row;
	int* cursor;
	int count;
	register OBJECT_INSTANCE* r;
	int i;
	register int rowId;
	int rowField;

	g = he_StreifeTargetGroup;
	count = 0;
	done = 0;
	state = 0;
	hit = 0;
	first = 0;
	msg.kind = 0;
	cursor = msg.ids;
	row = (char*) STREIFE_SELECTION_BEGIN;
	for (;;) {
		if (done != 0) {
			break;
		}
		if (row[0x1c] == 0) {
			row += 0x21c;
			if ((int) row >= (int) STREIFE_SELECTION_END) {
				break;
			}
			continue;
		}
		if (state == 0) {
			if (*(char**) (row + 0x10) == 0) {
				goto next;
			}
			rowField = *(int*) row;
			if (rowField == 0) {
				goto next;
			}
			i = *(char*) *(char**) (row + 0x10);
			state = 0x43;
			hit = *(char**) (row + 0x10);
			if ((char) i != 'C') {
				goto next;
			}
			if (rowField != g) {
				msg.kind = 'C';
				msg.flag36 = 2;
				first = rowField;
				cursor++;
				msg.owner = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				msg.v58 = *(int*) (g + 1);
				msg.v5c = *(int*) (first + 1);
				rowId = *(int*) (row - 0x168);
				cursor[-1] = rowId;
				count++;
				if (count < 4) {
					for (i = count; i < 4; i++) {
						cursor[i - count] = -1;
					}
				}
				for (i = 0; i < 4; i++) {
					if (*(int*) (hit + 0xc4 + i * 4) == rowId) {
						*(int*) (hit + 0xc4 + i * 4) = -1;
						goto state0_tail;
					}
				}
				goto next;
			}
			r = gm_QueryEntities(*(int*) (g + 0x5d), 1, 0, 0x146);
			for (i = 0; i < 4; i++) {
				if (*(int*) (hit + 0xc4 + i * 4) == *(int*) (row - 0x168)) {
					*(int*) (hit + 0xc4 + i * 4) = -1;
					break;
				}
			}
			i = *(unsigned short*) (row - 0x16c);
			((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, i, 0);
			cm_SendCancelCharacterActions(*(int*) (row - 0x168));
			ch_StartMovement(*(int*) (row - 0x168), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
		state0_tail:
			g = he_StreifeTargetGroup;
		}
		else {
			if (state != 0x43 || *(int*) row != first || *(char**) (row + 0x10) != hit) {
				goto next;
			}
			rowField = *(int*) row;
			if (rowField != g) {
				rowId = *(int*) (row - 0x168);
				*cursor = rowId;
				count++;
				cursor++;
				for (i = 0; i < 4; i++) {
					if (*(int*) (hit + 0xc4 + i * 4) == rowId) {
						*(int*) (hit + 0xc4 + i * 4) = -1;
						g = he_StreifeTargetGroup;
						break;
					}
				}
				if (count > 3) {
					done = 1;
				}
				goto next;
			}
			r = gm_QueryEntities(*(int*) (g + 0x5d), 1, 0, 0x146);
			for (i = 0; i < 4; i++) {
				if (*(int*) (hit + 0xc4 + i * 4) == *(int*) (row - 0x168)) {
					*(int*) (hit + 0xc4 + i * 4) = -1;
					break;
				}
			}
			i = *(unsigned short*) (row - 0x16c);
			((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, i, 0);
			cm_SendCancelCharacterActions(*(int*) (row - 0x168));
			ch_StartMovement(*(int*) (row - 0x168), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
		}
	next:
		row[0x1c] = 0;
		row += 0x21c;
		if ((int) row >= (int) STREIFE_SELECTION_END) {
			break;
		}
	}
	if (hit != 0) {
		cm_SendSetHE(*(int*) (hit + 0x70), hit);
	}
	if (msg.kind != 0) {
		cm_SendCopyEntityData(&msg);
	}
}
