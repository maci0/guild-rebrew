#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif

extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned short* cut_CombatDefenderEntity;
extern int cut_AttackerClickSampleBank;
extern int cut_DefenderClickSampleBank;

int gm_GetEntityControlMask(int, char*);
int* d3snd_QueueSound(int, int, char*, int, int);

#ifdef REBREW_GOLD
#define OBJ_TITLE_OFF 0x200
#else
#define OBJ_TITLE_OFF 0x204
#endif

/* ADDRESS: GOLD 0x004cfeb0 */
/* ADDRESS: GOLDTL 0x004d0f00 */
/* ADDRESS: GOLDDETL 0x004be1f0 */
void d2_SelectClickedCombatWorker(void)
{
	unsigned short* me;
	char* e;
	char* x;
	char* t;
	int i;

	me = cut_ActivePlayerEntity;
	sv_ClickedObjekt = 0;
	for (i = 0; i < 32; i++) {
		e = ch_ContextCharacters[i];
		if (e != 0 && e[0x188] != 0 && (gm_GetEntityControlMask(*me, e) & 0x800) != 0 && *(int*) (e + 0x184) != 0 &&
			e[8] != 0) {
			break;
		}
	}
	if (io_LeftButtonClicked == 0 || d2_CurrentElementId != -1) {
		return;
	}
	x = d2_HoveredSceneObject;
	if (x != 0 && ((SCENE_OBJECT_VIEW*) x)->scene_kind == 2) {
		t = *(char**) (x + OBJ_TITLE_OFF);
		if ((gm_GetEntityControlMask(*me, t) & 0x800) != 0 && io_RightShiftKeyDown == 0 &&
			(e == 0 || gm_EntitiesDifferByOwnerPtr(e, t) == 0)) {
			cut_ClearStatusOverlaySlots();
			t[0x188] = 1;
			if (*(int*) (t + 0x16c) == (*(int*) &cut_CombatDefenderEntity)) {
				d3snd_QueueSound(
					*(unsigned short*) t,
					cut_AttackerClickSampleBank,
					"_ARBEITER_KOMMENTARE_KLICK",
					-1,
					0
				);
			}
			else {
				d3snd_QueueSound(
					*(unsigned short*) t,
					cut_DefenderClickSampleBank,
					"_ARBEITER_KOMMENTARE_KLICK",
					-1,
					0
				);
			}
			x = d2_HoveredSceneObject;
		}
	}
	sv_ClickedObjekt = (int) x;
}
