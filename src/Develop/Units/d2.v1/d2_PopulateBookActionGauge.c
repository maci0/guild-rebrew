/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	char pad0[0x18];
	int x18;
	int x1c;
	char pad20[0x4c];
	int x6c;
	char pad70[0x280];
	int x2f0;
} Ctl;
/* SIZE 0x2f4 */

typedef struct {
	int x;
	int y;
	unsigned short* obj;
	int icon;
	int x10;
	int label;
	int value;
	int x1c;
	unsigned char state;
} Gauge;

#include "Develop/Units/vfs/txt_text_ids.h"

char* he_StartHandlungSearch(int, int, int, int, int);
void d2_SetLabelText(int, char*);
void gm_FormatEntityTitleAndName(int, int, int, char*);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	short height;
	char pad18[0x5c - 0x18];
	int value_06c;
	char pad60[0x2e8 - 0x60];
	void* associated_object;
} D2_CONTROL_TL;
#endif
/* ADDRESS: GOLDDETL 0x005984e0 */
/* ADDRESS: GOLDDE 0x005aa520 */
void d2_PopulateBookActionGauge(int eArg, int gArg, int a3, int a4)
{
	char buf[0x100];
	char* p;
	char* src;
	char* dst;
	char* e;
	Gauge* g;

	e = (char*) eArg;
	g = (Gauge*) gArg;

	p = he_StartHandlungSearch(2, 0, a3, 3, *(int*) (e + 1));
	if (p != 0 && *(int*) (p + a4 * 4 + 0xb0) != 0) {
		src = txt_TextEntries[6692];
		dst = buf;
		while ((*dst++ = *src++) != 0) {
		}
		g->state = 2;
		d2_SetLabelText(g->label, buf);
		((D2_CONTROL_TL*) d2_Controls)[g->label].width = 0xa0;
		((D2_CONTROL_TL*) d2_Controls)[g->label].height = 0x28;
		g->state = 2;
		return;
	}
	if (g->obj != 0 && ((char*) g->obj)[8] != 0) {
		gm_FormatEntityTitleAndName(*g->obj, 1, 1, buf);
		d2_SetLabelText(g->label, buf);
		((D2_CONTROL_TL*) d2_Controls)[g->label].value_06c = 1;
		((D2_CONTROL_TL*) d2_Controls)[g->label].width = 0xa0;
		g->state = 1;
		return;
	}
	d2_ClearGauge(g);
	src = txt_TextEntries[TXT_NO_ENTITY_NAME];
	dst = buf;
	while ((*dst++ = *src++) != 0) {
	}
	g->state = 0;
	d2_SetLabelText(g->label, buf);
	((D2_CONTROL_TL*) d2_Controls)[g->label].width = 0xa0;
	((D2_CONTROL_TL*) d2_Controls)[g->label].height = 0x28;
	d2_SetLabelText(g->value, "");
	g->state = 0;
	*(int*) (&((D2_CONTROL_TL*) d2_Controls)[g->icon].associated_object) = 0;
}
