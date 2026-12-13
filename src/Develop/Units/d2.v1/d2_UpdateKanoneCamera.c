#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>

extern char d2_KanoneShiftSpeedKey;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

extern float flt_1_0;
extern float flt_0_0;
extern float flt_0_8;

extern float flt_quarter_pi;
extern float flt_neg_twelfth_pi;
extern float flt_inv_90_0;
extern float flt_inv_120_0;
extern double dbl_two_pi;

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x005875c0 */
/* ADDRESS: GOLDDE 0x0056d280 */
void d2_UpdateKanoneCamera(char* o, float dt)
{
	extern float flt_1_6;
	extern float flt_1_5;
	extern float flt_neg_1_0;
	int dcol;
	int drow;
	int v;
	int h;
	float f;

	v = 0;
	h = 0;
	if (*(int*) (o + 0x7c) != 0) {
		return;
	}
	if (d2_KanoneShiftSpeedKey != 0) {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) + flt_0_8 * dt;
	}
	else {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) - flt_1_6 * dt;
	}
	if (*(float*) (o + 0x20) > flt_1_0 || *(float*) (o + 0x20) < 0.0f) {
		*(float*) (o + 0x20) = MAX(MIN(*(float*) (o + 0x20), flt_1_0), 0.0f);
	}
	if (io_LeftButtonHeld != 0) {
		if (io_ActiveCursorY < 0x50 || (int) io_ActiveCursorY > d2_ScreenHeight - 0x50) {
			*(int*) (o + 0x88) = 0;
			goto tail;
		}
		if (*(int*) (o + 0x88) == 0) {
			*(int*) (o + 0x80) = (int) io_ActiveCursorX;
			*(int*) (o + 0x84) = (int) io_ActiveCursorY;
			*(int*) (o + 0x88) = 1;
			*(float*) (o + 0x60) = 0;
			*(float*) (o + 0x5c) = 0;
			*(float*) (o + 0x58) = 0;
			*(float*) (o + 0x54) = 0;
			goto tail;
		}
		else if (*(int*) (o + 0x88) == 1) {
			drow = (int) io_ActiveCursorX - *(int*) (o + 0x80);
			*(int*) (o + 0x80) = (int) io_ActiveCursorX;
			dcol = (int) io_ActiveCursorY - *(int*) (o + 0x84);
			*(int*) (o + 0x84) = (int) io_ActiveCursorY;
			*(float*) (o + 0x10) = *(float*) (o + 0x10) - (float) dcol * flt_inv_120_0;
			*(float*) (o + 0x14) = *(float*) (o + 0x14) - (float) drow * flt_inv_90_0;
			goto tail;
		}
		else {
			goto no_track;
		}
	}
	if (*(int*) (o + 0x88) == 1) {
		*(int*) (o + 0x88) = 0;
		goto tail;
	}

no_track:
	if (io_UpKeyDown != 0 || io_ActiveCursorY <= 5) {
		v = 1;
	}
	if (io_DownKeyDown != 0 || (int) io_ActiveCursorY >= d2_ScreenHeight - 5) {
		v--;
	}
	if (io_LeftKeyDown != 0 || io_ActiveCursorX <= 5) {
		h = 1;
	}
	if (io_RightKeyDown != 0 || (int) io_ActiveCursorX >= d2_ViewportWidth - 10) {
		h--;
	}
	if (*(float*) (o + 0x54) != 0.0f && h == 0) {
		if (*(float*) (o + 0x54) < 0.0f) {
			f = flt_0_8 * dt + *(float*) (o + 0x54);
			*(float*) (o + 0x54) = f < 0.0f ? f : 0.0f;
		}
		else {
			f = *(float*) (o + 0x54) - flt_0_8 * dt;
			*(float*) (o + 0x54) = f > 0.0f ? f : 0.0f;
		}
	}
	else if (h == 0) {
		goto skip_h;
	}
	else if (h > 0) {
		if (*(float*) (o + 0x54) < 0.0f) {
			*(float*) (o + 0x54) = flt_0_8 * dt + *(float*) (o + 0x54);
		}
		else {
			*(float*) (o + 0x54) = flt_0_25 * dt + *(float*) (o + 0x54);
		}
		*(float*) (o + 0x54) = MIN(*(float*) (o + 0x54), flt_1_0);
	}
	else {
		if (*(float*) (o + 0x54) > 0.0f) {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) - flt_0_8 * dt;
		}
		else {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) - flt_0_25 * dt;
		}
		*(float*) (o + 0x54) = *(float*) (o + 0x54) > flt_neg_1_0 ? *(float*) (o + 0x54) : flt_neg_1_0;
	}
	*(float*) (o + 0x5c) = flt_1_5 * *(float*) (o + 0x54) * dt;
skip_h:
	if (*(float*) (o + 0x58) != 0.0f && v == 0) {
		if (*(float*) (o + 0x58) < 0.0f) {
			f = flt_0_8 * dt + *(float*) (o + 0x58);
			*(float*) (o + 0x58) = f < 0.0f ? f : 0.0f;
		}
		else {
			f = *(float*) (o + 0x58) - flt_0_8 * dt;
			*(float*) (o + 0x58) = f > 0.0f ? f : 0.0f;
		}
	}
	else if (v == 0) {
		goto skip_v;
	}
	else if (v > 0) {
		if (*(float*) (o + 0x58) < 0.0f) {
			*(float*) (o + 0x58) = flt_0_8 * dt + *(float*) (o + 0x58);
		}
		else {
			*(float*) (o + 0x58) = flt_0_25 * dt + *(float*) (o + 0x58);
		}
		*(float*) (o + 0x58) = MIN(*(float*) (o + 0x58), flt_1_0);
	}
	else {
		if (*(float*) (o + 0x58) > 0.0f) {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) - flt_0_8 * dt;
		}
		else {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) - flt_0_25 * dt;
		}
		*(float*) (o + 0x58) = *(float*) (o + 0x58) > flt_neg_1_0 ? *(float*) (o + 0x58) : flt_neg_1_0;
	}
	*(float*) (o + 0x60) = flt_0_8 * *(float*) (o + 0x58) * dt;
skip_v:
	*(float*) (o + 0x10) = *(float*) (o + 0x60) + *(float*) (o + 0x10);
	*(float*) (o + 0x14) = *(float*) (o + 0x5c) + *(float*) (o + 0x14);

tail:
	if (*(float*) (o + 0x10) < flt_neg_twelfth_pi || *(float*) (o + 0x10) > flt_quarter_pi) {
		*(float*) (o + 0x10) = MIN(MAX(*(float*) (o + 0x10), flt_neg_twelfth_pi), flt_quarter_pi);
		*(float*) (o + 0x58) = 0;
	}
	*(float*) (o + 0x14) = fmod(*(float*) (o + 0x14), dbl_two_pi);
}
