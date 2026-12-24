#include <math.h>
#include <string.h>
/* Scene camera; inferred owner in d3_camera.h. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
/* Sun-ray state shared with sonnenstrahlen.c. */
int CompareVector3WithinTolerance(float*, float*, float);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
float d3_Smoothstep(float, float, float);
/* Light colour word passed by value; byte layout from d3_ChangeObjectTransparency. */
typedef struct SUNRAY_COLOR {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} SUNRAY_COLOR;

void d3_ChangeObjectTransparency(char*, char*, SUNRAY_COLOR);

/* Gold and TL name the scene lookup, the sun-ray teardown and the state flag differently. */
#if defined(REBREW_GOLD)
D3_OBJECT_VIEW_GOLD* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_DestroySunRayObject(char*);

/* ADDRESS: GOLD 0x004172e0 */
/* ADDRESS: GOLDDE 0x004172e0 */
void d3_UpdateSunRays(char* object)
{
	float position[4];
	float x;
	float result = 0.0f;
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

		light = d3_FindSceneObject(0, 8, 0, "pLicht");
		if (light != 0) {
			a = light->rotationY.f32 - *(float*) (object + 0x88);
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
		a = fmod(*(float*) (object + 0x88) - *(float*) (camera + 0x88), 6.2831854820251465);
		if (a < 0.0f) {
			a += 6.2831855f;
		}
		v = fmod(a, 6.2831854820251465);
		a = v > 3.1415927f ? 3.1415927f - (v - 3.1415927f) : v;
		x = d3_Smoothstep(1.0995574f, 3.1415927f, a);
		a = fmod(*(float*) (camera + 0x84), 6.2831854820251465);
		result = fmod(a, 6.2831854820251465);
		result = d3_Smoothstep(-1.1780972f, 0.0f, result);
	}
	if (SonnenstrahlenAktiv == 1) {
		a = (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a >= 1.0) {
			SonnenstrahlenAktiv = 0;
		}
	}
	else if (SonnenstrahlenAktiv == -1) {
		a = 1.0f - (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a <= 0.0f) {
			SonnenstrahlenAktiv = 0;
			d3_DestroySunRayObject(object);
			SonnenstrahlenObjekt = 0;
			return;
		}
	}
	else {
		a = 1.0f;
	}
	{
		SUNRAY_COLOR color;
		float factor;

		factor = result * a;
		memset(&color, 0, sizeof(color));
		color.c = 1;
		color.a = (factor * x * 128.0f);
		d3_ChangeObjectTransparency(object, *(char**) (object + 0x1cc), color);
	}
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
static const float flt_0_002 = 0.002f;
D3_OBJECT_VIEW_TL* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_DestroySunRayObject(char*);

/* ADDRESS: GOLDTL 0x00418860 */
/* ADDRESS: GOLDDETL 0x00416660 */
void d3_UpdateSunRays(char* object)
{
	float position[4];
	float x;
	float result = 0.0f;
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
		D3_OBJECT_VIEW_TL* light;
		float rotation[3];

		light = d3_FindSceneObject(0, 8, 0, "pLicht");
		if (light != 0) {
			a = light->rotationY.f32 - *(float*) (object + 0x88);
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
		a = fmod(*(float*) (object + 0x88) - *(float*) (camera + 0x88), 6.2831854820251465);
		if (a < 0.0f) {
			a += 6.2831855f;
		}
		v = fmod(a, 6.2831854820251465);
		a = v > 3.1415927f ? 3.1415927f - (v - 3.1415927f) : v;
		x = d3_Smoothstep(1.0995574f, 3.1415927f, a);
		a = fmod(*(float*) (camera + 0x84), 6.2831854820251465);
		result = fmod(a, 6.2831854820251465);
		result = d3_Smoothstep(-1.1780972f, 0.0f, result);
	}
	if (SonnenstrahlenAktiv == 1) {
		a = (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a >= 1.0) {
			SonnenstrahlenAktiv = 0;
		}
	}
	else if (SonnenstrahlenAktiv == -1) {
		a = 1.0f - (float) ((double) (unsigned int) gm_GameTicks - SonnenstrahlenStartZeit) * 0.002f;
		if (a <= 0.0) {
			SonnenstrahlenAktiv = 0;
			d3_DestroySunRayObject(object);
			SonnenstrahlenObjekt = 0;
			return;
		}
	}
	else {
		a = 1.0f;
	}
	{
		SUNRAY_COLOR color;
		float factor;

		factor = result * a;
		memset(&color, 0, sizeof(color));
		color.c = 1;
		color.a = (factor * x * 128.0f);
		d3_ChangeObjectTransparency(object, *(char**) (object + 0x1cc), color);
	}
}
#endif
