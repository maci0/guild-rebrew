extern int d3_CurrentContextIndex;
extern char* lpGebaeudeINST;

#pragma pack(1)
struct SAVED_SCENE_REF {
	char type;
	char pad[4];
	int ref;
	char pad2;
};
#pragma pack()

#include "Develop/client_types.h"
extern COMMAND_STATUS_SLOT cm_CommandStatusQueue[0x8000];
#define g_f31161 ((struct SAVED_SCENE_REF *)((char *)cm_CommandStatusQueue + 1))

void __cdecl d3_SelectSceneContext(int, int);
int __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_FindRecordById(int);
int __cdecl gm_SearchTable67(int);
int __cdecl cut_FindCutsceneById(int);

void __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_WriteSceneFile(int, int);

/* ADDRESS: GOLD 0x00519ad0 */
void __cdecl ls_ResolveSavedSceneRefs(void)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		e = lpGebaeudeINST + i * 0xa9;
		if (*e != 0 && *(char**) (e + 0x61) != 0) {
			*(char**) (*(char**) (e + 0x61) + 0x200) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	for (i = 0; i < 0x8000; i++) {
		if (g_f31161[i].ref != 0) {
			if (g_f31161[i].type == 1) {
				g_f31161[i].ref = gm_LookupEntityRecordById(g_f31161[i].ref);
			}
			if (g_f31161[i].type == 3) {
				g_f31161[i].ref = gm_FindRecordById(g_f31161[i].ref);
			}
			if (g_f31161[i].type == 2) {
				g_f31161[i].ref = gm_SearchTable67(g_f31161[i].ref);
			}
			if (g_f31161[i].type == 9) {
				g_f31161[i].ref = cut_FindCutsceneById(g_f31161[i].ref);
			}
		}
	}
}

/* ADDRESS: GOLD 0x00519b80 */
int __cdecl ls_SaveSceneWithBuildingIds(int a)
{
	int save;
	int i;
	char* e;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		if (lpGebaeudeINST[i * 0xa9] != 0 && *(char**) (lpGebaeudeINST + i * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) (lpGebaeudeINST + i * 0xa9 + 0x61) + 0x200) =
			    *(int*) (lpGebaeudeINST + i * 0xa9 + 1);
		}
	}
	d3_WriteSceneFile(0, a);
	for (i = 0; i < 0x100; i++) {
		e = lpGebaeudeINST + i * 0xa9;
		if (*e != 0 && *(char**) (e + 0x61) != 0) {
			*(char**) (*(char**) (e + 0x61) + 0x200) = e;
		}
	}
	d3_SelectSceneContext(save, 1);
	return 1;
}
