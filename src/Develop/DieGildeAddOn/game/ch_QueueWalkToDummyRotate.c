/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
/* clang-format on */
extern float d3_UnitAxisVectors[3];
char* d3sm_GetObjectSuperMap(char* p);
void d3_TransformPoint(char* src, char* pos, float* out);
void d3_TransformDirection(char* src, float* v, float* out);
char d3sm_3D2SuperMap(char* g, float* v, int* a, int* b, int* c);
int d3_GetContextIndex(char* p);
char* ch_CreateAction(char* e, int kind, ...);

/* ADDRESS: GOLDDETL 0x0040a820 */
void ch_QueueWalkToDummyRotate(char* owner, char* e)
{
	char* g;
	char* r;
	float a[4];
	float b[4];
	int x;
	int y;
	int z;
	float ang;

	g = d3sm_GetObjectSuperMap(owner);
	d3_TransformPoint(e, e + 0x4c, a);
	d3_TransformDirection(e, d3_UnitAxisVectors, b);
	ang = d3_SignedPlanarAngle(d3_UnitAxisVectors, b);
	if (d3sm_3D2SuperMap(g, a, &x, &y, &z)) {
		r = ch_CreateAction(owner, 0x2d, x, y, d3_GetContextIndex(((D3_OBJECT_VIEW_TL*) e)->f_20c.p));
		((CH_ACTION_RECORD*) r)->f_160 |= 0x10;
		((CH_ACTION_RECORD*) r)->f_144 = a[0];
		((CH_ACTION_RECORD*) r)->f_148 = a[1];
		((CH_ACTION_RECORD*) r)->f_14c = a[2];
		ch_CreateAction(owner, 7, (int) (-ang * 57.29577791868204), 1);
	}
}
