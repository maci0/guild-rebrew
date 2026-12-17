/* clang-format off */
#include <string.h>
/* clang-format on */

extern char* ch_ActionQueuePool;
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
extern int ch_FadeSlots[0x30];
extern void* ch_PathGridMap;
extern char str_empty[];

int ch_ExecPlayAnimation();
int ch_RunStandUpAnimation();
void ch_DroppingObject(char* ev);
int ch_ExecTurnTowards();
void ch_Move2Universe(char* action);
void ch_ExecuteTurn90(char* task);
int ch_UpdateFade();
int ch_UpdateWait();
char* m_alloc(int, const char*);
void ch_DeclareAction(int, void*, int, const char*, int);
int ch_AllocMap(float);

/* Allocates the character action queue and registers the action handlers. */
/* ADDRESS: GOLDTL 0x0040bde0 */
/* ADDRESS: GOLDDETL 0x0040ace0 */
int ch_InitActionQueue(void)
{
	ch_ActionQueuePool = m_alloc(0xc5440, "ch:Open:ActionQueue");
	if (ch_ActionQueuePool == 0) {
		return 0;
	}
	memset(((int*) ch_ActionDefinitions), 0, sizeof(int[0x4c0]));
	memset(((int*) ch_CharacterSlots), 0, sizeof(int[0x300]));
	ch_DeclareAction(7, ch_ExecuteTurn90, 1, "bewegung/dreh_90_rechts", 2);
	ch_DeclareAction(0, ch_ExecFinishAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(23, ch_ExecPlayAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(45, ch_WalkOnPath, 1, "bewegung/gehen", 3);
	ch_DeclareAction(58, ch_WalkOnPath58, 1, "bewegung/gehen", 3);
	ch_DeclareAction(57, ch_RunWalkToRandomDummy, 1, &(*str_empty), 1);
	ch_DeclareAction(46, ch_ExecPlayAnimation, 1, &(*str_empty), 1);
	ch_DeclareAction(47, ch_RunAnimationEvent, 1, &(*str_empty), 0);
	ch_DeclareAction(48, ch_RunStandUpAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(49, ch_TakingObject, 1, &(*str_empty), 0);
	ch_DeclareAction(50, ch_DroppingObject, 1, &(*str_empty), 0);
	ch_DeclareAction(51, ch_Move2Universe, 1, &(*str_empty), 3);
	ch_DeclareAction(53, ch_ExecTurnTowards, 1, &(*str_empty), 1);
	ch_DeclareAction(54, ch_ExecuteAttachAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(55, ch_DequeueIfIdle, 1, &(*str_empty), 1);
	ch_DeclareAction(56, ch_UpdateFade, 1, &(*str_empty), 1);
	ch_DeclareAction(59, ch_UpdateWait, 1, &(*str_empty), 1);
	ch_DeclareAction(52, UsingGate, 1, &(*str_empty), 5);
	memset(ch_FadeSlots, 0, sizeof(ch_FadeSlots));
	(*(int*) &ch_PathGridMap) = ch_AllocMap(60.0f);
	return 1;
}
unsigned char _dpad_6b5c60[92] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
