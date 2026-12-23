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

#if defined(REBREW_GOLD)
#define MODE2_CHECK_INDEX(index) ((unsigned short) (unsigned char) (index))
#else
#define MODE2_CHECK_INDEX(index) (index)
#endif
/* ADDRESS: GOLDTL 0x00479d70 */
/* ADDRESS: GOLDDE 0x0047c970 */
int shp_ShowShapeFromBankMode2(int x, int y, int surface, Bank* bank, int idx)
{
	char msg[0x80];
	char* sh;
	char saved_mode;

	if (!bank) {
		return 0;
	}
	if (MODE2_CHECK_INDEX(idx) > bank->count) {
		sprintf(msg, "shp_ShowShapeFromBank:Shapenr is invalidate! Bank:%s", bank->name);
		return 0;
	}
#if defined(REBREW_GOLD)
	{
		unsigned int* slot = (unsigned int*) ((char*) bank + 0x45 + (idx & 0xff) * 4);
		sh = (char*) bank + *slot;
		saved_mode = sh[0xd];
		sh[0xd] = 2;
		d2_BlitShape(x, y, surface, (char*) bank + *slot);
	}
#else
	sh = (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4);
	saved_mode = sh[0xd];
	sh[0xd] = 2;
	d2_BlitShape(x, y, surface, (char*) bank + *(unsigned int*) ((char*) bank + 0x45 + idx * 4));
#endif
	sh[0xd] = saved_mode;
	return 1;
}
