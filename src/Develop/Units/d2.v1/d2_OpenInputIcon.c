#include <stdio.h>
extern char str_d2_OpenInputIcon_Too_many_inputs_on_screen[49];
extern char str_FONT[6];
extern char str_0_ii[7];

typedef struct
{
	int idx;
	int x;
	int y;
	int pad0c;
	int w;
	int h;
	int max;
	int f1c;
	int pad20;
	unsigned char digits;
	char pad25[3];
	int flags;
	char pad2c[0x12c - 0x2c];
	int f12c;
	int used;
	int ent;
	int font;
	int def;
	int f140;
	int f144;
	char pad148[0x154 - 0x148];
	int f154;
	char pad158[0x160 - 0x158];
} fcn_00467240_Fld;
// SIZE 0x160

typedef struct
{
	int i[0x2f4 / 4];
} fcn_00467240_Ent;
// SIZE 0x2f4

#include "Develop/client_types.h"
extern UI_FIELD g_102d140[];
#include "Develop/Units/d2.v1/d2_gui.h"
extern char s_67d47c[];
extern char s_67d474[];
extern char s_67d46c[];

#include "Develop/Units/Error/error_message.h"
int __cdecl d2_FindResourceByName(char* name);
int __cdecl d2_AllocateElement(void);
int __cdecl d2_MeasureTextWidth(char* s, int font);
#if defined(REBREW_GOLD)
int __cdecl d2_AllocGuiElement(void);
int __cdecl d2_CalcTextWidth(char* s, int font);
#endif

/* ADDRESS: GOLDTL 0x00467240 */
/* ADDRESS: GOLDDE 0x0045ac80 */
/* ADDRESS: GOLD 0x0046a100 */
int __cdecl d2_OpenInputIcon(int x, int y, int w, int h, unsigned char flags)
{
#if defined(REBREW_GOLD)
	int i;
	int n;
	int v;
	int id;
	fcn_00467240_Fld* f;
	char buf[24];

	i = 1;
	if (((fcn_00467240_Fld*) 0xfa6020)[1].used != 0) {
		while (((fcn_00467240_Fld*) 0xfa6020)[i].used != 0) {
			i++;
		}
		if (i > 0x7f) {
			ReportClientMessage(str_d2_OpenInputIcon_Too_many_inputs_on_screen);
			return -1;
		}
	}
	f = &((fcn_00467240_Fld*) 0xfa6020)[i];
	f->idx = i;
	f->x = x;
	f->y = y;
	f->w = w;
	f->h = h;
	f->max = 999;
	f->f1c = 0;
	f->f12c = 0;
	f->f140 = 1;
	f->f144 = 1;
	f->digits = 3;
	f->flags = flags;
	f->used = 1;
	f->font = d2_FindResourceByName(str_FONT);
	f->def = -1;
	f->f154 = 0;
	id = d2_AllocGuiElement();
	if (flags & 2) {
		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		sprintf(buf, str_0_ii, f->digits);
		sprintf(buf + 8, buf, f->f12c * f->f140);
		f->w = d2_CalcTextWidth(buf + 8, f->font);
	}
	if (flags & 1) {
		f->max = 0x20;
	}
	if (flags & 0x30) {
		*(int*) ((char*) &g_00f8f080[id] + 0x68) = 1;
	}
	*(int*) ((char*) &g_00f8f080[id] + 0x18) = 0x41;
	*(short*) ((char*) &g_00f8f080[id] + 0x10) = f->x;
	*(short*) ((char*) &g_00f8f080[id] + 0x12) = f->y;
	*(short*) ((char*) &g_00f8f080[id] + 0x14) = f->w;
	*(short*) ((char*) &g_00f8f080[id] + 0x16) = f->h;
	*(int*) ((char*) &g_00f8f080[id] + 0x08) = 0;
	*(int*) ((char*) &g_00f8f080[id] + 0x78) = f->idx;
	*(short*) ((char*) &g_00f8f080[id] + 0x1c) = 2;
	*(short*) ((char*) &g_00f8f080[id] + 0x22) = f->y;
	*(short*) ((char*) &g_00f8f080[id] + 0x1e) = f->x;
	*(short*) ((char*) &g_00f8f080[id] + 0x20) = (f->x + f->w);
	*(short*) ((char*) &g_00f8f080[id] + 0x24) = (f->y + f->h);
	*(int*) ((char*) &g_00f8f080[id] + 0x0c) = (int) f;
	f->ent = id;
	return id;
#else
	int i;
	int n;
	int v;
	int id;
	fcn_00467240_Fld* f;
	char buf[24];

	i = 1;
	if (((fcn_00467240_Fld*)g_102d140)[1].used != 0) {
		while (((fcn_00467240_Fld*)g_102d140)[i].used != 0) {
			i++;
		}
		if (i > 0x7f) {
			ReportClientMessage(s_67d47c);
			return -1;
		}
	}
	f = &((fcn_00467240_Fld*)g_102d140)[i];
	f->idx = i;
	f->x = x;
	f->y = y;
	f->w = w;
	f->h = h;
	f->max = 999;
	f->f1c = 0;
	f->f12c = 0;
	f->f140 = 1;
	f->f144 = 1;
	f->digits = 3;
	f->flags = flags;
	f->used = 1;
	f->font = d2_FindResourceByName(s_67d474);
	f->def = -1;
	f->f154 = 0;
	id = d2_AllocateElement();
	if (flags & 2) {
		v = f->max;
		for (n = 0; n < 10; n++) {
			if (v <= 0) {
				break;
			}
			v /= 10;
		}
		f->digits = n;
		sprintf(buf, s_67d46c, f->digits);
		sprintf(buf + 8, buf, f->f12c * f->f140);
		f->w = d2_MeasureTextWidth(buf + 8, f->font);
	}
	if (flags & 1) {
		f->max = 0x20;
	}
	if (flags & 0x30) {
		(*&((D2_CONTROL_TL*)d2_Controls)[id].value_078) = 1;
	}
	(*&((D2_CONTROL_TL*)d2_Controls)[id].kind) = 0x41;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].x) = f->x;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].y) = f->y;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].width) = f->w;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].height) = f->h;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].value_008) = 0;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].value_088) = f->idx;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].mode) = 2;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_top) = f->y;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_left) = f->x;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_right) = f->x + f->w;
	(*&((D2_CONTROL_TL*)d2_Controls)[id].clip_bottom) = f->y + f->h;
	(*(int*)&((D2_CONTROL_TL*)d2_Controls)[id].data) = (int) f;
	f->ent = id;
	return id;
#endif
}
