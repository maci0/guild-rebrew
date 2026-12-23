/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern int d2_CameraPanModeX;
extern int d2_CameraPanModeY;
/* clang-format on */
extern char flt_525_0[];
/* Draws the four direction arrows of the camera pad: each mode is 1 or 2
 * depending on whether the camera vector already sits at its limit. */

extern char* d3_ActiveCamera;
extern float d3_ZeroVec4[4];
#ifndef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */
#endif
#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#if defined(REBREW_GOLD)
extern float d2_UiCenterScale;
#endif

/* clang-format on */
#endif

void d2_SetClipRect(int, int, int, int);
#if defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int, int, int, void*, int);
#else
int d2_DrawSpriteFromSet(int, int, int, int, int);
#endif

#if defined(REBREW_GOLD)
#define CAM(off) ((float*) (d3_ActiveCamera + (off)))
#define SAME(off) CompareVector3WithinTolerance(CAM(off), (float*) d3_ZeroVec4, 0.2f)
#define HALF_W (d2_ScreenHeight / 2)
#define HALF_H (d2_ViewportWidth / 2)

#if defined(REBREW_GOLD)
extern char* d3_ActiveCamera;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
#endif

/* ADDRESS: GOLD 0x004cf370 */
/* ADDRESS: GOLDDE 0x004cf370 */
void d2_DrawCameraPanArrows(void)
{
	void* rec;
	int a;
	int b;
	int c;
	int d;
	int mode;

	a = 0;
	b = 0;
	c = 0;
	d = 0;
	rec = d2_GetResourceData(0x52c);
	mode = d2_CameraPanModeX;
	if (mode == -1) {
		a = 1;
		if (!SAME(0xfc)) {
			a = 2;
		}
	}
	else if (mode == 1) {
		b = 1;
		if (!SAME(0xe4)) {
			b = 2;
		}
	}
	else if (mode == 0) {
		if (!SAME(0xe4)) {
			b = 1;
		}
		if (!SAME(0xfc)) {
			a = 1;
		}
	}
	mode = d2_CameraPanModeY;
	if (mode == -1) {
		c = 1;
		if (!SAME(0xb4)) {
			c = 2;
		}
	}
	else if (mode == 1) {
		d = 1;
		if (!SAME(0xcc)) {
			d = 2;
		}
	}
	else if (mode == 0) {
		if (!SAME(0xb4)) {
			c = 1;
		}
		if (!SAME(0xcc)) {
			d = 1;
		}
	}
	d2_SetClipRect(0, 0, ((int*) d2_ScreenSurface)[1], ((int*) d2_ScreenSurface)[2]);
	if (c == 2) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 525.0f - 30.0f), d2_ScreenSurface, rec, 0);
	}
	else if (c == 1) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 525.0f - 30.0f), d2_ScreenSurface, rec, c);
	}
	if (b == 2) {
		d2_DrawSpriteFromSet(8, HALF_W + 0x14, d2_ScreenSurface, rec, b);
	}
	else if (b == 1) {
		d2_DrawSpriteFromSet(8, HALF_W + 0x14, d2_ScreenSurface, rec, 3);
	}
	if (a == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, HALF_W + 0x14, d2_ScreenSurface, rec, 4);
	}
	else if (a == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, HALF_W + 0x14, d2_ScreenSurface, rec, 5);
	}
	if (d == 2) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, rec, 6);
	}
	else if (d == 1) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, rec, 7);
	}
}
#else
/* ADDRESS: GOLDTL 0x004d03e0 */
/* ADDRESS: GOLDDETL 0x004bd6d0 */
void d2_DrawCameraPanArrows(void)
{
	int res;
	int left;
	int right;
	int up;
	int down;

	right = 0;
	left = 0;
	up = 0;
	down = 0;
	res = (int) d2_GetResourceData(0x52c);
	if (d3_CameraHorizontalIndex == -1) {
		right = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), d3_ZeroVec4, 0.2f) == 0) {
			right = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 1) {
		left = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), d3_ZeroVec4, 0.2f) == 0) {
			left = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 0) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), d3_ZeroVec4, 0.2f) == 0) {
			left = 1;
		}
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), d3_ZeroVec4, 0.2f) == 0) {
			right = 1;
		}
	}
	if (d3_CameraVerticalStep == -1) {
		up = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), d3_ZeroVec4, 0.2f) == 0) {
			up = 2;
		}
	}
	else if (d3_CameraVerticalStep == 1) {
		down = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), d3_ZeroVec4, 0.2f) == 0) {
			down = 2;
		}
	}
	else if (d3_CameraVerticalStep == 0) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), d3_ZeroVec4, 0.2f) == 0) {
			up = 1;
		}
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), d3_ZeroVec4, 0.2f) == 0) {
			down = 1;
		}
	}
	d2_SetClipRect(0, 0, *(int*) (d2_ScreenSurface + 4), *(int*) (d2_ScreenSurface + 8));
	if (up == 2) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth / 2 - 0x14,
			(*(float*) &flt_525_0 * d2_UiScale - 30.0f),
			d2_ScreenSurface,
			res,
			0
		);
	}
	else if (up == 1) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth / 2 - 0x14,
			(*(float*) &flt_525_0 * d2_UiScale - 30.0f),
			d2_ScreenSurface,
			res,
			1
		);
	}
	if (left == 2) {
		d2_DrawSpriteFromSet(8, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 2);
	}
	else if (left == 1) {
		d2_DrawSpriteFromSet(8, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 3);
	}
	if (right == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 4);
	}
	else if (right == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 5);
	}
	if (down == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth / 2 - 0x14, (d2_UiScale * 75.0f), d2_ScreenSurface, res, 6);
	}
	else if (down == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth / 2 - 0x14, (d2_UiScale * 75.0f), d2_ScreenSurface, res, 7);
	}
}
#endif
