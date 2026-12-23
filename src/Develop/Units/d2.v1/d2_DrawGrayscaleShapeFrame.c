/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
/* clang-format on */

typedef struct Shape {
	unsigned int len;
	short pad4;
	unsigned short w;
	short pad8;
	unsigned short h;
	unsigned char type;
} Shape;
/* SIZE 0xd */

typedef struct Bank {
	char magic[8];
	char ver;
	char pad9;
	char name[0x2a - 0xa];
	unsigned short count;
	unsigned short maxw;
	unsigned short maxh;
	unsigned int size;
	unsigned char type;
} Bank;
/* SIZE 0x35 */

typedef struct Tex {
	char pad0[0x10];
	int pw;
} Tex;
/* SIZE 0x14 */

void d2_DrawGrayscaleRleSprite(int x, int y, Tex* t, char* sh);

/* ADDRESS: GOLDTL 0x00479b70 */
int d2_DrawGrayscaleShapeFrame(int x, int y, Tex* tex, Bank* bank, int idx)
{
	char msg[0x80];
	char* shape;
	int saved;

	if (!bank) {
		return 0;
	}
	if (idx > bank->count) {
		sprintf(msg, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank->name);
		return 0;
	}
	shape = (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4);
	if (shp_SuppressDraw == 0) {
		saved = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = tex->pw;
		switch (((Shape*) shape)->type) {
		case 0:
			return 0;
		case 1:
			d2_DrawGrayscaleRleSprite(x, y, tex, shape);
			break;
		case 2:
			break;
		default:
			d2_RenderSurfaceWidth = saved;
			break;
		}
	}
	return 1;
}
