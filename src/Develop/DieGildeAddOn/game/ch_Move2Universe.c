#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

extern char d3_Universes[];

void ReportClientMessage(const char* msg);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
char* d3_FindSceneObject(char* a, int b, char* c, char* d);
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

#if defined(REBREW_GOLDDE)
#define MOVE_DEFAULT_NAME ((void*) 0x620880)
#else
#define MOVE_DEFAULT_NAME ((void*) 0x675908)
#endif

/* ADDRESS: GOLDTL 0x00407390 */
/* ADDRESS: GOLDDE 0x00406530 */
void ch_Move2Universe(char* a0)
{
	int _cond_634;
	register int _dummy_reg_19 = 0;
	register int _dummy_reg_56 = 0;
	int _cond_686;
	int _dummy_63;
	char* action;
	char* character;
	char* p;
	char name[0x80];
	int v5;
	int contextIndex;
	char v8[16];

	unsigned int _alias_a0 = a0;
	action = _alias_a0;
	contextIndex = *(int*) (a0 + 0x30);
	character = *(char**) (a0 + 0x14);
	if (contextIndex < 0) {
		ReportClientMessage(str_ch_Move2Universe_Invalid_universe_0);
		ch_RemoveQueueEntry(action);
		return;
	}
	else {
		if (contextIndex == 0) {
			if (!(*(int*) (action + 0x34) != -1)) {
				goto invalid_2;
			}
		}
		if (contextIndex != 0 && *(int*) (action + 0x34) == -1) {
			goto invalid;
		}
		goto valid;
	invalid_2:
		ReportClientMessage(str_ch_Move2Universe_invalid_combination_of_ids_and_2);
		goto remove_entry;
	invalid:
		ReportClientMessage(str_ch_Move2Universe_invalid_combination_of_ids_and);
	remove_entry:
		ch_RemoveQueueEntry(action);
		return;
	valid:
		v5 = ch_MoveCharacter2Universe(character, &d3_Universes[0x3dc * contextIndex]);
		if (v5 == 0) {
			ReportClientMessage(str_ch_Move2Universe_Could_not_change_universe);
			ch_RemoveQueueEntry(action);
			return;
		}
		{
			int renderSceneId;
			int saved;
			int characterSceneId;

			saved = d3_CurrentContextIndex;
			d3_SelectSceneContext(*(int*) (action + 0x30), 1);
			renderSceneId = ch_RenderSceneId;
			characterSceneId = *(int*) (character + 0x2c);
			if (*(int*) (action + 0x30) != 0) {
				if (renderSceneId == characterSceneId) {
					SelectTextureSet(
						*(void**) (character + 0x34),
						(char*) *(int*) (*(int*) (character + 0x34) + 0x1ec) + 0xf4,
						*(unsigned char*) (character + 0x23a),
						1
					);
				}
			}
			else {
				if (renderSceneId == characterSceneId) {
					SelectTextureSet(
						*(void**) (character + 0x34),
						(char*) *(int*) (*(int*) (character + 0x34) + 0x1ec) + 0xf4,
						0,
						0
					);
				}
			}
			ch_ClearSitting((char*) character);
			if (*(action + 0x17c)) {
				ch_SetPosition(character, (float*) (action + 0x180), 0);
			}
			else {
				if (*(action + 0xf0)) {
					strcpy(name, action + 0xf0);
				}
				else {
					*(int*) name = *(int*) MOVE_DEFAULT_NAME;
					*(int*) (name + 4) = *(int*) ((char*) MOVE_DEFAULT_NAME + 4);
					*(int*) (name + 8) = *(int*) ((char*) MOVE_DEFAULT_NAME + 8);
					*(short*) (name + 12) = *(short*) ((char*) MOVE_DEFAULT_NAME + 12);
				}
				p = d3_FindSceneObject(0, 0x100, 0, name);
				if (!!p || (p = d3_FindSceneObject(0, 0x100, 0, str_dummy_EINGANG)) != 0 ||
					(p = d3_FindSceneObject(0, 0x100, 0, str_dummy_EINGANG)) != 0) {
					d3_TransformPoint(p, 0x4c + p, (float*) v8);
					ch_SetPosition(character, (float*) v8, 0);
				}
			}
			*(int*) (character + 0x2c) = *(int*) (action + 0x34);
			*(int*) (character + 0x30) = *(int*) (action + 0x38);
			*(volatile int*) (character + 0x38) = 0;
			*(int*) (character + 0x3c) = 0;
			*(int*) (character + 0x40) = 0;
			ch_SetVisible(character, 1);
			if ((saved) == *(int*) (action + 0x30)) {
				if ((*(int*) (character + 0x2c) != -1 && ch_RenderSceneId != *(int*) (character + 0x2c))) {
					ch_SetVisible(character, 0);
				}
				else if ((ch_RenderSectorId != -1 && ch_RenderSectorId != *(int*) (character + 0x30))) {
					ch_SetVisible(character, 0);
				}
			}
			if (*(int*) (action + 0x28) != 0 && *(char*) (*(int*) (action + 0x28) + 9) == 0x38) {
				ch_SetVisible(character, 0);
			}
			{
				register int _reg_96;
				d3_SelectSceneContext(saved, 1);
				ch_RemoveQueueEntry(action);
			}
		}
	}
}
