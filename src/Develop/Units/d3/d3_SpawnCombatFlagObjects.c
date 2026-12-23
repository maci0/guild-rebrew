#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#ifdef REBREW_GOLD
#define FLAG_CONTEXT(o) (*(void**) ((o) + 0x1cc))
#define FLAG_SCENE_KIND(o) (*(int*) ((o) + 0x220))
#define FLAG_PICK_MASK(o) (*(int*) ((o) + 0x224))
#define FLAG_OWNER 0x200
#define FLAG_BITS 0x212
#define FLAG_BIT_CLEAR 0xf7
#define FLAG_BIT_SET 4
#define FLAG_BIT_ANIMATED 0x40
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
#define FLAG_CONTEXT(o) (((D3_OBJECT_VIEW_TL*) (o))->kontext.vp)
#define FLAG_SCENE_KIND(o) (((D3_OBJECT*) (o))->scene_kind)
#define FLAG_PICK_MASK(o) (((D3_OBJECT*) (o))->pick_mask)
#define FLAG_OWNER 0x204
#define FLAG_BITS 0x216
#define FLAG_BIT_CLEAR 0xfd
#define FLAG_BIT_SET 1
#define FLAG_BIT_ANIMATED 0x10
#endif

#include <stdio.h>
#include <string.h>

void d3_ApplyObjectAnimation(char* obj, char* name, int k);
char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);
char SelectTextureSet(void* obj, void* ctx, unsigned char a, char b);
void d3_TransformPoint(char* object, float* in, float* out);

/* ADDRESS: GOLDTL 0x004d1ad0 */
/* ADDRESS: GOLDDETL 0x004bedc0 */
/* ADDRESS: GOLD 0x004d0a80 */
/* ADDRESS: GOLDDE 0x004d0a80 */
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
		FLAG_SCENE_KIND(d3_CombatFlagObjects[cut_CombatUnitCount]) = 4;
		FLAG_PICK_MASK(d3_CombatFlagObjects[cut_CombatUnitCount]) = 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) =
			(*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) & FLAG_BIT_CLEAR) | FLAG_BIT_SET;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) |= FLAG_BIT_ANIMATED;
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
		SelectTextureSet(obj, FLAG_CONTEXT(obj), 1, 1);
		sprintf(d3_CombatFlagObjects[cut_CombatUnitCount], "sp_CONQUER_%i", cut_CombatUnitCount);
		*(int*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_OWNER) = 0;
		FLAG_SCENE_KIND(d3_CombatFlagObjects[cut_CombatUnitCount]) = 4;
		FLAG_PICK_MASK(d3_CombatFlagObjects[cut_CombatUnitCount]) = 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) =
			(*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) & FLAG_BIT_CLEAR) | FLAG_BIT_SET;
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
