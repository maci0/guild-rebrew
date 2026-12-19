/* clang-format off */
#include "Develop/Units/d3/client_lighting.h"
/* clang-format on */
extern char str_Pos_6_2f_6_2f_6_2f_Radius_i_s[41];
extern char str_Pos_6_2f_6_2f_6_2f_Ang_3_2f_3_2f_3_2f_s[57];
extern char str_Pos_6_2f_6_2f_6_2f_Radius_i_Intensity_i_FallOff[70];
extern char str_Pos_6_2f_6_2f_6_2f_Ang_3_2f_3_2f_3_2f_Intensity[71];
extern char str_Pos_6_2f_6_2f_6_2f_Intensity_i_s[44];
extern int d3_DebugSelectedNode;
void d3_SetViewport(float, float, float, float, int, int, int, unsigned int, unsigned int);
int d3_SetActiveCamera(int);
void d3_RenderScene(int, int);
int d3_UpdateScene(int, int, int, int);
int sprintf(char*, const char*, ...);

extern char d3_Initialized;
extern int d3_TopViewCamera;
extern int d3_FrontViewCamera;
extern int d3_SideViewCamera;
extern int d3_MegaCamera;
extern char d3_RenderSubViewFlag;
extern char d3_QuadViewEnabled;
extern char d3_RenderSceneCamerasBusy;

typedef struct {
	unsigned int w;
	unsigned int h;
	char pad8[0x4c - 8];
	int f4c;
	int f50;
	int f54;
} D3_INIT_CONFIG;
extern D3_INIT_CONFIG d3_InitConfig;

/* ADDRESS: GOLDTL 0x004441c0 */
void d3_RenderSceneCameras(void)
{
	char v4;
	unsigned int displayValue;
	int* p;
	char formatBuffer[256];

	if (!d3_RenderSceneCamerasBusy && d3_Initialized && d3_SceneRenderLock <= 0) {
		v4 = d3_QuadViewEnabled;
		displayValue = d3_InitConfig.f54;
		d3_RenderSceneCamerasBusy = 1;
		if (v4) {
			d3_SetViewport(
				((d3_InitConfig.w >> 1) - 1),
				(d3_InitConfig.h >> 1),
				0,
				0,
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				displayValue,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(d3_TopViewCamera);
			d3_RenderScene(0x17e, 0);
			d3_SetViewport(
				(d3_InitConfig.w >> 1),
				(d3_InitConfig.h >> 1),
				(d3_InitConfig.w >> 1),
				0,
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				d3_InitConfig.f54,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(d3_FrontViewCamera);
			d3_RenderScene(0x17e, 0);
			displayValue = d3_InitConfig.h >> 1;
			d3_SetViewport(
				(d3_InitConfig.w >> 1),
				(displayValue - 1),
				0,
				(displayValue + 1),
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				d3_InitConfig.f54,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(d3_SideViewCamera);
			d3_RenderScene(0x17e, 0);
			d3_SetViewport(
				(d3_InitConfig.w >> 1),
				((d3_InitConfig.h >> 1) - 1),
				(d3_InitConfig.w >> 1),
				((d3_InitConfig.h >> 1) + 1),
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				d3_InitConfig.f54,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			d3_SetActiveCamera(d3_MegaCamera);
			((void (*)(int, char)) d3_RenderScene)(0x17e, d3_RenderSubViewFlag);
			((int (*)(int, char, int, int)) d3_UpdateScene)(0x17e, d3_RenderSubViewFlag, 1, 1);
		}
		else {
			d3_SetViewport(
				d3_InitConfig.w,
				d3_InitConfig.h,
				0,
				0,
				d3_InitConfig.f4c,
				d3_InitConfig.f50,
				displayValue,
				d3_InitConfig.w,
				d3_InitConfig.h
			);
			if (d3_DebugSelectedNode && *(int*) (d3_DebugSelectedNode + 0x218) == 3) {
				d3_SetActiveCamera(d3_DebugSelectedNode);
			}
			((void (*)(int, char)) d3_RenderScene)(0x17e, d3_RenderSubViewFlag);
			((int (*)(int, char, int, int)) d3_UpdateScene)(0x17e, d3_RenderSubViewFlag, 1, 1);
		}
		p = (int*) d3_DebugSelectedNode;
		if (p) {
			switch (p[0x86]) {
			case 1:
			case 2:
			case 3:
			case 4:
				sprintf(
					formatBuffer,
					str_Pos_6_2f_6_2f_6_2f_Ang_3_2f_3_2f_3_2f_s,
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					(double) (*((float*) p + 0x21) * 57.2957764f),
					(double) (*((float*) p + 0x22) * 57.2957764f),
					(double) (*((float*) p + 0x23) * 57.2957764f),
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 5:
			case 6:
				sprintf(
					formatBuffer,
					str_Pos_6_2f_6_2f_6_2f_Radius_i_Intensity_i_FallOff,
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					(int) *((float*) p + 0x24),
					(int) *((float*) p + 0x25),
					(double) *((float*) p + 0x26),
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 0:
				displayValue = *((float*) p + 0x1a);
				sprintf(
					formatBuffer,
					str_Pos_6_2f_6_2f_6_2f_Radius_i_s,
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					displayValue,
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 8:
				if (*((unsigned char*) p + 0x215) & 4) {
					displayValue = *((float*) p + 0x25);
					sprintf(
						formatBuffer,
						str_Pos_6_2f_6_2f_6_2f_Ang_3_2f_3_2f_3_2f_Intensity,
						(double) *((float*) p + 0x13),
						(double) *((float*) p + 0x14),
						(double) *((float*) p + 0x15),
						(double) (*((float*) p + 0x21) * 57.2957764f),
						(double) (*((float*) p + 0x22) * 57.2957764f),
						(double) (*((float*) p + 0x23) * 57.2957764f),
						displayValue,
						p
					);
					d3_RenderSceneCamerasBusy = 0;
					return;
				}
				displayValue = *((float*) p + 0x25);
				sprintf(
					formatBuffer,
					str_Pos_6_2f_6_2f_6_2f_Intensity_i_s,
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					displayValue,
					p
				);
				d3_RenderSceneCamerasBusy = 0;
				return;
			case 7:
				displayValue = *((float*) p + 0x25);
				sprintf(
					formatBuffer,
					str_Pos_6_2f_6_2f_6_2f_Ang_3_2f_3_2f_3_2f_Intensity,
					(double) *((float*) p + 0x13),
					(double) *((float*) p + 0x14),
					(double) *((float*) p + 0x15),
					(double) (*((float*) p + 0x21) * 57.2957764f),
					(double) (*((float*) p + 0x22) * 57.2957764f),
					(double) (*((float*) p + 0x23) * 57.2957764f),
					displayValue,
					p
				);
				break;
			}
		}
		d3_RenderSceneCamerasBusy = 0;
	}
	return;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
