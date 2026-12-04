#include <string.h>

typedef struct
{
	int i[0x2f4 / 4];
} D2_SHOWTXT_ENT;
// SIZE 0x2f4

#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"
int __cdecl d2_AllocGuiElement(void);
int __cdecl d2_CalcTextWidth(const char*, int);

#define SHOWTXT_ENTRY(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define SHOWTXT_FIELD(i, member) (SHOWTXT_ENTRY(i).member)
#define SHOWTXT_TEXT(i) SHOWTXT_FIELD(i, value_078)
#define SHOWTXT_ALLOCATE d2_AllocGuiElement
#define SHOWTXT_TAG ((const char*) 0x5fe95c)
/* These four-byte globals supply the low-word views stored in Gold controls. */
extern int d2_DefaultFontId;
#define SHOWTXT_FONT d2_DefaultFontId
extern int d2_FontHeight;
#define SHOWTXT_HEIGHT d2_FontHeight
#define SHOWTXT_SCREEN_HEIGHT d2_ScreenHeight
#define SHOWTXT_SCREEN_WIDTH d2_ViewportWidth
#define SHOWTXT_MEASURE d2_CalcTextWidth
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;
extern char str_d2_ShowTxt[];

int __cdecl d2_AllocateElement(void);
int __cdecl m_alloc(int, char*);
int __cdecl d2_MeasureTextWidth(char*, int);

#define SHOWTXT_ENTRY(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define SHOWTXT_FIELD(i, member) (*(int*) &SHOWTXT_ENTRY(i).member)
#define SHOWTXT_TEXT(i) SHOWTXT_FIELD(i, value_088)
#define SHOWTXT_ALLOCATE d2_AllocateElement
#define SHOWTXT_TAG str_d2_ShowTxt
#define SHOWTXT_FONT d2_DefaultFont
#define SHOWTXT_HEIGHT d2_FontHeight
#define SHOWTXT_SCREEN_HEIGHT d2_ScreenHeight
#define SHOWTXT_SCREEN_WIDTH d2_ViewportWidth
#define SHOWTXT_MEASURE d2_MeasureTextWidth
#endif

/* ADDRESS: GOLDTL 0x0046fcd0 */
/* ADDRESS: GOLDDE 0x00463230 */
int __cdecl d2_CreateShowTxtElement(int xpos, int ypos, char* name)
{
	int idx;
	char c;
	char* s;
	char* d;

	idx = SHOWTXT_ALLOCATE();
	SHOWTXT_TEXT(idx) = (int) m_alloc(0x101, SHOWTXT_TAG);
	if (SHOWTXT_TEXT(idx) == 0) {
		return -1;
	}
	s = name;
	d = (char*) SHOWTXT_TEXT(idx);
	do {
		c = *s;
		s++;
		*d = c;
		d++;
	} while (c != 0);
	memcpy(&SHOWTXT_FIELD(idx, font), &SHOWTXT_FONT, sizeof(SHOWTXT_FIELD(idx, font)));
	SHOWTXT_FIELD(idx, kind) = 0x43;
	SHOWTXT_FIELD(idx, x) = xpos;
	SHOWTXT_FIELD(idx, y) = ypos;
	SHOWTXT_FIELD(idx, width) = SHOWTXT_MEASURE(name, SHOWTXT_FIELD(idx, font)) + 0x60;
	memcpy(&SHOWTXT_FIELD(idx, height), &SHOWTXT_HEIGHT, sizeof(SHOWTXT_FIELD(idx, height)));
	SHOWTXT_FIELD(idx, mode) = 2;
	SHOWTXT_FIELD(idx, clip_top) = 0;
	SHOWTXT_FIELD(idx, clip_bottom) = SHOWTXT_SCREEN_HEIGHT;
	SHOWTXT_FIELD(idx, clip_left) = 0;
	SHOWTXT_FIELD(idx, clip_right) = SHOWTXT_SCREEN_WIDTH;
	return idx;
}
