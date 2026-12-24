#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#pragma pack(1)
/* SIZE 0xa */
struct LS_SAVED_SCENE_REF {
	char reference_kind;
	char pad[4];
	int reference_value;
	char pad2;
};
#pragma pack()

#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#define ls_SavedSceneRefs ((struct LS_SAVED_SCENE_REF*) ((char*) cm_CommandStatusQueue + 1))

/* The scene object field that holds its building moved by 4 bytes in the T&L editions. */
#ifdef REBREW_GOLD
extern unsigned char* lpGebaeudeINST;
#define SCENE_OBJECT_BUILDING 0x200
#else
#define SCENE_OBJECT_BUILDING 0x204
#endif

void d3_SelectSceneContext(int, int);
int gm_LookupEntityRecordById(int);
int gm_FindRecordById(int);
int gm_SearchTable67(int);
int cut_FindCutsceneById(int);

/* ADDRESS: GOLDTL 0x0051ea70 */
/* ADDRESS: GOLDDETL 0x00507d40 */
/* ADDRESS: GOLD 0x00519ad0 */
/* ADDRESS: GOLDDE 0x00519aa0 */
void ls_RebindSavedSceneRefs(void)
{
	int savedContextIndex;
	int buildingIndex;
	int referenceIndex;
	char* buildingRecord;

	savedContextIndex = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (buildingIndex = 0; buildingIndex < 0x100; buildingIndex++) {
		buildingRecord = ((char*) lpGebaeudeINST) + buildingIndex * 0xa9;
		if (*buildingRecord != 0 && ((BUILDING_RECORD*) buildingRecord)->scene_object.p != 0) {
			*(char**) (((BUILDING_RECORD*) buildingRecord)->scene_object.p + SCENE_OBJECT_BUILDING) = buildingRecord;
		}
	}
	d3_SelectSceneContext(savedContextIndex, 1);
	for (referenceIndex = 0; referenceIndex < 0x8000; referenceIndex++) {
		if (ls_SavedSceneRefs[referenceIndex].reference_value != 0) {
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 1) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					gm_LookupEntityRecordById(ls_SavedSceneRefs[referenceIndex].reference_value);
			}
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 3) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					gm_FindRecordById(ls_SavedSceneRefs[referenceIndex].reference_value);
			}
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 2) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					gm_SearchTable67(ls_SavedSceneRefs[referenceIndex].reference_value);
			}
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 9) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					cut_FindCutsceneById(ls_SavedSceneRefs[referenceIndex].reference_value);
			}
		}
	}
}
