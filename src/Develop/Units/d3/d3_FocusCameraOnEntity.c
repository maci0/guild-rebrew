#include <math.h>

#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#define MINV(a, b) ((b) < (a) ? (b) : (a))

#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

extern float d3_UnitAxisVectors[3];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_SavedCameraPos[3];
extern float d3_CameraTargetRotation[3];
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char* d2_SelectedBuilding;
extern char* d3_FocusedEntityObject;

typedef struct {
	char pad0[0x8c];
	float pos[3];
	int pad98;
	float rot[3];
} Save;

typedef struct {
	char pad0[0x21c];
} House;

#pragma pack(push, 1)
typedef struct {
	char pad0[0x61];
	char* obj;
} Ent;
#pragma pack(pop)

int __cdecl d3_GetObjectVerticalBounds(char* e, float* lo, float* hi);
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
void __cdecl d3_TransposeMatrix4x4(int* src, int* dst);
void __cdecl d3_TransformPoint(char* e, char* pos, float* out);
float __cdecl d3_SampleAverageTerrainHeight(float* p);
void __cdecl d3_FreeObjectAnimation(char* cam);
void __cdecl d3_AnimateObjectTransform(char* cam, float* a, float* b, int d, int e);

/* ADDRESS: GOLDTL 0x0052cbb0 */
/* ADDRESS: GOLDDE 0x005158d0 */
void __cdecl d3_FocusCameraOnEntity(Ent* entity)
{
	float n;
	float q[4];
	float rot[3];
	float lo;
	float hi;
	float off[4];
	float p[4];
	float m[16];
	float d[4];
	float h;
	float dx;
	float dz;
	float dy;
	float len;
	float a;
	float b;
	float c;
	char* obj;
	char* cam;
	Save* save;

	obj = entity->obj;
	d3_GetObjectVerticalBounds(obj, &lo, &hi);
#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) ((char*) d3_ActiveCamera + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) ((char*) d3_ActiveCamera + 0x18c));
#endif
	a = d3_UnitAxisVectors[0] * -600.0f;
	b = d3_UnitAxisVectors[1] * -600.0f;
	c = d3_UnitAxisVectors[2] * -600.0f;
	off[0] = m[8] * c + m[4] * b + m[0] * a;
	off[1] = m[9] * c + m[5] * b + m[1] * a;
	off[2] = m[10] * c + m[6] * b + m[2] * a;
	d3_TransformPoint(obj, obj + 0x4c, p);
	q[0] = p[0] + off[0];
	q[1] = p[1] + off[1];
	q[2] = p[2] + off[2];
	h = d3_SampleAverageTerrainHeight(q);
	q[1] = ((g_6a2560 - g_6a2558) * d3_CameraHeightFraction + g_6a2558) + h;
	d[1] = q[1] - p[1];
	d3_GetObjectVerticalBounds(obj, &lo, &hi);
	n = off[1] / ((hi - lo) * 0.5f + d[1]);
	q[0] = (float) (q[0] - (n * off[0] - off[0] * 1.8));
	q[2] = (float) (q[2] - (n * off[2] - off[2] * 1.8));
	cam = (char*) d3_ActiveCamera;
	*(int*) &rot[0] = *(int*) (cam + 0x84);
	*(int*) &rot[1] = *(int*) (cam + 0x88);
	*(int*) &rot[2] = *(int*) (cam + 0x8c);
	d3_FreeObjectAnimation(cam);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	h = d3_SampleAverageTerrainHeight(q);
	q[1] = ((g_6a2560 - g_6a2558) * d3_CameraHeightFraction + g_6a2558) + h;
	cam = (char*) d3_ActiveCamera;
	dx = q[0] - *(float*) (cam + 0x4c);
	dy = q[1] - *(float*) (cam + 0x50);
	dz = q[2] - *(float*) (cam + 0x54);
	n = (float) g_6a256c;
	len = (float) sqrt(dz * dz + dy * dy + dx * dx) * n * 0.0005f;
	d3_AnimateObjectTransform(cam, q, rot, (int) MINV(MAXV(n, len), (float) (g_6a256c * 3)), 0x68);
	d3_CameraTargetRotation[0] = rot[0];
	d3_CameraTargetRotation[1] = rot[1];
	d3_CameraTargetRotation[2] = rot[2];
	d3_SavedCameraPos[0] = q[0];
	d3_SavedCameraPos[1] = q[1];
	d3_SavedCameraPos[2] = q[2];
	save = (Save*) gm_GetEntityTableEntry((char*) (((House*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[gm_LocalPlayerSlot])));
	if (save != 0) {
		*(int*) &save->pos[0] = *(int*) &q[0];
		*(int*) &save->pos[1] = *(int*) &q[1];
		*(int*) &save->pos[2] = *(int*) &q[2];
		*(int*) &save->rot[0] = *(int*) &rot[0];
		*(int*) &save->rot[1] = *(int*) &rot[1];
		*(int*) &save->rot[2] = *(int*) &rot[2];
	}
	d2_SelectedBuilding = (char*) entity;
	d3_FocusedEntityObject = entity->obj;
}
