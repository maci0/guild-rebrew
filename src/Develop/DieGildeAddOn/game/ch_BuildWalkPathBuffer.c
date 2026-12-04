/* Project a walk order to screen cells and build the path buffer. */

struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};

char* __cdecl d3sm_GetObjectSuperMap(int);
char __cdecl d3sm_3D2SuperMap(float*, float*, int*, int*, float*);
#if defined(REBREW_GOLD)
char __cdecl d3_SampleHeightmap(float*, float*, int*, int*, float*);
#endif
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
unsigned short __cdecl FindPath(struct path_421350*, char*, int, int, int, int, int);
void __cdecl m_FreeTracked(int);
int __cdecl m_alloc(int, char*);
int __cdecl ch_DownsamplePath(char*, void*, char*, void*);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4081c0: addresses read from its body (D18) */
#define ADDR_675AD8 0x13315e8
#else
#define ADDR_675AD8 0x675ad8
#endif
/* ADDRESS: GOLDTL 0x004090d0 */
/* ADDRESS: GOLDDE 0x004081c0 */
/* ADDRESS: GOLD 0x00408490 */
unsigned int __cdecl ch_BuildWalkPathBuffer(int self)
{
#if defined(REBREW_GOLD)
#define WALK_PATH_COUNT 0x14696e0
#define WALK_PATH_CAPACITY 0x14696e4
#define WALK_PATH_CELLS_PTR 0x14696e8
#define WALK_PATH_CELLS 0x14686e0
#define WALK_PATH_ALLOC_TAG 0x5f1a60
#define d3sm_3D2SuperMap d3_SampleHeightmap
#elif defined(REBREW_GOLDDE)
#define WALK_PATH_COUNT 0x1475b20
#define WALK_PATH_CAPACITY 0x1475b24
#define WALK_PATH_CELLS_PTR 0x1475b28
#define WALK_PATH_CELLS 0x1474b20
#define WALK_PATH_ALLOC_TAG ADDR_675AD8
#else
#define WALK_PATH_COUNT 0x14d0c20
#define WALK_PATH_CAPACITY 0x14d0c24
#define WALK_PATH_CELLS_PTR 0x14d0c28
#define WALK_PATH_CELLS 0x14cfc20
#define WALK_PATH_ALLOC_TAG ADDR_675AD8
#endif
	int a0;
	int v1;
	char* v4;
	int v6;
	int v8;
	int v10;
	int v11;
	unsigned int v12;
	int v13;
	int v14;
	char v9[4];
	short pathResult;

	v1 = *(int*) (self + 0x14);
	v4 = d3sm_GetObjectSuperMap(v1);
	if (!d3sm_3D2SuperMap((float*) v4,
	                  (float*) (*(int*) (*(int*) (self + 0x14) + 0x34) + 0x4c),
	                  &a0, &v10, (float*) v9)) {
		return 0;
	}
	if (!d3sm_3D2SuperMap((float*) v4,
	                  (float*) (*(int*) (*(int*) (self + 0x110) + 0x34) + 0x4c),
	                  (int*) &v12, &v11, (float*) v9)) {
		return 0;
	}
	if (a0 < 1) {
		a0 = 1;
	} else {
		v8 = *(int*) (v4 + 0x20) - 2;
		if (a0 > v8) {
			a0 = v8;
		}
	}
	if (v10 < 1) {
		v10 = 1;
	} else {
		v8 = *(int*) (v4 + 0x20) - 2;
		if (v10 > v8) {
			v10 = v8;
		}
	}
	d3sm_FindNearestValidCell((int) v4, a0, v10, &v14, &v13);
	a0 = v14;
	v10 = v13;
	ch_FindWalkableCell(v4, (float*) (*(int*) (v1 + 0x34) + 0x4c),
	             (float*) (self + 0x144), v12, v11, &v14, &v13, 4, 0);
	v12 = v14;
	v11 = v13;
	*(int*) WALK_PATH_CELLS_PTR = WALK_PATH_CELLS;
	*(int*) WALK_PATH_CAPACITY = 0x200;
	pathResult = FindPath((struct path_421350*) WALK_PATH_COUNT, v4, a0, v10, v14, v13,
	                  *(unsigned char*) (v1 + 0x240));
	if (pathResult == -1) {
		return 0;
	}
	if (*(int*) (self + 0xf4)) {
		m_FreeTracked(*(int*) (self + 0xf4));
		*(int*) (self + 0xf4) = 0;
	}
	v6 = m_alloc(*(int*) WALK_PATH_COUNT * 2, (char*) WALK_PATH_ALLOC_TAG);
	*(int*) (self + 0xf4) = v6;
	if (v6 == 0) {
		__asm { int 3 }
	}
	*(int*) (self + 0xf0) =
	    ch_DownsamplePath((char*) v1, (void*) WALK_PATH_COUNT, (char*) *(int*) (self + 0xf4),
	                 v4);
	v1 = *(int*) (self + 0x110);
	*(int*) (self + 0xf8) = 0;
	*(int*) (self + 0xfc) = 0xffffffff;
	*(int*) (self + 0x134) = *(int*) (*(int*) (v1 + 0x34) + 0x4c);
	*(int*) (self + 0x138) = *(int*) (*(int*) (v1 + 0x34) + 0x50);
	*(int*) (self + 0x13c) = *(int*) (*(int*) (v1 + 0x34) + 0x54);
	return 1;
#undef WALK_PATH_COUNT
#undef WALK_PATH_CAPACITY
#undef WALK_PATH_CELLS_PTR
#undef WALK_PATH_CELLS
#undef WALK_PATH_ALLOC_TAG
#if defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#endif
}
