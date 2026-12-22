#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
#include <string.h>

char* ch_FindCharacterByName(char*);
char* gm_FindRecordById(int);
char* gm_SearchTable67(int);
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(char*);
void d3_SelectSceneContext(int, int);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
char* ch_CreateAction(char*, int, int);

#if defined(REBREW_GOLD)
#define CHR_DUMMY_SCENE_STRIDE 992
#else
#define CHR_DUMMY_SCENE_STRIDE 988
#endif

/* ADDRESS: GOLD 0x004c9830 */
/* ADDRESS: GOLDTL 0x004ca3d0 */
/* ADDRESS: GOLDDETL 0x004b7bb0 */
/* ADDRESS: GOLDDE 0x004c9830 */
int cm_ExChrWalkToDummy(char* command, char* result)
{
	int saved;
	char buf[0x80];
	char* character;
	char* s;
	char* r;
	char* dummy;
	char* queuedWalk;
	int k;

	s = 0;
	r = 0;
	sprintf(buf, "sp_%i", *(int*) (command + 0x10));
	character = ch_FindCharacterByName(buf);
	if (character == 0) {
		return 1;
	}
	if (*(int*) (command + 0x18) != -1) {
		s = gm_FindRecordById(*(int*) (command + 0x18));
	}
	else {
		r = gm_SearchTable67(*(int*) (command + 0x14));
	}
	saved = d3_CurrentContextIndex;
	if (*(int*) (command + 0x18) != -1) {
		k = init_EnsureObjektSceneContext(s);
	}
	else if (*(int*) (command + 0x14) != -1) {
		k = init_AllocateGebaeudeSceneSlot(r);
	}
	else {
		k = 0;
	}
	if (k == -1) {
		return 2;
	}
	if (ch_SceneBusyTable[k * CHR_DUMMY_SCENE_STRIDE] != 0) {
		return 3;
	}
	if (command[0x1c] != 0) {
		d3_SelectSceneContext(k, 1);
		dummy = d3_FindSceneObject(0, 0x160, 0, command + 0x1c);
		d3_SelectSceneContext(saved, 1);
		if (dummy == 0) {
			return 4;
		}
		ch_QueueStandUpAnimation(character, "sitzend/aufstehen");
		queuedWalk = ch_QueueWalkToDummy(character, dummy);
		if (queuedWalk != 0) {
			strcpy(queuedWalk + 0x70, "cm_ExChrWalkToDummy");
		}
	}
	else {
		ch_QueueStandUpAnimation(character, "sitzend/aufstehen");
		ch_CreateAction(character, 0x39, k);
	}
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
