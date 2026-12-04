#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern unsigned char* lpGebaeudeINST;

#pragma pack(1)
// SIZE 0xa
struct ref_fb5761 {
	char type;
	char pad[4];
	int ref;
	char pad2;
};
#pragma pack()

extern struct ref_fb5761 g_fb5761[0x8000];



void __cdecl d3_SelectSceneContext(int, int);
int __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_FindRecordById(int);
int __cdecl gm_SearchTable67(int);
int __cdecl cut_FindCutsceneById(int);

/* ADDRESS: GOLDDE 0x00507d40 */
void __cdecl ls_RebindSavedSceneRefs(void)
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
		if (g_fb5761[i].ref != 0) {
			if (g_fb5761[i].type == 1) {
				g_fb5761[i].ref = gm_LookupEntityRecordById(g_fb5761[i].ref);
			}
			if (g_fb5761[i].type == 3) {
				g_fb5761[i].ref = gm_FindRecordById(g_fb5761[i].ref);
			}
			if (g_fb5761[i].type == 2) {
				g_fb5761[i].ref = gm_SearchTable67(g_fb5761[i].ref);
			}
			if (g_fb5761[i].type == 9) {
				g_fb5761[i].ref = cut_FindCutsceneById(g_fb5761[i].ref);
			}
		}
	}
}
