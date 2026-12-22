#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

extern char d3_Universes[];

void ReportClientMessage(const char* msg);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_TransformPoint(char* src, char* pos, float* out);
char SelectTextureSet(void* obj, void* ctx, unsigned char a, char b);
#include "Develop/DieGildeAddOn/game/ch_action.h"
extern char str_ch_Move2Universe_invalid_combination_of_ids_and_2[117];
extern char str_ch_Move2Universe_invalid_combination_of_ids_and[117];
extern char str_ch_Move2Universe_Could_not_change_universe[49];
extern char str_dummy_EINGANG[14];
extern char str_ch_Move2Universe_Invalid_universe_0[43];
void ch_SetPosition(char* obj, float* position, int flag);
void d3_SelectSceneContext(int a, int b);
void ch_SetVisible(char* obj, int shown);

extern char str_dummy_EINGANG[];
#define MOVE_DEFAULT_NAME ((void*) str_dummy_EINGANG)

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#define ch_UNIVERSE_STRIDE 0x3dc
#endif
/* ADDRESS: GOLDTL 0x00407390 */
/* ADDRESS: GOLDDETL 0x00406530 */
/* ADDRESS: GOLDDE 0x004067f0 */
/* ADDRESS: GOLD 0x004067f0 */
void ch_Move2Universe(char* handlung_rec)
{
	char* action;
	char* character;
	char* entrance_object;
	int contextIndex;
	int move_result;
	char entrance_position[16];
	char entrance_name[0x80];

	action = handlung_rec;
	character = *(char**) (handlung_rec + 0x14);
	if (*(int*) (action + 0x30) < 0) {
		ReportClientMessage(str_ch_Move2Universe_Invalid_universe_0);
		ch_RemoveQueueEntry(action);
		return;
	}
	if ((*(int*) (action + 0x30) == 0 && (contextIndex = *(int*) (action + 0x34)) != -1) ||
		(*(int*) (action + 0x30) != 0 && (contextIndex = *(int*) (action + 0x34)) == -1)) {
		if (*(int*) (action + 0x30) != 0 || contextIndex == -1) {
			ReportClientMessage(str_ch_Move2Universe_invalid_combination_of_ids_and);
		}
		else {
			ReportClientMessage(str_ch_Move2Universe_invalid_combination_of_ids_and_2);
		}
		ch_RemoveQueueEntry(action);
		return;
	}
	move_result = ch_MoveCharacter2Universe(character, &d3_Universes[*(int*) (action + 0x30) * ch_UNIVERSE_STRIDE]);
	if (move_result == 0) {
		ReportClientMessage(str_ch_Move2Universe_Could_not_change_universe);
		ch_RemoveQueueEntry(action);
		return;
	}
	{
		int saved;
		int renderSceneId;
		int characterSceneId;

		saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(*(int*) (action + 0x30), 1);
		contextIndex = *(int*) (action + 0x30);
		characterSceneId = *(int*) (character + 0x2c);
		if (contextIndex == 0) {
			if (ch_RenderSceneId == characterSceneId) {
				SelectTextureSet(
					*(void**) (character + 0x34),
					(char*) *(int*) (*(int*) (character + 0x34) + 0x1ec) + 0xf4,
					0,
					0
				);
			}
		}
		else if (contextIndex != 0) {
			if (ch_RenderSceneId == characterSceneId) {
				SelectTextureSet(
					*(void**) (character + 0x34),
					(char*) *(int*) (*(int*) (character + 0x34) + 0x1ec) + 0xf4,
					*(unsigned char*) (character + 0x23a),
					1
				);
			}
		}
		ch_ClearSitting((unsigned char*) character);
		if (action[0x17c]) {
			ch_SetPosition(character, (float*) (action + 0x180), 0);
		}
		else {
			if (action[0xf0]) {
				strcpy(entrance_name, action + 0xf0);
			}
			else {
				*(int*) entrance_name = *(int*) str_dummy_EINGANG;
				*(int*) (entrance_name + 4) = *(int*) ((char*) MOVE_DEFAULT_NAME + 4);
				*(int*) (entrance_name + 8) = *(int*) ((char*) MOVE_DEFAULT_NAME + 8);
				*(short*) (entrance_name + 12) = *(short*) ((char*) MOVE_DEFAULT_NAME + 12);
			}
			entrance_object = d3_FindSceneObject(0, 0x100, 0, entrance_name);
			if (entrance_object != 0 || (entrance_object = d3_FindSceneObject(0, 0x100, 0, str_dummy_EINGANG)) != 0 ||
				(entrance_object = d3_FindSceneObject(0, 0x100, 0, str_dummy_EINGANG)) != 0) {
				d3_TransformPoint(entrance_object, entrance_object + 0x4c, (float*) entrance_position);
				ch_SetPosition(character, (float*) entrance_position, 0);
			}
		}
		*(int*) (character + 0x2c) = *(int*) (action + 0x34);
		*(int*) (character + 0x30) = *(int*) (action + 0x38);
		*(int*) (character + 0x38) = 0;
		*(int*) (character + 0x3c) = 0;
		*(int*) (character + 0x40) = 0;
		ch_SetVisible(character, 1);
		if (saved == *(int*) (action + 0x30)) {
			if ((*(int*) (character + 0x2c) != -1 && ch_RenderSceneId != *(int*) (character + 0x2c)) ||
				(ch_RenderSectorId != -1 && ch_RenderSectorId != *(int*) (character + 0x30))) {
				ch_SetVisible(character, 0);
			}
		}
		if (*(int*) (action + 0x28) != 0 && *(char*) (*(int*) (action + 0x28) + 9) == 0x38) {
			ch_SetVisible(character, 0);
		}
		d3_SelectSceneContext(saved, 1);
		ch_RemoveQueueEntry(action);
	}
}
