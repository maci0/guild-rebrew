#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
int d2_FindResourceByName(const char* name);
int d2_GetResourceData(int idx);
void d2_DrawSpriteGridSlot(int a, int x, int y, int w, int h);

#define CURSOR_X (*(short*) &d2_MouseX)
#define CURSOR_Y (*(short*) ((char*) &d2_MouseX + 0x2))
#define CURSOR_BANK ((char*) d2_CursorShapeBank)
#define CURSOR_BANK_NAME "_MOUSE_CURSOR"
#define CURSOR_MODE io_LeftButtonHeld
#define CURSOR_SURFACE d2_ScreenSurface
#define CURSOR_DRAW d2_DrawSpriteGridSlot
#else
extern char* d2_CursorShapeBank;

int d2_FindResourceByName(const char* name);
char* d2_GetResourceData(int idx);
void d2_DrawCursorAndCounters(int a, int x, int y, int w, int h);

#define CURSOR_X d2_MouseX
#define CURSOR_Y d2_MouseY
#define CURSOR_BANK d2_CursorShapeBank
#define CURSOR_BANK_NAME "_MOUSE_CURSOR"
#define CURSOR_MODE io_LeftButtonHeld
#define CURSOR_SURFACE d2_ScreenSurface
#define CURSOR_DRAW d2_DrawCursorAndCounters
#endif

#if defined(REBREW_GOLD)
extern void* d2_CursorShapeBank;
extern int io_LeftButtonHeld;
#endif

/* ADDRESS: GOLDTL 0x00473a10 */
/* ADDRESS: GOLDDETL 0x00466710 */
/* ADDRESS: GOLDDE 0x00476f00 */
int d2_DrawMouseCursor(int x, int y)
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
