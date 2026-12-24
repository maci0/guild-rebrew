#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
/* clang-format on */
/* ADDRESS: GOLD 0x0052ea60 */
/* ADDRESS: GOLDDE 0x0052ea30 */
void d2_InitWindowBounds(int index)
{
	int offset;
	int id;
	char* item;
	offset = index * 0x3c4;
	id = *(int*) (offset + ((int) d2_Windows + 0x388));
	if (id != -1) {
		item = (char*) (*(int*) &d2_FileObjTable + id * 0x54);
		*(short*) (offset + ((int) d2_Windows + 0x8)) = *(short*) (item + 0x50);
		*(short*) (offset + ((int) d2_Windows + 0xa)) = *(short*) (item + 0x52);
		*(int*) (offset + ((int) d2_Windows + 0x398)) = 0x18;
		*(int*) (offset + ((int) d2_Windows + 0x39c)) = 0x18;
		*(int*) (offset + ((int) d2_Windows + 0x3a0)) = 0x1b;
		*(int*) (offset + ((int) d2_Windows + 0x3a4)) = 0xb;
	}
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
struct D2_RES_BOUNDS;

/* SIZE 0x54 */
struct D2_RES_BOUNDS {
	char pad[0x50];
	short x;
	short y;
};

/* SIZE 0x3cc */
struct s_1015f4c {
	int x;
	int y;
	char pad[0x384];
	int idx;
	char pad2[0xc];
	int w;
	int h;
	int c;
	int d;
	char pad3[0x20];
};

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern s_1015f4c d2_WindowMetricsView[];

/* ADDRESS: GOLDTL 0x005340f0 */
/* ADDRESS: GOLDDETL 0x0051c9e0 */
void d2_InitWindowBounds(int i)
{
	struct D2_RES_BOUNDS* p;

	if (((struct s_1015f4c*) d2_WindowMetricsView)[i].idx != -1) {
		p = &((struct D2_RES_BOUNDS*) d2_FileObjTable)[((struct s_1015f4c*) d2_WindowMetricsView)[i].idx];
		((struct s_1015f4c*) d2_WindowMetricsView)[i].x = p->x;
		((struct s_1015f4c*) d2_WindowMetricsView)[i].y = p->y;
		((struct s_1015f4c*) d2_WindowMetricsView)[i].w = 0x18;
		((struct s_1015f4c*) d2_WindowMetricsView)[i].h = 0x18;
		((struct s_1015f4c*) d2_WindowMetricsView)[i].c = 0x1b;
		((struct s_1015f4c*) d2_WindowMetricsView)[i].d = 0xb;
	}
}
#endif
