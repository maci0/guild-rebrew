/* clang-format off */
extern float flt_1_0;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
/* clang-format on */

extern char d2_KanoneShiftSpeedKey;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

extern float flt_quarter_pi;
extern float flt_neg_twelfth_pi;
extern float flt_inv_90_0;
extern float flt_inv_120_0;
extern double dbl_two_pi;

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x005875c0 */
/* ADDRESS: GOLDDETL 0x0056d280 */
/* ADDRESS: GOLDDE 0x0057ec40 */
void d2_UpdateKanoneCamera(char* o, float dt)
{
	int drow;
	int dcol;
	int v;
	int h;
	float pitch;

	v = 0;
	h = 0;
	if (*(int*) (o + 0x7c) != 0) {
		return;
	}
	if (d2_KanoneShiftSpeedKey != 0) {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) + dt * 0.8f;
	}
	else {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) - dt * 1.6f;
	}
	*(float*) (o + 0x20) = (*(float*) (o + 0x20) > 1.0f ? 1.0f : *(float*) (o + 0x20)) > 0.0f
							   ? (*(float*) (o + 0x20) > 1.0f ? 1.0f : *(float*) (o + 0x20))
							   : 0.0f;
	if (io_LeftButtonHeld != 0) {
		if (io_ActiveCursorY < 0x50) {
			goto reset_drag;
		}
		if (io_ActiveCursorY > d2_ScreenHeight - 0x50) {
		reset_drag:
			*(int*) (o + 0x88) = 0;
			goto tail;
		}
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
	}
	else if (*(int*) (o + 0x88) == 1) {
		*(int*) (o + 0x88) = 0;
		goto tail;
	}
	if (*(int*) (o + 0x88) == 1) {
		drow = io_ActiveCursorX - *(int*) (o + 0x80);
		dcol = io_ActiveCursorY - *(int*) (o + 0x84);
		*(int*) (o + 0x80) = io_ActiveCursorX;
		pitch = *(float*) (o + 0x10) - (float) dcol * flt_inv_120_0;
		*(int*) (o + 0x84) = io_ActiveCursorY;
		*(float*) (o + 0x10) = pitch;
		*(float*) (o + 0x14) = *(float*) (o + 0x14) - (float) drow * flt_inv_90_0;
		goto tail;
	}

	if (io_UpKeyDown != 0 || io_ActiveCursorY <= 5) {
		v = 1;
	}
	if (io_DownKeyDown != 0 || io_ActiveCursorY >= d2_ScreenHeight - 5) {
		v--;
	}
	if (io_LeftKeyDown != 0 || io_ActiveCursorX <= 5) {
		h = 1;
	}
	if (io_RightKeyDown != 0 || io_ActiveCursorX >= d2_ViewportWidth - 10) {
		h--;
	}
	if (*(float*) (o + 0x54) != 0.0f) {
		if (h == 0) {
			if (*(float*) (o + 0x54) < 0.0f) {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) + dt * 0.8f;
				*(float*) (o + 0x54) = *(float*) (o + 0x54) < 0.0f ? *(float*) (o + 0x54) : 0.0f;
			}
			else {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * 0.8f;
				*(float*) (o + 0x54) = *(float*) (o + 0x54) > 0.0f ? *(float*) (o + 0x54) : 0.0f;
			}
			goto h_set;
		}
	}
	else if (h == 0) {
		goto h_end;
	}
	if (h > 0) {
		if (*(float*) (o + 0x54) < 0.0f) {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) + dt * 0.8f;
		}
		else {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) + dt * 0.25f;
		}
		*(float*) (o + 0x54) = MIN(*(float*) (o + 0x54), flt_1_0);
	}
	else {
		if (*(float*) (o + 0x54) > 0.0f) {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * 0.8f;
		}
		else {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * 0.25f;
		}
		*(float*) (o + 0x54) = *(float*) (o + 0x54) > flt_neg_1_0 ? *(float*) (o + 0x54) : flt_neg_1_0;
	}
h_set:
	*(float*) (o + 0x5c) = dt * *(float*) (o + 0x54) * 1.5f;
h_end:
	if (*(float*) (o + 0x58) != 0.0f) {
		if (v == 0) {
			if (*(float*) (o + 0x58) < 0.0f) {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) + dt * 0.8f;
				*(float*) (o + 0x58) = *(float*) (o + 0x58) < 0.0f ? *(float*) (o + 0x58) : 0.0f;
			}
			else {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * 0.8f;
				*(float*) (o + 0x58) = *(float*) (o + 0x58) > 0.0f ? *(float*) (o + 0x58) : 0.0f;
			}
			goto v_set;
		}
	}
	else if (v == 0) {
		goto v_end;
	}
	if (v > 0) {
		if (*(float*) (o + 0x58) < 0.0f) {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) + dt * 0.8f;
		}
		else {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) + dt * 0.25f;
		}
		*(float*) (o + 0x58) = MIN(*(float*) (o + 0x58), flt_1_0);
	}
	else {
		if (*(float*) (o + 0x58) > 0.0f) {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * 0.8f;
		}
		else {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * 0.25f;
		}
		*(float*) (o + 0x58) = *(float*) (o + 0x58) > flt_neg_1_0 ? *(float*) (o + 0x58) : flt_neg_1_0;
	}
v_set:
	*(float*) (o + 0x60) = dt * *(float*) (o + 0x58) * 0.8f;
v_end:
	*(float*) (o + 0x10) = *(float*) (o + 0x60) + *(float*) (o + 0x10);
	*(float*) (o + 0x14) = *(float*) (o + 0x5c) + *(float*) (o + 0x14);

tail:
	if (*(float*) (o + 0x10) < flt_neg_twelfth_pi || *(float*) (o + 0x10) > flt_quarter_pi) {
		*(float*) (o + 0x10) = MIN(MAX(*(float*) (o + 0x10), flt_neg_twelfth_pi), flt_quarter_pi);
		*(float*) (o + 0x58) = 0;
	}
	*(float*) (o + 0x14) = fmod(*(float*) (o + 0x14), dbl_two_pi);
}
