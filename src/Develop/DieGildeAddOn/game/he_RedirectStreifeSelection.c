/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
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

/* SIZE 0x21c: the fields of an entity record used here */
typedef struct {
	unsigned short entity_index; /* +0x000 */
	char p2[2];
	int entity_id; /* +0x004 */
	char p8[0x164];
	int home_building; /* +0x16c */
	char p170[0xc];
	char* action; /* +0x17c */
	char p180[8];
	char selected; /* +0x188 */
	char p189[0x93];
} STREIFE_ENTITY;

#define ROW_INDEX(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].entity_index)
#define ROW_ID(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].entity_id)
#define ROW_HOME(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].home_building)
#define ROW_ACTION(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].action)
#define ROW_SELECTED(n) (((STREIFE_ENTITY*) gm_EntitySlotTable)[n].selected)

/* ADDRESS: GOLD 0x0052bbf0 */
/* ADDRESS: GOLDTL 0x00531320 */
/* ADDRESS: GOLDDETL 0x00519ca0 */
/* ADDRESS: GOLDDE 0x0052bbc0 */
void he_RedirectStreifeSelection(void)
{
	STREIFE_REDIRECT_MSG msg;
	int done;
	int state;
	int first;
	char* hit;
	int n;
	int* cursor;
	int count;
	OBJECT_INSTANCE* r;
	int i;

	count = 0;
	done = 0;
	state = 0;
	hit = 0;
	first = 0;
	msg.kind = 0;
	cursor = msg.ids;
	for (n = 0; n < 0x300; n++) {
		if (done) {
			break;
		}
		if (ROW_SELECTED(n) != 0) {
			if (state == 0) {
				if (ROW_ACTION(n) != 0 && ROW_HOME(n) != 0) {
					state = 0x43;
					hit = ROW_ACTION(n);
					if (*ROW_ACTION(n) == 'C') {
						if (ROW_HOME(n) != he_StreifeTargetGroup) {
							msg.kind = 'C';
							msg.flag36 = 2;
							first = ROW_HOME(n);
							msg.owner = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
							msg.v58 = *(int*) (he_StreifeTargetGroup + 1);
							msg.v5c = *(int*) (ROW_HOME(n) + 1);
							*cursor++ = ROW_ID(n);
							count++;
							for (i = count; i < 4; i++) {
								cursor[i - count] = -1;
							}
							for (i = 0; i < 4; i++) {
								if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
									*(int*) (hit + 0xc4 + i * 4) = -1;
									break;
								}
							}
						}
						else {
							r = gm_QueryEntities(*(int*) (he_StreifeTargetGroup + 0x5d), 1, 0, 0x146);
							for (i = 0; i < 4; i++) {
								if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
									*(int*) (hit + 0xc4 + i * 4) = -1;
									break;
								}
							}
							((void (*)(char*, int, int, int))
								 he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, ROW_INDEX(n), 0);
							cm_SendCancelCharacterActions(ROW_ID(n));
							ch_StartMovement(ROW_ID(n), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
						}
					}
				}
			}
			else if (state == 0x43 && ROW_HOME(n) == first && ROW_ACTION(n) == hit) {
				if (ROW_HOME(n) != he_StreifeTargetGroup) {
					*cursor = ROW_ID(n);
					count++;
					cursor++;
					for (i = 0; i < 4; i++) {
						if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
							*(int*) (hit + 0xc4 + i * 4) = -1;
							break;
						}
					}
					if (count > 3) {
						done = 1;
					}
				}
				else {
					r = gm_QueryEntities(*(int*) (he_StreifeTargetGroup + 0x5d), 1, 0, 0x146);
					for (i = 0; i < 4; i++) {
						if (*(int*) (hit + 0xc4 + i * 4) == ROW_ID(n)) {
							*(int*) (hit + 0xc4 + i * 4) = -1;
							break;
						}
					}
					((void (*)(char*, int, int, int))
						 he_AssignActionSlot)((char*) he_StreifeTargetGroup, 0, ROW_INDEX(n), 0);
					cm_SendCancelCharacterActions(ROW_ID(n));
					ch_StartMovement(ROW_ID(n), *(int*) (he_StreifeTargetGroup + 1), r->entity_id.s32, 0, 0, 0);
				}
			}
			ROW_SELECTED(n) = 0;
		}
	}
	if (hit != 0) {
		cm_SendSetHE(*(int*) (hit + 0x70), hit);
	}
	if (msg.kind != 0) {
		cm_SendCopyEntityData(&msg);
	}
}
