/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	char pad000[0x10];
	int w;
	char pad014[0x134 - 0x14];
	int ent;
	int font;
	char pad13c[0x154 - 0x13c];
	char* cur;
	int len;
	int fixed;
} D2_TEXT_FIELD;
/* SIZE 0x160 */

typedef struct {
	int i[0x2f4 / 4];
} D2_TEXT_FIELD_ENT;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern UI_FIELD d2_UiFields[];

int d2_MeasureTextWidth(char* s, int font);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00467100 */
void d2_SetFieldText(int fld, char* text)
{
	D2_TEXT_FIELD* f;
	char* e;
	char* cur;
	int len;

	f = &((D2_TEXT_FIELD*) d2_UiFields)[fld];
	e = (char*) *(int*) (&((D2_CONTROL_TL*) d2_Controls)[f->ent].parent);
	if (e == 0) {
		return;
	}
	cur = f->cur;
	if (cur == 0) {
		return;
	}
	if (f->len != 0) {
		memmove(cur, cur + f->len, strlen(*(char**) (e + 0x3c)) - (cur - *(char**) (e + 0x3c)) + 1);
	}
	len = strlen(text);
	f->len = len;
	memmove(f->cur + len, f->cur, strlen(*(char**) (e + 0x3c)) - (f->cur - *(char**) (e + 0x3c)) + 1);
	memcpy(f->cur, text, f->len);
	f->w = d2_MeasureTextWidth(text, f->font);
	if (f->fixed != 0) {
		((D2_CONTROL_TL*) d2_Controls)[f->ent].width = f->w;
	}
	else {
		((D2_CONTROL_TL*) d2_Controls)[f->ent].width = f->w >= 0 ? 0 : f->w;
	}
}
