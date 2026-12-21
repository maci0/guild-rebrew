#include <stdio.h>
extern char str_d2_OpenInputIcon_Too_many_inputs_on_screen[49];
extern char str_FONT[6];
extern char str_0_ii[7];

typedef struct {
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
} D2_INPUT_FIELD;
/* SIZE 0x160 */

typedef struct {
	int i[0x2f4 / 4];
} D2_FILE_ENT;
/* SIZE 0x2f4 */

#include "Develop/client_types.h"
extern UI_FIELD d2_UiFields[];
#include "Develop/Units/d2.v1/d2_gui.h"
extern char s_67d47c[];
extern char s_67d474[];
extern char s_67d46c[];

#include "Develop/Units/Error/error_message.h"
int d2_FindResourceByName(char* name);
int d2_MeasureTextWidth(char* s, int font);
#if defined(REBREW_GOLD)
int d2_CalcTextWidth(char* s, int font);
#endif

/* ADDRESS: GOLDTL 0x00467240 */
/* ADDRESS: GOLDDETL 0x0045ac80 */
/* ADDRESS: GOLD 0x0046a100 */
/* ADDRESS: GOLDDE 0x0046a110 */
int d2_OpenInputIcon(int x, int y, int w, int h, unsigned char flags)
{
#if defined(REBREW_GOLD)
	int input_field_slot;
	int decimal_digit_count;
	int remaining_max_value;
	int control_id;
	D2_INPUT_FIELD* input_field;
	char buf[24];

	input_field_slot = 1;
	while (((D2_INPUT_FIELD*) 0xfa6020)[input_field_slot].used != 0) {
		input_field_slot++;
	}
	if (input_field_slot > 0x7f) {
		ReportClientMessage(str_d2_OpenInputIcon_Too_many_inputs_on_screen);
		return -1;
	}
	input_field = &((D2_INPUT_FIELD*) 0xfa6020)[input_field_slot];
	input_field->idx = input_field_slot;
	input_field->x = x;
	input_field->y = y;
	input_field->w = w;
	input_field->h = h;
	input_field->max = 999;
	input_field->f1c = 0;
	input_field->f12c = 0;
	input_field->f140 = 1;
	input_field->f144 = 1;
	input_field->digits = 3;
	input_field->flags = flags;
	input_field->used = 1;
	input_field->font = d2_FindResourceByName(str_FONT);
	input_field->def = -1;
	input_field->f154 = 0;
	control_id = d2_AllocGuiElement();
	if (flags & 2) {
		remaining_max_value = input_field->max;
		for (decimal_digit_count = 0; decimal_digit_count < 10; decimal_digit_count++) {
			if (remaining_max_value <= 0) {
				break;
			}
			remaining_max_value /= 10;
		}
		input_field->digits = decimal_digit_count;
		sprintf(buf, str_0_ii, input_field->digits);
		sprintf(buf + 8, buf, input_field->f12c * input_field->f140);
		input_field->w = d2_CalcTextWidth(buf + 8, input_field->font);
	}
	if (flags & 1) {
		input_field->max = 0x20;
	}
	if (flags & 0x30) {
		*(int*) ((char*) &d2_Controls[control_id] + 0x68) = 1;
	}
	*(int*) ((char*) &d2_Controls[control_id] + 0x18) = 0x41;
	*(short*) ((char*) &d2_Controls[control_id] + 0x10) = input_field->x;
	*(short*) ((char*) &d2_Controls[control_id] + 0x12) = input_field->y;
	*(short*) ((char*) &d2_Controls[control_id] + 0x14) = input_field->w;
	*(short*) ((char*) &d2_Controls[control_id] + 0x16) = input_field->h;
	*(int*) ((char*) &d2_Controls[control_id] + 0x08) = 0;
	*(int*) ((char*) &d2_Controls[control_id] + 0x78) = input_field->idx;
	*(short*) ((char*) &d2_Controls[control_id] + 0x1c) = 2;
	*(short*) ((char*) &d2_Controls[control_id] + 0x22) = input_field->y;
	*(short*) ((char*) &d2_Controls[control_id] + 0x1e) = input_field->x;
	*(short*) ((char*) &d2_Controls[control_id] + 0x20) = (input_field->x + input_field->w);
	*(short*) ((char*) &d2_Controls[control_id] + 0x24) = (input_field->y + input_field->h);
	*(int*) ((char*) &d2_Controls[control_id] + 0x0c) = (int) input_field;
	input_field->ent = control_id;
	return control_id;
#else
	int input_field_slot;
	int decimal_digit_count;
	int remaining_max_value;
	int control_id;
	D2_INPUT_FIELD* input_field;
	char buf[24];

	input_field_slot = 1;
	if (((D2_INPUT_FIELD*) d2_UiFields)[1].used != 0) {
		while (((D2_INPUT_FIELD*) d2_UiFields)[input_field_slot].used != 0) {
			input_field_slot++;
		}
		if (input_field_slot > 0x7f) {
			ReportClientMessage(s_67d47c);
			return -1;
		}
	}
	input_field = &((D2_INPUT_FIELD*) d2_UiFields)[input_field_slot];
	input_field->idx = input_field_slot;
	input_field->x = x;
	input_field->y = y;
	input_field->w = w;
	input_field->h = h;
	input_field->max = 999;
	input_field->f1c = 0;
	input_field->f12c = 0;
	input_field->f140 = 1;
	input_field->f144 = 1;
	input_field->digits = 3;
	input_field->flags = flags;
	input_field->used = 1;
	input_field->font = d2_FindResourceByName(s_67d474);
	input_field->def = -1;
	input_field->f154 = 0;
	control_id = d2_AllocateElement();
	if (flags & 2) {
		remaining_max_value = input_field->max;
		for (decimal_digit_count = 0; decimal_digit_count < 10; decimal_digit_count++) {
			if (remaining_max_value <= 0) {
				break;
			}
			remaining_max_value /= 10;
		}
		input_field->digits = decimal_digit_count;
		sprintf(buf, s_67d46c, input_field->digits);
		sprintf(buf + 8, buf, input_field->f12c * input_field->f140);
		input_field->w = d2_MeasureTextWidth(buf + 8, input_field->font);
	}
	if (flags & 1) {
		input_field->max = 0x20;
	}
	if (flags & 0x30) {
		(*&((D2_CONTROL_TL*) d2_Controls)[control_id].value_078) = 1;
	}
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].kind) = 0x41;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].x) = input_field->x;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].y) = input_field->y;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].width) = input_field->w;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].height) = input_field->h;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].value_008) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].value_088) = input_field->idx;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].mode) = 2;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_top) = input_field->y;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_left) = input_field->x;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_right) = input_field->x + input_field->w;
	(*&((D2_CONTROL_TL*) d2_Controls)[control_id].clip_bottom) = input_field->y + input_field->h;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[control_id].data) = (int) input_field;
	input_field->ent = control_id;
	return control_id;
#endif
}
