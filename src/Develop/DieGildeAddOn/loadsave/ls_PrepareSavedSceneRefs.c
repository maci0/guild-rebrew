extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"

#pragma pack(1)
/* SIZE 0xa */
struct LS_SAVED_SCENE_REF {
	char reference_kind;
	char pad[4];
	char* reference_value;
	char pad2;
};
#pragma pack()

#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#define ls_SavedSceneRefs ((struct LS_SAVED_SCENE_REF*) ((char*) cm_CommandStatusQueue + 1))

void d3_SelectSceneContext(int, int);

#if defined(REBREW_GOLD)
#define SCENE_NODE_ID_OFFSET 0x200
#else
#define SCENE_NODE_ID_OFFSET 0x204
#endif

/* ADDRESS: GOLD 0x00519a30 */
/* ADDRESS: GOLDTL 0x0051e9d0 */
/* ADDRESS: GOLDDETL 0x00507ca0 */
/* ADDRESS: GOLDDE 0x00519a00 */
void ls_PrepareSavedSceneRefs(void)
{
	int savedContextIndex;
	int buildingIndex;
	int referenceIndex;

	savedContextIndex = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (buildingIndex = 0; buildingIndex < 0x100; buildingIndex++) {
		if (((char*) lpGebaeudeINST)[buildingIndex * 0xa9] != 0 &&
			*(char**) (((char*) lpGebaeudeINST) + buildingIndex * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) (((char*) lpGebaeudeINST) + buildingIndex * 0xa9 + 0x61) + SCENE_NODE_ID_OFFSET) =
				*(int*) (((char*) lpGebaeudeINST) + buildingIndex * 0xa9 + 1);
		}
	}
	d3_SelectSceneContext(savedContextIndex, 1);
	for (referenceIndex = 0; referenceIndex < 0x8000; referenceIndex++) {
		if (ls_SavedSceneRefs[referenceIndex].reference_value != 0) {
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 1) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					*(char**) (ls_SavedSceneRefs[referenceIndex].reference_value + 4);
			}
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 3) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					*(char**) (ls_SavedSceneRefs[referenceIndex].reference_value + 2);
			}
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 2) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					*(char**) (ls_SavedSceneRefs[referenceIndex].reference_value + 1);
			}
			if (ls_SavedSceneRefs[referenceIndex].reference_kind == 9) {
				ls_SavedSceneRefs[referenceIndex].reference_value =
					*(char**) ls_SavedSceneRefs[referenceIndex].reference_value;
			}
		}
	}
}
