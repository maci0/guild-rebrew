#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#pragma pack(1)
/* SIZE 0xa */
struct LS_SAVED_SCENE_REF {
	char type;
	char pad[4];
	int ref;
	char pad2;
};
#pragma pack()

extern struct LS_SAVED_SCENE_REF ls_SavedSceneRefs[0x8000];


void d3_SelectSceneContext(int, int);
int gm_LookupEntityRecordById(int);
int gm_FindRecordById(int);
int gm_SearchTable67(int);
int cut_FindCutsceneById(int);

/* ADDRESS: GOLDDE 0x00507d40 */
void ls_RebindSavedSceneRefs(void)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		e = ((char*)lpGebaeudeINST) + i * 0xa9;
		if (*e != 0 && ((BUILDING_RECORD*) e)->f_61.p != 0) {
			*(char**) (((BUILDING_RECORD*) e)->f_61.p + 0x204) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	for (i = 0; i < 0x8000; i++) {
		if (ls_SavedSceneRefs[i].ref != 0) {
			if (ls_SavedSceneRefs[i].type == 1) {
				ls_SavedSceneRefs[i].ref = gm_LookupEntityRecordById(ls_SavedSceneRefs[i].ref);
			}
			if (ls_SavedSceneRefs[i].type == 3) {
				ls_SavedSceneRefs[i].ref = gm_FindRecordById(ls_SavedSceneRefs[i].ref);
			}
			if (ls_SavedSceneRefs[i].type == 2) {
				ls_SavedSceneRefs[i].ref = gm_SearchTable67(ls_SavedSceneRefs[i].ref);
			}
			if (ls_SavedSceneRefs[i].type == 9) {
				ls_SavedSceneRefs[i].ref = cut_FindCutsceneById(ls_SavedSceneRefs[i].ref);
			}
		}
	}
}
