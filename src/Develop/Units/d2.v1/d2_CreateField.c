#include <stdio.h>

#include "Develop/client_types.h"
extern char str_d2_OpenInputIcon_Too_many_inputs_on_screen[49];
extern char str_FONT[6];
extern char str_0_ii[7];
typedef UI_FIELD D2_CREATED_FIELD;
// SIZE 0x160

typedef struct
{
	char pad00[0x50];
	short w;
	short h;
} D2_FIELD_RES_DEF;
// SIZE 0x54

typedef struct
{
	int i[0x2f4 / 4];
} D2_FIELD_ELEMENT_WORDS;
// SIZE 0x2f4

extern UI_FIELD g_102d140[];
extern char* d2_FileObjTable;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_ScreenHeight;
extern int g_1040494;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_67d47c[];
extern char s_67d474[];
extern char s_67d46c[];

#include "Develop/Units/Error/error_message.h"
int __cdecl d2_FindResourceByName(char* name);
void __cdecl d2_AddRefcount(int def);
int __cdecl d2_AllocateElement(void);
#if defined(REBREW_GOLD)
extern short g_00fb9070;
extern short g_00fb9072;
int __cdecl d2_AllocGuiElement(void);
#endif

/* ADDRESS: GOLDTL 0x00466cb0 */
/* ADDRESS: GOLDDE 0x0045a830 */
/* ADDRESS: GOLD 0x00469c90 */
int __cdecl d2_CreateField(int x, int y, int def, unsigned char flags)
{
#if defined(REBREW_GOLD)
	int i;
	int n;
	int v;
	int id;
	D2_CREATED_FIELD* f;
	D2_FIELD_RES_DEF* resource;

	i = 1;
	if (((D2_CREATED_FIELD*) 0xfa6020)[1].used != 0) {
		do {
			i++;
		} while (((D2_CREATED_FIELD*) 0xfa6020)[i].used != 0);
		if (i > 0x7f) {
			ReportClientMessage(str_d2_OpenInputIcon_Too_many_inputs_on_screen);
			return -1;
		}
	}
	f = &((D2_CREATED_FIELD*) 0xfa6020)[i];
	f->x = x;
	f->y = y;
	f->def = def;
	f->idx = i;
	resource = &((D2_FIELD_RES_DEF*) d2_FileObjTable)[def];
	f->w = resource->w;
	f->h = resource->h;
	f->f1c = 0;
	f->f12c = 0;
	f->max = 999;
	f->digits = 3;
	f->flags = flags | 0x100;
	f->used = 1;
	f->font = d2_FindResourceByName(str_FONT);
	d2_AddRefcount(def);
	if (flags & 2) {
		char buf[24];

		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		sprintf(buf, str_0_ii, f->digits);
		sprintf(buf + 8, buf, f->f140 * f->f12c);
	}
	if (flags & 0x80) {
		f->max = f->max > 0x19 ? f->max : 0x19;
	}
	id = d2_AllocGuiElement();
	*(int*) ((char*) &g_00f8f080[id] + 0x18) = 0x41;
	*(short*) ((char*) &g_00f8f080[id] + 0x10) = f->x;
	*(short*) ((char*) &g_00f8f080[id] + 0x12) = f->y;
	*(short*) ((char*) &g_00f8f080[id] + 0x14) = f->w;
	*(short*) ((char*) &g_00f8f080[id] + 0x16) = f->h;
	*(int*) ((char*) &g_00f8f080[id] + 0x08) = def;
	*(int*) ((char*) &g_00f8f080[id] + 0x78) = i;
	*(short*) ((char*) &g_00f8f080[id] + 0x1c) = 2;
	*(short*) ((char*) &g_00f8f080[id] + 0x22) = 0;
	*(short*) ((char*) &g_00f8f080[id] + 0x24) = g_00fb9070;
	*(short*) ((char*) &g_00f8f080[id] + 0x1e) = 0;
	*(short*) ((char*) &g_00f8f080[id] + 0x20) = g_00fb9072;
	*(int*) ((char*) &g_00f8f080[id] + 0x0c) = (int) f;
	*(short*) ((char*) &g_00f8f080[id] + 0x74) = *(short*) 0x5fe73c;
	f->ent = id;
	return id;
#else
	int i;
	int n;
	int v;
	int id;
	D2_CREATED_FIELD* f;

	i = 1;
	if (g_102d140[1].used != 0) {
		while (g_102d140[i].used != 0) {
			i++;
		}
		if (i > 0x7f) {
			ReportClientMessage(s_67d47c);
			return -1;
		}
	}
	f = &g_102d140[i];
	f->x = x;
	f->y = y;
	f->def = def;
	f->idx = i;
	f->w = ((D2_FIELD_RES_DEF*)d2_FileObjTable)[def].w;
	f->h = ((D2_FIELD_RES_DEF*)d2_FileObjTable)[def].h;
	f->f1c = 0;
	f->f12c = 0;
	f->max = 999;
	f->digits = 3;
	f->flags = flags | 0x100;
	f->used = 1;
	f->font = d2_FindResourceByName(s_67d474);
	d2_AddRefcount(def);
	if (flags & 2) {
		char buf[24];

		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		sprintf(buf, s_67d46c, f->digits);
		sprintf(buf + 8, buf, f->f140 * f->f12c);
	}
	if (flags & 0x80) {
		f->max = f->max > 0x19 ? f->max : 0x19;
	}
	id = d2_AllocateElement();
	(*&((D2_CONTROL_TL*)d2_Controls)[id].kind) = 0x41;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].x) = f->x;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].y) = f->y;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].width) = f->w;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].height) = f->h;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].value_008) = def;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].value_088) = i;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].mode) = 2;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_top) = 0;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_bottom) = d2_ScreenHeight;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_left) = 0;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_right) = g_1040494;
	(*(int*)&((D2_CONTROL_TL*)d2_Controls)[id].data) = (int) f;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].font) = d2_DefaultFont;
	f->ent = id;
	return id;
#endif
}
