extern int d2_ScreenSurface;
#if defined(REBREW_GOLD)
int __cdecl d2_FindResourceByName(const char* name);
int __cdecl d2_GetResourceData(int idx);
void __cdecl d2_DrawSpriteGridSlot(int a, int x, int y, int w, int h);

#define CURSOR_X (*(short*) 0xf8a674)
#define CURSOR_Y (*(short*) 0xf8a676)
#define CURSOR_BANK (*(char**) 0x6ed9cc)
#define CURSOR_BANK_NAME ((const char*) 0x5fe988)
#define CURSOR_MODE (*(int*) 0x1467390)
#define CURSOR_SURFACE d2_ScreenSurface
#define CURSOR_DRAW d2_DrawSpriteGridSlot
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_CursorShapeBank;
extern char s_67d5ec[];

int __cdecl d2_FindResourceByName(const char* name);
char* __cdecl d2_GetResourceData(int idx);
void __cdecl d2_DrawCursorAndCounters(int a, int x, int y, int w, int h);

#define CURSOR_X d2_MouseX
#define CURSOR_Y d2_MouseY
#define CURSOR_BANK d2_CursorShapeBank
#define CURSOR_BANK_NAME s_67d5ec
#define CURSOR_MODE io_LeftButtonHeld
#define CURSOR_SURFACE d2_ScreenSurface
#define CURSOR_DRAW d2_DrawCursorAndCounters
#endif

/* ADDRESS: GOLDTL 0x00473a10 */
/* ADDRESS: GOLDDE 0x00466710 */
int __cdecl d2_DrawMouseCursor(int x, int y)
{
	int px;
	int py;
	int a;
	int b;

	a = 6;
	b = 6;
	px = CURSOR_X + x;
	py = CURSOR_Y + y;
	if (!CURSOR_BANK) {
		CURSOR_BANK = (char*) d2_GetResourceData(d2_FindResourceByName(CURSOR_BANK_NAME));
	}
	if (CURSOR_MODE) {
		px--;
		py++;
		a = 7;
		b = 5;
	}
	CURSOR_DRAW(CURSOR_SURFACE, px, py, a, b);
	return 1;
}
