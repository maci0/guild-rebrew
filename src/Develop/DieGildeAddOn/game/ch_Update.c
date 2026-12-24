/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern char d3_Universes[];
int d3_ActiveScene = (int) d3_Universes;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char tp_ch_PathGrid[];

void ch_BackupGrid(char* m);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action.h"
/* clang-format on */
char* d3sm_GetObjectSuperMap(char* obj);
char d3sm_3D2SuperMap(char* map, float* pos, int* col, int* row, float* height);
char* ch_CreateAction(char* e, int kind, int a, int b, int c);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/Error/error_message.h"
/* clang-format on */

#if defined(REBREW_GOLD)
#define CH_UPDATE_FLAG_OFF 0x96d
#define CH_UPDATE_SCENE_OFF 0x208
#else
#define CH_UPDATE_FLAG_OFF 0x163d
#define CH_UPDATE_SCENE_OFF 0x20c
#endif

/* ADDRESS: GOLDDETL 0x00405050 */
/* ADDRESS: GOLDDE 0x00405310 */
int ch_Update(void)
{
	char** p;
	char* t;
	char* map;
	unsigned short f;
	int row;
	int col;
	float height;
	float pos[4];
	char* list[32];

	ch_UpdateTime = gm_GameTicks;
	ch_FootstepVoicesThisFrame = 0;
	if (ch_SkipUpdateFlag == 0) {
		return 0;
	}
	if (ch_PathGridSceneCache != (char*) d3_ActiveScene || ch_RenderContextSceneCache != (char*) d3_ActiveScene) {
		if (*(char**) tp_ch_PathGrid != 0 && ch_PathGridSceneCache != (char*) d3_ActiveScene) {
			ch_BackupGrid(*(char**) tp_ch_PathGrid);
			ch_PathGridSceneCache = (char*) d3_ActiveScene;
		}
		if (d3_ActiveScene != 0 && d3_CurrentContextIndex != 0 && *(char**) ((char*) d3_ActiveScene + 0xb0) != 0 &&
			ch_RenderContextSceneCache != (char*) d3_ActiveScene) {
			ch_BackupGrid(*(char**) ((char*) d3_ActiveScene + 0xb0));
			ch_RenderContextSceneCache = (char*) d3_ActiveScene;
		}
	}
	for (p = (char**) ch_CharacterSlots; (int) p < (int) (ch_CharacterSlots + 0x300); p++) {
		if (*p == 0 || (*(*p + 0x8c) & 4) != 0) {
			continue;
		}
		t = *(char**) (*p + 0x128);
		ch_CheckAniMorph(*p);
		if (t != 0) {
			if ((*(*p + 0x8d) & 0x20) != 0 && *(char**) (*p + 0x70) != 0) {
				d3_RemoveObjectAnimation(
					*(char**) (*(char**) (*p + 0x34) + 0x1ec) + 0xf4,
					*(char**) (*(char**) (*p + 0x70) + 0x68)
				);
				*(char**) (*p + 0x70) = 0;
				*(*p + 0x8d) &= 0xdf;
			}
			ch_ExecuteAction(*p);
		}
		else if (
			*(char**) (*p + 0x88) == (char*) d3_ActiveScene && (f = *(unsigned short*) (*p + 0x8c), (f & 0x32) == 0) &&
			(f & 0x8000) == 0 && *(int*) (*p + 0x124) == 0
		) {
			if (ch_FindNearbyCharacters(*p, list, 20.0f) != 0) {
				map = d3sm_GetObjectSuperMap(*p);
				ch_SelectNearbyPosition(*(char**) (*p + 0x34) + 0x4c, pos);
				if (d3sm_3D2SuperMap(map, pos, &col, &row, &height)) {
					ch_CreateAction(*p, 0x2d, col, row, d3_CurrentContextIndex);
				}
			}
		}
		else {
			*(*p + 0x8c) &= 0xf7;
		}
		if (*(int*) (*p + 0x124) != 0) {
			ch_UpdateAttachedModelPosition(*p, 0);
		}
		if (*(int*) (*p + 0x22c) != 0) {
			ch_Updatelowpoly(*p);
		}
		if (t == 0 && (char*) d3_ActiveScene == *(char**) (*p + 0x88) && d3_CurrentContextIndex != 0 &&
			*(int*) (*p + 0x70) == 0) {
			f = *(unsigned short*) (*p + 0x8c);
			if ((f & 0x1000) != 0 && (f & 2) == 0 &&
				(*(*(char**) (*(char**) (*p + 0x34) + 0x1ec) + CH_UPDATE_FLAG_OFF) & 0x40) == 0) {
				if ((f & 0x10) != 0) {
					ch_AttachAni(*p, "sitzend/sitz_newnoise", 0);
					if (*(char**) (*p + 0x70) != 0) {
						*(*(char**) (*p + 0x70) + 0x6c) = 0;
						*(*(char**) (*p + 0x70) + 0x6d) &= 0xef;
						*(*p + 0x8d) |= 0x20;
					}
					else {
						*(*p + 0x8d) &= 0xef;
					}
				}
				else {
					ch_AttachAni(*p, "stehen/stehen_newnoise", 0);
					if (*(char**) (*p + 0x70) != 0) {
						*(*(char**) (*p + 0x70) + 0x6c) = 0;
						*(*(char**) (*p + 0x70) + 0x6d) &= 0xef;
						*(*p + 0x8d) |= 0x20;
					}
					else {
						*(*p + 0x8d) &= 0xef;
					}
				}
			}
		}
		if (*p != 0 && *(int*) (*p + 0x88) != *(int*) (*(char**) (*p + 0x34) + CH_UPDATE_SCENE_OFF)) {
			ReportMessage("ch_Update(): invalid c->universe!");
		}
	}
	ch_UpdateFades();
	ch_LastUpdateTime = gm_GameTicks;
	return 1;
}
