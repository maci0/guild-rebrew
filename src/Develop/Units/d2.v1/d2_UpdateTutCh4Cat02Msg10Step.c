/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x3c */
struct fsm {
	int state;
	int next;
	int pad8;
	int since;
	char pad10[0x28];
	int flag;
};

#pragma pack(1)
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad[0x24c];
};

/* SIZE 0x29 */
struct item {
	unsigned char good;
	char pad1[0x26];
	unsigned short owner;
};
#pragma pack()

extern int* const d2_TutorialState;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00565510 */
/* ADDRESS: GOLDDE 0x00576ee0 */
int d2_UpdateTutCh4Cat02Msg10Step(int* ev)
{
	struct item* p;

	if (ev[0] == 0x2b && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->good].category == 2 && p->owner == gm_LocalPlayerSlot &&
			(*(struct fsm**) &d2_TutorialState)->flag == 0 &&
			(ev[3] == 5 || ev[3] == 2 || ev[3] == 0xd || ev[3] == 8)) {
			(*(struct fsm**) &d2_TutorialState)->flag = 1;
			(*(struct fsm**) &d2_TutorialState)->next = 0xa;
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
		}
	}
	else if (ev[0] == 0x10 && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->good].category == 2 && p->owner == gm_LocalPlayerSlot) {
			if (ev[2] == 0 && (*(struct fsm**) &d2_TutorialState)->flag == 0) {
				(*(struct fsm**) &d2_TutorialState)->next = 9;
			}
			if (ev[2] == 1) {
				if ((*(struct fsm**) &d2_TutorialState)->flag == 1) {
					(*(struct fsm**) &d2_TutorialState)->next = 0xb;
				}
				else {
					(*(struct fsm**) &d2_TutorialState)->next = 4;
				}
			}
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}
