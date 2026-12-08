#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

typedef struct {
	float x;
	float y;
	float z;
} Vec3;
/* SIZE 0xc */

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;
/* SIZE 0x10 */

typedef struct {
	float m[16];
} Mat4;
/* SIZE 0x40 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d3/d3_camera.h"
extern float d3_ProjectionMatrix[16];

int gm_GetEntityControlMask(int who, char* obj);
void d3_UpdateObjectCameraTransform(char* obj, char* cam, int flag);
Vec3* __stdcall D3DXVec3ProjectDispatch(Vec3* out, Vec3* v, void* vp, Mat4* proj, Mat4* view, Mat4* world);

typedef Vec3* (*BoxFn)(char* obj, char* mesh, int arg);

/* Flags every selectable object whose box centre projects into the
 * drag rectangle. */
/* ADDRESS: GOLDDE 0x0051d190 */
void d3_UpdateSelectionBoxCharacters(void)
{
	int x0;
	int x1;
	int y0;
	int y1;
	Vec3 v;
	Vec4 s;
	Mat4 m;
	int k;
	char* obj;
	char* p;
	char* e;
	Vec3* b;
	int i;

	if (d3_SelectionBoxActive == 0) {
		return;
	}
	d3_SelectionBoxEndX = MINV(MAXV(d3_ViewportLeft, io_ActiveCursorX), d3_ViewportRight - 1);
	d3_SelectionBoxEndY = MINV(MAXV(d3_ViewportTop, io_ActiveCursorY), d3_ViewportBottom - 1);
	x0 = MINV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
	y0 = MINV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
	x1 = MAXV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
	y1 = MAXV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
	for (k = 0; k < 32; k++) {
		obj = ch_ContextCharacters[k];
		if (obj == 0 || obj[8] == 0) {
			continue;
		}
		i = gm_GetEntityControlMask(gm_LocalPlayerSlot, obj);
		obj[0x188] = 0;
		if ((i & 0x800) == 0) {
			continue;
		}
		p = *(char**) (obj + 0x184);
		if (p == 0 || *(int*) (p + 0x88) != d3_ActiveScene) {
			continue;
		}
		e = *(char**) (p + 0x34);
		if (*(char**) (e + 0x1cc) == 0) {
			continue;
		}
		d3_UpdateObjectCameraTransform(e, d3_ActiveCamera, 0);
		b = (*(BoxFn*) (*(char**) (*(char**) (e + 0x1cc) + 0x318) + 0x1f0))(e, *(char**) (e + 0x1cc), *(int*) (e + 0x1ec) + 0x48);
		if (b == 0) {
			continue;
		}
		s.x = 0.0f;
		s.y = 0.0f;
		s.z = 0.0f;
		m.m[1] = m.m[2] = m.m[3] = m.m[4] = m.m[6] = m.m[7] = m.m[8] = m.m[9] = m.m[11] = m.m[12] =
			m.m[13] = m.m[14] = 0.0f;
		m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
		/* the reference adds the first corner eight times: b never advances */
		for (i = 0; i < 8; i++) {
			s.x += b->x;
			s.y += b->y;
			s.z += b->z;
		}
		s.x *= 0.125f;
		s.y *= 0.125f;
		s.z *= 0.125f;
		v.x = s.x;
		v.y = s.y;
		v.z = s.z;
		if (v.z >= 0.0f) {
			D3DXVec3ProjectDispatch(&v, &v, d3_D3DViewport, (Mat4*) d3_ProjectionMatrix, &m, &m);
			if (v.z >= 0.0f && v.z <= 1.0f && x0 <= v.x && x1 >= v.x && y0 <= v.y && y1 >= v.y) {
				obj[0x188] = 1;
			}
		}
	}
}
