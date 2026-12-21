extern int d3_CurrentContextIndex;
extern unsigned char* lpGebaeudeINST;

#pragma pack(1)
struct SAVED_SCENE_REF {
	char reference_kind;
	char pad[4];
	int reference_value;
	char pad2;
};
#pragma pack()

#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#include "Develop/client_types.h"
#define ls_SavedSceneRefs ((struct SAVED_SCENE_REF*) ((char*) cm_CommandStatusQueue + 1))

void d3_SelectSceneContext(int, int);
int gm_LookupEntityRecordById(int);
int gm_FindRecordById(int);
int gm_SearchTable67(int);
int cut_FindCutsceneById(int);

void d3_WriteSceneFile(int, int);

/* ADDRESS: GOLD 0x00519ad0 */
/* ADDRESS: GOLDDE 0x00519aa0 */
void ls_ResolveSavedSceneRefs(void)
{
	int saved_context_index;
	int building_or_reference_index;
	char* building_instance;

	saved_context_index = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (building_or_reference_index = 0; building_or_reference_index < 0x100; building_or_reference_index++) {
		building_instance = (char*) lpGebaeudeINST + building_or_reference_index * 0xa9;
		if (*building_instance != 0 && *(char**) (building_instance + 0x61) != 0) {
			*(char**) (*(char**) (building_instance + 0x61) + 0x200) = building_instance;
		}
	}
	d3_SelectSceneContext(saved_context_index, 1);
	for (building_or_reference_index = 0; building_or_reference_index < 0x8000; building_or_reference_index++) {
		if (ls_SavedSceneRefs[building_or_reference_index].reference_value != 0) {
			if (ls_SavedSceneRefs[building_or_reference_index].reference_kind == 1) {
				ls_SavedSceneRefs[building_or_reference_index].reference_value =
					gm_LookupEntityRecordById(ls_SavedSceneRefs[building_or_reference_index].reference_value);
			}
			if (ls_SavedSceneRefs[building_or_reference_index].reference_kind == 3) {
				ls_SavedSceneRefs[building_or_reference_index].reference_value =
					gm_FindRecordById(ls_SavedSceneRefs[building_or_reference_index].reference_value);
			}
			if (ls_SavedSceneRefs[building_or_reference_index].reference_kind == 2) {
				ls_SavedSceneRefs[building_or_reference_index].reference_value =
					gm_SearchTable67(ls_SavedSceneRefs[building_or_reference_index].reference_value);
			}
			if (ls_SavedSceneRefs[building_or_reference_index].reference_kind == 9) {
				ls_SavedSceneRefs[building_or_reference_index].reference_value =
					cut_FindCutsceneById(ls_SavedSceneRefs[building_or_reference_index].reference_value);
			}
		}
	}
}

/* ADDRESS: GOLD 0x00519b80 */
/* ADDRESS: GOLDDE 0x00519b50 */
int ls_SaveSceneWithBuildingIds(int scene_stream)
{
	int saved_context_index;
	int building_index;
	char* building_instance;

	saved_context_index = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (building_index = 0; building_index < 0x100; building_index++) {
		if (((char*) lpGebaeudeINST)[building_index * 0xa9] != 0 &&
			*(char**) ((char*) lpGebaeudeINST + building_index * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) ((char*) lpGebaeudeINST + building_index * 0xa9 + 0x61) + 0x200) =
				*(int*) ((char*) lpGebaeudeINST + building_index * 0xa9 + 1);
		}
	}
	d3_WriteSceneFile(0, scene_stream);
	for (building_index = 0; building_index < 0x100; building_index++) {
		building_instance = (char*) lpGebaeudeINST + building_index * 0xa9;
		if (*building_instance != 0 && *(char**) (building_instance + 0x61) != 0) {
			*(char**) (*(char**) (building_instance + 0x61) + 0x200) = building_instance;
		}
	}
	d3_SelectSceneContext(saved_context_index, 1);
	return 1;
}
