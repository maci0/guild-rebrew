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
void ls_ResolveSavedSceneRefs(void)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		e = (char*) lpGebaeudeINST + i * 0xa9;
		if (*e != 0 && *(char**) (e + 0x61) != 0) {
			*(char**) (*(char**) (e + 0x61) + 0x200) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	for (i = 0; i < 0x8000; i++) {
		if (ls_SavedSceneRefs[i].reference_value != 0) {
			if (ls_SavedSceneRefs[i].reference_kind == 1) {
				ls_SavedSceneRefs[i].reference_value = gm_LookupEntityRecordById(ls_SavedSceneRefs[i].reference_value);
			}
			if (ls_SavedSceneRefs[i].reference_kind == 3) {
				ls_SavedSceneRefs[i].reference_value = gm_FindRecordById(ls_SavedSceneRefs[i].reference_value);
			}
			if (ls_SavedSceneRefs[i].reference_kind == 2) {
				ls_SavedSceneRefs[i].reference_value = gm_SearchTable67(ls_SavedSceneRefs[i].reference_value);
			}
			if (ls_SavedSceneRefs[i].reference_kind == 9) {
				ls_SavedSceneRefs[i].reference_value = cut_FindCutsceneById(ls_SavedSceneRefs[i].reference_value);
			}
		}
	}
}

/* ADDRESS: GOLD 0x00519b80 */
int ls_SaveSceneWithBuildingIds(int a)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		if (((char*) lpGebaeudeINST)[i * 0xa9] != 0 && *(char**) ((char*) lpGebaeudeINST + i * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) ((char*) lpGebaeudeINST + i * 0xa9 + 0x61) + 0x200) =
				*(int*) ((char*) lpGebaeudeINST + i * 0xa9 + 1);
		}
	}
	d3_WriteSceneFile(0, a);
	for (i = 0; i < 0x100; i++) {
		e = (char*) lpGebaeudeINST + i * 0xa9;
		if (*e != 0 && *(char**) (e + 0x61) != 0) {
			*(char**) (*(char**) (e + 0x61) + 0x200) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	return 1;
}
