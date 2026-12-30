/* The sky: a dome of 8 by 6 screen samples with a list of moving texture layers. Attested file name. */
/* clang-format off */
#include <math.h>
#include "Units/d3/d3_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

#define D3_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D3_MIN(a, b) ((a) < (b) ? (a) : (b))

#define SKY_COLUMNS 8
#define SKY_ROWS 6
#define SKY_SAMPLES (SKY_COLUMNS * SKY_ROWS)

/* D3DTLVERTEX; Gold keeps the visible flag and the alpha of a sample in the specular colour. */
typedef struct SKY_VERTEX {
	float x;
	float y;
	float z;
	float rhw;
	unsigned int diffuse;
	unsigned char specular[4];
	float u;
	float v;
} SKY_VERTEX;
/* SIZE 0x20 */

#ifdef REBREW_GOLD
typedef SCENE_RESOURCE SKY_TEXTURE;
#else
typedef struct SKY_TEXTURE {
	char pad0[0x50];
	int handle;
} SKY_TEXTURE;
#endif

typedef struct SKY_LAYER SKY_LAYER;
struct SKY_LAYER {
	float scale;
	float u_offset;
	float u_scroll_rate;
	float alpha_progress;
	float alpha_rate;
	float v_offset;
	float v_scale;
	SKY_TEXTURE* texture;
#ifndef REBREW_GOLD
	SKY_LAYER* next;
#endif
	union {
		unsigned int value;
		unsigned char bytes[4]; /* [2]: 1 additive, 2 alpha test */
	} style;
	unsigned char start_alpha;
	unsigned char target_alpha;
	unsigned char alpha;
	char pad;
#ifdef REBREW_GOLD
	SKY_LAYER* next;
#endif
};
/* SIZE 0x2c */

typedef struct SKY_BUFFER SKY_BUFFER;
typedef struct SKY_BUFFER_VTBL {
	void* slots0[2];
	unsigned long(__stdcall* Release)(SKY_BUFFER* self);
	void* slots3[8];
	void(__stdcall* Lock)(SKY_BUFFER* self, unsigned int offset, unsigned int size, void** data, unsigned int flags);
	void(__stdcall* Unlock)(SKY_BUFFER* self);
} SKY_BUFFER_VTBL;
struct SKY_BUFFER {
	SKY_BUFFER_VTBL* vtbl;
};

typedef struct SKY_DOME {
#ifdef REBREW_GOLD
	SKY_VERTEX vertices[SKY_SAMPLES];
	float samples[SKY_SAMPLES][4]; /* direction; [3]: angle around the vertical axis */
	short indices[(SKY_ROWS - 1) * (SKY_COLUMNS - 1) * 6];
	unsigned char color[4];
#else
	SKY_BUFFER* vertex_buffer;
	SKY_BUFFER* index_buffer;
	unsigned char color[4];
#endif
	int vertex_count; /* -1: rebuild the mesh */
	int index_count;
	float angle;
	float min_height;
	float fade_height;
	float fade_scale;
	SKY_LAYER* layers;
	unsigned long last_tick;
	float elapsed_ticks;
#ifndef REBREW_GOLD
	unsigned char visible[SKY_SAMPLES];
	unsigned char alpha[SKY_SAMPLES];
	float samples[SKY_SAMPLES][4]; /* direction; [3]: angle around the vertical axis */
#endif
} SKY_DOME;
/* SIZE 0xacc (Gold), 0x390 (T&L) */

int d3_ActiveSky = 0;
int d3_SceneLightingColors[6];

extern const float d3_UnitAxisVectors[3];

#ifdef REBREW_GOLD
extern unsigned char d3_HardwareRendering;
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_SetRenderStates(unsigned char blend, unsigned char additive, unsigned char test);

/* IDirect3DDevice3 view */
typedef struct SKY_DEVICE SKY_DEVICE;
typedef struct SKY_DEVICE_VTBL {
	void* slots0[29];
	int(__stdcall* DrawIndexedPrimitive)(
		SKY_DEVICE* self,
		int type,
		int vertex_type,
		void* vertices,
		int vertex_count,
		void* indices,
		int index_count,
		int flags
	);
	void* slots30[8];
	int(__stdcall* SetTexture)(SKY_DEVICE* self, int stage, void* texture);
} SKY_DEVICE_VTBL;
struct SKY_DEVICE {
	SKY_DEVICE_VTBL* vtbl;
};
#define SKY_DEVICE3 ((SKY_DEVICE*) d3d_Device)
#define SKY_LOAD_SURFACE(texture) ts_Validate(texture, 0)

/* ADDRESS: GOLD 0x0045ce50 */
/* ADDRESS: GOLDDE 0x0045ce60 */
char d3sky_DrawLayer(SKY_DOME* dome, SKY_LAYER* layer)
{
	float scale;
	unsigned int color;
	unsigned char rgb[4];
	int i;
	float* uv;
	unsigned int* vtx;
	float f;

	if (dome == 0 || dome->vertex_count <= 0 || layer == 0 || layer->texture == 0) {
		return 0;
	}
	scale = layer->scale;
	scale *= 0.5f;
	scale *= 0.31830987f;
	if (layer->alpha == 0) {
		return 1;
	}
	d3d_LastResult = SKY_DEVICE3->vtbl->SetTexture(SKY_DEVICE3, 0, layer->texture->com64);
	if (d3d_LastResult != 0) {
		dd_HandleDDCError(
			"D:\\develop\\Units\\d3\\d3_sky.c",
			0x26,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, l->t->surftext)"
		);
	}
	d3d_SetRenderStates(layer->alpha < 0xff, layer->style.bytes[2] & 1, (layer->style.bytes[2] >> 1) & 1);
	if (layer->style.bytes[2] & 1) {
		rgb[2] = dome->color[2] * dome->color[3] >> 8;
		rgb[1] = dome->color[1] * dome->color[3] >> 8;
		rgb[0] = dome->color[0] * dome->color[3] >> 8;
		color = *(unsigned int*) rgb;
	}
	else {
		color = (unsigned short) (layer->alpha << 8);
		color |= dome->color[2];
		color = (color << 8) | dome->color[1];
		color = (color << 8) | dome->color[0];
	}
	i = 0;
	if (dome->vertex_count > 0) {
		uv = &dome->samples[0][1];
		vtx = &dome->vertices[0].diffuse;
		do {
			if (((unsigned char*) vtx)[6] != 0) {
				f = uv[2];
				vtx[0] = color;
				f += dome->angle;
				f *= scale;
				*(float*) &vtx[2] = f + layer->u_offset;
				f = layer->v_scale * uv[0];
				f = -f;
				*(float*) &vtx[3] = f + layer->v_offset;
			}
			i++;
			uv += 4;
			vtx += 8;
		} while (i < dome->vertex_count);
	}
	if (dome->vertex_count != 0 && dome->index_count != 0) {
		d3d_LastResult = SKY_DEVICE3->vtbl->DrawIndexedPrimitive(
			SKY_DEVICE3,
			4,
			0x1c4,
			dome,
			dome->vertex_count,
			dome->indices,
			dome->index_count,
			0x1c
		);
		if (d3d_LastResult != 0) {
			dd_HandleDDCError(
				"D:\\develop\\Units\\d3\\d3_sky.c",
				0x43,
				"d3d_Device->lpVtbl->DrawIndexedPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, "
				"(void*)&s->buffer, s->num_buffer, s->indices, s->num_indices, D3DDP_DONOTUPDATEEXTENTS | "
				"D3DDP_DONOTLIGHT | D3DDP_DONOTCLIP)"
			);
		}
		return d3d_LastResult == 0;
	}
	return 1;
}
#else
float* __stdcall D3DXMatrixTranspose(float* out, const float* in);
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char additive,
	int color,
	unsigned char alpha_test,
	unsigned char cull
);
SKY_TEXTURE* ts_LoadBMP(const char* name, unsigned int style, int flags, int control);
void ts_Validate(SKY_TEXTURE* texture);

/* IDirect3DDevice8 view */
typedef struct SKY_DEVICE SKY_DEVICE;
typedef struct SKY_DEVICE_VTBL {
	void* slots0[23];
	long(__stdcall* CreateVertexBuffer)(
		SKY_DEVICE* self,
		unsigned int size,
		unsigned long usage,
		unsigned long vertex_type,
		int pool,
		SKY_BUFFER** buffer
	);
	long(__stdcall* CreateIndexBuffer)(
		SKY_DEVICE* self,
		unsigned int size,
		unsigned long usage,
		int format,
		int pool,
		SKY_BUFFER** buffer
	);
	void* slots25[25];
	int(__stdcall* SetRenderState)(SKY_DEVICE* self, unsigned int state, unsigned int value);
	void* slots51[10];
	void(__stdcall* SetTexture)(SKY_DEVICE* self, int stage, int texture);
	void* slots62[9];
	void(__stdcall* DrawIndexedPrimitive)(
		SKY_DEVICE* self,
		int type,
		int min_index,
		int vertex_count,
		int start_index,
		int triangle_count
	);
	void* slots72[4];
	int(__stdcall* SetVertexShader)(SKY_DEVICE* self, unsigned int shader);
	void* slots77[6];
	int(__stdcall* SetStreamSource)(SKY_DEVICE* self, unsigned int stream, SKY_BUFFER* data, unsigned int stride);
	void* slot84;
	int(__stdcall* SetIndices)(SKY_DEVICE* self, SKY_BUFFER* data, unsigned int base_vertex);
} SKY_DEVICE_VTBL;
struct SKY_DEVICE {
	SKY_DEVICE_VTBL* vtbl;
};
#define SKY_DEVICE8 ((SKY_DEVICE*) d3_Direct3DDevice8)
#define SKY_LOAD_SURFACE(texture) ts_Validate(texture)

/* ADDRESS: GOLDTL 0x00458e00 */
/* ADDRESS: GOLDDETL 0x0044e5c0 */
char d3sky_DrawLayer(SKY_DOME* dome, SKY_LAYER* layer)
{
	float x;
	float y;
	float scale;
	float xstep;
	float ystep;
	float f;
	unsigned char col[4];
	SKY_VERTEX* buf;
	int i;
	int row;
	int column;
	int shade;

	if (dome != 0 && dome->vertex_count > 0 && layer != 0 && layer->texture != 0) {
		scale = layer->scale * 0.5f;
		scale = scale * 0.31830987334251404f;
		if (layer->alpha == 0) {
			return 1;
		}
		SKY_DEVICE8->vtbl->SetTexture(SKY_DEVICE8, 0, layer->texture->handle);
		d3_SetRenderMaterialState(layer->alpha, layer->style.bytes[2] & 1, 0, (layer->style.bytes[2] >> 1) & 1, 0);
		if (layer->style.bytes[2] & 1) {
			shade = dome->color[3];
			col[2] = (dome->color[2] * shade) >> 8;
			col[1] = (dome->color[1] * shade) >> 8;
			col[0] = (dome->color[0] * shade) >> 8;
		}
		else {
			*(unsigned int*) col = (((layer->alpha << 8 | dome->color[2]) << 8) | dome->color[1]) << 8 | dome->color[0];
		}
		xstep = (float) (d3_RootData.d3_ViewportRect[2] - d3_RootData.d3_ViewportRect[0]);
		xstep *= 0.1428571492433548f;
		ystep = (float) (d3_RootData.d3_ViewportRect[3] - d3_RootData.d3_ViewportRect[1]) * 0.2f;
		dome->vertex_buffer->vtbl->Lock(dome->vertex_buffer, 0, dome->vertex_count << 5, (void**) &buf, 0x2000);
		y = d3_RootData.d3_ViewportRect[1];
		for (row = 0; row < SKY_ROWS; row++) {
			x = d3_RootData.d3_ViewportRect[0];
			for (column = 0; column < SKY_COLUMNS; column++) {
				i = row * SKY_COLUMNS + column;
				if (dome->visible[i] != 0) {
					buf[i].x = x;
					buf[i].y = y;
					buf[i].z = 1.0f;
					buf[i].rhw = 1.0f;
					buf[i].diffuse = *(unsigned int*) col;
					buf[i].specular[3] = dome->alpha[i];
					buf[i].u = (dome->samples[i][3] + dome->angle) * scale + layer->u_offset;
					f = layer->v_scale * dome->samples[i][1];
					f = -f;
					buf[i].v = f + layer->v_offset;
				}
				x += xstep;
			}
			y += ystep;
		}
		dome->vertex_buffer->vtbl->Unlock(dome->vertex_buffer);
		if (dome->vertex_count != 0 && dome->index_count != 0) {
			SKY_DEVICE8->vtbl->DrawIndexedPrimitive(SKY_DEVICE8, 4, 0, dome->vertex_count, 0, dome->index_count / 3);
		}
		return 1;
	}
	return 0;
}
#endif

/* Where Gold and T&L keep the visible flag and the alpha of a sample */
#ifdef REBREW_GOLD
#define SKY_VISIBLE(dome, i) (dome)->vertices[i].specular[2]
#define SKY_ALPHA(dome, i) (dome)->vertices[i].specular[3]
#define SKY_INDICES (dome->indices)
#else
#define SKY_VISIBLE(dome, i) (dome)->visible[i]
#define SKY_ALPHA(dome, i) (dome)->alpha[i]
#define SKY_INDICES ((short*) locked)
#endif

/* ADDRESS: GOLD 0x0045d020 */
/* ADDRESS: GOLDDE 0x0045d030 */
/* ADDRESS: GOLDTL 0x00459050 */
/* ADDRESS: GOLDDETL 0x0044e810 */
void d3sky_RecalcVertices(SKY_DOME* dome)
{
	float m[16];
	float v[4];
	float corners[4][4];
	float edges[2][4];
	int r;
	int c;
#ifdef REBREW_GOLD
	int sample;
#else
	unsigned int sample;
	void* locked;
#endif
	int count;
	float t;

	if (dome == 0) {
		return;
	}

	v[0] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x18c) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	v[1] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x190) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	v[2] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x194) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b4);

	dome->angle = (float) fmod(vGetYAngleBetweenOneWay((float*) d3_UnitAxisVectors, v), 6.2831854820251465);
	dome->vertex_count = SKY_SAMPLES;

#ifdef REBREW_GOLD
	vMatInverse((int*) (d3_ActiveCamera + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) (d3_ActiveCamera + 0x18c));
#endif

	corners[0][0] = d3_ScanHeadStorage.d3_FrustumCornerRays[12] * m[0] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[13] * m[4] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[14] * m[8];
	corners[0][1] = d3_ScanHeadStorage.d3_FrustumCornerRays[12] * m[1] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[13] * m[5] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[14] * m[9];
	corners[0][2] = d3_ScanHeadStorage.d3_FrustumCornerRays[12] * m[2] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[13] * m[6] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[14] * m[10];
	corners[1][0] = d3_ScanHeadStorage.d3_FrustumCornerRays[8] * m[0] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[9] * m[4] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[10] * m[8];
	corners[1][1] = d3_ScanHeadStorage.d3_FrustumCornerRays[8] * m[1] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[9] * m[5] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[10] * m[9];
	corners[1][2] = d3_ScanHeadStorage.d3_FrustumCornerRays[8] * m[2] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[9] * m[6] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[10] * m[10];
	corners[2][0] = d3_ScanHeadStorage.d3_FrustumCornerRays[4] * m[0] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[5] * m[4] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[6] * m[8];
	corners[2][1] = d3_ScanHeadStorage.d3_FrustumCornerRays[4] * m[1] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[5] * m[5] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[6] * m[9];
	corners[2][2] = d3_ScanHeadStorage.d3_FrustumCornerRays[4] * m[2] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[5] * m[6] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[6] * m[10];
	corners[3][0] = d3_ScanHeadStorage.d3_FrustumCornerRays[0] * m[0] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[1] * m[4] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[2] * m[8];
	corners[3][1] = d3_ScanHeadStorage.d3_FrustumCornerRays[0] * m[1] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[1] * m[5] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[2] * m[9];
	corners[3][2] = d3_ScanHeadStorage.d3_FrustumCornerRays[0] * m[2] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[1] * m[6] +
					d3_ScanHeadStorage.d3_FrustumCornerRays[2] * m[10];

	for (r = 0; r < SKY_ROWS; r++) {
		t = (float) r * 0.2f;
		vInterpolate(corners[0], corners[2], t, edges[0]);
		vInterpolate(corners[1], corners[3], t, edges[1]);
		for (c = 0; c < SKY_COLUMNS; c++) {
			sample = c + r * SKY_COLUMNS;
			vInterpolate(edges[0], edges[1], (float) c * 0.14285715f, dome->samples[sample]);
			vNormalize(dome->samples[sample]);
			SKY_VISIBLE(dome, sample) = dome->samples[sample][1] > dome->min_height ? 1 : 0;
			SKY_ALPHA(dome, sample) = (unsigned char) (int)
				D3_MIN(255.0f, D3_MAX(0.0f, (dome->samples[sample][1] - dome->fade_height) * dome->fade_scale));
		}
	}

	count = 0;
#ifndef REBREW_GOLD
	dome->index_buffer->vtbl->Lock(dome->index_buffer, 0, 0x1a4, &locked, 0x2000);
#endif

	for (r = 0; r < SKY_ROWS - 1; r++) {
		for (c = 0; c < SKY_COLUMNS - 1; c++) {
#ifdef REBREW_GOLD
			if (SKY_VISIBLE(dome, (r * SKY_COLUMNS + c)) != 0 && SKY_VISIBLE(dome, (r * SKY_COLUMNS + c) + 1) != 0 &&
				SKY_VISIBLE(dome, (r * SKY_COLUMNS + c) + 8) != 0 &&
				SKY_VISIBLE(dome, (r * SKY_COLUMNS + c) + 9) != 0 &&
				(SKY_ALPHA(dome, (r * SKY_COLUMNS + c)) > 0 || SKY_ALPHA(dome, (r * SKY_COLUMNS + c) + 1) > 0 ||
				 SKY_ALPHA(dome, (r * SKY_COLUMNS + c) + 8) > 0 || SKY_ALPHA(dome, (r * SKY_COLUMNS + c) + 9) > 0)) {
#else
			sample = r * SKY_COLUMNS + c;
			/* The last test reads the visible flag, not the alpha, as the native code does. */
			if (dome->visible[sample] != 0 && dome->visible[sample + 1] != 0 && dome->visible[sample + 8] != 0 &&
				dome->visible[sample + 9] != 0 &&
				(dome->alpha[sample] > 0 || dome->alpha[sample + 1] > 0 || dome->alpha[sample + 8] > 0 ||
				 dome->visible[sample + 9] > 0)) {
#endif
				SKY_INDICES[count++] = (short) (r * SKY_COLUMNS + c);
				SKY_INDICES[count++] = (short) (r * SKY_COLUMNS + c + 1);
				SKY_INDICES[count++] = (short) (r * SKY_COLUMNS + c + 8);
				SKY_INDICES[count++] = (short) (r * SKY_COLUMNS + c + 1);
				SKY_INDICES[count++] = (short) (r * SKY_COLUMNS + c + 9);
				SKY_INDICES[count++] = (short) (r * SKY_COLUMNS + c + 8);
			}
		}
	}

#ifndef REBREW_GOLD
	dome->index_buffer->vtbl->Unlock(dome->index_buffer);
#endif
	dome->index_count = count;
}

#ifdef REBREW_GOLD
/* ADDRESS: GOLD 0x0045d4f0 */
/* ADDRESS: GOLDDE 0x0045d500 */
unsigned char d3sky_Draw(SKY_DOME* dome)
{
	SKY_LAYER* layer;
	SKY_LAYER* first_visible_layer;
	float progress;
	int start_alpha;
	int target_alpha;
	int alpha;

	if (d3d_Device != 0 && d3_HardwareRendering != 0 && dome != 0) {
		if (dome->vertex_count == -1) {
			d3sky_RecalcVertices(dome);
		}
		dome->elapsed_ticks = (float) ((*(unsigned int*) &gm_GameTicks) - dome->last_tick);
		dome->last_tick = (*(unsigned int*) &gm_GameTicks);
		layer = dome->layers;
		if (layer != 0) {
			do {
				progress = layer->alpha_progress + dome->elapsed_ticks * layer->alpha_rate;
				layer->alpha_progress = progress;
				if (progress > 1.0) {
					layer->alpha_rate = 0.0f;
					layer->alpha_progress = 1.0f;
				}
				start_alpha = layer->start_alpha;
				target_alpha = layer->target_alpha;
				alpha = (int) (((double) target_alpha - (double) start_alpha) * layer->alpha_progress +
							   (double) start_alpha);
				if (alpha > 0xff) {
					alpha = 0xff;
				}
				layer->alpha = (unsigned char) alpha;
				layer->u_offset = (float) fmod(layer->u_offset + layer->u_scroll_rate * dome->elapsed_ticks, 1.0);
				layer = layer->next;
			} while (layer != 0);
			first_visible_layer = dome->layers;
			for (layer = first_visible_layer->next; layer != 0; layer = layer->next) {
				if (layer->alpha == 0xff && !(layer->style.bytes[2] & 1) && !(layer->style.bytes[2] & 2)) {
					first_visible_layer = layer;
				}
			}
			if (first_visible_layer != 0 && dome->vertex_count > 0 && d3_SceneRenderLock <= 1) {
				d3_SceneRenderLock++;
				d3d_BeginScene(d3_FogEnabled, d3_FogColor, 0);
				do {
					d3sky_DrawLayer(dome, first_visible_layer);
					first_visible_layer = first_visible_layer->next;
				} while (first_visible_layer != 0);
				d3d_EndScene();
				d3_SceneRenderLock--;
			}
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0045d680 */
/* ADDRESS: GOLDDE 0x0045d690 */
void d3sky_Invalidate(char* sky, char flags)
{
	SKY_DOME* dome = (SKY_DOME*) sky;
	float direction[4];
	float edges[2][4];
	float row_fraction;
	float screen_y, screen_x;
	float column_step, row_step;
	int viewport_width, viewport_height;
	int row, column;

	if (dome == 0) {
		return;
	}
	dome->vertex_count = -1;
	if (flags == 0) {
		return;
	}
	viewport_width = d3_RootData.d3_ViewportRect[2] - d3_RootData.d3_ViewportRect[0];
	viewport_height = d3_RootData.d3_ViewportRect[3] - d3_RootData.d3_ViewportRect[1];
	column_step = (float) viewport_width * 0.14285715f;
	row_step = (float) viewport_height * 0.2f;
	screen_y = d3_RootData.d3_ViewportRect[1];
	for (row = 0; row < SKY_ROWS; row++) {
		row_fraction = (float) row * 0.2f;
		vInterpolate(
			&d3_ScanHeadStorage.d3_FrustumCornerRays[12],
			&d3_ScanHeadStorage.d3_FrustumCornerRays[4],
			row_fraction,
			edges[0]
		);
		vInterpolate(
			&d3_ScanHeadStorage.d3_FrustumCornerRays[8],
			d3_ScanHeadStorage.d3_FrustumCornerRays,
			row_fraction,
			edges[1]
		);
		screen_x = d3_RootData.d3_ViewportRect[0];
		for (column = 0; column < SKY_COLUMNS; column++) {
			vInterpolate(edges[0], edges[1], (float) column * 0.14285715f, direction);
			vNormalize(direction);
			dome->samples[row * SKY_COLUMNS + column][3] = atan2(direction[0], direction[2]);
			dome->vertices[row * SKY_COLUMNS + column].x = screen_x;
			dome->vertices[row * SKY_COLUMNS + column].y = screen_y;
			dome->vertices[row * SKY_COLUMNS + column].z = 1.0f;
			dome->vertices[row * SKY_COLUMNS + column].rhw = 1.0f;
			screen_x += column_step;
		}
		screen_y += row_step;
	}
}
#else
/* ADDRESS: GOLDTL 0x00459530 */
/* ADDRESS: GOLDDETL 0x0044ecf0 */
char d3sky_Draw(SKY_DOME* dome)
{
	SKY_LAYER* layer;
	SKY_LAYER* first_layer;
	float alpha_progress;
	int start_alpha;
	int target_alpha;
	int alpha;
	int depth_mode;

	if (dome) {
		if (dome->vertex_count == -1) {
			d3sky_RecalcVertices(dome);
		}
		dome->elapsed_ticks = ((unsigned long) gm_GameTicks - dome->last_tick);
		dome->last_tick = gm_GameTicks;
		layer = dome->layers;
		if (layer) {
			do {
				alpha_progress = layer->alpha_progress + dome->elapsed_ticks * layer->alpha_rate;
				layer->alpha_progress = alpha_progress;
				if (alpha_progress > 1.0) {
					layer->alpha_rate = 0;
					layer->alpha_progress = 1.0f;
				}
				start_alpha = layer->start_alpha;
				target_alpha = layer->target_alpha;
				alpha = ((double) start_alpha + ((double) target_alpha - (double) start_alpha) * layer->alpha_progress);
				if (alpha > 0xff) {
					alpha = 0xff;
				}
				layer->alpha = alpha;
				layer->u_offset = fmod(layer->u_offset + layer->u_scroll_rate * dome->elapsed_ticks, 1.0);
				layer = layer->next;
			} while (layer);
			first_layer = dome->layers;
			for (layer = first_layer->next; layer; layer = layer->next) {
				if (layer->alpha == 0xff && !(layer->style.bytes[2] & 1) && !(layer->style.bytes[2] & 2)) {
					first_layer = layer;
				}
			}
			if (first_layer && dome->vertex_count > 0 && d3_SceneRenderLock <= 1) {
				SKY_DEVICE8->vtbl->SetRenderState(SKY_DEVICE8, 0x88, 0);
				SKY_DEVICE8->vtbl->SetRenderState(SKY_DEVICE8, 7, 0);
				SKY_DEVICE8->vtbl->SetVertexShader(SKY_DEVICE8, 0x1c4);
				SKY_DEVICE8->vtbl->SetStreamSource(SKY_DEVICE8, 0, dome->vertex_buffer, sizeof(SKY_VERTEX));
				SKY_DEVICE8->vtbl->SetIndices(SKY_DEVICE8, dome->index_buffer, 0);
				do {
					d3sky_DrawLayer(dome, first_layer);
					first_layer = first_layer->next;
				} while (first_layer);
				SKY_DEVICE8->vtbl->SetRenderState(SKY_DEVICE8, 0x88, 1);
				if (d3_LightingEnabled) {
					depth_mode = (d3_WBufferEnabled != 0) + 1;
				}
				else {
					depth_mode = 0;
				}
				SKY_DEVICE8->vtbl->SetRenderState(SKY_DEVICE8, 7, depth_mode);
			}
		}
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00459710 */
/* ADDRESS: GOLDDETL 0x0044eed0 */
void d3sky_Invalidate(char* sky, char flags)
{
	SKY_DOME* dome = (SKY_DOME*) sky;
	float direction[4];
	float edges[2][4];
	float row_fraction;
	int row;
	int column;

	if (dome == 0) {
		return;
	}
	dome->vertex_count = -1;
	if (flags == 0) {
		return;
	}
	for (row = 0; row < SKY_ROWS; row++) {
		row_fraction = row * 0.2f;
		vInterpolate(
			&d3_ScanHeadStorage.d3_FrustumCornerRays[12],
			&d3_ScanHeadStorage.d3_FrustumCornerRays[4],
			row_fraction,
			edges[0]
		);
		vInterpolate(
			&d3_ScanHeadStorage.d3_FrustumCornerRays[8],
			d3_ScanHeadStorage.d3_FrustumCornerRays,
			row_fraction,
			edges[1]
		);
		for (column = 0; column < SKY_COLUMNS; column++) {
			vInterpolate(edges[0], edges[1], column * 0.14285715f, direction);
			vNormalize(direction);
			dome->samples[row * SKY_COLUMNS + column][3] = atan2(direction[0], direction[2]);
		}
	}
}
#endif

/* ADDRESS: GOLD 0x0045d7f0 */
/* ADDRESS: GOLDTL 0x004597f0 */
/* ADDRESS: GOLDDETL 0x0044efb0 */
/* ADDRESS: GOLDDE 0x0045d800 */
void d3sky_DeleteLayer(char* owner, char* n)
{
	SKY_DOME* dome = (SKY_DOME*) owner;
	SKY_LAYER* layer = (SKY_LAYER*) n;
	SKY_LAYER* p;

	if (dome == 0 || layer == 0) {
		return;
	}
	p = dome->layers;
	if (p == layer) {
		dome->layers = layer->next;
	}
	else {
		while (p != 0 && p->next != layer) {
			p = p->next;
		}
		if (p != 0 && p->next == layer) {
			p->next = layer->next;
		}
	}
	((void (*)(SKY_TEXTURE*)) ts_Delete)(layer->texture);
	m_free_debug(layer);
}

/* ADDRESS: GOLDTL 0x00459870 */
/* ADDRESS: GOLDDETL 0x0044f030 */
/* ADDRESS: GOLD 0x0045d870 */
/* ADDRESS: GOLDDE 0x0045d880 */
SKY_LAYER* d3sky_CreateLayer(
	SKY_DOME* dome,
	unsigned int insert_at_head,
	const char* texture_name,
	unsigned int style,
	float scale,
	float u_offset,
	float v_scale,
	float v_offset
)
{
	SKY_LAYER* layer;
	SKY_LAYER* tail;

	layer = 0;
	if (dome != 0 && texture_name != 0) {
		layer = m_alloc(sizeof(SKY_LAYER), "d3_sky:CreateLayer");
		if (layer != 0) {
			layer->scale = scale;
			layer->u_offset = u_offset;
			layer->u_scroll_rate = 0;
			layer->v_scale = v_scale;
			layer->v_offset = v_offset;
			layer->start_alpha = style;
			layer->target_alpha = style;
			layer->alpha_progress = 1.0f;
			layer->alpha_rate = 0;
			layer->style.value = style;
			layer->texture = ts_LoadBMP(texture_name, style, 0, 0);
			if (layer->texture != 0) {
				SKY_LOAD_SURFACE(layer->texture);
			}
			if (insert_at_head == 0) {
				layer->next = 0;
				if (dome->layers != 0) {
					tail = dome->layers;
					while (tail->next != 0) {
						tail = tail->next;
					}
					tail->next = layer;
				}
				else {
					dome->layers = layer;
				}
			}
			else {
				layer->next = dome->layers;
				dome->layers = layer;
			}
		}
	}
	return layer;
}

/* ADDRESS: GOLD 0x0045d950 */
/* ADDRESS: GOLDTL 0x00459940 */
/* ADDRESS: GOLDDETL 0x0044f100 */
/* ADDRESS: GOLDDE 0x0045d960 */
void d3sky_LayerSetMove(SKY_DOME* dome, SKY_LAYER* layer, float value)
{
	if (dome != 0 && layer != 0) {
		if (value != 0.0f) {
			layer->u_scroll_rate = value * -0.000001f;
		}
		else {
			layer->u_scroll_rate = 0;
		}
	}
}

/* ADDRESS: GOLD 0x0045d990 */
/* ADDRESS: GOLDTL 0x00459980 */
/* ADDRESS: GOLDDETL 0x0044f140 */
/* ADDRESS: GOLDDE 0x0045d9a0 */
void d3sky_LayerSetFade(SKY_DOME* dome, SKY_LAYER* layer, char target_alpha, float duration)
{
	int zero;

	zero = 0;
	if ((int) dome == zero || (int) layer == zero) {
		return;
	}
	if (duration != 0.0f) {
		layer->start_alpha = layer->alpha;
		layer->target_alpha = target_alpha;
		*(int*) &layer->alpha_progress = zero;
		layer->alpha_rate = 1.0f / duration;
	}
	else {
		layer->alpha_progress = 1.0f;
		*(int*) &layer->alpha_rate = zero;
		layer->start_alpha = layer->alpha;
		layer->target_alpha = layer->alpha;
	}
}

/* ADDRESS: GOLD 0x0045d9e0 */
/* ADDRESS: GOLDTL 0x004599d0 */
/* ADDRESS: GOLDDETL 0x0044f190 */
/* ADDRESS: GOLDDE 0x0045d9f0 */
void d3sky_LayerReplaceTexture(void* owner, const char* name)
{
	SKY_LAYER* layer = (SKY_LAYER*) owner;
	SKY_TEXTURE* texture;

	((void (*)(SKY_TEXTURE*)) ts_Delete)(layer->texture);
	texture = ts_LoadBMP(name, layer->style.value, 0, 0);
	layer->texture = texture;
	if (texture != 0) {
		SKY_LOAD_SURFACE(texture);
	}
}

#ifndef REBREW_GOLD
/* ADDRESS: GOLDTL 0x00459a10 */
/* ADDRESS: GOLDDETL 0x0044f1d0 */
void d3_CreateSkyDomeBuffers(SKY_DOME* dome)
{
	SKY_BUFFER** ib;

	if (dome == 0) {
		return;
	}
	if (dome->vertex_buffer != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount = dome->vertex_buffer->vtbl->Release(dome->vertex_buffer);
		dome->vertex_buffer = 0;
	}
	SKY_DEVICE8->vtbl
		->CreateVertexBuffer(SKY_DEVICE8, SKY_SAMPLES * sizeof(SKY_VERTEX), 0x228, 0x1c4, 0, &dome->vertex_buffer);
	ib = &dome->index_buffer;
	if (*ib != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount = (*ib)->vtbl->Release(*ib);
		*ib = 0;
	}
	SKY_DEVICE8->vtbl->CreateIndexBuffer(SKY_DEVICE8, 0x1a4, 0x228, 0x65, 0, ib);
	dome->vertex_count = -1;
}

/* ADDRESS: GOLDTL 0x00459a90 */
/* ADDRESS: GOLDDETL 0x0044f250 */
void d3_ReleaseSkyDomeBuffers(SKY_DOME* dome)
{
	SKY_BUFFER* q;

	if (dome == 0) {
		return;
	}
	q = dome->index_buffer;
	if (q != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount = q->vtbl->Release(q);
		dome->index_buffer = 0;
	}
	q = dome->vertex_buffer;
	if (q != 0) {
		d8_vesa_Storage.d3_LastReleaseRefCount = q->vtbl->Release(q);
		dome->vertex_buffer = 0;
	}
	dome->vertex_count = -1;
}
#endif

/* ADDRESS: GOLD 0x0045da20 */
/* ADDRESS: GOLDDE 0x0045da30 */
/* ADDRESS: GOLDTL 0x00459ae0 */
/* ADDRESS: GOLDDETL 0x0044f2a0 */
SKY_DOME* d3sky_Create(float min_height, float fade_height, float fade_scale)
{
	SKY_DOME* dome;

	dome = m_alloc(sizeof(SKY_DOME), "d3_sky:Create");
	if (dome != 0) {
		*(int*) dome->color = -1;
		dome->layers = 0;
		dome->min_height = min_height;
		dome->last_tick = gm_GameTicks;
		dome->elapsed_ticks = 0;
		dome->fade_height = fade_height;
		dome->fade_scale = fade_scale;
#ifndef REBREW_GOLD
		d3_CreateSkyDomeBuffers(dome);
#endif
		d3sky_Invalidate((char*) dome, 1);
	}
	return dome;
}

/* ADDRESS: GOLD 0x0045da90 */
/* ADDRESS: GOLDDE 0x0045daa0 */
/* ADDRESS: GOLDTL 0x00459b40 */
/* ADDRESS: GOLDDETL 0x0044f300 */
void d3sky_Delete(char* owner)
{
	SKY_DOME* dome = (SKY_DOME*) owner;

	if (dome == 0) {
		return;
	}
	while (dome->layers != 0) {
		d3sky_DeleteLayer((char*) dome, (char*) dome->layers);
	}
#ifndef REBREW_GOLD
	d3_ReleaseSkyDomeBuffers(dome);
#endif
	m_free_debug(dome);
}

/* T&L sets the alpha byte of the light colours. */
#ifdef REBREW_GOLD
#define SKY_COLOR(rgb) (rgb)
#else
#define SKY_COLOR(rgb) (0xff000000 | (rgb))
#endif

/* ADDRESS: GOLD 0x0045dad0 */
/* ADDRESS: GOLDTL 0x00459b80 */
/* ADDRESS: GOLDDETL 0x0044f340 */
/* ADDRESS: GOLDDE 0x0045dae0 */
void d3sky_Init(void)
{
	d3_SceneLightingColors[0] = SKY_COLOR(0x40);
	d3_SceneLightingColors[1] = SKY_COLOR(0xe08080);
	d3_SceneLightingColors[2] = SKY_COLOR(0xe0e0e0);
	d3_SceneLightingColors[3] = SKY_COLOR(0xffffff);
	d3_SceneLightingColors[4] = SKY_COLOR(0xe0e0e0);
	d3_SceneLightingColors[5] = SKY_COLOR(0xe08080);
}

/* ADDRESS: GOLD 0x0045db10 */
/* ADDRESS: GOLDDE 0x0045db20 */
/* ADDRESS: GOLDTL 0x00459bc0 */
/* ADDRESS: GOLDDETL 0x0044f380 */
void d3sky_Done(void)
{
	if (d3_ActiveSky != 0) {
		d3sky_Delete((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
}
