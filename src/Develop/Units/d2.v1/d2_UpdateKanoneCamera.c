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
	int drow;
	int dcol;
	int v;
	int h;

	v = 0;
	h = 0;
	if (*(int*) (o + 0x7c) != 0) {
		return;
	}
	if (d2_KanoneShiftSpeedKey != 0) {
		*(float*) (o + 0x20) = dt * flt_0_8 + *(float*) (o + 0x20);
	}
	else {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) - dt * 1.6f;
	}
	if (*(float*) (o + 0x20) <= flt_1_0 && *(float*) (o + 0x20) <= 0.0f) {
		*(float*) (o + 0x20) = 0.0f;
	}
	else {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) > flt_1_0 ? flt_1_0 : *(float*) (o + 0x20);
	}
	if (io_LeftButtonHeld != 0) {
		if (io_ActiveCursorY >= 0x50 && (int) io_ActiveCursorY <= d2_ScreenHeight - 0x50) {
			if (*(int*) (o + 0x88) == 0) {
				*(int*) (o + 0x80) = io_ActiveCursorX;
				*(int*) (o + 0x84) = io_ActiveCursorY;
				*(int*) (o + 0x88) = 1;
				*(float*) (o + 0x60) = 0;
				*(float*) (o + 0x5c) = 0;
				*(float*) (o + 0x58) = 0;
				*(float*) (o + 0x54) = 0;
				goto tail;
			}
			if (*(int*) (o + 0x88) == 1) {
				drow = (int) io_ActiveCursorX - *(int*) (o + 0x80);
				*(int*) (o + 0x80) = io_ActiveCursorX;
				dcol = (int) io_ActiveCursorY - *(int*) (o + 0x84);
				*(int*) (o + 0x84) = io_ActiveCursorY;
				*(float*) (o + 0x10) = *(float*) (o + 0x10) - (float) dcol * flt_inv_120_0;
				*(float*) (o + 0x14) = *(float*) (o + 0x14) - (float) drow * flt_inv_90_0;
				goto tail;
			}
		}
		else {
			*(int*) (o + 0x88) = 0;
			goto tail;
		}
	}
	else if (*(int*) (o + 0x88) == 1) {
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
	if (*(float*) (o + 0x54) != 0.0f) {
		if (h == 0) {
			if (*(float*) (o + 0x54) < 0.0f) {
				*(float*) (o + 0x54) = dt * flt_0_8 + *(float*) (o + 0x54);
				*(float*) (o + 0x54) = *(float*) (o + 0x54) < 0.0f ? *(float*) (o + 0x54) : 0.0f;
			}
			else {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * flt_0_8;
				*(float*) (o + 0x54) = *(float*) (o + 0x54) > 0.0f ? *(float*) (o + 0x54) : 0.0f;
			}
			*(float*) (o + 0x5c) = dt * *(float*) (o + 0x54) * 1.5f;
			goto no_track_v;
		}
	}
	if (h != 0) {
		if (h > 0) {
			if (*(float*) (o + 0x54) > 0.0f) {
				*(float*) (o + 0x54) = dt * flt_0_25 + *(float*) (o + 0x54);
			}
			else {
				*(float*) (o + 0x54) = dt * flt_0_8 + *(float*) (o + 0x54);
			}
			*(float*) (o + 0x54) = MIN(*(float*) (o + 0x54), flt_1_0);
		}
		else {
			if (*(float*) (o + 0x54) >= 0.0f) {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * flt_0_8;
			}
			else {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * flt_0_25;
			}
			*(float*) (o + 0x54) = *(float*) (o + 0x54) > (-1.0f) ? *(float*) (o + 0x54) : (-1.0f);
		}
		*(float*) (o + 0x5c) = dt * *(float*) (o + 0x54) * 1.5f;
	}

no_track_v:
	if (*(float*) (o + 0x58) != 0.0f) {
		if (v == 0) {
			if (*(float*) (o + 0x58) < 0.0f) {
				*(float*) (o + 0x58) = dt * flt_0_8 + *(float*) (o + 0x58);
				*(float*) (o + 0x58) = *(float*) (o + 0x58) < 0.0f ? *(float*) (o + 0x58) : 0.0f;
			}
			else {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * flt_0_8;
				*(float*) (o + 0x58) = *(float*) (o + 0x58) > 0.0f ? *(float*) (o + 0x58) : 0.0f;
			}
			*(float*) (o + 0x60) = (dt * *(float*) (o + 0x58)) * flt_0_8;
			goto done_track;
		}
	}
	if (v != 0) {
		if (v > 0) {
			if (*(float*) (o + 0x58) > 0.0f) {
				*(float*) (o + 0x58) = dt * flt_0_25 + *(float*) (o + 0x58);
			}
			else {
				*(float*) (o + 0x58) = dt * flt_0_8 + *(float*) (o + 0x58);
			}
			*(float*) (o + 0x58) = MIN(*(float*) (o + 0x58), flt_1_0);
		}
		else {
			if (*(float*) (o + 0x58) >= 0.0f) {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * flt_0_8;
			}
			else {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * flt_0_25;
			}
			*(float*) (o + 0x58) = *(float*) (o + 0x58) > (-1.0f) ? *(float*) (o + 0x58) : (-1.0f);
		}
		*(float*) (o + 0x60) = (dt * *(float*) (o + 0x58)) * flt_0_8;
	}

done_track:
	*(float*) (o + 0x10) = *(float*) (o + 0x60) + *(float*) (o + 0x10);
	*(float*) (o + 0x14) = *(float*) (o + 0x5c) + *(float*) (o + 0x14);

tail:
	if (*(float*) (o + 0x10) < flt_neg_twelfth_pi || *(float*) (o + 0x10) > flt_quarter_pi) {
		*(float*) (o + 0x10) = MIN(MAX(*(float*) (o + 0x10), flt_neg_twelfth_pi), flt_quarter_pi);
		*(float*) (o + 0x58) = 0;
	}
	*(float*) (o + 0x14) = fmod(*(float*) (o + 0x14), dbl_two_pi);
}
