#include "Develop/Units/d3/d3_object_view_tl.h"

#include <math.h>
typedef struct {
	float r;
	float g;
	float b;
	float a;
} D3_D3DLIGHT_COLOR;

typedef struct {
	float x;
	float y;
	float z;
} D3_D3DLIGHT_VEC3;

/* SIZE 0x68 */
typedef struct {
	unsigned int Type;
	D3_D3DLIGHT_COLOR Diffuse;
	D3_D3DLIGHT_COLOR Specular;
	D3_D3DLIGHT_COLOR Ambient;
	D3_D3DLIGHT_VEC3 Position;
	D3_D3DLIGHT_VEC3 Direction;
	float Range;
	float Falloff;
	float Attenuation0;
	float Attenuation1;
	float Attenuation2;
	float Theta;
	float Phi;
} D3_D3DLIGHT8;

#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef int(__stdcall* D3D8_SET_LIGHT_FN)(D3D_DEVICE_VIEW*, int, D3_D3DLIGHT8*);

extern double dbl_flt_max;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_epsilon;
extern float d3_LightAtten0Base;
extern float d3_LightAtten1Base;
extern float d3_LightAtten2Base;
extern float d3_LightAtten0Scale;
extern float d3_LightAtten1Scale;
extern float d3_LightAtten2Scale;
extern float d3_DirLightPowerScale;
extern float d3_PointLightPowerScale;

void __stdcall D3DXVec3TransformCoordDispatch(D3_D3DLIGHT_VEC3*, D3_D3DLIGHT_VEC3*, float*);
void __stdcall D3DXVec3TransformNormalDispatch(D3_D3DLIGHT_VEC3*, D3_D3DLIGHT_VEC3*, float*);

/* ADDRESS: GOLDTL 0x00451150 */
/* ADDRESS: GOLDDE 0x00446d30 */
char d3_SetupD3DLight(int index, char* e, float scale, float* m4, float* m7)
{
	D3_D3DLIGHT8 light;
	float power;

	light.Ambient.b = 0.0f;
	light.Ambient.g = 0.0f;
	light.Ambient.r = 0.0f;
	light.Ambient.a = 1.0f;
	if (((D3_OBJECT_VIEW_TL*) e)->flags2.s32 == 7) {
		light.Type = 3;
		light.Direction.x = ((D3_OBJECT_VIEW_TL*) e)->lightVectorX;
		light.Direction.y = ((D3_OBJECT_VIEW_TL*) e)->lightVectorY;
		light.Direction.z = ((D3_OBJECT_VIEW_TL*) e)->lightVectorZ;
		if (m7 != 0) {
			D3DXVec3TransformNormalDispatch(&light.Direction, &light.Direction, m7);
		}
		light.Range = sqrt(dbl_flt_max);
		power = d3_DirLightPowerScale * ((D3_OBJECT_VIEW_TL*) e)->lightIntensity.f32 * scale;
		if (index & 0x80000000) {
			light.Ambient.r = (power * ((D3_OBJECT_VIEW_TL*) e)->lightColorRed.f32) * flt_0_6;
			light.Ambient.g = (power * ((D3_OBJECT_VIEW_TL*) e)->lightColorGreen.f32) * flt_0_6;
			light.Ambient.b = (power * ((D3_OBJECT_VIEW_TL*) e)->lightColorBlue.f32) * flt_0_6;
			power *= 0.4f;
		}
	}
	else {
		light.Type = 1;
		light.Position.x = ((D3_OBJECT_VIEW_TL*) e)->lightVectorX;
		light.Position.y = ((D3_OBJECT_VIEW_TL*) e)->lightVectorY;
		light.Position.z = ((D3_OBJECT_VIEW_TL*) e)->lightVectorZ;
		if (m4 != 0) {
			D3DXVec3TransformCoordDispatch(&light.Position, &light.Position, m4);
		}
		light.Range = ((D3_OBJECT_VIEW_TL*) e)->lightRange.f32;
		if (((D3_OBJECT_VIEW_TL*) e)->f_1e8.vp != 0) {
			power = *(float*) (((D3_OBJECT_VIEW_TL*) e)->f_1e8.p + 0x1a0) *
					((D3_OBJECT_VIEW_TL*) e)->lightIntensity.f32 * d3_PointLightPowerScale;
		}
		else {
			power = d3_PointLightPowerScale * ((D3_OBJECT_VIEW_TL*) e)->lightIntensity.f32;
		}
		power *= scale;
		light.Attenuation0 = d3_LightAtten0Scale * ((D3_OBJECT_VIEW_TL*) e)->lightAttenuationScale.f32 + flt_epsilon +
							 d3_LightAtten0Base;
		light.Attenuation1 = d3_LightAtten1Scale * ((D3_OBJECT_VIEW_TL*) e)->lightAttenuationScale.f32 +
							 d3_LightAtten1Base + flt_epsilon;
		light.Attenuation2 = d3_LightAtten2Scale * ((D3_OBJECT_VIEW_TL*) e)->lightAttenuationScale.f32 +
							 d3_LightAtten2Base + flt_epsilon;
	}
	light.Diffuse.r = power * ((D3_OBJECT_VIEW_TL*) e)->lightColorRed.f32;
	light.Diffuse.g = power * ((D3_OBJECT_VIEW_TL*) e)->lightColorGreen.f32;
	light.Diffuse.b = power * ((D3_OBJECT_VIEW_TL*) e)->lightColorBlue.f32;
	light.Diffuse.a = 1.0f;
	((D3D8_SET_LIGHT_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_render_state[6])((d3_Direct3DDevice8), index & 0x7fffffff, &light);
	return 1;
}
