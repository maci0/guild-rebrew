#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"

#include <stdio.h>
#include <string.h>
extern char* d3_CombatFlagObjects[];

void d3_ApplyObjectAnimation(char* obj, char* name, int k);
char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);
char SelectTextureSet(void* obj, void* ctx, unsigned char a, char b);
void d3_TransformPoint(char* object, float* in, float* out);

/* ADDRESS: GOLDTL 0x004d1ad0 */
/* ADDRESS: GOLDDETL 0x004bedc0 */
char d3_SpawnCombatFlagObjects(char* dummy)
{
	float dir[3];
	float pos[4];
	char* obj;

	if (strstr(dummy, "dummy_sp_ESCAPE") != 0) {
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		d3_TransformPoint(dummy, (float*) (dummy + 0x4c), pos);
		obj = d3_CreateSceneModelObject(0, pos, dir, "ub_FLUCHTFLAGGE");
		d3_CombatFlagObjects[cut_CombatUnitCount] = obj;
		strcpy(obj, "sp_ESCAPE");
		((D3_OBJECT*) d3_CombatFlagObjects[cut_CombatUnitCount])->scene_kind = 4;
		((D3_OBJECT*) d3_CombatFlagObjects[cut_CombatUnitCount])->pick_mask = 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + 0x216) =
			(*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + 0x216) & 0xfd) | 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + 0x216) |= 0x10;
		d3_ApplyObjectAnimation(d3_CombatFlagObjects[cut_CombatUnitCount], "sonstiges/anim_FLUCHTFLAGGE.baf", 1);
		cut_CombatUnitCount++;
		return 1;
	}
	if (strstr(dummy, "dummy_CONQUER") != 0) {
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		d3_TransformPoint(dummy, (float*) (dummy + 0x4c), pos);
		obj = d3_CreateSceneModelObject(0, pos, dir, "ub_CONQUER");
		d3_CombatFlagObjects[cut_CombatUnitCount] = obj;
		SelectTextureSet(obj, ((D3_OBJECT_VIEW_TL*) obj)->kontext.vp, 1, 1);
		sprintf(d3_CombatFlagObjects[cut_CombatUnitCount], "sp_CONQUER_%i", cut_CombatUnitCount);
		*(int*) (d3_CombatFlagObjects[cut_CombatUnitCount] + 0x204) = 0;
		((D3_OBJECT*) d3_CombatFlagObjects[cut_CombatUnitCount])->scene_kind = 4;
		((D3_OBJECT*) d3_CombatFlagObjects[cut_CombatUnitCount])->pick_mask = 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + 0x216) =
			(*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + 0x216) & 0xfd) | 1;
		cut_CombatUnitCount++;
	}
	return 1;
}
unsigned char _dpad_9b0e20[16];
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_9b9e40[896];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_9b9e48[120];
unsigned char _dpad_9b9f40[640];
#endif
