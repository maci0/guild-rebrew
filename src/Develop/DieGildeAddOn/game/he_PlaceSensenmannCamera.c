#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char d3_UnitAxisVectors[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_80_0;

void d3_SelectSceneContext(int, int);
int gm_ResolveEntityById(int*, int, int, int);
void d3_TransformPoint(void*, void*, float*);
void d3_TransformDirection(void*, void*, float*);
float d3_WrapYawDelta(float*, float*);
void d3_AnimateObjectTransform(void*, float*, float*, int, int);

#ifdef REBREW_GOLD
#define he_VIEW_RENDER_OFFSET 0x10
#else
#define he_VIEW_RENDER_OFFSET 0x318
#endif

/* Places the camera at the referenced entity's aim point once both the
 * camera chain and the resolved entity expose a view target. The aim vector
 * is rotated by the view direction and sent as a placement message. */
/* ADDRESS: GOLDTL 0x00558b70 */
/* ADDRESS: GOLDDETL 0x0053eed0 */
/* ADDRESS: GOLDDE 0x00550850 */
unsigned int he_PlaceSensenmannCamera(HE_ACTION_RECORD* eventRecord)
{
	float from[4];
	float to[4];
	float aim[4];
	float delta[4];
	float angle;
	int saved;
	BUILDING_RECORD* ent;
	char* view;

	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);

	view = eventRecord->f_c8.p;
	if (view == 0) {
		goto fail;
	}
	view = *(char**) (view + 0x1cc);
	if (view == 0) {
		goto fail;
	}
	if (*(int*) (view + he_VIEW_RENDER_OFFSET) == 0) {
		goto fail;
	}
	gm_ResolveEntityById((int*) &ent, 0, 0, eventRecord->f_b4.s32);

	if (ent == 0) {
		goto fail;
	}
	view = ent->scene_object.p;
	if (view == 0) {
		goto fail;
	}
	view = *(char**) (view + 0x1cc);
	if (view == 0) {
		goto fail;
	}
	if (*(int*) (view + he_VIEW_RENDER_OFFSET) == 0) {
		goto fail;
	}
	view = ent->scene_object.p;
	d3_TransformPoint(view, view + 0x4c, from);

	from[1] = from[1] + *(float*) (*(char**) (*(char**) (ent->scene_object.p + 0x1cc) + he_VIEW_RENDER_OFFSET) + 0x1d4);
	from[1] = from[1] + flt_80_0;

	d3_TransformPoint(eventRecord->f_c8.p, eventRecord->f_c8.p + 0x4c, to);
	delta[0] = from[0] - to[0];
	delta[1] = from[1] - to[1];
	delta[2] = from[2] - to[2];
	d3_TransformDirection(eventRecord->f_c8.p, (char*) &d3_UnitAxisVectors, aim);
	angle = d3_WrapYawDelta(aim, delta);
	view = eventRecord->f_c8.p;
	if (view == 0) {
		goto fail;
	}
	aim[0] = *(float*) (view + 0x84);
	aim[1] = *(float*) (view + 0x88);
	aim[2] = *(float*) (view + 0x8c);
	aim[1] = aim[1] + angle;
	d3_AnimateObjectTransform(view, to, aim, 0x78, 8);
	d3_SelectSceneContext(saved, 1);
	return 1;
fail:
	d3_SelectSceneContext(saved, 1);
	return 0;
}
