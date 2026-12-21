#include "Develop/DieGildeAddOn/game/spiel.h"

/* SIZE 0x10 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_80_0;

void d3_SelectSceneContext(int, int);

void d3_TransformPoint(char*, char*, struct vec4*);
float d3_WrapYawDelta(struct vec4*, char*);

#ifdef REBREW_GOLD
#define SENSEN_MODEL_READY_OFF 0x10
#else
#define SENSEN_MODEL_READY_OFF 0x318
#endif

/* ADDRESS: GOLDDETL 0x0053ed30 */
/* ADDRESS: GOLDDE 0x005506c0 */
int he_AimSensenmann(HE_ACTION_RECORD* u)
{
	BUILDING_RECORD* x;
	struct vec4 b;
	struct vec4 a;
	struct vec4 d;
	int t;
	char* c;

	t = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	c = u->f_c8.p;
	if (c != 0 && *(char**) (c + 0x1cc) != 0 && *(char**) (*(char**) (c + 0x1cc) + SENSEN_MODEL_READY_OFF) != 0) {
		gm_ResolveEntityById((void**) (&x), 0, 0, u->f_b4.s32);
		if (x != 0 && x->scene_object.p != 0 && *(char**) (x->scene_object.p + 0x1cc) != 0 &&
			*(char**) (*(char**) (x->scene_object.p + 0x1cc) + SENSEN_MODEL_READY_OFF) != 0) {
			d3_TransformPoint(x->scene_object.p, x->scene_object.p + 0x4c, &a);
			a.y =
				(a.y + *(float*) (*(char**) (*(char**) (x->scene_object.p + 0x1cc) + SENSEN_MODEL_READY_OFF) + 0x1d4)) +
				flt_80_0;
			d3_TransformPoint(u->f_c8.p, u->f_c8.p + 0x4c, &b);
			d.x = a.x - b.x;
			d.y = a.y - b.y;
			d.z = a.z - b.z;
			d3_WrapYawDelta(&d, u->f_c8.p + 0x84);
			u->f_e0 = *(int*) (u->f_c8.p + 0x84);
			u->f_e4 = *(int*) (u->f_c8.p + 0x88);
			u->f_e8 = *(int*) (u->f_c8.p + 0x8c);
			u->f_d0.f32 = b.x;
			*(float*) (((char*) u) + 0xd4) = b.y;
			*(float*) (((char*) u) + 0xd8) = b.z;
			u->f_c4.s32 = 1;
			d3_SelectSceneContext(t, 1);
			return 1;
		}
	}
	d3_SelectSceneContext(t, 1);
	return 0;
}
