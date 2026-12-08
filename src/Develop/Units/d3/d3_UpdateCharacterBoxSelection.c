typedef struct {
	float x;
	float y;
	float z;
} Vec3;
/* SIZE 0xc */

/* the centre accumulator is a 4-float vector; only x, y and z are summed */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;
/* SIZE 0x10 */

typedef struct {
	float m[4][4];
} Mat4;
/* SIZE 0x40 */

typedef float* (* BoundsFn)(char*, char*, int);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d3/d3_camera.h"
extern float d3_ProjectionMatrix[16];
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void d3_UpdateObjectCameraTransform(char*, char*, int);
Vec3* __stdcall D3DXVec3ProjectDispatch(Vec3*, Vec3*, char*, Mat4*, Mat4*, Mat4*);

/* ADDRESS: GOLDDE 0x0051cea0 */
void d3_UpdateCharacterBoxSelection(void)
{
	int x0;
	int x1;
	int y0;
	int y1;
	Vec3 v;
	Vec4 c;
	Mat4 m;
	int k;
	char* e;
	char* o;
	char* s;
	char* sub;
	float* p;
	int i;

	if (d3_SelectionBoxActive != 0) {
		d3_SelectionBoxEndX = MIN(MAX(d3_ViewportLeft, io_ActiveCursorX), d3_ViewportRight - 1);
		d3_SelectionBoxEndY = MIN(MAX(d3_ViewportTop, io_ActiveCursorY), d3_ViewportBottom - 1);
		x0 = MIN(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
		y0 = MIN(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
		x1 = MAX(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
		y1 = MAX(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
		for (k = 0; k < 32; k++) {
			e = ch_ContextCharacters[k];
			if (e == 0 || e[8] == 0) {
				continue;
			}
			i = ((int (*)(int, int, int, char*)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, 0, 0, e);
			e[0x188] = 0;
			if ((i & 0x800) == 0) {
				continue;
			}
			o = *(char**) (e + 0x184);
			if (o == 0 || *(int*) (o + 0x88) != d3_ActiveScene) {
				continue;
			}
			s = *(char**) (o + 0x34);
			if (*(char**) (s + 0x1cc) == 0) {
				continue;
			}
			d3_UpdateObjectCameraTransform(s, d3_ActiveCamera, 0);
			sub = *(char**) (s + 0x1cc);
			p = (*(BoundsFn*) (*(char**) (sub + 0x318) + 0x1f0))(s, sub, *(int*) (s + 0x1ec) + 0x48);
			if (p == 0) {
				continue;
			}
			c.x = 0.0f;
			c.y = 0.0f;
			c.z = 0.0f;
			m.m[0][1] = m.m[0][2] = m.m[0][3] = m.m[1][0] = m.m[1][2] = m.m[1][3] = m.m[2][0] = m.m[2][1] =
			    m.m[2][3] = m.m[3][0] = m.m[3][1] = m.m[3][2] = 0.0f;
			m.m[0][0] = m.m[1][1] = m.m[2][2] = m.m[3][3] = 1.0f;
			for (i = 0; i < 8; i++) {
				c.x += p[0];
				c.y += p[1];
				c.z += p[2];
			}
			c.x *= 0.125f;
			c.y *= 0.125f;
			c.z *= 0.125f;
			v.x = c.x;
			v.y = c.y;
			v.z = c.z;
			if (v.z >= 0.0f) {
				D3DXVec3ProjectDispatch(&v, &v, d3_D3DViewport, (Mat4*) d3_ProjectionMatrix, &m, &m);
				if (v.z >= 0.0f && v.z <= 1.0f && x0 <= v.x && x1 >= v.x && y0 <= v.y && y1 >= v.y) {
					e[0x188] = 1;
				}
			}
		}
	}
}
