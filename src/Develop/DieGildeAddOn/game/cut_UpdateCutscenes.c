/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"


#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

/* SIZE 0xe */

typedef struct {
	int id;
	int done;
	unsigned char type;
	char pad9[3];
	int key;
	char pad10[8];
	GAME_TIMESTAMP t;
	unsigned char flags;
	char pad27;
	int busy;
	char pad2c[4];
	char active;
	char pad31[0xe3];
} Ent;
/* SIZE 0x114 */

typedef struct {
	EVENT_CHECK fn;
	char pad4[0x10];
} Kind;
/* SIZE 0x14 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
/* clang-format on */

void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
int gm_CompareGameTime(GAME_TIMESTAMP*, GAME_TIMESTAMP*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/cutscene.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004e6650 */
/* ADDRESS: GOLDDETL 0x004d2ea0 */
/* ADDRESS: GOLDDE 0x004e4cc0 */
int cut_UpdateCutscenes(void)
{
	GAME_TIMESTAMP t;
	int i;
	int r;

	for (i = 0; i < 96; i++) {
		if (((Ent*) cut_Cutscenes)[i].active != 0 && (((Ent*) cut_Cutscenes)[i].flags & 5) == 0) {
			t = ((Ent*) cut_Cutscenes)[i].t;
			gm_AddTime(&t, 0, -60, 0);
			if (((Ent*) cut_Cutscenes)[i].key == -1 &&
				((nt_NetSyncFlags & 8) != 0 || ((*(int*) &gm_ClientModeFlags) & 8) != 0)) {
				((Ent*) cut_Cutscenes)[i].key = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			}
			if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == ((Ent*) cut_Cutscenes)[i].key &&
				((Ent*) cut_Cutscenes)[i].busy == 0 && gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_GameTime), &t) > 0) {
				r = cut_CutsceneReady((int*) &((Ent*) cut_Cutscenes)[i]);
				if (r == -1) {
					gm_AddTime(&((Ent*) cut_Cutscenes)[i].t, 0, 5, 0);
					if (((Ent*) cut_Cutscenes)[i].t.hour >= 22) {
						gm_AddTime(&((Ent*) cut_Cutscenes)[i].t, 9, 0, 0);
					}
					continue;
				}
				if (r == 0) {
					gm_AddTime(&((Ent*) cut_Cutscenes)[i].t, 0, 30, 0);
					if (((Ent*) cut_Cutscenes)[i].t.hour >= 22) {
						gm_AddTime(&((Ent*) cut_Cutscenes)[i].t, 9, 0, 0);
					}
					continue;
				}
				if (((Kind*) (he_EventCallbacks + 0x10))[((Ent*) cut_Cutscenes)[i].type].fn != 0 &&
					((Kind*) (he_EventCallbacks + 0x10))[((Ent*) cut_Cutscenes)[i].type].fn(
						(char*) &((Ent*) cut_Cutscenes)[i]
					) == 0) {
					cm_RequestRemoveCutscene(((Ent*) cut_Cutscenes)[i].id);
					continue;
				}
			}
			if (((Kind*) (he_EventCallbacks + 0x10))[((Ent*) cut_Cutscenes)[i].type].fn == 0 &&
				gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_GameTime), &((Ent*) cut_Cutscenes)[i].t) > 0) {
				((Ent*) cut_Cutscenes)[i].done = 1;
			}
			if (gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_GameTime), &((Ent*) cut_Cutscenes)[i].t) > 0 &&
				((Ent*) cut_Cutscenes)[i].done == 0) {
				if (cut_IsParticipant(
						*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c),
						(unsigned char*) &((Ent*) cut_Cutscenes)[i]
					) != 0 &&
					(((Ent*) cut_Cutscenes)[i].flags & 0x80) != 0) {
					if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c + 0x208) ==
						((Ent*) cut_Cutscenes)[i].id) {
						((Ent*) cut_Cutscenes)[i].done = 1;
					}
				}
				else if (
					((Ent*) cut_Cutscenes)[i].key == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) &&
					(((Ent*) cut_Cutscenes)[i].flags & 2) != 0
				) {
					((Ent*) cut_Cutscenes)[i].done = 1;
				}
				else {
					cut_FreeCutscene(((Ent*) cut_Cutscenes)[i].id);
				}
			}
			if (gm_CompareGameTime(&(*(GAME_TIMESTAMP*) &gm_GameTime), &t) > 0 && ((Ent*) cut_Cutscenes)[i].done != 0) {
				d2_InsideBuildingActive = 0;
				cut_ExecuteCutscene((int*) &((Ent*) cut_Cutscenes)[i]);
				cut_FreeCutscene(((Ent*) cut_Cutscenes)[i].id);
			}
		}
	}
	return 0;
}
unsigned char _dpad_9a9220[1088];
unsigned char _dpad_9a9660[26500];
