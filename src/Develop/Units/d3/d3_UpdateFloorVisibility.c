#include <math.h>

#include "Develop/Units/d3/d3_floor_tl.h"
extern char* d3_ActiveCamera;

extern float g_1042150;
extern float g_1042154;
extern float g_1042158;
extern float g_1042160;
extern float g_1042164;
extern float g_1042168;
extern float g_1042180;
extern float g_1042184;
extern float g_1042188;
extern float g_1042190;
extern float g_1042194;
extern float g_1042198;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;

extern unsigned int __cdecl d3_ProjectFloorCellBounds(int, int, int, int);
extern unsigned char __cdecl d3_TestBoxAgainstFrustum(void*, char*, char*);

typedef int (__stdcall* D3_MESH_QUERY_FN)(void*);


/* ADDRESS: GOLDTL 0x00441050 */
/* Recomputes the two cached shadow boxes of an entity from the eight
 * surrounding placements and sums the visibility/occupancy callbacks of the
 * 8x8 cell grid. Returns the number of lit cells. */
/* ADDRESS: GOLDDE 0x00439a10 */
int __cdecl d3_UpdateFloorVisibility(D3_FLOOR_TL* floor)
{
	float* m;
	float dx;
	float dy;
	float dz;



	float* f;
	float* p;
	char* w;
	void** objects;
	D3_MESH_QUERY_FN fn;
	int count;


	float center[4];
	unsigned int i;
	unsigned int j;
	int k;
	unsigned char res;

	m = (float*) d3_ActiveCamera;
	dx = floor->f_50.f32 - m[0x13];
	dy = floor->f_54.f32 - m[0x14];
	dz = floor->f_58.f32 - m[0x15];
	count = 0;
	g_1042180 = dy * m[0x67] + dz * m[0x6b] + dx * m[0x63];
	g_1042184 = dx * m[0x64] + dy * m[0x68] + dz * m[0x6c];
	g_1042188 = dy * m[0x69] + dz * m[0x6d] + dx * m[0x65];
	g_1042190 = floor->f_64 * m[0x67] + floor->f_68 * m[0x6b]
		+ m[0x63] * floor->f_60.f32;
	g_1042194 = m[0x64] * floor->f_60.f32 + m[0x68] * floor->f_64
		+ m[0x6c] * floor->f_68;
	g_1042198 = floor->f_64 * m[0x69] + floor->f_68 * m[0x6d]
		+ m[0x65] * floor->f_60.f32;
	g_1042150 = floor->f_74 * m[0x67] + floor->f_78.f32 * m[0x6b]
		+ m[0x63] * floor->f_70;
	g_1042154 = m[0x64] * floor->f_70 + m[0x68] * floor->f_74
		+ m[0x6c] * floor->f_78.f32;
	g_1042158 = floor->f_74 * m[0x69] + floor->f_78.f32 * m[0x6d]
		+ m[0x65] * floor->f_70;
	g_1042160 = floor->f_84.f32 * m[0x67] + floor->f_88 * m[0x6b]
		+ m[0x63] * floor->f_80;
	g_1042164 = m[0x64] * floor->f_80 + m[0x68] * floor->f_84.f32
		+ m[0x6c] * floor->f_88;
	g_1042168 = floor->f_84.f32 * m[0x69] + floor->f_88 * m[0x6d]
		+ m[0x65] * floor->f_80;
	for (i = 0, w = ((char *) floor) + 0x280; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			p = (float*) d3_ProjectFloorCellBounds((int) floor, (int) (w - 0x1e0), j, i);
			res = d3_TestBoxAgainstFrustum(p, w, w + 4);
			*(unsigned char*) (w + 0x11) = res;
			if ((res & 0x40) != 0) {
				*(char*) (w + 0xe) = 0;
			} else {
				*(char*) (w + 0xe) = 1;
				f = p + 0x16;
				center[0] = p[0];
				center[1] = p[1];
				center[2] = p[2];
				k = 7;
				do {
					center[0] = center[0] + f[-2];
					center[1] = center[1] + f[-1];
					center[2] = center[2] + *f;
					f = f + 0x14;
					k -= 1;
				} while (k != 0);
				center[0] = center[0] * 0.125f;
				count += 1;
				center[1] = center[1] * 0.125f;
				center[2] = center[2] * 0.125f;
				*(float*) (w - 0x20) = center[0];
				*(float*) (w - 0x1c) = center[1];
				*(float*) (w - 0x18) = center[2];
				center[3] = (float) sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				*(float*) (w - 4) = center[3];
			}
			objects = (void**) (w - 0x1cc);
			k = 8;
			do {
				if (objects[1] != 0) {
					if (*(unsigned char*) (w + 0xe) > 0) {
						d3_RenderedVertexCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x14))(objects[1]);
						d3_RenderedFaceCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x10))(objects[1]);
					}
					d3_FrameFaceCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x10))(objects[1]);
					d3_FrameVertexCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[1] + 0x14))(objects[1]);
				}
				if (objects[0] != 0) {
					if (*(unsigned char*) (w + 0xe) > 0) {
						d3_RenderedVertexCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x14))(objects[0]);
						d3_RenderedFaceCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x10))(objects[0]);
					}
					d3_FrameFaceCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x10))(objects[0]);
					d3_FrameVertexCount += (*(D3_MESH_QUERY_FN*) ((char*) *(void**) objects[0] + 0x14))(objects[0]);
				}
				objects = (void**) ((char*) objects + 0x34);
				k -= 1;
			} while (k != 0);
			w += 0x1f4;
		}
	}
	return count;
}
