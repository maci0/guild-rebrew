#include <stdio.h>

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

void d2_BlitShape(int x, int y, int surface, char* sh);

/* ADDRESS: GOLDTL 0x00479af0 */
int shp_ShowShapeFromBank(int x, int y, int surface, Bank* bank, int idx)
{
	char msg[0x80];

	if (!bank) {
		return 0;
	}
	if (idx > bank->count) {
		sprintf(msg, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank->name);
		return 0;
	}
	d2_BlitShape(x, y, surface, (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4));
	return 1;
}
