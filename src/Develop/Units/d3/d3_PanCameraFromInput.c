#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
extern const float d3_UnitAxisVectors[3];
extern unsigned short d2_CursorStateId;
extern short io_ActiveCursorX;
extern int d2_InteriorBuilding;
extern int d2_VisitedBuilding;
extern volatile int gm_GameTicks;
extern int io_MouseLeftBound;
extern int d3_ActiveScene;
extern char io_DownKeyDown;
extern char io_RightKeyDown;
extern char io_LeftKeyDown;
extern char io_UpKeyDown;
#include <math.h>

#if defined(REBREW_GOLD)
void d3_TransposeMatrix4x4(int* src, int* dst);
#define TRANSPOSE_MATRIX(out, in) d3_TransposeMatrix4x4((int*) (in), (int*) (out))
#else
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
#define TRANSPOSE_MATRIX D3DXMatrixTranspose
#endif
void d3_SetNodePosition(char* p, int* v);

extern int d3_CameraPanLastTick;
extern float d3_CameraPanVelY;
extern float d3_CameraPanVelX;
extern float flt_1_0;
extern float g_773e24[3];
extern float g_774748;
extern float g_773df4;
#if defined(REBREW_GOLD)
#define PAN_6A2570 ((int) &d3_CameraPanSpeedScale)
#define PAN_773E24 0x6f1c74
#define PAN_773E28 0x6f1c78
#define PAN_773E2C 0x6f1c7c
#define PAN_774748 0x6f238c
#define PAN_773DF4 0x6f1c44
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x514440: 0x514aba, 0x514d40..0x514d69 */
#define PAN_6A2570 ((int) &d3_CameraPanSpeedScale)
#define PAN_773E24 0x71d144
#define PAN_773E28 0x71d148
#define PAN_773E2C 0x71d14c
#define PAN_774748 0x71d864
#define PAN_773DF4 0x71d114
#else
#define PAN_6A2570 ((int) &d3_CameraPanSpeedScale)
#define PAN_773E24 0x773e24
#define PAN_773E28 0x773e28
#define PAN_773E2C 0x773e2c
#define PAN_774748 0x774748
#define PAN_773DF4 0x773df4
#endif
/* ADDRESS: GOLDTL 0x0052b720 */
/* ADDRESS: GOLDDETL 0x00514440 */
/* ADDRESS: GOLD 0x005263e0 */
/* ADDRESS: GOLDDE 0x005263a0 */
int d3_PanCameraFromInput(void)
{
	unsigned short mode;
	short pos;
	int ret;
	int skipx;
	int skipy;
	float f;
	float step;
	float v[4];
	float q[4];
	float d[4];
	float mat[16];

	mode = d2_CursorStateId;
	skipx = 0;
	skipy = 0;
	ret = 0;
	if (mode >= 1 && mode <= 8) {
		d2_CursorStateId = 0;
	}
	if (d3_ActiveCameraAnimation != 0 || d3_CameraAnimating != 0) {
		return 0;
	}
	if (d3_CameraPanLastTick != 0) {
		f = (double) (unsigned int) (gm_GameTicks - d3_CameraPanLastTick) * 0.4;
	}
	else {
		f = 1.0f;
	}
	f = (f < 4.0) ? f : 4.0;
	pos = io_ActiveCursorX;
	d3_CameraPanLastTick = gm_GameTicks;
	step = 5.0 * f;
	if ((io_ActiveCursorY == d2_MouseTopBoundary && pos < io_MouseLeftBound + 0x40) ||
		(io_ActiveCursorY < d2_MouseTopBoundary + 0x40 && pos == io_MouseLeftBound)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = 10.0f;
		}
		if (d3_CameraPanVelY < 50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY + step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = -10.0f;
		}
		if (d3_CameraPanVelX > -50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
		}
		d2_CursorStateId = 5;
		goto done;
	}
	if ((io_ActiveCursorY == d2_MouseTopBoundary && pos > d2_MouseRightBoundary - 0x40) ||
		(io_ActiveCursorY < d2_MouseTopBoundary + 0x40 && pos == d2_MouseRightBoundary)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = 10.0f;
		}
		if (d3_CameraPanVelY < 50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY + step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = 10.0f;
		}
		if (d3_CameraPanVelX < 50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX + step;
		}
		d2_CursorStateId = 6;
		goto done;
	}
	if ((io_ActiveCursorY == d2_MouseBottomBoundary && pos > d2_MouseRightBoundary - 0x40) ||
		(io_ActiveCursorY > d2_MouseBottomBoundary - 0x40 && pos == d2_MouseRightBoundary)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = -10.0f;
		}
		if (d3_CameraPanVelY > -50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY - step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = 10.0f;
		}
		if (d3_CameraPanVelX < 50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX + step;
		}
		d2_CursorStateId = 8;
		goto done;
	}
	if ((io_ActiveCursorY == d2_MouseBottomBoundary && pos < io_MouseLeftBound + 0x40) ||
		(io_ActiveCursorY > d2_MouseBottomBoundary - 0x40 && pos == io_MouseLeftBound)) {
		if (d3_CameraPanVelY == 0.0f) {
			d3_CameraPanVelY = -10.0f;
		}
		if (d3_CameraPanVelY > -50.0) {
			d3_CameraPanVelY = d3_CameraPanVelY - step;
		}
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = -10.0f;
		}
		if (d3_CameraPanVelX > -50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
		}
		d2_CursorStateId = 7;
		goto done;
	}
	if (pos != io_MouseLeftBound && !io_LeftKeyDown) {
		if (pos != d2_MouseRightBoundary && !io_RightKeyDown) {
			if (io_ActiveCursorY != d2_MouseBottomBoundary && !io_DownKeyDown) {
				if (io_ActiveCursorY == d2_MouseTopBoundary || io_UpKeyDown) {
					if (d3_CameraPanVelY == 0.0f) {
						d3_CameraPanVelY = 10.0f;
					}
					if (d3_CameraPanVelY < 50.0) {
						d3_CameraPanVelY = d3_CameraPanVelY + step;
					}
					skipx = 1;
					d2_CursorStateId = 2;
				}
			}
			else {
				if (d3_CameraPanVelY == 0.0f) {
					d3_CameraPanVelY = -10.0f;
				}
				if (d3_CameraPanVelY > -50.0) {
					d3_CameraPanVelY = d3_CameraPanVelY - step;
				}
				skipx = 1;
				d2_CursorStateId = 1;
			}
		}
		else {
			if (d3_CameraPanVelX == 0.0f) {
				d3_CameraPanVelX = 10.0f;
			}
			if (d3_CameraPanVelX < 50.0) {
				d3_CameraPanVelX = d3_CameraPanVelX + step;
			}
			d2_CursorStateId = 3;
			skipy = 1;
		}
	}
	else {
		if (d3_CameraPanVelX == 0.0f) {
			d3_CameraPanVelX = -10.0f;
		}
		if (d3_CameraPanVelX > -50.0) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
		}
		d2_CursorStateId = 4;
		skipy = 1;
	}
	if (!skipy) {
		if (d3_CameraPanVelX > 0.0f) {
			d3_CameraPanVelX = d3_CameraPanVelX - step;
			if (d3_CameraPanVelX < 0.0f) {
				d3_CameraPanVelX = 0.0f;
			}
		}
		else if (d3_CameraPanVelX < 0.0f) {
			d3_CameraPanVelX = d3_CameraPanVelX + step;
			if (d3_CameraPanVelX > 0.0f) {
				d3_CameraPanVelX = 0.0f;
			}
		}
	}
	if (!skipx) {
		if (d3_CameraPanVelY > 0.0f) {
			d3_CameraPanVelY = d3_CameraPanVelY - step;
			if (d3_CameraPanVelY < 0.0f) {
				d3_CameraPanVelY = 0.0f;
			}
		}
		else if (d3_CameraPanVelY < 0.0f) {
			d3_CameraPanVelY = d3_CameraPanVelY + step;
			if (d3_CameraPanVelY > 0.0f) {
				d3_CameraPanVelY = 0.0f;
			}
		}
	}
done:
	if (d3_ActiveCamera == 0) {
		goto end;
	}
	if (d3_CameraPanVelX == 0.0f && d3_CameraPanVelY == 0.0f) {
		goto end;
	}
	if (d2_InteriorBuilding != 0) {
		f = f * 0.5;
	}
	else if (d2_VisitedBuilding != 0) {
		f = f * 0.25;
	}
	step = d3_CameraPanSpeedScale * f * (d3_CameraHeightFraction * 1.5 + 0.6f);
	TRANSPOSE_MATRIX(mat, (float*) ((char*) d3_ActiveCamera + 0x18c));
	d[0] = d3_CameraPanVelX * step * 1.1;
	d[1] = d3_CameraPanVelY * step * 1.1;
	q[0] = d3_UnitAxisVectors[0] * mat[0] + d3_UnitAxisVectors[1] * mat[4] + d3_UnitAxisVectors[2] * mat[8];
	q[2] = d3_UnitAxisVectors[0] * mat[2] + d3_UnitAxisVectors[1] * mat[6] + d3_UnitAxisVectors[2] * mat[10];
	q[1] = 0.0f;
	if ((float) sqrt((q[0] * q[0] + q[2] * q[2])) < 0.1f) {
		v[0] = d[0];
		v[1] = d[1];
		v[2] = 0.0f;
		q[0] = mat[0] * v[0] + mat[4] * v[1] + mat[8] * v[2];
		q[2] = mat[2] * v[0] + mat[6] * v[1] + mat[10] * v[2];
	}
	else {
		step = -d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) &q[0]);
		v[0] = d[0];
		v[1] = 0.0f;
		v[2] = d[1];
		q[0] = d[0] * cos(step) + d[1] * sin(step);
		q[2] = d[1] * cos(step) - d[0] * sin(step);
	}
	q[1] = 0.0f;
	v[0] = *(float*) ((char*) d3_ActiveCamera + 0x4c) + q[0];
	v[1] = *(float*) ((char*) d3_ActiveCamera + 0x50);
	v[2] = *(float*) ((char*) d3_ActiveCamera + 0x54) + q[2];
	if (CompareVector3WithinTolerance(g_773e24, v, 0.1f) == 0) {
		char* obj;
		float t;
		float u;
		int n;

		obj = *(char**) ((char*) d3_ActiveScene + 0xb0);
		if (obj != 0) {
			t = *(float*) obj + *(float*) (obj + 0x10) * 20.0f;
			if (v[0] < t) {
				v[0] = t;
			}
			else {
				n = *(int*) (obj + 0x20) - 20;
				t = *(float*) obj + (float) n * *(float*) (obj + 0x10);
				if (v[0] > t) {
					v[0] = t;
				}
			}
			t = *(float*) (obj + 8) + *(float*) (obj + 0x18) * 20.0f;
			n = *(int*) (obj + 0x20) - 20;
			u = *(float*) (obj + 8) + (float) n * *(float*) (obj + 0x18);
			if (!(v[2] > u)) {
				v[2] = u;
			}
			if (!(v[2] < t)) {
				v[2] = t;
			}
		}
		d3_SetNodePosition((char*) d3_ActiveCamera, (int*) v);
		ret = 1;
	}
	g_773e24[0] = q[0];
	g_773e24[1] = q[1];
	g_773e24[2] = q[2];
end:
	g_774748 = d3_CameraPanVelX;
	g_773df4 = d3_CameraPanVelY;
	return ret;
}
