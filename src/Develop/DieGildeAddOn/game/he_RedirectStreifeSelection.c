#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern int he_StreifeTargetGroup;
#include "Develop/DieGildeAddOn/game/game_player.h"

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
#include "Develop/DieGildeAddOn/game/he_action.h"
void cm_SendCancelCharacterActions(int);
void ch_StartMovement(int, int, int, int, int, int);
int cm_SendSetHE(int, char*);
void cm_SendCopyEntityData(STREIFE_REDIRECT_MSG*);

#if defined(REBREW_GOLD)
#define STREIFE_SELECTION_BEGIN 0x770cec
#define STREIFE_SELECTION_END 0x7d60ec
#elif defined(REBREW_GOLDDE)
#define STREIFE_SELECTION_BEGIN 0x79ceac
#define STREIFE_SELECTION_END 0x8022ac
#else
#define STREIFE_SELECTION_BEGIN 0x7f4e0c
#define STREIFE_SELECTION_END 0x85a20c
#endif
/* ADDRESS: GOLDTL 0x00531320 */
/* ADDRESS: GOLDDE 0x00519ca0 */
void he_RedirectStreifeSelection(void)
{
	STREIFE_REDIRECT_MSG msg;
	int* cursor;
	char* row;
	char* hit;
	char* p;
	OBJECT_INSTANCE* r;
	int count;
	int first;
	int state;
	int done;
	int g;
	int i;

	g = he_StreifeTargetGroup;
	cursor = msg.ids;
	count = 0;
	done = 0;
	state = 0;
	hit = 0;
	first = 0;
	msg.kind = 0;
	for (row = (char*) STREIFE_SELECTION_BEGIN; (int) row < STREIFE_SELECTION_END; row += 0x21c) {
		if (done != 0) {
			break;
		}
		if (row[0x1c] == 0) {
			continue;
		}
		if (state == 0) {
			p = *(char**) (row + 0x10);
			if (p == 0 || *(int*) row == 0) {
				goto next;
			}
			state = 0x43;
			hit = p;
			if (*p != 'C') {
				goto next;
			}
			if (*(int*) row != g) {
				msg.kind = 'C';
				msg.flag36 = 2;
				first = *(int*) row;
				cursor++;
				msg.owner = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				msg.v58 = *(int*) (g + 1);
				msg.v5c = *(int*) (*(int*) row + 1);
				cursor[-1] = *(int*) (row - 0x168);
				count++;
				if (count < 4) {
					for (i = 0; i < 4 - count; i++) {
						cursor[i] = -1;
					}
				}
				for (i = 0; i < 4; i++) {
					if (*(int*) (hit + 0xc4 + i * 4) == *(int*) (row - 0x168)) {
						*(int*) (hit + 0xc4 + i * 4) = -1;
						g = he_StreifeTargetGroup;
						break;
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
			((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, *(unsigned short*) (row - 0x16c), 0);
			cm_SendCancelCharacterActions(*(int*) (row - 0x168));
			ch_StartMovement(*(int*) (row - 0x168), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
			g = he_StreifeTargetGroup;
		} else {
			if (state != 0x43 || *(int*) row != first || *(char**) (row + 0x10) != hit) {
				goto next;
			}
			if (*(int*) row != g) {
				*cursor = *(int*) (row - 0x168);
				count++;
				cursor++;
				for (i = 0; i < 4; i++) {
					if (*(int*) (hit + 0xc4 + i * 4) == *(int*) (row - 0x168)) {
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
			((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, *(unsigned short*) (row - 0x16c), 0);
			cm_SendCancelCharacterActions(*(int*) (row - 0x168));
			ch_StartMovement(*(int*) (row - 0x168), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
			g = he_StreifeTargetGroup;
		}
	next:
		row[0x1c] = 0;
	}
	if (hit != 0) {
		cm_SendSetHE(((HE_ACTION_RECORD*) hit)->f_70, hit);
	}
	if (msg.kind != 0) {
		cm_SendCopyEntityData(&msg);
	}
}
