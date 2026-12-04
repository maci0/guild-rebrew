#include <math.h>
#include <string.h>
/* Scene camera; inferred owner in d3_camera.h. */
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
extern char* d3_ActiveCamera;
/* Sun-ray state shared with sonnenstrahlen.c. */
extern char* SonnenstrahlenObjekt;
extern volatile int gm_GameTicks;
extern int SonnenstrahlenStartZeit;
int __cdecl CompareVector3WithinTolerance(float*, float*, float);
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);
float __cdecl d3_Smoothstep(float, float, float);
/* Light colour word passed by value; byte layout from d3_ChangeObjectTransparency. */
typedef struct SUNRAY_COLOR {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} SUNRAY_COLOR;

void __cdecl d3_ChangeObjectTransparency(char*, char*, SUNRAY_COLOR);

/* Gold and TL name the scene lookup, the sun-ray teardown and the state flag differently. */
#if defined(REBREW_GOLD)
extern int SonnenstrahlenAktiv;
D3_OBJECT_VIEW_GOLD* __cdecl d3_FindSceneObjectGold(char*, int, char*, char*);
void __cdecl d3_DestroySonnenstrahlen(char*);

/* ADDRESS: GOLD 0x004172e0 */
void __cdecl d3_UpdateSunRays(char* object)
{
	float position[4];
	float x;
	float result;
	float a;

	if (object == 0 || *(int*) (object + 0x1cc) == 0 || d3_ActiveCamera == 0) {
		return;
	}
	a = *(float*) (d3_ActiveCamera + 0x4c);
	position[0] = a;
	a = *(float*) (d3_ActiveCamera + 0x50);
	position[1] = a;
	a = *(float*) (d3_ActiveCamera + 0x54);
	position[2] = a;
	if (!CompareVector3WithinTolerance(position, (float*) (object + 0x4c), 0.0001f)) {
		d3_SetNodePosition(object, position);
	}
	{
		D3_OBJECT_VIEW_GOLD* light;
		float rotation[3];

		light = d3_FindSceneObjectGold(0, 8, 0, "pLicht");
		if (light != 0) {
			a = light->f_88.f32 - *(float*) (object + 0x88);
			if (fabs(a) >= 0.009999999776482582) {
				a = (a > 0.0f ? 0.0002f : -0.0002f) + *(float*) (object + 0x88);
				rotation[0] = 0.0f;
				rotation[1] = a;
				rotation[2] = 0.0f;
				d3_SetObjectRotation(object, rotation);
			}
		}
	}
	{
		char* camera;
		float v;
		camera = d3_ActiveCamera;
		a = (float) fmod(*(float*) (object + 0x88) - *(float*) (camera + 0x88), 6.2831854820251465);
		if (a < 0.0f) {
			a += 6.2831855f;
		}
		v = (float) fmod(a, 6.2831854820251465);
		a = v > 3.1415927f ? 3.1415927f - (v - 3.1415927f) : v;
		x = d3_Smoothstep(1.0995574f, 3.1415927f, a);
		a = (float) fmod(*(float*) (camera + 0x84), 6.2831854820251465);
		result = d3_Smoothstep(-1.1780972f, 0.0f, (float) fmod(a, 6.2831854820251465));
	}
	if (SonnenstrahlenAktiv == 1) {
		a = (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a >= 1.0) {
			SonnenstrahlenAktiv = 0;
		}
	} else if (SonnenstrahlenAktiv == -1) {
		a = 1.0f - (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a <= 0.0f) {
			SonnenstrahlenAktiv = 0;
			d3_DestroySonnenstrahlen(object);
			SonnenstrahlenObjekt = 0;
			return;
		}
	} else {
		a = 1.0f;
	}
	{
		SUNRAY_COLOR color;
		float factor;

		factor = a * result;
		memset(&color, 0, sizeof(color));
		color.c = 1;
		color.a = (unsigned char) (factor * x * 128.0f);
		d3_ChangeObjectTransparency(object, *(char**) (object + 0x1cc), color);
	}
}
#else
extern int g_6b5cfc;
extern float flt_1;
extern float flt_0_0;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_662a7c;
extern float g_662b28;
extern double g_662958;
extern double g_662b38;
extern double dbl_1_0;
D3_OBJECT_VIEW_TL* __cdecl d3_FindSceneObject(char*, int, char*, char*);
void __cdecl d3_DestroySunRayObject(char*);

/* ADDRESS: GOLDTL 0x00418860 */
/* ADDRESS: GOLDDE 0x00416660 */
void __cdecl d3_UpdateSunRays(char* obj)
{
	float vec[3];
	float x;
	float result;
	float a;

	if (obj == 0 || *(int*) (obj + 0x1cc) == 0 || d3_ActiveCamera == 0) {
		return;
	}
	a = *(float*) (d3_ActiveCamera + 0x4c);
	vec[0] = a;
	a = *(float*) (d3_ActiveCamera + 0x50);
	vec[1] = a;
	a = *(float*) (d3_ActiveCamera + 0x54);
	vec[2] = a;
	if (CompareVector3WithinTolerance(vec, (float*) (obj + 0x4c), 0.0001f) == 0) {
		d3_SetNodePosition(obj, vec);
	}
	{
		D3_OBJECT_VIEW_TL* light;
		float pos[3];

		light = d3_FindSceneObject(0, 8, 0, "pLicht");
		if (light != 0) {
			a = light->f_88.f32 - *(float*) (obj + 0x88);
			if (fabs(a) >= 0.01) {
				pos[1] = (a > 0.0f ? 0.0002f : -0.0002f) + *(float*) (obj + 0x88);
				pos[0] = 0.0f;
				pos[2] = 0.0f;
				d3_SetObjectRotation(obj, pos);
			}
		}
	}
	{
		char* camera;
		camera = d3_ActiveCamera;
		a = (float) fmod(*(float*) (obj + 0x88) - *(float*) (camera + 0x88), g_662958);
		if (a < flt_0_0) {
			a += 6.2831855f;
		}
		a = (float) fmod(a, g_662958);
		if (a > g_6628fc) {
			a = g_6628fc - (a - g_6628fc);
		}
		x = d3_Smoothstep(1.0995574f, 3.1415927f, a);
		a = (float) fmod(*(float*) (camera + 0x84), g_662958);
		result = d3_Smoothstep(-1.1780972f, 0.0f, (float) fmod(a, g_662958));
	}
	if (g_6b5cfc == 1) {
		a = (float) (((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * g_662b28);
		if (a >= dbl_1_0) {
			g_6b5cfc = 0;
		}
	} else if (g_6b5cfc == -1) {
		a = flt_1 - (float) (((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * g_662b28);
		if (a <= 0.0) {
			g_6b5cfc = 0;
			d3_DestroySunRayObject(obj);
			SonnenstrahlenObjekt = 0;
			return;
		}
	} else {
		a = flt_1;
	}
	{
		SUNRAY_COLOR color;

		memset(&color, 0, sizeof(color));
		color.c = 1;
		color.a = (unsigned char) (a * result * x * g_662a7c);
		d3_ChangeObjectTransparency(obj, *(char**) (obj + 0x1cc), color);
	}
}
#endif
