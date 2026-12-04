#include <math.h>

#include "Develop/Units/d3/d3_object_view_tl.h"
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

// SIZE 0x68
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
typedef int (__stdcall* D3D8_SET_LIGHT_FN)(D3D_DEVICE_VIEW*, int, D3_D3DLIGHT8*);












extern double g_662d38;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_662d30;
extern float g_67bbfc;
extern float g_67bc00;
extern float g_67bc04;
extern float g_67bc0c;
extern float g_67bc10;
extern float g_67bc14;
extern float g_67bc1c;
extern float g_67bc20;

void __stdcall fcn_005eb225(D3_D3DLIGHT_VEC3*, D3_D3DLIGHT_VEC3*, float*);
void __stdcall fcn_005eb250(D3_D3DLIGHT_VEC3*, D3_D3DLIGHT_VEC3*, float*);

/* ADDRESS: GOLDTL 0x00451150 */
/* ADDRESS: GOLDDE 0x00446d30 */
char __cdecl d3_SetupD3DLight(int index, char* e, float scale, float* m4, float* m7)
{
	D3_D3DLIGHT8 light;
	float power;

	light.Ambient.b = 0.0f;
	light.Ambient.g = 0.0f;
	light.Ambient.r = 0.0f;
	light.Ambient.a = 1.0f;
	if (((D3_OBJECT_VIEW_TL*) e)->flags2.s32 == 7) {
		light.Type = 3;
		light.Direction.x = ((D3_OBJECT_VIEW_TL*) e)->f_1d8;
		light.Direction.y = ((D3_OBJECT_VIEW_TL*) e)->f_1dc;
		light.Direction.z = ((D3_OBJECT_VIEW_TL*) e)->f_1e0;
		if (m7 != 0) {
			fcn_005eb250(&light.Direction, &light.Direction, m7);
		}
		light.Range = sqrt(g_662d38);
		power = g_67bc1c * ((D3_OBJECT_VIEW_TL*) e)->f_94.f32 * scale;
		if (index & 0x80000000) {
			light.Ambient.r = (power * ((D3_OBJECT_VIEW_TL*) e)->f_5c.f32) * flt_0_6;
			light.Ambient.g = (power * ((D3_OBJECT_VIEW_TL*) e)->f_60.f32) * flt_0_6;
			light.Ambient.b = (power * ((D3_OBJECT_VIEW_TL*) e)->f_64.f32) * flt_0_6;
			power *= 0.4f;
		}
	} else {
		light.Type = 1;
		light.Position.x = ((D3_OBJECT_VIEW_TL*) e)->f_1d8;
		light.Position.y = ((D3_OBJECT_VIEW_TL*) e)->f_1dc;
		light.Position.z = ((D3_OBJECT_VIEW_TL*) e)->f_1e0;
		if (m4 != 0) {
			fcn_005eb225(&light.Position, &light.Position, m4);
		}
		light.Range = ((D3_OBJECT_VIEW_TL*) e)->f_90.f32;
		if (((D3_OBJECT_VIEW_TL*) e)->f_1e8.vp != 0) {
			power = *(float*) (((D3_OBJECT_VIEW_TL*) e)->f_1e8.p + 0x1a0) * ((D3_OBJECT_VIEW_TL*) e)->f_94.f32 * g_67bc20;
		} else {
			power = g_67bc20 * ((D3_OBJECT_VIEW_TL*) e)->f_94.f32;
		}
		power *= scale;
		light.Attenuation0 = g_67bc0c * ((D3_OBJECT_VIEW_TL*) e)->f_98.f32 + g_662d30 + g_67bbfc;
		light.Attenuation1 = g_67bc10 * ((D3_OBJECT_VIEW_TL*) e)->f_98.f32 + g_67bc00 + g_662d30;
		light.Attenuation2 = g_67bc14 * ((D3_OBJECT_VIEW_TL*) e)->f_98.f32 + g_67bc04 + g_662d30;
	}
	light.Diffuse.r = power * ((D3_OBJECT_VIEW_TL*) e)->f_5c.f32;
	light.Diffuse.g = power * ((D3_OBJECT_VIEW_TL*) e)->f_60.f32;
	light.Diffuse.b = power * ((D3_OBJECT_VIEW_TL*) e)->f_64.f32;
	light.Diffuse.a = 1.0f;
	((D3D8_SET_LIGHT_FN) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->unk_98[6])((d3_Direct3DDevice8), index & 0x7fffffff, &light);
	return 1;
}
