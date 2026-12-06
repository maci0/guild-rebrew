#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char* lpGebaeudeINST;

#pragma pack(1)
/* SIZE 0xa */
struct LS_SAVED_SCENE_REF {
	char type;
	char pad[4];
	char* ref;
	char pad2;
};
#pragma pack()

extern struct LS_SAVED_SCENE_REF ls_SavedSceneRefs[0x8000];



void d3_SelectSceneContext(int, int);

#if defined(REBREW_GOLD)
#define SCENE_NODE_ID_OFFSET 0x200
#else
#define SCENE_NODE_ID_OFFSET 0x204
#endif

/* ADDRESS: GOLDDE 0x00507ca0 */
void ls_PrepareSavedSceneRefs(void)
{
	int save;
	int i;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 0x100; i++) {
		if (((char*)lpGebaeudeINST)[i * 0xa9] != 0 && *(char**) (((char*)lpGebaeudeINST) + i * 0xa9 + 0x61) != 0) {
			*(int*) (*(char**) (((char*)lpGebaeudeINST) + i * 0xa9 + 0x61) + SCENE_NODE_ID_OFFSET) =
			    *(int*) (((char*)lpGebaeudeINST) + i * 0xa9 + 1);
		}
	}
	d3_SelectSceneContext(save, 1);
	for (i = 0; i < 0x8000; i++) {
		if (ls_SavedSceneRefs[i].ref != 0) {
			if (ls_SavedSceneRefs[i].type == 1) {
				ls_SavedSceneRefs[i].ref = *(char**) (ls_SavedSceneRefs[i].ref + 4);
			}
			if (ls_SavedSceneRefs[i].type == 3) {
				ls_SavedSceneRefs[i].ref = *(char**) (ls_SavedSceneRefs[i].ref + 2);
			}
			if (ls_SavedSceneRefs[i].type == 2) {
				ls_SavedSceneRefs[i].ref = *(char**) (ls_SavedSceneRefs[i].ref + 1);
			}
			if (ls_SavedSceneRefs[i].type == 9) {
				ls_SavedSceneRefs[i].ref = *(char**) ls_SavedSceneRefs[i].ref;
			}
		}
	}
}
