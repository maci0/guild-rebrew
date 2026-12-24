#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_particle_emitter.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0 to 1. */
#define RAND_UNIT_FLOAT() ((float) rand() * 3.0518509447574615e-05f)

/* Rain drop or snow flake: a point in the cube from -1 to 1 around the camera
 * and the two screen points of its line or triangle. SIZE 0x28 */
typedef struct {
	float x;
	float y;
	float z;
	float size;
	float wind;
	float fall;
	float x0;
	float y0;
	float x1;
	float y1;
} D3_WEATHER_POINT;

/* SIZE 0x60 */
typedef struct {
	int count;
	int capacity;
	int count_start;
	int count_end;
	D3_WEATHER_POINT* drops;
	float wind_x_start;
	float wind_z_start;
	float wind_x;
	float wind_z;
	float wind_x_end;
	float wind_z_end;
	unsigned int tick;
	unsigned int count_start_tick;
	unsigned int count_end_tick;
	unsigned int wind_start_tick;
	unsigned int wind_end_tick;
	float x; /* camera angles of the last frame */
	float y;
	float z;
	int pad_4c;
	float px; /* camera position of the last frame */
	float py;
	float pz;
	int pad_5c;
} D3_RAIN;

/* SIZE 0x94 */
typedef struct {
	int count;
	int capacity;
	int count_start;
	int count_end;
	int f_10;
	int f_14[9];
	D3_WEATHER_POINT* flakes;
	float wind_x_start;
	float wind_z_start;
	float wind_x;
	float wind_z;
	float wind_x_end;
	float wind_z_end;
	float limit;
	int f_58;
	unsigned int tick;
	unsigned int count_start_tick;
	unsigned int count_end_tick;
	unsigned int wind_start_tick;
	unsigned int wind_end_tick;
	float x; /* camera angles of the last frame */
	float y;
	float z;
	int pad_7c;
	float px; /* camera position of the last frame */
	float py;
	float pz;
	int pad_8c;
	int texture;
} D3_SNOW;

/* Option codes of d3_SetRainEffectOptions and d3_SetSnowEffectOptions. */
enum {
	D3_WEATHER_SET_COUNT = 0,
	D3_WEATHER_FADE_COUNT = 1,
	D3_WEATHER_FADE_WIND = 2,
	D3_WEATHER_RAISE_LIMIT = 3
};

/* The update functions use the first words as they need. SIZE 0x54 */
typedef struct {
	float velocity[3];
	float f_0c;
	float direction[3]; /* direction[0] is the exact alpha of some effects */
	float peak;
	char pad_20[0x10];
	unsigned int tick;
	float f_34;
	float position[3];
	float f_44;
	float size;
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
	unsigned char frame;
	union {
		unsigned char all;
		struct {
			unsigned char active : 1;
		} bits;
	} flags;
	char pad_52[2];
} D3_PARTICLE;

typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

/* Texture style: byte 0 is the alpha, bits 0 and 1 of byte 2 the blending. */
typedef union {
	Bytes4 bytes;
	unsigned int value;
} D3_STYLE;

int* d3_CreateParticleSystem(
	int count,
	const char* texture_name,
	Bytes4 style,
	float size,
	int scene_object,
	void (*update)(void)
);

#ifdef REBREW_GOLD
/* D3DTLVERTEX. SIZE 0x20 */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	unsigned int specular;
	float u;
	float v;
} D3_TL_VERTEX;

typedef struct {
	void* m[28];
	int(__stdcall* DrawPrimitive)(void* self, int type, unsigned int fvf, D3_TL_VERTEX* vertices, int count, int flags);
	void* m29[9];
	int(__stdcall* SetTexture)(void* self, int stage, void* texture);
} DeviceVtbl;

#define D3D_DEVICE_VTBL (*(DeviceVtbl**) d3d_Device)

/* DDSURFACEDESC2. SIZE 0x7c */
typedef struct {
	unsigned int size;
	unsigned int flags;
	unsigned int height;
	unsigned int width;
	int pitch;
	unsigned int depth;
	unsigned int mip_count;
	unsigned int alpha_depth;
	unsigned int reserved;
	void* pixels;
	unsigned int color_keys[8];
	D3D_PIXEL_FORMAT format;
	unsigned int caps[4];
	unsigned int texture_stage;
} SNOW_SURFACE_DESC;

/* Mip levels 1x1 to 256x256, one table per pixel format. */
SNOW_SURFACE_DESC d3_SnowMips8[9];
SNOW_SURFACE_DESC d3_SnowDither[9];
SNOW_SURFACE_DESC d3_SnowMips16[9];
SNOW_SURFACE_DESC d3_SnowMips32[9];

extern unsigned char g_fd7c4c[];

void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test);
unsigned char d3_SetTextureColorKey(SCENE_RESOURCE* texture, unsigned char enabled);
#else
typedef struct Device Device;
typedef struct VBuf VBuf;

/* SIZE 0x14 */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
} RAIN_VERTEX;

/* SIZE 0x1c */
typedef struct {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int color;
	float u;
	float v;
} SNOW_VERTEX;

/* SIZE 0x150 */
typedef struct {
	void* m[61];
	long(__stdcall* SetIndices)(Device* self, unsigned int base, unsigned int index);
	void* m62[8];
	long(__stdcall* DrawPrimitive)(Device* self, int type, unsigned int start, unsigned int count);
	void* m71[5];
	long(__stdcall* SetVertexShader)(Device* self, unsigned int fvf);
	void* m77[6];
	long(__stdcall* SetStreamSource)(Device* self, unsigned int n, VBuf* vb, unsigned int stride);
} DeviceVtbl;

/* SIZE 0x4 */
struct Device {
	DeviceVtbl* vtbl;
};

/* SIZE 0x34 */
typedef struct {
	void* m[11];
	long(__stdcall* Lock)(VBuf* self, unsigned int off, unsigned int size, void** out, unsigned int flags);
	long(__stdcall* Unlock)(VBuf* self);
} VBufVtbl;

/* SIZE 0x4 */
struct VBuf {
	VBufVtbl* vtbl;
};

#define D3D_DEVICE ((Device*) d3_Direct3DDevice8)
#define RAIN_BUFFER ((VBuf*) d3_RainVertexBuffer)
#define SNOW_BUFFER ((VBuf*) d3_SnowVertexBuffer)

void d3_BeginScenePass(int, int, int);
int d3_LoadOrReuseTexture(const char* name, unsigned int style, unsigned char flags, unsigned char control);
void d3_LoadTextureSurface(int texture);
#endif

/* ADDRESS: GOLD 0x00413b30 */
/* ADDRESS: GOLDTL 0x00415310 */
/* ADDRESS: GOLDDETL 0x00413710 */
/* ADDRESS: GOLDDE 0x00413b30 */
int* d3_CreateRain(int count)
{
	D3_RAIN* rain;
	D3_WEATHER_POINT* drop;
	int capacity;
	int i;
	double value;

	rain = m_alloc(sizeof(D3_RAIN), "d3t:RainInfo");
	i = 0;
	if (rain == 0) {
		return 0;
	}
	rain->count = count;
	rain->capacity = count;
	rain->count_start = count;
	rain->count_end = count;
	rain->wind_x_start = 1.0f;
	rain->wind_z_start = 0.0f;
	rain->wind_x = 1.0f;
	rain->wind_z = 0.0f;
	rain->wind_x_end = 1.0f;
	rain->wind_z_end = 0.0f;
	rain->tick = gm_GameTicks;
	rain->count_start_tick = gm_GameTicks;
	rain->count_end_tick = gm_GameTicks;
	rain->wind_start_tick = gm_GameTicks;
	rain->wind_end_tick = gm_GameTicks;
	if (d3_ActiveCamera != 0) {
		rain->x = *(float*) (d3_ActiveCamera + 0x84);
		rain->y = *(float*) (d3_ActiveCamera + 0x88);
		rain->z = *(float*) (d3_ActiveCamera + 0x8c);
		rain->px = *(float*) (d3_ActiveCamera + 0x4c);
		rain->py = *(float*) (d3_ActiveCamera + 0x50);
		rain->pz = *(float*) (d3_ActiveCamera + 0x54);
	}
	capacity = count;
	if (capacity < 1) {
		capacity = 1;
	}
	if ((rain->drops = m_alloc(capacity * sizeof(D3_WEATHER_POINT), "d3t:RainDropList")) == 0) {
		m_FreeTracked(rain);
		return 0;
	}
	drop = rain->drops;
	while (i < rain->count) {
		value = rand() * 3.0518509447574615e-5f - 0.5f;
		drop->x = value + value;
		value = rand() * 3.0518509447574615e-5f - 0.5f;
		drop->y = value + value;
		value = rand() * 3.0518509447574615e-5f - 0.5f;
		drop->z = value + value;
		drop->size = rand() * 7.629627361893654e-6f + 0.25f;
		drop->wind = rand() * 1.5259255405908334e-6f + 0.25f;
		drop->fall = rand() * 1.5259255405908334e-6f + 0.25f;
		drop++;
		i++;
	}
	return (int*) rain;
}

/* ADDRESS: GOLD 0x00413d00 */
/* ADDRESS: GOLDTL 0x004154e0 */
/* ADDRESS: GOLDDETL 0x004138e0 */
/* ADDRESS: GOLDDE 0x00413d00 */
void d3_DestroyRain(D3_RAIN* rain)
{
	if (rain == 0) {
		return;
	}
	if (rain->drops != 0) {
		m_FreeTracked(rain->drops);
		rain->drops = 0;
	}
	m_FreeTracked(rain);
}

/* ADDRESS: GOLD 0x00413d30 */
/* ADDRESS: GOLDTL 0x00415510 */
/* ADDRESS: GOLDDETL 0x00413910 */
/* ADDRESS: GOLDDE 0x00413d30 */
void d3_SetRainEffectOptions(D3_RAIN* effect, int optionCount, ...)
{
	D3_WEATHER_POINT* drop;
	D3_WEATHER_POINT* resizedDrops;
	va_list args;
	int optionIndex;
	int k;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	va_start(args, optionCount);
	do {
		int optionMode;

		optionMode = va_arg(args, int);
		if (optionMode >= 0) {
			if (optionMode > 1) {
				if (optionMode == D3_WEATHER_FADE_WIND) {
					effect->wind_x_end = (float) va_arg(args, int) * 0.001f;
					effect->wind_x_start = effect->wind_x;
					effect->wind_z_start = effect->wind_z;
					effect->wind_z_end = (float) va_arg(args, int) * 0.001f;
					effect->wind_start_tick = effect->tick;
					effect->wind_end_tick = va_arg(args, int) + effect->tick;
				}
			}
			else {
				if (va_arg(args, int) >= effect->capacity) {
					k = *((int*) args - 1) + 100;
					resizedDrops = m_alloc(k * sizeof(D3_WEATHER_POINT), "d3t:RainDropList");
					if (resizedDrops == 0) {
						va_end(args);
						return;
					}
					memcpy(resizedDrops, effect->drops, effect->capacity * sizeof(D3_WEATHER_POINT));
					m_FreeTracked(effect->drops);
					effect->drops = resizedDrops;
					effect->capacity = k;
					drop = (D3_WEATHER_POINT*) ((char*) effect->drops + effect->count * sizeof(D3_WEATHER_POINT));
					if (effect->count < k) {
						k -= effect->count;
						do {
							drop->x = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->y = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->z = ((float) rand() * 3.0518509447574615e-05f - 0.5f) * 2.0f;
							drop->size = (float) rand() * 7.629627e-06f + 0.25f;
							drop->wind = (float) rand() * 1.5259255e-06f + 0.25f;
							drop->fall = (float) rand() * 1.5259255e-06f + 0.25f;
							drop++;
						} while (--k);
					}
				}
				if (optionMode == D3_WEATHER_SET_COUNT) {
					effect->count = *((int*) args - 1);
				}
				else {
					effect->count_start = effect->count;
					effect->count_end = *((int*) args - 1);
					effect->count_start_tick = effect->tick;
					effect->count_end_tick = va_arg(args, int) + effect->tick;
				}
			}
		}
		optionIndex++;
	} while (optionIndex < optionCount);
	va_end(args);
}

typedef struct {
	float x;
	float y;
	float z;
	float w;
} VEC4;

/* Advances the camera anchor, then integrates the wind drift of every rain
   drop and rebuilds the screen positions. Out-of-range drops are logged and reset. */
/* ADDRESS: GOLD 0x00413f30 */
/* ADDRESS: GOLDTL 0x00415710 */
/* ADDRESS: GOLDDETL 0x00413b10 */
/* ADDRESS: GOLDDE 0x00413f30 */
void d3_UpdateRain(D3_RAIN* rain, float dt)
{
	float* m;
	D3_WEATHER_POINT* s;
	D3_WEATHER_POINT* d;
	VEC4 in;
	VEC4 b;
	float out[16];
	VEC4 u;
	VEC4 t;
	VEC4 w;
	VEC4 transform;
	int iw;
	int ih;
	float d0;
	float d1;
	float d2;
	float wind_x;
	float wind_z;
	float hw;
	float hh;
	float half;
	float cx;
	float cy;
	float num;
	float sv;
	float f;
	float f2;
	float x;
	float* drop_x;
	int i;
	char msg0[0x80];
	char msg1[0x80];
	char msg2[0x80];

	in.x = rain->x - *(float*) (d3_ActiveCamera + 0x84);
	in.y = rain->y - *(float*) (d3_ActiveCamera + 0x88);
	in.z = rain->z - *(float*) (d3_ActiveCamera + 0x8c);
	d3_BuildEulerRotationMatrix(&in.x, out);
	b.x = out[0] * 0.0f + out[4] * 0.0f + out[8] * 2.5f;
	b.y = out[1] * 0.0f + out[5] * 0.0f + out[9] * 2.5f;
	rain->x = *(float*) (d3_ActiveCamera + 0x84);
	rain->y = *(float*) (d3_ActiveCamera + 0x88);
	rain->z = *(float*) (d3_ActiveCamera + 0x8c);
	d0 = rain->px - *(float*) (d3_ActiveCamera + 0x4c);
	d1 = rain->py - *(float*) (d3_ActiveCamera + 0x50);
	d2 = rain->pz - *(float*) (d3_ActiveCamera + 0x54);
	m = (float*) (d3_ActiveCamera + 0x18c);
	transform.x = d0 * m[0] + d1 * m[4] + d2 * m[8];
	transform.y = d0 * m[1] + d1 * m[5] + d2 * m[9];
	transform.z = d0 * m[2] + d1 * m[6] + d2 * m[10];
	transform.x *= 0.0025f;
	transform.y *= 0.0025f;
	transform.z *= 0.0025f;
	rain->px = *(float*) (d3_ActiveCamera + 0x4c);
	rain->py = *(float*) (d3_ActiveCamera + 0x50);
	rain->pz = *(float*) (d3_ActiveCamera + 0x54);
	wind_x = rain->wind_x;
	wind_z = rain->wind_z;
	m = (float*) (d3_ActiveCamera + 0x18c);
	t.x = wind_x * m[0] + wind_z * m[8] + m[4] * 0.0f;
	t.y = wind_x * m[1] + wind_z * m[9] + m[5] * 0.0f;
	t.z = wind_x * m[2] + wind_z * m[10] + m[6] * 0.0f;
	u.x = (m[0] + m[8]) * 0.0f - m[4] * 0.75f;
	u.y = (m[1] + m[9]) * 0.0f - m[5] * 0.75f;
	u.z = (m[2] + m[10]) * 0.0f - m[6] * 0.75f;
	iw = (d3_ViewportRect[2] - d3_ViewportRect[0]) >> 1;
	ih = (d3_ViewportRect[3] - d3_ViewportRect[1]) >> 1;
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportRect[0] + hw;
	cy = (float) d3_ViewportRect[1] + hh;
	s = rain->drops;
	drop_x = &s->x;
	for (i = 0; i < rain->count; drop_x += 10, i++) {
		d = (D3_WEATHER_POINT*) drop_x;
		w.x = t.x * d->wind + u.x * d->fall;
		x = w.x * dt + *drop_x + transform.x + b.x;
		*drop_x = x;
		if (x < -1000.0 || x > 1000.0) {
			sprintf(msg1, "Drop %li: X is %f", (long) i, (double) x);
			sprintf(msg1, "    Rain->WindX: %f    Rain->WindZ: %f", (double) rain->wind_x, (double) rain->wind_z);
			*drop_x = 0;
		}
		while (*drop_x < -1.0) {
			*drop_x += 2.0;
		}
		while (*drop_x >= 1.0) {
			*drop_x -= 2.0;
		}
		w.y = t.y * d->wind + u.y * d->fall;
		d->y = (w.y * dt + transform.y + b.y) + d->y;
		if (d->y < -1000.0 || d->y > 1000.0) {
			sprintf(msg0, "Drop %li: Y is %f", (long) i, (double) d->y);
			sprintf(msg0, "    Rain->WindX: %f    Rain->WindZ: %f", (double) rain->wind_x, (double) rain->wind_z);
			d->y = 0;
		}
		while (d->y < -1.0) {
			d->y += 2.0;
		}
		while (d->y >= 1.0) {
			d->y -= 2.0;
		}
		w.z = t.z * d->wind + u.z * d->fall;
		d->z += w.z * dt + transform.z * 2.0f;
		if (d->z < -1000.0 || d->z > 1000.0) {
			sprintf(msg2, "Drop %li: Z is %f", (long) i, (double) d->z);
			sprintf(msg2, "    Rain->WindX: %f    Rain->WindZ: %f", (double) rain->wind_x, (double) rain->wind_z);
			d->z = 0;
		}
		while (d->z < -1.0) {
			d->z += 2.0;
		}
		while (d->z >= 1.0) {
			d->z -= 2.0;
		}
		num = ((float) rain->count * 0.5f + half * 0.33333334f) * 3.0f;
		f = num / (d->z * 2.0f + 3.0f);
		d->x0 = f * *drop_x + cx;
		d->y0 = cy - f * d->y;
		w.x = (w.x) * (d->size);
		w.y = (w.y) * (d->size);
		w.z = (w.z) * (d->size);
		sv = w.z + d->z;
		f2 = num / (sv * 2.0f + 3.0f);
		d->x1 = (w.x + *drop_x) * f2 + cx;
		d->y1 = cy - (w.y + d->y) * f2;
	}
}

/* ADDRESS: GOLD 0x00414590 */
/* ADDRESS: GOLDTL 0x00415d70 */
/* ADDRESS: GOLDDETL 0x00414170 */
/* ADDRESS: GOLDDE 0x00414590 */
void d3_RenderRainLines(D3_RAIN* l)
{
	int span;
	int rem;
	float dt;
#ifdef REBREW_GOLD
	D3_TL_VERTEX buf[128];
#else
	RAIN_VERTEX* buf;
#endif
	unsigned int color;
	int c1;
	int c2;
	float z;
	D3_WEATHER_POINT* s;
	int i;
	int k;
	int n;
	float fade;
#ifdef REBREW_GOLD
	float left;
	float right;
	float top;
	float bottom;
#endif

#ifdef REBREW_GOLD
	if (l == 0) {
#else
	if (l == 0 || d3_RainVertexBuffer == 0) {
#endif
		return;
	}
	if (l->count_start_tick != l->count_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->count_end_tick) {
			l->count = l->count_end;
		}
		else {
			span = l->count_end_tick - l->count_start_tick;
			rem = l->count_end_tick - (unsigned int) gm_GameTicks;
			l->count = (span - rem) * l->count_end / span + l->count_start * rem / span;
		}
	}
	if (l->wind_start_tick != l->wind_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->wind_end_tick) {
			l->wind_x = l->wind_x_end;
			l->wind_z = l->wind_z_end;
		}
		else {
			span = l->wind_end_tick - l->wind_start_tick;
			rem = l->wind_end_tick - (unsigned int) gm_GameTicks;
			l->wind_x = rem * l->wind_x_start / span + (span - rem) * l->wind_x_end / span;
			l->wind_z = rem * l->wind_z_start / span + (span - rem) * l->wind_z_end / span;
		}
	}
	dt = ((unsigned int) gm_GameTicks - l->tick) * 0.1f;
	l->tick = gm_GameTicks;
	if (l->count == 0) {
		return;
	}
	d3_UpdateRain(l, dt);
#ifdef REBREW_GOLD
	d3d_BeginScene(0, 0, 1);
	d3d_SetBlendAndAlphaState(1, 0, 0);
	n = l->count;
	fade = 1.0f - n * 0.0005f;
	c1 = (128.0f * fade);
	c2 = (fade * 96.0f);
	color = ((((c2 | 0xffff8000) << 8) | c1) << 8) | c1;
	k = 0;
	s = l->drops;
	for (i = 0; i < l->count; s++, i++) {
		left = (float) d3_ViewportRect[0];
		if (s->x0 >= left) {
			right = (float) d3_ViewportRect[2];
			if (s->x0 < right && s->x1 >= left && s->x1 < right) {
				top = (float) d3_ViewportRect[1];
				if (s->y0 >= top) {
					bottom = (float) d3_ViewportRect[3];
					if (s->y0 < bottom && s->y1 >= top && s->y1 < bottom) {
						z = (1.0f - s->z) * 0.025f;
						buf[k].x = s->x0;
						buf[k].y = s->y0;
						buf[k].z = z;
						buf[k].rhw = 1.0f;
						buf[k].u = 0.0f;
						buf[k].v = 0.0f;
						buf[k].color = color;
						buf[k].specular = 0;
						k++;
						buf[k].x = s->x1;
						buf[k].y = s->y1;
						buf[k].z = z;
						buf[k].rhw = 1.0f;
						buf[k].u = 0.0f;
						buf[k].v = 0.0f;
						buf[k].color = color;
						buf[k].specular = 0;
						k++;
					}
				}
			}
		}
		if (k >= 0x80) {
			d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 2, 0x1c4, buf, k, 0x1c);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0x927,
					"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_LINELIST, D3DFVF_TLVERTEX, VertBuff, n, "
					"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
				);
			}
			k = 0;
		}
	}
	if (k != 0) {
		d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 2, 0x1c4, buf, k, 0x1c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0x92c,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_LINELIST, D3DFVF_TLVERTEX, VertBuff, n, "
				"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
			);
		}
	}
	d3d_EndScene();
#else
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x80, 0, 0, 0, 0);
	D3D_DEVICE->vtbl->SetVertexShader(D3D_DEVICE, 0x44);
	D3D_DEVICE->vtbl->SetStreamSource(D3D_DEVICE, 0, RAIN_BUFFER, 0x14);
	n = l->count;
	fade = 1.0f - n * 0.0005f;
	c1 = (128.0f * fade);
	c2 = (fade * 96.0f);
	color = 0x80000000 | ((c2 & 0xff) << 16) | ((c1 & 0xff) << 8) | (c1 & 0xff);
	k = 0;
	s = l->drops;
	for (i = 0; i < l->count; s++, i++) {
		if (k == 0) {
			RAIN_BUFFER->vtbl->Lock(RAIN_BUFFER, 0, 0, (void**) &buf, 0x2000);
		}
		z = (1.0f - s->z) * 0.025f;
		buf[k].x = s->x0;
		buf[k].y = s->y0;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].color = color;
		k++;
		buf[k].x = s->x1;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].color = color;
		k++;
		if (k >= 0x80) {
			RAIN_BUFFER->vtbl->Unlock(RAIN_BUFFER);
			D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 2, 0, k / 2);
			k = 0;
		}
	}
	if (k != 0) {
		RAIN_BUFFER->vtbl->Unlock(RAIN_BUFFER);
		D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 2, 0, k / 2);
	}
	d3_EndScenePass();
#endif
}

/* ADDRESS: GOLD 0x004148f0 */
/* ADDRESS: GOLDTL 0x00416060 */
/* ADDRESS: GOLDDETL 0x00414460 */
/* ADDRESS: GOLDDE 0x004148f0 */
int* d3_CreateSnowEffect(int count)
{
	D3_SNOW* s;
	D3_WEATHER_POINT* f;
	int i;
	int n;
	D3_STYLE flags;
	char* fill;

	s = m_alloc(sizeof(D3_SNOW), "d3t:SnowInfo");
	i = 0;
	if (s == 0) {
		return 0;
	}
	s->count = count;
	s->capacity = count;
	s->count_start = count;
	s->count_end = count;
	s->f_10 = 5;
	s->f_14[0] = 0;
	s->f_14[1] = 0;
	s->f_14[2] = 0;
	s->f_14[3] = 0;
	s->f_14[4] = 0;
	s->f_14[5] = 0;
	s->f_14[6] = 0;
	s->f_14[7] = 0;
	s->f_14[8] = 0;
	s->limit = 0.0f;
	s->f_58 = -1;
	s->wind_x_start = 1.0f;
	s->wind_z_start = 0.0f;
	s->wind_x = 1.0f;
	s->wind_z = 0.0f;
	s->wind_x_end = 1.0f;
	s->wind_z_end = 0.0f;
	s->tick = gm_GameTicks;
	s->count_start_tick = gm_GameTicks;
	s->count_end_tick = gm_GameTicks;
	s->wind_start_tick = gm_GameTicks;
	s->wind_end_tick = gm_GameTicks;
	if (d3_ActiveCamera != 0) {
		s->x = *(float*) (d3_ActiveCamera + 0x84);
		s->y = *(float*) (d3_ActiveCamera + 0x88);
		s->z = *(float*) (d3_ActiveCamera + 0x8c);
		s->px = *(float*) (d3_ActiveCamera + 0x4c);
		s->py = *(float*) (d3_ActiveCamera + 0x50);
		s->pz = *(float*) (d3_ActiveCamera + 0x54);
	}
	if (count < 1) {
		count = 1;
	}
	s->flakes = m_alloc(count * sizeof(D3_WEATHER_POINT), "d3t:SnowFlakeList");
	if (s->flakes == 0) {
		m_FreeTracked(s);
		return 0;
	}
	f = s->flakes;
	for (; i < s->count; i++) {
		count = rand();
		f->x = ((float) count * (1.0f / 32767.0f) - 0.5f) * 2.0f;
		count = rand();
		f->y = ((float) count * (1.0f / 32767.0f) - 0.5f) * 2.0f;
		count = rand();
		f->z = ((float) count * (1.0f / 32767.0f) - 0.5f) * 2.0f;
		count = rand();
		f->size = (float) count * (0.5f / 32767.0f) + 0.75f;
		count = rand();
		f->wind = (float) count * (0.01f / 32767.0f) + 0.025f;
		count = rand();
		f->fall = (float) count * (0.01f / 32767.0f) + 0.025f;
		f++;
	}
	n = 4;
	fill = (char*) &flags;
	/* Block-fill prelude recorded C probes did not emit (archived docs/codegen-walls.md 6b). */
#ifdef NOASM
	{
		char* fill_dst_ = fill;
		int fill_len_ = n;

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fill        ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	flags.bytes.c |= 2;
	s->texture = (int) d3_LoadOrReuseTexture("Schneeflocke", flags.value, 0, 0);
	if (s->texture != 0) {
#if defined(REBREW_GOLD)
		d3_LoadTextureSurface((SCENE_RESOURCE*) s->texture, 0);
#else
		d3_LoadTextureSurface(s->texture);
#endif
	}
	return (int*) s;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00414b50 */
/* ADDRESS: GOLDDE 0x00414b50 */
void d3_DestroySnowEffect(D3_SNOW* snow)
{
	unsigned char* p;
	unsigned char* fp;
	int i;
	int ck;

	i = 0;
	if (snow == 0) {
		return;
	}
	d3_ReleaseTexture((SCENE_RESOURCE*) snow->texture);
	if (snow->flakes != 0) {
		m_FreeTracked(snow->flakes);
		snow->flakes = 0;
	}
	p = (unsigned char*) d3_TextureBank;
	for (; i < d3_TextureBankCount; i++) {
		if (*(int*) (p + 0x40) > 0) {
			if (strnicmp("DC_", (char*) p, 3) == 0 && (p[0x68] & 2) == 0) {
				if (d3d_UsedTexFormat.fourcc == 0 && p[0x7d] > 8) {
					ck = 1;
				}
				else {
					ck = 0;
				}
				if (!d3_SetTextureColorKey((SCENE_RESOURCE*) p, ck)) {
					d3_ReloadTexture((char*) p);
				}
				*(int*) (p + 0x58) = 0;
			}
		}
		p += 0x80;
	}
	d3_ResetFloorTileCache();
	i = 0;
	fp = g_fd7c4c;
	do {
		if (i != d3_CurrentContextIndex && *(int*) (fp - 0x2c) != 0 && *(void**) fp != 0) {
			d3_ReloadFloorTextureMipmaps(*(char**) fp);
		}
		fp += 0x3e0;
		i++;
	} while ((int) fp < ((int) d3_AnimListSentinel + 0xc));
	if (d3_CurrentFloor != 0) {
		d3_ReloadFloorTextureMipmaps((char*) d3_CurrentFloor);
	}
	m_FreeTracked(snow);
}
#else
/* ADDRESS: GOLDTL 0x004162c0 */
/* ADDRESS: GOLDDETL 0x004146c0 */
void d3_DestroySnowEffect(D3_SNOW* snow)
{
	if (snow == 0) {
		return;
	}
	d3_ReleaseTexture(snow->texture);
	if (snow->flakes != 0) {
		m_FreeTracked(snow->flakes);
		snow->flakes = 0;
	}
	m_FreeTracked(snow);
}
#endif

/* ADDRESS: GOLD 0x00414c60 */
/* ADDRESS: GOLDTL 0x00416300 */
/* ADDRESS: GOLDDETL 0x00414700 */
/* ADDRESS: GOLDDE 0x00414c60 */
void d3_SetSnowEffectOptions(D3_SNOW* effect, int optionCount, ...)
{
	D3_WEATHER_POINT* flake;
	D3_WEATHER_POINT* resizedFlakes;
	int* optionCursor;
	int optionIndex;
	int k;
	int remaining;

	optionIndex = 0;
	if (optionCount <= 0) {
		return;
	}
	optionCursor = &optionCount;
	do {
		int optionMode;

		optionMode = *++optionCursor;
		switch (optionMode) {
		case D3_WEATHER_SET_COUNT:
		case D3_WEATHER_FADE_COUNT:
			if (*++optionCursor >= effect->capacity) {
				k = *optionCursor + 100;
				resizedFlakes = m_alloc(k * sizeof(D3_WEATHER_POINT), "d3t:SnowFlakeList");
				if (resizedFlakes == 0) {
					return;
				}
				memcpy(resizedFlakes, effect->flakes, effect->capacity * sizeof(D3_WEATHER_POINT));
				m_FreeTracked(effect->flakes);
				effect->flakes = resizedFlakes;
				effect->capacity = k;
				flake = (D3_WEATHER_POINT*) ((char*) resizedFlakes + effect->count * sizeof(D3_WEATHER_POINT));
				if (effect->count < k) {
					k -= effect->count;
					remaining = k;
					do {
						flake->x = ((float) rand() * 3.051851e-5f - 0.5f) * 2.0f;
						flake->y = ((float) rand() * 3.051851e-5f - 0.5f) * 2.0f;
						flake->z = ((float) rand() * 3.051851e-5f - 0.5f) * 2.0f;
						flake->size = (float) rand() * 1.5259255e-5f + 0.75f;
						flake->wind = (float) rand() * 3.051851e-7f + 0.025f;
						flake->fall = (float) rand() * 3.051851e-7f + 0.025f;
						flake++;
					} while (--remaining);
				}
			}
			if (optionMode == D3_WEATHER_SET_COUNT) {
				effect->count = *optionCursor;
			}
			else {
				effect->count_start = effect->count;
				effect->count_end = *optionCursor;
				effect->count_start_tick = effect->tick;
				effect->count_end_tick = *++optionCursor + effect->tick;
			}
			break;
		case D3_WEATHER_FADE_WIND:
			effect->wind_x_end = (float) *++optionCursor * 0.001f;
			effect->wind_x_start = effect->wind_x;
			effect->wind_z_start = effect->wind_z;
			effect->wind_z_end = (float) *++optionCursor * 0.001f;
			effect->wind_start_tick = effect->tick;
			effect->wind_end_tick = *++optionCursor + effect->tick;
			break;
		case D3_WEATHER_RAISE_LIMIT:
			optionMode = *++optionCursor;
			effect->limit = MAX(effect->limit, (float) optionMode * 2500.0f);
			break;
		}
		optionIndex++;
	} while (optionIndex < optionCount);
}

#if defined(REBREW_GOLD)
/* Native Gold camera, viewport and unit-float loads. */
#define d3_ViewportLeft (*(int*) d3_ViewportRect)
#define d3_ViewportTop (*(int*) ((char*) d3_ViewportRect + 0x4))
#define d3_ViewportRight (*(int*) ((char*) d3_ViewportRect + 0x8))
#define d3_ViewportBottom (*(int*) ((char*) d3_ViewportRect + 0xc))
static const float flt_1 = 1.0f;
#define flt_1_0 flt_1
#endif

/* Rotates the camera position into the view matrix, then rebuilds the screen
 * position and the two extrusion points of every record (stride 0x28) in the
 * emitter's track list. */
/* ADDRESS: GOLD 0x00414ea0 */
/* ADDRESS: GOLDTL 0x00416540 */
/* ADDRESS: GOLDDETL 0x00414940 */
/* ADDRESS: GOLDDE 0x00414ea0 */
void d3_UpdateSnowFlakes(D3_SNOW* self, float dt)
{
	float in[4];
	float dv0;
	float dv1;
	float dv2;
	float v[4];
	float x0;
	int iw;
	int ih;
	float out[16];
	char* cam2;
	float* r;
	float move[4];
	float t[4];
	float u[4];
	float b[4];
	float hw;
	float hh;
	float half;
	float cx;
	float cy;
	float s;
	float w;
	float s7;
	int i;

	in[0] = self->x - *(float*) (d3_ActiveCamera + 0x84);
	in[1] = self->y - *(float*) (d3_ActiveCamera + 0x88);
	in[2] = self->z - *(float*) (d3_ActiveCamera + 0x8c);
	d3_BuildEulerRotationMatrix(in, out);
	v[0] = 0.0f;
	v[1] = 0.0f;
	v[2] = 1.9f;
	b[0] = v[0] * out[0] + v[1] * out[4] + v[2] * out[8];
	self->x = *(float*) (d3_ActiveCamera + 0x84);
	self->y = *(float*) (d3_ActiveCamera + 0x88);
	self->z = *(float*) (d3_ActiveCamera + 0x8c);
	b[1] = v[0] * out[1] + v[1] * out[5] + v[2] * out[9];
	dv0 = self->px - *(float*) (d3_ActiveCamera + 0x4c);
	dv1 = self->py - *(float*) (d3_ActiveCamera + 0x50);
	dv2 = self->pz - *(float*) (d3_ActiveCamera + 0x54);
	move[0] = *(float*) (d3_ActiveCamera + 0x1ac) * dv2 + *(float*) (d3_ActiveCamera + 0x19c) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x18c) * dv0;
	move[1] = *(float*) (d3_ActiveCamera + 0x1b0) * dv2 + *(float*) (d3_ActiveCamera + 0x1a0) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x190) * dv0;
	move[2] = *(float*) (d3_ActiveCamera + 0x1b4) * dv2 + *(float*) (d3_ActiveCamera + 0x1a4) * dv1 +
			  *(float*) (d3_ActiveCamera + 0x194) * dv0;
	s = 0.0025f;
	move[0] *= s;
	move[1] *= s;
	move[2] *= s;
	*(int*) &self->px = *(int*) (d3_ActiveCamera + 0x4c);
	*(int*) &self->py = *(int*) (d3_ActiveCamera + 0x50);
	*(int*) &self->pz = *(int*) (d3_ActiveCamera + 0x54);
	cam2 = d3_ActiveCamera;
#define d3_ActiveCamera cam2
	dv0 = self->wind_x;
	dv1 = self->wind_z;
	v[0] = dv0;
	v[1] = 0.0f;
	v[2] = dv1;
	iw = ((d3_ViewportRight - d3_ViewportLeft) >> 1);
	ih = ((d3_ViewportBottom - d3_ViewportTop) >> 1);
	t[0] = v[0] * *(float*) (d3_ActiveCamera + 0x18c) + v[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	t[1] = v[0] * *(float*) (d3_ActiveCamera + 0x190) + v[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	t[2] = v[0] * *(float*) (d3_ActiveCamera + 0x194) + v[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b4);
	v[0] = 0.0f;
	v[1] = -1.0f;
	v[2] = 0.0f;
	u[0] = v[0] * *(float*) (d3_ActiveCamera + 0x18c) + v[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	u[1] = v[0] * *(float*) (d3_ActiveCamera + 0x190) + v[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	u[2] = v[0] * *(float*) (d3_ActiveCamera + 0x194) + v[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   v[2] * *(float*) (d3_ActiveCamera + 0x1b4);
#undef d3_ActiveCamera
	hw = (float) iw;
	hh = (float) ih;
	half = (hw > hh) ? hw : hh;
	cx = (float) d3_ViewportLeft + hw;
	cy = (float) d3_ViewportTop + hh;
	i = 0;
	r = &self->flakes->x;
	while (i < self->count) {
		x0 = (u[0] * r[5] + t[0] * r[4]) * dt + r[0] + move[0] + b[0];
		r[0] = x0;
		if (x0 < (-1.0)) {
			do {
				r[0] += 2.0;
			} while (r[0] < (-1.0));
		}
		if (r[0] >= 1.0) {
			do {
				r[0] -= 2.0;
			} while (r[0] >= 1.0);
		}
		x0 = (u[1] * r[5] + t[1] * r[4]) * dt + r[1] + move[1] + b[1];
		r[1] = x0;
		if (r[1] < (-1.0)) {
			do {
				r[1] += 2.0;
			} while (r[1] < (-1.0));
		}
		if (r[1] >= 1.0) {
			do {
				r[1] -= 2.0;
			} while (r[1] >= 1.0);
		}
		x0 = (u[2] * r[5] + t[2] * r[4]) * dt + (move[2] + move[2]);
		x0 += r[2];
		r[2] = x0;
		if (r[2] < (-1.0f)) {
			do {
				r[2] += 2.0f;
			} while (r[2] < (-1.0f));
		}
		if (r[2] >= 1.0f) {
			do {
				r[2] -= 2.0f;
			} while (r[2] >= 1.0f);
		}
		s = (half * 3.0f) / (r[2] + r[2] + 3.0f);
		r[6] = s * r[0] + cx;
		s7 = cy - s * r[1];
		r[7] = s7;
		w = (1.0f - r[2]) * 13.5f + 1.0f;
		w *= r[3];
		r[8] = r[6] + w;
		r[9] = w + s7;
		r += 10;
		i++;
	}
}

/* ADDRESS: GOLD 0x00415380 */
/* ADDRESS: GOLDTL 0x00416a20 */
/* ADDRESS: GOLDDETL 0x00414e20 */
/* ADDRESS: GOLDDE 0x00415380 */
void d3_RenderSnowLines(D3_SNOW* l)
{
	int span;
	int rem;
	float dt;
	float z;
#ifdef REBREW_GOLD
	D3_TL_VERTEX buf[192];
#else
	SNOW_VERTEX* buf;
#endif
	D3_WEATHER_POINT* s;
	int i;
	int k;
	if (l == 0) {
		return;
	}
	if (l->count_start_tick != l->count_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->count_end_tick) {
			l->count = l->count_end;
		}
		else {
			span = l->count_end_tick - l->count_start_tick;
			rem = l->count_end_tick - (unsigned int) gm_GameTicks;
			l->count = (span - rem) * l->count_end / span + l->count_start * rem / span;
		}
	}
	if (l->wind_start_tick != l->wind_end_tick) {
		if ((unsigned int) gm_GameTicks >= l->wind_end_tick) {
			l->wind_x = l->wind_x_end;
			l->wind_z = l->wind_z_end;
		}
		else {
			span = l->wind_end_tick - l->wind_start_tick;
			rem = l->wind_end_tick - (unsigned int) gm_GameTicks;
			l->wind_x = rem * l->wind_x_start / span + (span - rem) * l->wind_x_end / span;
			l->wind_z = rem * l->wind_z_start / span + (span - rem) * l->wind_z_end / span;
		}
	}
	dt = ((unsigned int) gm_GameTicks - l->tick) * 0.1f;
	l->tick = gm_GameTicks;
	d3_UpdateSnowFlakes(l, dt);
#ifdef REBREW_GOLD
	d3d_BeginScene(0, 0, 1);
	d3d_SetBlendAndAlphaState(1, 1, 0);
	d3d_LastResult = D3D_DEVICE_VTBL->SetTexture(d3d_Device, 0, *(void**) (l->texture + 0x64));
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3_tools\\d3_tools.c",
			0xb7e,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, Snow->Texture->surftext)"
		);
	}
	k = 0;
	for (i = 0, s = l->flakes; i < l->count; s++, i++) {
		if ((float) d3_ViewportRect[0] <= s->x0 && (float) d3_ViewportRect[2] > s->x1 &&
			(float) d3_ViewportRect[1] <= s->y0 && (float) d3_ViewportRect[3] > s->y1) {
			z = (1.0f - s->z) * 0.025f;
			buf[k].x = (s->x0 + s->x1) * 0.5f;
			buf[k].y = s->y0;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 0.5f;
			buf[k].v = 0.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
			buf[k].x = s->x1;
			buf[k].y = s->y1;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 1.0f;
			buf[k].v = 1.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
			buf[k].x = s->x0;
			buf[k].y = s->y1;
			buf[k].z = z;
			buf[k].rhw = 1.0f;
			buf[k].u = 0.0f;
			buf[k].v = 1.0f;
			buf[k].color = 0x50646464;
			buf[k].specular = 0;
			k++;
		}
		if (k >= 0xc0) {
			d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 4, 0x1c4, buf, k, 0x1c);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xba8,
					"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, VertBuff, n, "
					"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
				);
			}
			k = 0;
		}
	}
	if (k != 0) {
		d3d_LastResult = D3D_DEVICE_VTBL->DrawPrimitive(d3d_Device, 4, 0x1c4, buf, k, 0x1c);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xbad,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, VertBuff, n, "
				"D3DDP_DONOTLIGHT|D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS)"
			);
		}
	}
	d3d_EndScene();
#else
	d3_BeginScenePass(0, 0, 0);
	d3_SetRenderMaterialState(0x7f, 1, 0, 0, 0);
	D3D_DEVICE->vtbl->SetVertexShader(D3D_DEVICE, 0x144);
	D3D_DEVICE->vtbl->SetStreamSource(D3D_DEVICE, 0, SNOW_BUFFER, 0x1c);
	D3D_DEVICE->vtbl->SetIndices(D3D_DEVICE, 0, *(unsigned int*) (l->texture + 0x50));
	k = 0;
	for (i = 0, s = l->flakes; i < l->count; s++, i++) {
		if (k == 0) {
			SNOW_BUFFER->vtbl->Lock(SNOW_BUFFER, 0, 0, (void**) &buf, 0x2000);
		}
		z = (1.0f - s->z) * 0.025f;
		buf[k].x = (s->x0 + s->x1) * 0.5f;
		buf[k].y = s->y0;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 0.5f;
		buf[k].v = 0.0f;
		buf[k].color = 0x50646464;
		k++;
		buf[k].x = s->x1;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 1.0f;
		buf[k].v = 1.0f;
		buf[k].color = 0x50646464;
		k++;
		buf[k].x = s->x0;
		buf[k].y = s->y1;
		buf[k].z = z;
		buf[k].rhw = 1.0f;
		buf[k].u = 0.0f;
		buf[k].v = 1.0f;
		buf[k].color = 0x50646464;
		k++;
		if (k >= 0xc0) {
			SNOW_BUFFER->vtbl->Unlock(SNOW_BUFFER);
			D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 4, 0, k / 3);
			k = 0;
		}
	}
	if (k != 0) {
		SNOW_BUFFER->vtbl->Unlock(SNOW_BUFFER);
		D3D_DEVICE->vtbl->DrawPrimitive(D3D_DEVICE, 4, 0, k / 3);
	}
	d3_EndScenePass();
#endif
}

/* Native Gold emitter count/color precede the add-on fields by eight bytes. */
#if defined(REBREW_GOLD)
#define D3_PARTICLE_COUNT_OFFSET 0xd0
#define D3_PARTICLE_COLOR_OFFSET 0xc8
#else
#define D3_PARTICLE_COUNT_OFFSET 0xd8
#define D3_PARTICLE_COLOR_OFFSET 0xd0
#endif

/* Particle-system update: advances, reflects, recolors or respawns each of
 * P->count particles (stride 0x54) from E = P->particles. Returns 1 when the
 * update ran; P+0x20 bit 1 is set when no active particle was updated. */
/* ADDRESS: GOLDTL 0x00416d50 */
/* ADDRESS: GOLDDETL 0x00415150 */
/* ADDRESS: GOLDDE 0x004156a0 */
char d3_UpdateParticleSystem(unsigned char* P, int pos)
{
	unsigned char* P_local = P;
	float normal[4]; /* 16-byte slot: d3_NormalizeVector normalizes v3[0..2] */
	unsigned char* E;
	int spawned;
	int killed;
	int i;
	unsigned int d;
	float ratio;
	float f, vx, vy, vz, nlen, len;

	spawned = 0;
	killed = 0;
	*(unsigned*) (P_local + 0x20) &= ~2u;
	ratio = *(float*) (P_local + 0x10) / (2.0f * *(float*) (P_local + 0xc) + *(float*) (P_local + 4));
	E = *(unsigned char**) (P_local + 0x28);

	for (i = 0; i < *(int*) (P_local + D3_PARTICLE_COUNT_OFFSET); i++, E += 0x54) {
		if ((*(unsigned*) (P_local + 0x20) & 1u) == 0 &&
			((E[0x51] & 1u) != 0 || (unsigned) spawned >= *(unsigned*) (P_local + 0x24))) {
			if ((E[0x51] & 1u) == 0) {
				continue;
			}

			d = (unsigned int) pos - *(unsigned int*) (E + 0x30);
			f = (float) d * 0.33333334f;
			*(int*) (E + 0x30) = pos;
			vx = f * *(float*) E + *(float*) (E + 0x38);
			*(float*) (E + 0x38) = f * *(float*) E + *(float*) (E + 0x38);
			vy = f * *(float*) (E + 4) + *(float*) (E + 0x3c);
			*(float*) (E + 0x3c) = f * *(float*) (E + 4) + *(float*) (E + 0x3c);
			vz = f * *(float*) (E + 8) + *(float*) (E + 0x40);
			*(float*) (E + 0x40) = f * *(float*) (E + 8) + *(float*) (E + 0x40);
			len = sqrt(
				*(float*) E * *(float*) E + *(float*) (E + 4) * *(float*) (E + 4) +
				*(float*) (E + 8) * *(float*) (E + 8)
			);
			nlen = len;
			if (!((float) sqrt(vz * vz + vy * vy + vx * vx) <= *(float*) (P_local + 0xc)) ||
				!(nlen > *(float*) (P_local + 0x14))) {
				*(float*) (E + 4) = *(float*) (E + 4) - f * *(float*) (P_local + 0x1c);
			}
			else {
				normal[0] = vx;
				normal[1] = vy;
				normal[2] = vz;
				d3_NormalizeVector(normal);
				if (normal[1] < 0.0f) {
					E[0x51] &= ~1u;
				}
				else {
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x38) = radius * normal[0];
					}
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x3c) = radius * normal[1];
					}
					{
						float radius = *(float*) (P_local + 0xc);
						*(float*) (E + 0x40) = radius * normal[2];
					}
					f = (normal[2] * *(float*) (E + 8) + (normal[1] * *(float*) (E + 4) + normal[0] * *(float*) E)) *
						-2.0f;
					vx = normal[0] * f + *(float*) E;
					*(float*) E = vx;
					vy = normal[1] * f + *(float*) (E + 4);
					*(float*) (E + 4) = vy;
					vz = normal[2] * f + *(float*) (E + 8);
					*(float*) (E + 8) = normal[2] * f + *(float*) (E + 8);
					if (nlen > *(float*) (P_local + 0x14)) {
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) E = damping * vx;
						}
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) (E + 4) = damping * vy;
						}
						{
							float damping = *(float*) (P_local + 0x18);
							*(float*) (E + 8) = damping * vz;
						}
					}
				}
			}

			f = MIN(1.0f, 0.2f + MAX(0.0f, *(float*) (E + 0x3c) / *(float*) (P_local + 4))) * 255.0f;
			*(float*) (E + 0x10) = f;
			if (f > 0.0 && *(float*) (E + 0x3c) > 0.0f) {
				E[0x4f] = f;
			}
			else {
				E[0x51] &= ~1u;
			}
			killed++;
			continue;
		}

		*(float*) (E + 0x38) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x3c) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x40) = (float) (rand() * 3.0518509e-05f * 10.0) - 5.0f;
		*(float*) (E + 0x38) += *(float*) (P_local + 0);
		{
			float velY = *(float*) (P_local + 4);
			*(float*) (E + 0x3c) = velY + *(float*) (E + 0x3c);
		}
		*(float*) (E + 0x40) += *(float*) (P_local + 8);
		*(float*) (E + 4) = -(*(float*) (P_local + 4) - *(float*) (P_local + 0xc));
		*(float*) E =
			(rand() * 3.0518509e-05f) * ((2.0f * *(float*) (P_local + 0xc)) + (2.0f * *(float*) (P_local + 0xc))) -
			(2.0f * *(float*) (P_local + 0xc));
		*(float*) (E + 8) =
			(rand() * 3.0518509e-05f) * ((2.0f * *(float*) (P_local + 0xc)) + (2.0f * *(float*) (P_local + 0xc))) -
			(2.0f * *(float*) (P_local + 0xc));
		*(float*) E *= ratio;
		{
			float r = ratio;
			*(float*) (E + 4) = r * *(float*) (E + 4);
		}
		{
			float r = ratio;
			*(float*) (E + 8) = r * *(float*) (E + 8);
		}
		*(int*) (E + 0x4c) = *(int*) (P_local + D3_PARTICLE_COLOR_OFFSET);
		*(float*) (E + 0x10) = 255.0f;
		*(float*) (E + 0x48) = *(float*) (P_local + 0xe4);
		*(int*) (E + 0x30) = pos;
		E[0x51] |= 1u;
		spawned++;
	}

	*(unsigned*) (P_local + 0x20) &= ~1u;
	if (killed == 0) {
		*(unsigned*) (P_local + 0x20) |= 2u;
	}
	return 1;
}

#if defined(REBREW_GOLD)
#define D3_OBJECT_SUBSYSTEM_OFFSET 0x10
#else
#define D3_OBJECT_SUBSYSTEM_OFFSET 0x318
#endif

/* ADDRESS: GOLD 0x00415ad0 */
/* ADDRESS: GOLDDETL 0x00415580 */
/* ADDRESS: GOLDDE 0x00415ad0 */
void* d3_CreateObjectParticleEffect(
	char* e,
	const char* name,
	unsigned char flag,
	int kind,
	void* posArg,
	int n,
	int unused,
	float aArg,
	float p0Arg,
	float p1Arg,
	float p2Arg,
	float p3Arg
)
{
	float* pos = posArg;
	D3_PARTICLE_EMITTER* s;
	Bytes4 f;

	s = 0;
	if (e != 0 && *(char**) (e + 0x1cc) != 0 && *(char**) (*(char**) (e + 0x1cc) + D3_OBJECT_SUBSYSTEM_OFFSET) != 0) {
		memset(&f, 0, sizeof(f));
		f.a = 0x7f;
		f.c = (flag & 1) | 2;
		s = (D3_PARTICLE_EMITTER*)
			d3_CreateParticleSystem(n, name, f, aArg, (int) e, (void (*)(void)) d3_UpdateParticleSystem);
		if (s != 0) {
			d3_SetEffectPosition((char*) s, (float*) d3_ZeroVec4);
			s->f_0 = pos[0];
			s->f_4 = pos[1];
			s->f_8 = pos[2];
			s->tickOrColor.s32 = 2;
			s->f_c = *(float*) (*(char**) (*(char**) (e + 0x1cc) + D3_OBJECT_SUBSYSTEM_OFFSET) + 0x1d4);
			s->f_4 = s->f_c + s->f_4;
			s->f_10 = p0Arg;
			s->f_14 = p1Arg;
			s->f_18 = p2Arg;
			s->f_1c = p3Arg;
			s->colorBaseAndRandomMask.s32 = kind;
			s->f_c = s->f_c * 0.75f;
		}
	}
	return s;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
static const double dbl_9_6 = 9.6f;
static const double dbl_2_div_9 = 0.2222222222222222;
static const double dbl_2_div_7 = 0.2857142857142857;

/* ADDRESS: GOLDTL 0x00417270 */
void d3_InitLensFlareParticles(D3_PARTICLE_EMITTER* emitter, float gravity, float alpha_decay_rate, float floor_height)
{
	int particle_index;
	D3_PARTICLE* particle;

	emitter->f_0 = gravity;
	emitter->f_4 = alpha_decay_rate;
	emitter->f_8 = floor_height;
	particle = (D3_PARTICLE*) emitter->particles;
	for (particle_index = 0; particle_index < emitter->particleCapacity; particle_index++) {
		particle->flags.all &= 0xfe;
		particle->red = (rand() & 0x3f) - 0x42;
		particle->green = (rand() & 0x3f) + 0x64;
		particle->blue = (rand() & 0x3f) + 0x32;
		particle++;
	}
}

/* ADDRESS: GOLDTL 0x004172e0 */
unsigned char d3_UpdateLensFlareParticles(D3_PARTICLE_EMITTER* emitter, unsigned int current_tick)
{
	float delta_time;
	int particle_index;
	D3_PARTICLE* particle;

	particle_index = 0;
	if (emitter->f_20.s32 != 0) {
		particle = (D3_PARTICLE*) emitter->particles;
		emitter->f_20.s32 = 0;
		for (; particle_index < emitter->particleCapacity; particle_index++, particle++) {
			if (!(particle->flags.all & 1)) {
				particle->position[0] = (((float) ((((float) rand()) * 3.051851e-5f) * 4.0)) - 2.0f);
				particle->position[1] = (((float) ((((float) rand()) * 3.051851e-5f) * 3.0)) - 1.5f);
				particle->position[2] = (((float) ((((float) rand()) * 3.051851e-5f) * 4.0)) - 2.0f);
				particle->velocity[0] = (((float) ((((float) rand()) * 3.051851e-5f) * 10.0)) - 5.0f);
				particle->velocity[1] = (((((float) rand()) * 3.051851e-5f) * 4.0f) + 0.5f);
				particle->velocity[2] = ((float) ((((float) rand()) * 3.051851e-5f) * dbl_9_6)) - 4.8f;
				particle->direction[0] = ((rand() & 0x7f) + 0x7f);
				particle->size = ((((float) rand()) * 3.051851e-5f) + 1.0f);
				particle->flags.all |= 1;
				particle->tick = current_tick;
			}
		}
	}
	particle = (D3_PARTICLE*) emitter->particles;
	for (particle_index = 0; particle_index < emitter->particleCapacity; particle_index++, particle++) {
		if (particle->flags.all & 1) {
			delta_time = (float) (current_tick - particle->tick) * 0.33333334f;
			particle->tick = current_tick;
			particle->position[0] = delta_time * particle->velocity[0] + particle->position[0];
			particle->position[1] = delta_time * particle->velocity[1] + particle->position[1];
			particle->position[2] = delta_time * particle->velocity[2] + particle->position[2];
			if (particle->position[1] < emitter->f_8) {
				particle->position[1] = emitter->f_8;
				particle->velocity[1] = particle->velocity[1] * -0.37f;
				particle->velocity[0] = particle->velocity[0] - particle->velocity[0] * 0.61f;
				particle->velocity[2] = particle->velocity[2] - particle->velocity[2] * 0.59f;
			}
			else {
				particle->velocity[1] = particle->velocity[1] - delta_time * emitter->f_0;
			}
			particle->direction[0] = particle->direction[0] - delta_time * emitter->f_4;
			if (particle->direction[0] > 0.0) {
				particle->alpha = (int) particle->direction[0];
			}
			else {
				particle->flags.all = particle->flags.all & 0xfe;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00417530 */
void d3_ResetParticleEmitter(D3_PARTICLE_EMITTER* o, float f, float v)
{
	int i;
	D3_PARTICLE* p;

	o->f_0 = f;
	o->f_4 = v;
	p = (D3_PARTICLE*) o->particles;
	for (i = 0; i < o->particleCapacity; i++) {
		p->flags.all &= ~1;
		p++;
	}
}

static const double dbl_0_25 = 0.25;

/* ADDRESS: GOLDTL 0x00417570 */
unsigned char d3_UpdateParticleEmitter(D3_PARTICLE_EMITTER* obj, int now)
{
	char* rec;
	int i;
	unsigned int dt;
	float f1;
	float fv;
	unsigned char flags;

	rec = obj->particles;
	i = 0;
	if (obj->particleCapacity > 0) {
		do {
			flags = *(unsigned char*) (rec + 0x51);
			if (flags & 1) {
				dt = now - *(int*) (rec + 0x30);
				*(int*) (rec + 0x30) = now;
				f1 = dt * 0.33333334f;
				*(float*) (rec + 0x38) = f1 * *(float*) rec + *(float*) (rec + 0x38);
				*(float*) (rec + 0x3c) = f1 * *(float*) (rec + 4) + *(float*) (rec + 0x3c);
				*(float*) (rec + 0x40) = f1 * *(float*) (rec + 8) + *(float*) (rec + 0x40);
				*(float*) (rec + 0x10) -= f1 * obj->f_4;
				if (*(float*) (rec + 0x10) > 0.0) {
					*(unsigned char*) (rec + 0x4f) = (unsigned char) *(float*) (rec + 0x10);
				}
				else {
					*(unsigned char*) (rec + 0x51) = flags & 0xfe;
				}
			}
			else {
				*(float*) (rec + 0x38) =
					(obj->f_e4.f32 * dbl_2_div_7 + obj->f_e4.f32 * dbl_2_div_7) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_7;
				*(float*) (rec + 0x3c) =
					(obj->f_e4.f32 * dbl_2_div_9 + obj->f_e4.f32 * dbl_2_div_9) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_9;
				*(float*) (rec + 0x40) =
					(obj->f_e4.f32 * dbl_2_div_7 + obj->f_e4.f32 * dbl_2_div_7) * (rand() * 3.051851e-5f) -
					obj->f_e4.f32 * dbl_2_div_7;
				*(float*) rec =
					(obj->f_0 * dbl_0_25 + obj->f_0 * dbl_0_25) * (rand() * 3.051851e-5f) - obj->f_0 * dbl_0_25;
				*(float*) (rec + 4) = rand() * 3.051851e-5f - 0.5 + obj->f_0;
				*(float*) (rec + 8) =
					(obj->f_0 * dbl_0_25 + obj->f_0 * dbl_0_25) * (rand() * 3.051851e-5f) - obj->f_0 * dbl_0_25;
				*(unsigned char*) (rec + 0x4e) = rand() & 0x3f;
				*(unsigned char*) (rec + 0x4d) = rand() & 0x3f;
				*(unsigned char*) (rec + 0x4c) = rand() & 0x3f;
				*(float*) (rec + 0x10) = (float) (rand() & 0x3f);
				fv = obj->f_e4.f32 - 2.0f;
				*(float*) (rec + 0x48) = (fv + fv) * (rand() * 3.051851e-5f) - fv + obj->f_e4.f32;
				*(int*) (rec + 0x30) = now;
				*(unsigned char*) (rec + 0x51) |= 1;
			}
			i++;
			rec += 0x54;
		} while (i < obj->particleCapacity);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004177d0 */
int* d3_CreateLensFlareEmitter(int a1, int n)
{
	Bytes4 f;
	float v[4];
	int* s;

	memset(&f, 0, sizeof(f));
	f.c |= 2;
	f.a = 0x7f;
	s = d3_CreateParticleSystem(n, "Ref-Map-Linse", f, 7.0f, a1, (void (*)(void)) d3_UpdateLensFlareParticles);
	if (s != 0) {
		v[0] = -37.0f;
		v[1] = 35.0f;
		v[2] = 0.0f;
		v[3] = 0.0f;
		d3_InitLensFlareParticles((D3_PARTICLE_EMITTER*) s, 0.9f, 4.0f, -5.0f);
		d3_SetEffectPosition((char*) s, v);
	}
	return s;
}
#endif

#define EMITTER ((D3_PARTICLE_EMITTER*) emitter)

/* Update the animated particle records of an emitter.  Each active record
 * integrates its position, ages the elapsed timer and re-seeds itself when it
 * expires; the live records are counted and, once the emitter is enabled, the
 * free records up to half its capacity are seeded and the dirty flag cleared. */
/* ADDRESS: GOLD 0x00415bb0 */
/* ADDRESS: GOLDTL 0x00417870 */
/* ADDRESS: GOLDDETL 0x00415670 */
/* ADDRESS: GOLDDE 0x00415bb0 */
char d3_UpdateBloodSprayParticles(char* emitter, int timeNow)
{
	D3_PARTICLE* rec;
	char* base;
	int count;
	int half;
	int i;
	unsigned int t;
	float v;
	float f;

	half = (EMITTER->f_20.u32 >> 1);
	count = 0;
	base = EMITTER->particles;
	for (i = 0; i < EMITTER->particleCapacity; i++) {
		rec = (D3_PARTICLE*) base + i;
		if (rec->flags.all & 1) {
			t = (timeNow - ((D3_PARTICLE*) EMITTER->particles + i)->tick);
			v = (float) t * 0.001f;
			((D3_PARTICLE*) EMITTER->particles + i)->position[0] =
				((D3_PARTICLE*) EMITTER->particles + i)->direction[0] +
				((D3_PARTICLE*) EMITTER->particles + i)->velocity[0];
			((D3_PARTICLE*) EMITTER->particles + i)->position[1] =
				((D3_PARTICLE*) EMITTER->particles + i)->direction[1] +
				((D3_PARTICLE*) EMITTER->particles + i)->velocity[1];
			((D3_PARTICLE*) EMITTER->particles + i)->position[2] =
				((D3_PARTICLE*) EMITTER->particles + i)->direction[2] + *(float*) (EMITTER->particles + i * 0x54 + 8);
			((D3_PARTICLE*) EMITTER->particles + i)->size = 0.8f * v + ((D3_PARTICLE*) EMITTER->particles + i)->size;
			((D3_PARTICLE*) EMITTER->particles + i)->velocity[1] =
				((D3_PARTICLE*) EMITTER->particles + i)->velocity[1] - v;
			if (((D3_PARTICLE*) EMITTER->particles + i)->position[1] < -10.0) {
				rec->flags.all &= 0xfe;
			}
			rec->direction[0] = rec->position[0];
			rec->direction[1] = rec->position[1];
			rec->direction[2] = rec->position[2];
			f = rec->position[1] * 1.5f + 50.0f;
			if (0.0f > f) {
				f = 0.0f;
			}
			rec->alpha = (int) f;
		}
		if (!(rec->flags.all & 1)) {
			count++;
		}
	}
	if (!(EMITTER->f_20.s32 & 1) && count >= EMITTER->particleCapacity) {
		return 0;
	}
	if ((EMITTER->f_20.s32 & 1) != 0 && count > half) {
		rec = (D3_PARTICLE*) EMITTER->particles;
		for (i = 0; i < EMITTER->particleCapacity; i++, rec++) {
			if (i >= half) {
				break;
			}
			if (!(rec->flags.all & 1)) {
				rec->flags.all |= 1;
				rec->position[0] = (float) rand() * 3.0518509447574615e-05f - 0.5f;
				rec->position[1] = (EMITTER->f_4 + 1.0f) * (float) rand() * 3.0518509447574615e-05f + EMITTER->f_c;
				rec->position[2] = (float) rand() * 3.0518509447574615e-05f - 0.5f;
				rec->velocity[0] = (float) rand() * EMITTER->f_4 * 6.10370189e-05f - EMITTER->f_4;
				v = (rec->position[1] - 55.0f) * EMITTER->f_8;
				rec->velocity[1] = v - ((float) rand() * 3.05185108e-06f + 0.2f);
				rec->velocity[2] = ((rec->position[1] - 55.0f) + rec->velocity[1]) * EMITTER->f_0 +
								   (float) rand() * 1.5259255e-6f + 0.4f;
				rec->tick = timeNow;
				rec->size = EMITTER->f_e4.f32;
				rec->direction[0] = rec->position[0];
				rec->direction[1] = rec->position[1];
				rec->direction[2] = rec->position[2];
				f = rec->position[1] * 1.5f + 50.0f;
				if (0.0f > f) {
					f = 0.0f;
				}
				rec->alpha = (int) f;
			}
		}
		EMITTER->f_20.s32 &= ~1;
	}
	return 1;
}

#undef EMITTER

/* ADDRESS: GOLD 0x00415e90 */
/* ADDRESS: GOLDTL 0x00417b50 */
/* ADDRESS: GOLDDETL 0x00415950 */
/* ADDRESS: GOLDDE 0x00415e90 */
int* d3_SpawnBlutEffect(
	int attached_scene_object,
	int mode,
	int z_velocity_scale,
	int spray_speed_spread,
	int y_velocity_scale,
	int vertical_spawn_base
)
{
	Bytes4 flags;
	int* result;
	int particle_index;

	memset(&flags, 0, sizeof(flags));
	flags.c |= 2;
	flags.a = 0x7f;
	result = d3_CreateParticleSystem(
		200,
		"Blut",
		flags,
		1.0f,
		attached_scene_object,
		(void (*)(void)) d3_UpdateBloodSprayParticles
	);
	if (result != 0) {
		result[8] = mode * 2 | 1;
		result[0] = z_velocity_scale;
		result[1] = spray_speed_spread;
		result[2] = y_velocity_scale;
		result[3] = vertical_spawn_base;
		for (particle_index = 0; particle_index < ((D3_PARTICLE_EMITTER*) result)->particleCapacity; particle_index++) {
			*((unsigned char*) result[10] + particle_index * 0x54 + 0x51) &= 0xfe;
		}
	}
	return result;
}

/* ADDRESS: GOLD 0x00415f30 */
/* ADDRESS: GOLDTL 0x00417bf0 */
/* ADDRESS: GOLDDETL 0x004159f0 */
/* ADDRESS: GOLDDE 0x00415f30 */
int d3_UpdateExplosionParticles(D3_PARTICLE_EMITTER* track, unsigned int tick)
{
	D3_PARTICLE* keyframes;
	float progress;
	int keyframe_index;

	keyframes = (D3_PARTICLE*) track->particles;
	progress = (float) (tick - keyframes->tick) / (float) track->f_20.u32;
	if (progress >= 0.0 && progress <= 1.0) {
		progress = 1.0f - ((float) cos((progress + 1.0f) * 1.5707964f) + 1.0f);
		for (keyframe_index = 0; keyframe_index < track->particleCapacity; keyframe_index++) {
			keyframes[keyframe_index].position[0] = progress * keyframes[keyframe_index].direction[0];
			keyframes[keyframe_index].position[1] = (keyframes[keyframe_index].direction[1] + track->f_8) * progress;
			keyframes[keyframe_index].position[2] = progress * keyframes[keyframe_index].direction[2];
			keyframes[keyframe_index].size = (progress * 0.4f + 1.0f) * track->f_e4.f32;
			keyframes[keyframe_index].alpha = ((1.0f - progress) * 255.0f);
		}
	}
	return tick < ((D3_PARTICLE*) track->particles)->tick + track->f_20.u32;
}

/* ADDRESS: GOLD 0x00416040 */
/* ADDRESS: GOLDTL 0x00417d00 */
/* ADDRESS: GOLDDETL 0x00415b00 */
/* ADDRESS: GOLDDE 0x00416040 */
int* d3_CreateExplosionEmitter(
	char* attached_scene_object,
	float* emitter_position,
	int particle_count,
	float radial_extent,
	float vertical_extent,
	float third_shape_parameter,
	float base_particle_scale,
	int duration_ticks
)
{
	Bytes4 texture_flags;
	D3_PARTICLE_EMITTER* emitter;
	float* particle;
	float direction_jitter[4];
	float direction_extent;
	float inverse_particle_count;
	float azimuth;

	int count;
	int slow_particle_interval;
	int particle_index;

	memset(&texture_flags, 0, sizeof(texture_flags));
	texture_flags.c |= 1;
	texture_flags.a = 0xff;
	emitter = (D3_PARTICLE_EMITTER*) d3_CreateParticleSystem(
		particle_count,
		"Explosion",
		texture_flags,
		base_particle_scale,
		(int) attached_scene_object,
		(void (*)(void)) d3_UpdateExplosionParticles
	);
	if (emitter != 0) {
		count = emitter->particleCapacity;
		slow_particle_interval = count / 6;
		inverse_particle_count = 1.0f / (float) count;
		d3_SetEffectPosition((char*) emitter, emitter_position);
		emitter->f_0 = radial_extent;
		emitter->f_4 = vertical_extent;
		emitter->f_8 = third_shape_parameter;
		emitter->f_20.s32 = duration_ticks;
		for (particle_index = 0, particle = (float*) emitter->particles; particle_index < emitter->particleCapacity;
			 particle_index++, particle += 0x15) {
			*(unsigned char*) ((char*) particle + 0x51) |= 1;
			direction_jitter[0] = rand() * 3.0518509447574615e-05f;
			direction_jitter[1] = rand() * 3.0518509447574615e-05f;
			direction_jitter[2] = rand() * 3.0518509447574615e-05f;
			direction_jitter[0] = direction_jitter[0] * (emitter->f_4 * 0.1f);
			direction_jitter[1] = direction_jitter[1] * (emitter->f_4 * 0.1f);
			direction_jitter[2] = (emitter->f_4 * 0.1f) * direction_jitter[2];
			direction_jitter[0] = direction_jitter[0] - emitter->f_4 * 0.05f;
			direction_jitter[1] = direction_jitter[1] - emitter->f_4 * 0.025f;
			direction_jitter[2] = direction_jitter[2] - emitter->f_4 * 0.05f;
			azimuth = rand() * 1.9175345e-4f;
			direction_extent =
				(float) sin(((float) particle_index * inverse_particle_count) * 1.5707964f) * emitter->f_4;
			particle[5] = direction_extent;
			direction_extent = sqrt(emitter->f_0 * emitter->f_0 - direction_extent * direction_extent);
			particle[4] = (float) sin(azimuth) * direction_extent + direction_jitter[0];

			particle[5] = direction_jitter[1] + particle[5];

			particle[6] = (float) cos(azimuth) * direction_extent + direction_jitter[2];
			if (particle_index % slow_particle_interval == 0) {
				particle[4] = particle[4] * 0.4f;
				particle[5] = particle[5] * 0.2f;
				particle[6] = particle[6] * 0.4f;
			}
		}
	}
	return (int*) emitter;
}

/* velocity[0] and velocity[1] are the rise and the fall of the alpha here. */
/* ADDRESS: GOLD 0x00416240 */
/* ADDRESS: GOLDTL 0x00417f00 */
/* ADDRESS: GOLDDETL 0x00415d00 */
/* ADDRESS: GOLDDE 0x00416240 */
int d3_UpdateSmokeParticles(D3_PARTICLE_EMITTER* track, unsigned int tick)
{
	D3_PARTICLE* keyframe;
	float progress;
	int inactive_count;
	int keyframe_index;

	inactive_count = 0;
	keyframe_index = 0;
	keyframe = (D3_PARTICLE*) track->particles;
	for (; keyframe_index < track->particleCapacity; keyframe_index++, keyframe++) {
		if (tick >= keyframe->tick && tick <= keyframe->tick + track->f_20.u32) {
			progress = (float) (tick - keyframe->tick) / (float) track->f_20.u32;
			keyframe->position[0] = progress * keyframe->direction[0];
			keyframe->position[1] = progress * keyframe->direction[1];
			keyframe->position[2] = progress * keyframe->direction[2];
			if (progress < keyframe->peak) {
				keyframe->alpha = (keyframe->velocity[0] * track->f_0 * progress);
			}
			else {
				keyframe->alpha = ((1.0 - (progress - keyframe->peak) * keyframe->velocity[1]) * track->f_0);
			}
			keyframe->flags.bits.active = 1;
		}
		else {
			keyframe->flags.bits.active = 0;
		}
		if (!keyframe->flags.bits.active) {
			inactive_count++;
		}
	}
	return inactive_count < track->particleCapacity;
}

/* ADDRESS: GOLD 0x00416340 */
/* ADDRESS: GOLDTL 0x00418000 */
/* ADDRESS: GOLDDETL 0x00415e00 */
/* ADDRESS: GOLDDE 0x00416340 */
int* d3_CreateSmokeEmitter(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	int unused_particle_parameter,
	int vertical_peak_reference,
	float initial_vertical_direction,
	int intensity_scale,
	float direction_jitter_width,
	float* direction,
	int duration_ticks,
	int spawn_interval_ticks,
	Bytes4 color
)
{
	Bytes4 texture_flags;
	float direction_jitter[4];
	int* emitter;
	int start_tick;
	float half_jitter_width;
	unsigned char* particle;
	int spawn_delay_ticks;
	int particle_index;
	int color_variation_mask;

	memset(&texture_flags, 0, sizeof(texture_flags));
	texture_flags.a = 0x7f;
	texture_flags.c |= 2;
	emitter = d3_CreateParticleSystem(
		particle_count,
		"Rauch",
		texture_flags,
		base_particle_scale,
		attached_scene_object,
		(void (*)(void)) d3_UpdateSmokeParticles
	);
	if (emitter != 0) {
		start_tick = gm_GameTicks;
		color_variation_mask = color.d;
		d3_SetEffectPosition((char*) emitter, emitter_position);
		emitter[0] = intensity_scale;
		emitter[1] = vertical_peak_reference;
		emitter[4] = *(int*) &direction[0];
		emitter[5] = *(int*) &direction[1];
		emitter[6] = *(int*) &direction[2];
		emitter[8] = duration_ticks;
		particle_index = 0;
		particle = (unsigned char*) emitter[10];
		if (((D3_PARTICLE_EMITTER*) emitter)->particleCapacity > 0) {
			spawn_delay_ticks = 0;
			half_jitter_width = direction_jitter_width * 0.5f;
			do {
				*(float*) (particle + 0x10) = direction[0];
				*(float*) (particle + 0x14) = direction[1];
				*(float*) (particle + 0x18) = direction[2];
				*(float*) (particle + 0x14) = initial_vertical_direction;
				direction_jitter[0] = RAND_UNIT_FLOAT();
				direction_jitter[1] = RAND_UNIT_FLOAT();
				direction_jitter[2] = RAND_UNIT_FLOAT();
				direction_jitter[0] *= direction_jitter_width;
				direction_jitter[1] *= direction_jitter_width;
				direction_jitter[2] *= direction_jitter_width;
				direction_jitter[0] -= half_jitter_width;
				direction_jitter[1] -= half_jitter_width;
				direction_jitter[2] -= half_jitter_width;
				*(float*) (particle + 0x10) += direction_jitter[0];
				*(float*) (particle + 0x14) += direction_jitter[1];
				*(float*) (particle + 0x18) += direction_jitter[2];
				*(float*) particle =
					1.0f / (*(float*) (particle + 0x1c) =
								(*(float*) (particle + 0x14) - *(float*) (emitter + 1)) / *(float*) (particle + 0x14));
				particle[0x4f] = 0;
				*(float*) (particle + 4) = 1.0f / (1.0f - *(float*) (particle + 0x1c));
				particle[0x4e] = ((rand() & color_variation_mask) + color.c);
				particle[0x4d] = ((rand() & color_variation_mask) + color.b);
				particle[0x4c] = ((rand() & color_variation_mask) + color.a);
				*(int*) (particle + 0x30) = (rand() & 7) + spawn_delay_ticks + start_tick;
				++particle_index;
				spawn_delay_ticks += spawn_interval_ticks;
				particle += 0x54;
			} while (particle_index < ((D3_PARTICLE_EMITTER*) emitter)->particleCapacity);
		}
	}
	return emitter;
}

#if defined(REBREW_GOLD)
#define ROCK_SUB_COUNT(e) ((e)[0x70])
#else
#define ROCK_SUB_COUNT(e) ((e)[0x5c])
#endif
#define EMITTER ((D3_PARTICLE_EMITTER*) obj)

/* ADDRESS: GOLD 0x00416550 */
/* ADDRESS: GOLDTL 0x00418210 */
/* ADDRESS: GOLDDETL 0x00416010 */
/* ADDRESS: GOLDDE 0x00416550 */
int d3_UpdateRockDebrisParticles(char* obj, int now)
{
	int flags;
	unsigned int n;
	float half;
	int r2;
	float f;
	int color;
	int mask;
	int i;
	int alive;
	int r;
	unsigned char* e;
	char* p;
	float dt;
	float len;

	flags = EMITTER->f_20.s32;
	if (flags & 1) {
		EMITTER->f_20.s32 = flags & ~1;
		n = 1;
		color = EMITTER->tickOrColor.s32;
		e = EMITTER->f_dc;
		mask = ((unsigned char*) &color)[3];
		if (e != 0 && ROCK_SUB_COUNT(e) > 0) {
			n = ROCK_SUB_COUNT(e);
		}
		p = EMITTER->particles;
		for (i = 0; i < EMITTER->particleCapacity; i++, p += 0x54) {
			if ((*(unsigned char*) (p + 0x51) & 1) == 0) {
				r = rand();
				*(unsigned char*) (p + 0x4e) = ((r & mask) + ((unsigned char*) &color)[2]);
				r = rand();
				*(unsigned char*) (p + 0x4d) = ((r & mask) + ((unsigned char*) &color)[1]);
				r = rand();
				*(unsigned char*) (p + 0x4c) = ((r & mask) + ((unsigned char*) &color)[0]);
				*(unsigned char*) (p + 0x50) = (i % n);
				r = rand();
				*(float*) (p + 0x38) = (float) (((float) r * 3.0518509e-05f) * 4.0) - 2.0f;
				r = rand();
				*(float*) (p + 0x3c) = ((float) r * 3.0518509e-05f) * 1.5f;
				r = rand();
				*(float*) (p + 0x40) = (float) (((float) r * 3.0518509e-05f) * 4.0) - 2.0f;
				r = rand();
				*(float*) p = ((float) r * 3.0518509e-05f) * (EMITTER->f_10 * 2.0f) - EMITTER->f_10;
				r = rand();
				*(float*) (p + 4) = ((float) r * 3.0518509e-05f) * EMITTER->f_18 + EMITTER->f_14;
				r = rand();
				*(float*) (p + 8) = ((float) r * 3.0518509e-05f) * (EMITTER->f_10 * 2.0f) - EMITTER->f_10;
				f = sqrt((*(float*) p * *(float*) p + *(float*) (p + 8) * *(float*) (p + 8)));
				if (f > EMITTER->f_10 || f < EMITTER->f_10 * 0.4) {
					half = EMITTER->f_10 * 0.25f;
					r2 = rand();
					f = (((float) r2 * 3.0518509e-05f) * (half * 2.0f) - half + EMITTER->f_10) / f;
					*(float*) p = f * *(float*) p;
					*(float*) (p + 8) = f * *(float*) (p + 8);
				}
				r = rand();
				*(float*) (p + 0x10) = ((r & 0x3f) + 0xc0);
				r = rand();
				{
					unsigned char fb;
					int nnow;
					float fv;

					fb = *(unsigned char*) (p + 0x51);
					nnow = now;
					fv = ((float) r * 3.0518509e-05f) * (EMITTER->f_0 * 2.0f) - EMITTER->f_0 + EMITTER->f_e4.f32;
					*(int*) (p + 0x30) = nnow;
					*(unsigned char*) (p + 0x51) = (fb | 1);
					*(float*) (p + 0x48) = fv;
				}
			}
		}
	}
	p = EMITTER->particles;
	alive = 0;
	for (i = 0; i < EMITTER->particleCapacity; i++, p += 0x54) {
		if (*(unsigned char*) (p + 0x51) & 1) {
			dt = (float) (unsigned int) (now - *(int*) (p + 0x30)) * 0.33333334f;
			*(int*) (p + 0x30) = now;
			*(float*) (p + 0x38) += dt * *(float*) p;
			*(float*) (p + 0x3c) += dt * *(float*) (p + 4);
			*(float*) (p + 0x40) += dt * *(float*) (p + 8);
			if (*(float*) (p + 0x3c) < EMITTER->f_c) {
				*(float*) (p + 0x3c) = EMITTER->f_c;
				*(float*) p = *(float*) p - *(float*) p * 0.29f;
				*(float*) (p + 4) = *(float*) (p + 4) * -0.34f;
				*(float*) (p + 8) = *(float*) (p + 8) - *(float*) (p + 8) * 0.31f;
				len = fabs(*(float*) (p + 4));
				if (len < 0.2) {
					*(float*) p = 0.0f;
					*(float*) (p + 4) = 0.0f;
					*(float*) (p + 8) = 0.0f;
				}
			}
			else {
				if (*(float*) (p + 4) != 0.0f) {
					*(float*) (p + 4) = *(float*) (p + 4) - dt * EMITTER->f_4;
				}
			}
			f = dt * EMITTER->f_8;
			*(float*) (p + 0x10) = *(float*) (p + 0x10) - f;
			if (*(float*) (p + 0x10) > 0.0) {
				*(unsigned char*) (p + 0x4f) = (int) *(float*) (p + 0x10);
			}
			else {
				*(unsigned char*) (p + 0x51) &= (unsigned char) ~1;
			}
		}
		if (!(*(unsigned char*) (p + 0x51) & 1)) {
			alive++;
		}
	}
	if (alive >= EMITTER->particleCapacity && (EMITTER->f_20.s32 & 2) == 0) {
		return 0;
	}
	return 1;
}

#undef EMITTER

/* ADDRESS: GOLD 0x004168e0 */
/* ADDRESS: GOLDTL 0x004185a0 */
/* ADDRESS: GOLDDETL 0x004163a0 */
/* ADDRESS: GOLDDE 0x004168e0 */
int* d3_SpawnRockDebrisEffect(
	int attached_scene_object,
	float* emitter_position,
	int particle_count,
	float base_particle_scale,
	int particle_scale_variation,
	int gravity,
	int opacity_fade_rate,
	int bounce_floor_height,
	int horizontal_launch_speed,
	int minimum_vertical_launch_speed,
	int vertical_launch_speed_spread,
	int packed_particle_color
)
{
	Bytes4 effectFlags;
	int* effectState;

	memset(&effectFlags, 0, sizeof(effectFlags));
	effectFlags.c |= 2;
	effectFlags.a = 0x7f;
	effectState = d3_CreateParticleSystem(
		particle_count,
		"Erdbrocken_an0",
		effectFlags,
		base_particle_scale,
		attached_scene_object,
		(void (*)(void)) d3_UpdateRockDebrisParticles
	);
	if (effectState != 0) {
		d3_SetEffectPosition((char*) effectState, emitter_position);
		effectState[0] = particle_scale_variation;
		effectState[1] = gravity;
		effectState[2] = opacity_fade_rate;
		effectState[3] = bounce_floor_height;
		effectState[4] = horizontal_launch_speed;
		effectState[5] = minimum_vertical_launch_speed;
		effectState[6] = vertical_launch_speed_spread;
		effectState[8] = 1;
		effectState[9] = packed_particle_color;
	}
	return effectState;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x00416980 */
/* ADDRESS: GOLDDE 0x00416980 */
void d3_InitSnowMipMaps(void)
{
	SNOW_SURFACE_DESC descriptor;
	char palette[4096];
	SCENE_RESOURCE* texture;
	void* surface;
	void* palette_object;
	float* temporary;
	float* pixel;
	float* above;
	float* below;
	int level;
	int width;
	int height;
	int area;
	int i;
	int pass;
	int row;
	int column;
	int samples;
	float sum;
	float maximum;
	float minimum;
	float negative_minimum;
	float scale;
	float value;
	texture = d3_LoadOrReuseTexture("snow_256_ns", 0, 0, 0);
	palette_object = 0;
	if (texture != 0) {
		d3_SetTextureColorKey(texture, 1);
		d3_LoadTextureSurface(texture, 0);
		surface = texture->com60;
		if (surface == 0) {
			d3_ReleaseTexture(texture);
			texture = 0;
			goto allocate_source;
		}
		{
			char* q;
			int n;

			n = sizeof(descriptor);
			q = (char*) &descriptor;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (q);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
			/* clang-format off */
		__asm {
			mov edi, q           ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle clear_tail       ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		clear_tail:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		}
		descriptor.size = 124;
		surface = texture->com60;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, int, void*))(
			*(int**) surface
		)[25])(surface, 0, &descriptor, 0x11, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xea5,
				"snow_tex->surf->lpVtbl->Lock(snow_tex->surf, 0, &snow_ddsd, DDLOCK_WAIT|DDLOCK_READONLY, NULL)"
			);
			if (d3d_LastResult != 0) {
				d3_ReleaseTexture(texture);
				texture = 0;
				goto allocate_source;
			}
		}
		if (descriptor.format.flags & 0x20) {
			surface = texture->com60;
			d3d_LastResult = ((int(__stdcall*)(void*, void**))(*(int**) surface)[20])(surface, &palette_object);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xeae,
					"snow_tex->surf->lpVtbl->GetPalette(snow_tex->surf, &lppal)"
				);
				if (d3d_LastResult != 0) {
					surface = texture->com60;
					d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(int**) surface)[32])(surface, 0);
					if (d3d_LastResult != 0) {
						d3d_LogResultError(
							"D:\\develop\\Units\\d3_tools\\d3_tools.c",
							0xeb2,
							"snow_tex->surf->lpVtbl->Unlock(snow_tex->surf, NULL)"
						);
					}
					d3_ReleaseTexture(texture);
					texture = 0;
					goto allocate_source;
				}
			}
			d3d_LastResult = ((int(__stdcall*)(void*, int, int, int, void*))(
				*(int**) palette_object
			)[4])(palette_object, 0, 0, 256, palette);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3_tools\\d3_tools.c",
					0xeb8,
					"lppal->lpVtbl->GetEntries(lppal, 0, 0, 256, pal)"
				);
			}
		}
		goto source_ready;
	}
allocate_source:
	descriptor.size = 124;
	descriptor.width = 256;
	descriptor.height = 256;
	descriptor.format.size = 32;
	descriptor.format.flags = 32;
	descriptor.format.fourcc = 0;
	descriptor.format.bits = 0;
	descriptor.format.red_mask = 0;
	descriptor.format.green_mask = 0;
	descriptor.format.blue_mask = 0;
	descriptor.format.alpha_mask = 0;
	descriptor.pitch = 256;
	descriptor.pixels = m_alloc(65536, "d3t:snow_ddsd");
	if (descriptor.pixels == 0) {
		return;
	}
source_ready:
	d3_SnowMips8[8].size = 124;
	d3_SnowMips8[8].width = 256;
	d3_SnowMips8[8].height = 256;
	d3_SnowMips8[8].format.size = 32;
	d3_SnowMips8[8].format.flags = 32;
	d3_SnowMips8[8].format.fourcc = 0;
	d3_SnowMips8[8].format.bits = 8;
	d3_SnowMips8[8].format.red_mask = 0;
	d3_SnowMips8[8].format.green_mask = 0;
	d3_SnowMips8[8].format.blue_mask = 0;
	d3_SnowMips8[8].format.alpha_mask = 0;
	d3_SnowMips8[8].pitch = 256;
	d3_SnowMips8[8].pixels = m_alloc(65536, "d3t:SnowMipMap8");
	if (d3_SnowMips8[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips8[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips8[level].size = 124;
		d3_SnowMips8[level].width = width;
		d3_SnowMips8[level].height = height;
		d3_SnowMips8[level].format = d3_SnowMips8[8].format;
		d3_SnowMips8[level].pitch = d3_SnowMips8[level].width;
		d3_SnowMips8[level].pixels = m_alloc(d3_SnowMips8[level].height * d3_SnowMips8[level].pitch, "d3t:SnowMipMap8");
		if (d3_SnowMips8[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips8[level], &d3_SnowMips8[8]);
	}
	d3_SnowMips16[8].size = 124;
	d3_SnowMips16[8].width = 256;
	d3_SnowMips16[8].height = 256;
	d3_SnowMips16[8].format = d3d_UsedTexFormat.alpha_format;
	d3_SnowMips16[8].pitch = 512;
	d3_SnowMips16[8].pixels = m_alloc(131072, "d3t:SnowMipMap16");
	if (d3_SnowMips16[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips16[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips16[level].size = 124;
		d3_SnowMips16[level].width = width;
		d3_SnowMips16[level].height = height;
		d3_SnowMips16[level].format = d3_SnowMips16[8].format;
		d3_SnowMips16[level].pitch = d3_SnowMips16[level].width * 2;
		d3_SnowMips16[level].pixels =
			m_alloc(d3_SnowMips16[level].height * d3_SnowMips16[level].pitch, "d3t:SnowMipMap16");
		if (d3_SnowMips16[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips16[level], &d3_SnowMips16[8]);
	}
	d3_SnowMips32[8].size = 124;
	d3_SnowMips32[8].width = 256;
	d3_SnowMips32[8].height = 256;
	d3_SnowMips32[8].format.size = 32;
	d3_SnowMips32[8].format.flags = 64;
	d3_SnowMips32[8].format.fourcc = 0;
	d3_SnowMips32[8].format.bits = 32;
	d3_SnowMips32[8].format.red_mask = 0xff0000;
	d3_SnowMips32[8].format.green_mask = 0xff00;
	d3_SnowMips32[8].format.blue_mask = 0xff;
	d3_SnowMips32[8].format.alpha_mask = 0;
	d3_SnowMips32[8].pitch = 1024;
	d3_SnowMips32[8].pixels = m_alloc(262144, "d3t:SnowMipMap32");
	if (d3_SnowMips32[8].pixels == 0) {
		return;
	}
	d3_ConvertSurfaceFormat(&d3_SnowMips32[8], palette, &descriptor, palette);
	for (level = 0; level < 8; level++) {
		width = 1 << level;
		height = 1 << level;
		d3_SnowMips32[level].size = 124;
		d3_SnowMips32[level].width = width;
		d3_SnowMips32[level].height = height;
		d3_SnowMips32[level].format = d3_SnowMips32[8].format;
		d3_SnowMips32[level].pitch = d3_SnowMips32[level].width * 4;
		d3_SnowMips32[level].pixels =
			m_alloc(d3_SnowMips32[level].height * d3_SnowMips32[level].pitch, "d3t:SnowMipMap32");
		if (d3_SnowMips32[level].pixels == 0) {
			return;
		}
		d3_ScaleSurface(&d3_SnowMips32[level], &d3_SnowMips32[8]);
	}
	if (texture != 0) {
		surface = texture->com60;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(int**) surface)[32])(surface, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3_tools\\d3_tools.c",
				0xf36,
				"snow_tex->surf->lpVtbl->Unlock(snow_tex->surf, NULL)"
			);
		}
		d3_ReleaseTexture(texture);
	}
	else {
		m_FreeTracked(descriptor.pixels);
		descriptor.pixels = 0;
	}
	temporary = m_alloc(262144, "d3t:SnowDitherTemp");
	if (temporary == 0) {
		return;
	}
	for (level = 0; level < 9; level++) {
		width = 1 << level;
		height = 1 << level;
		area = width * height;
		for (i = 0; i < area; i++) {
			temporary[i] = (rand() & 255);
		}
		for (pass = 0; pass < 4; pass++) {
			for (row = 0; row < height; row++) {
				for (column = 0; column < width; column++) {
					above = &temporary[(row - 1) * width + column];
					below = &temporary[(row + 1) * width + column];
					pixel = &temporary[row * width + column];
					sum = *pixel;
					samples = 1;
					if (column > 0) {
						sum += pixel[-1];
						samples++;
					}
					if (column < width - 1) {
						sum += pixel[1];
						samples++;
					}
					if (row > 0) {
						sum += *above;
						samples++;
					}
					if (row < height - 1) {
						sum += *below;
						samples++;
					}
					*pixel = sum / samples;
				}
			}
		}
		minimum = 1.0e35f;
		maximum = -1.0e35f;
		for (i = 0; i < area; i++) {
			if (temporary[i] < minimum) {
				minimum = temporary[i];
			}
			if (maximum < temporary[i]) {
				maximum = temporary[i];
			}
		}
		negative_minimum = -minimum;
		scale = 255.0f / (maximum - minimum);
		for (i = 0; i < area; i++) {
			value = (negative_minimum + temporary[i]) * scale;
			temporary[i] = __min(__max(0.0f, value), 255.0f);
		}
		{
			SNOW_SURFACE_DESC* desc = &d3_SnowDither[level];
			desc->size = 124;
			desc->width = width;
			desc->height = height;
		}
		d3_SnowDither[level].format.flags = 32;
		d3_SnowDither[level].format.bits = 8;
		d3_SnowDither[level].pitch = width;
		d3_SnowDither[level].pixels = m_alloc(width * width, "d3t:SnowDither");
		if (d3_SnowDither[level].pixels == 0) {
			return;
		}
		for (i = 0; i < area; i++) {
			((unsigned char*) d3_SnowDither[level].pixels)[i] = temporary[i];
		}
	}
	m_FreeTracked(temporary);
}
#endif
