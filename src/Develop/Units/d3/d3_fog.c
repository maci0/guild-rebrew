/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern float d3_FogStart;
extern float d3_FogEnd;
extern float d3_FogInvRange;
extern float d3_FogStartSquared;
extern char d3_FogEnabled;
extern float d3_FogCutoffZ;
extern float d3_ViewportZFar;
extern float d3_ViewportScreenHeight;
extern float d3_ViewportScreenWidth;
extern float d3_ViewportY;
extern float d3_ViewportX;
extern float d3_ViewportHeightF;
extern float d3_ViewportWidthF;

void d3_SetViewport(float, float, float, float, float, float, float, float, float);
void d3_InvalidateSceneRenderCache(unsigned char);
/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef long(__stdcall* FloatRenderStateFn)(D3D_DEVICE_VIEW*, int, float);

extern float d3_SceneFogStart;
extern float d3_SceneFogEnd;

/* ADDRESS: GOLD 0x0043a610 */
/* ADDRESS: GOLDTL 0x00438840 */
/* ADDRESS: GOLDDETL 0x00431a90 */
void d3_SetFogRange(float a, float b)
{
	float lim;

	if (d3_FogStart == a && d3_FogEnd == b) {
		return;
	}
	d3_FogInvRange = 255.0f / (b - a);
	d3_FogStart = a;
	d3_FogEnd = b;
	d3_FogStartSquared = a * a;
	if (d3_FogEnabled != 0) {
		lim = d3_FogCutoffZ;
	}
	else {
		d3_FogCutoffZ = d3_ViewportZFar;
		lim = d3_ViewportZFar;
	}
	if (b < lim) {
		d3_SetViewport(
			d3_ViewportWidthF,
			d3_ViewportHeightF,
			d3_ViewportX,
			d3_ViewportY,
			d3_ViewportZNear,
			b,
			d3_ProjectionDist,
			d3_ViewportScreenWidth,
			d3_ViewportScreenHeight
		);
	}
	d3_InvalidateSceneRenderCache(0);
}

#if defined(REBREW_GOLD)
extern unsigned char g_633450;
extern unsigned char g_fe798d;

/* ADDRESS: GOLD 0x0043a6f0 */
void d3_SetFogParameters(float fog_start, float fog_end, int fog_color)
{
	char on;

	if (g_633450 == 0 || (g_fe798d & 0x20) == 0) {
		return;
	}
	if (fog_start < fog_end) {
		on = 1;
		d3_SetFogRange(fog_start, fog_end);
		d3_SceneFogStart = fog_start;
		d3_SceneFogEnd = fog_end;
	}
	else {
		on = 0;
		if (d3_FogEnabled != 0) {
			d3_SetViewport(
				d3_ViewportWidthF,
				d3_ViewportHeightF,
				d3_ViewportX,
				d3_ViewportY,
				d3_ViewportZNear,
				d3_FogCutoffZ,
				d3_ProjectionDist,
				d3_ViewportScreenWidth,
				d3_ViewportScreenHeight
			);
		}
		d3_SceneFogStart = fog_start;
		d3_SceneFogEnd = fog_end;
	}
	d3_FogEnabled = on;
	d3_FogColor = fog_color;
}
#endif

/* ADDRESS: GOLDTL 0x00438920 */
/* ADDRESS: GOLDDETL 0x00431b70 */
void d3_SetFog(float fog_start, float fog_end, int fog_color)
{
	char on;

	if (fog_start < fog_end) {
		on = 1;
		d3_SetFogRange(fog_start, fog_end);
		d3_SceneFogStart = fog_start;
		d3_SceneFogEnd = fog_end;
		((FloatRenderStateFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->SetRenderState)((d3_Direct3DDevice8), 0x24, d3_FogStart);
		((FloatRenderStateFn) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->SetRenderState)((d3_Direct3DDevice8), 0x25, d3_FogEnd);
	}
	else {
		on = 0;
		if (d3_FogEnabled != 0) {
			d3_SetViewport(
				d3_ViewportWidthF,
				d3_ViewportHeightF,
				d3_ViewportX,
				d3_ViewportY,
				d3_ViewportZNear,
				d3_FogCutoffZ,
				d3_ProjectionDist,
				d3_ViewportScreenWidth,
				d3_ViewportScreenHeight
			);
		}
		d3_SceneFogStart = fog_start;
		d3_SceneFogEnd = fog_end;
	}
	d3_FogEnabled = on;
	d3_FogColor = fog_color;
}
