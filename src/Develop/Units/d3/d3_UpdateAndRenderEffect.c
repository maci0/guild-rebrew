#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
void d3_ComposeObserverMatrix(char*, char*, int, float*);

#if defined(REBREW_GOLD)
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
	float x, y, z;    /* 0x00 */
	char pad0c[4];    /* 0x0c */
	float sx, sy;     /* 0x10 */
	char pad18[4];    /* 0x18 */
	float inv_z;      /* 0x1c */
	char pad20[0x20]; /* 0x20 */
	union {
		unsigned int value;
		unsigned char c[4];
	} color;                /* 0x40 */
	char pad44[8];          /* 0x44 */
	unsigned char left : 1; /* 0x4c */
	unsigned char right : 1;
	unsigned char top : 1;
	unsigned char bottom : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char visible : 1;
	char pad4d[2];     /* 0x4d */
	unsigned char fog; /* 0x4f */
} EFFECT_VERTEX;

typedef struct {
	EFFECT_VERTEX* verts[3]; /* 0x00 */
	int* material;           /* 0x0c */
	int* uvs;                /* 0x10 */
	char* texture;           /* 0x14 */
	char pad18[0x0c];        /* 0x18 */
	unsigned char b0 : 7;    /* 0x24 */
	unsigned char visible : 1;
	char pad25[3]; /* 0x25 */
} EFFECT_FACE;

typedef struct {
	char pad00[0x38];
	float x, y, z;          /* 0x38 */
	char pad44[4];          /* 0x44 */
	float size;             /* 0x48 */
	unsigned char color[4]; /* 0x4c */
	unsigned char variant;  /* 0x50 */
	unsigned char flags;    /* 0x51 */
	char pad52[2];          /* 0x52 */
} EFFECT_PARTICLE;

typedef struct {
	float x, y, z;
	float w; /* written by the transform, never read */
} EFFECT_POSITION;

typedef struct {
	int key;
	EFFECT_FACE* face;
} EFFECT_SORT_ENTRY;

typedef struct {
	char pad00[0x28];
	EFFECT_PARTICLE* particles; /* 0x28 */
	char pad2c[0xa4];
	int count;            /* 0xd0 */
	char* texture;        /* 0xd4 */
	int texture_index;    /* 0xd8 */
	EFFECT_VERTEX* verts; /* 0xdc */
	EFFECT_FACE* faces;   /* 0xe0 */
	char pade4[4];
	char matrix[0x210];  /* 0xe8 */
	unsigned char flags; /* 0x2f8 */
	char pad2f9[0x17];
	char (*update)(void* effect, unsigned int ticks); /* 0x310 */
} EFFECT_OBJECT;

extern float d3_ViewportCenterY;
extern float d3_ViewportZNear;
extern char* d3_TextureBank;
extern int g_fb95a0;
extern int g_fb95c0;
extern float g_fc5338;
/* Squared distance of the vertex being fogged. */
extern float g_fc294c;
extern unsigned char g_633450;
/* Vertices, faces and sort entries of the frame, and the face limit. */
extern int g_fc2dc4;
extern int g_fc7b60;
extern int g_fc2dcc;
extern int g_fe73f8;
extern EFFECT_SORT_ENTRY* g_fc2dc8;

void d3_BuildViewMatrix(char* source, char* view, int flags, float* out);
char* d3_FindTextureVariant(int texture_index, char animation_frame_index);

/* ADDRESS: GOLD 0x00455a80 */
/* ADDRESS: GOLDDE 0x00455a90 */
void d3_UpdateAndRenderEffect(void* arg)
{
	EFFECT_OBJECT* obj = arg;
	EFFECT_PARTICLE* p;
	EFFECT_VERTEX* v;
	EFFECT_VERTEX* v1;
	EFFECT_VERTEX* v2;
	EFFECT_VERTEX* v3;
	EFFECT_FACE* face;
	EFFECT_FACE* face2;
	char* texture;
	unsigned char color[4];
	unsigned char fog_level;
	unsigned char visible;
	double fog;
	float matrix[16];
	EFFECT_POSITION pos;
	float inv_z;
	float half;
	float center_x;
	float center_y;
	float half_width;
	float half_height;
	int i;
	int count;

	if (obj->update == 0 || obj->update(obj, (unsigned int) gm_GameTicks) == 0) {
		d3_FreeMeshObject((char*) obj);
		return;
	}
	g_fc7b60 += obj->count * 2;
	g_fc2dc4 += obj->count * 4;
	d3_BuildViewMatrix(obj->matrix, (obj->flags & 0x80) ? 0 : (char*) d3_ActiveCamera, 0, matrix);
	for (i = 0; i < obj->count; i++) {
		p = &obj->particles[i];
		visible = 0;
		face = &obj->faces[i * 2];
		if ((p->flags & 1) && p->color[3] > 0) {
			half = p->size * 0.5f;
			v = &obj->verts[i * 4];
			pos.x = matrix[4] * p->y + matrix[8] * p->z + matrix[0] * p->x + matrix[12];
			pos.y = matrix[5] * p->y + matrix[9] * p->z + matrix[1] * p->x + matrix[13];
			pos.z = matrix[6] * p->y + matrix[10] * p->z + matrix[2] * p->x + matrix[14];
			inv_z = 1.0f / pos.z;
			pos.w = matrix[7] * p->y + matrix[11] * p->z + matrix[3] * p->x + matrix[15];
			g_fc294c = pos.x * pos.x + pos.y * pos.y + pos.z * pos.z;
			if (g_fc294c > d3_FogStartSquared) {
				fog = 255.0 - MIN(255.0, (sqrt(g_fc294c) - d3_FogStart) * d3_FogInvRange);
			}
			else {
				fog = 255.0;
			}
			fog_level = (int) fog;
			d3_FrameMinDepth = MIN(d3_FrameMinDepth, pos.z);
			g_fc5338 = MAX(g_fc5338, pos.z);
			visible = 1;
			center_x = pos.x * (d3_ProjectionDist * inv_z) + d3_ViewportCenterX;
			center_y = pos.y * (d3_ProjectionScaleY * inv_z) + d3_ViewportCenterY;
			half_width = d3_ProjectionDist * inv_z * half;
			half_height = -(d3_ProjectionScaleY * inv_z * half);
			if (center_x - half_width >= (float) d3_ViewportRect[2] ||
				center_x + half_width < (float) d3_ViewportRect[0] ||
				center_y - half_height >= (float) d3_ViewportRect[3] ||
				center_y + half_height < (float) d3_ViewportRect[1] || pos.z >= d3_ViewportZFar ||
				pos.z < d3_ViewportZNear) {
				visible = 0;
			}
		}
		face2 = face + 1;
		face->visible = face2->visible = visible;
		if (visible) {
			v1 = v + 1;
			v2 = v + 2;
			v3 = v + 3;
			texture = p->variant > 0 ? (char*) d3_FindTextureVariant(obj->texture_index, p->variant) : obj->texture;
			face->verts[0] = v;
			face->verts[1] = v1;
			face->verts[2] = v2;
			face->uvs = &g_fb95a0;
			face->texture = texture;
			face2->verts[0] = v;
			face2->verts[1] = v3;
			face2->verts[2] = v1;
			face2->uvs = &g_fb95c0;
			face2->texture = texture;
			if (texture != 0 && (texture[0x6e] & 1)) {
				color[2] = (p->color[2] * p->color[3]) >> 8;
				color[1] = (p->color[1] * p->color[3]) >> 8;
				color[0] = (p->color[0] * p->color[3]) >> 8;
			}
			else {
				*(unsigned int*) color = *(unsigned int*) p->color;
			}
			v->color.value = v1->color.value = v2->color.value = v3->color.value = *(unsigned int*) color;
			v->fog = v1->fog = v2->fog = v3->fog = fog_level;
			v->b4 = v1->b4 = v2->b4 = v3->b4 = 0;
			v->b5 = v1->b5 = v2->b5 = v3->b5 = 0;
			v->visible = v1->visible = v2->visible = v3->visible = 1;

			v->sx = center_x - half_width;
			v->sy = center_y - half_height;
			v->inv_z = inv_z;
			v->x = pos.x - half;
			v->y = pos.y + half;
			v->z = pos.z;
			v->left = v2->left = v->sx < (float) d3_ViewportRect[0];
			v->right = v2->right = (float) d3_ViewportRect[2] <= v->sx;
			v->top = v3->top = (float) d3_ViewportRect[1] > v->sy;
			v->bottom = v3->bottom = (float) d3_ViewportRect[3] <= v->sy;

			v1->sx = center_x + half_width;
			v1->sy = center_y + half_height;
			v1->inv_z = inv_z;
			v1->x = pos.x + half;
			v1->y = pos.y - half;
			v1->z = pos.z;
			v1->left = v3->left = v1->sx < (float) d3_ViewportRect[0];
			v1->right = v3->right = (float) d3_ViewportRect[2] <= v1->sx;
			v1->top = v2->top = (float) d3_ViewportRect[1] > v1->sy;
			v1->bottom = v2->bottom = (float) d3_ViewportRect[3] <= v1->sy;

			v2->sx = center_x - half_width;
			v2->sy = center_y + half_height;
			v2->inv_z = inv_z;
			v2->x = pos.x - half;
			v2->y = pos.y - half;
			v2->z = pos.z;

			v3->sx = center_x + half_width;
			v3->sy = center_y - half_height;
			v3->inv_z = inv_z;
			v3->x = pos.x + half;
			v3->y = pos.y + half;
			v3->z = pos.z;
		}
	}
	count = MIN(obj->count * 2, g_fe73f8 - g_fc2dcc);
	if (g_633450) {
		face = obj->faces;
		for (i = 0; i < count; i++, face++) {
			if (face->visible) {
				texture = face->texture;
				g_fc2dc8->face = face;
				if (texture != 0) {
					g_fc2dc8->key = ((texture - d3_TextureBank) >> 7) + 0x8000;
					*(int*) (texture + 0x54) = d3_CurrentTick;
				}
				else {
					g_fc2dc8->key = 0;
				}
				face->material = &d3_DefaultEffectMaterial;
				g_fc2dc8++;
				g_fc2dcc++;
			}
		}
		return;
	}
	v = obj->verts;
	for (i = 0; i < obj->count * 4; i++, v++) {
		if (v->visible) {
			v->color.c[2] = (int) ((v->color.c[0] * 0.11f + v->color.c[2] * 0.3f + v->color.c[1] * 0.59f) * 0.25f);
		}
	}
	face = obj->faces;
	for (i = 0; i < count; i++, face++) {
		if (face->visible) {
			g_fc2dc8->face = face;
			face->material = &d3_DefaultEffectMaterial;
			g_fc2dc8->key = (int) ((d3_InvViewportZFar * 16777216.0f) * face->verts[0]->z * 3.0);
			g_fc2dc8++;
			g_fc2dcc++;
		}
	}
}

#else
typedef struct {
	char pad00[0x38];
	float x, y, z;          /* 0x38 */
	char pad44[4];          /* 0x44 */
	float size;             /* 0x48 */
	unsigned char color[4]; /* 0x4c */
	unsigned char variant;  /* 0x50 */
	unsigned char flags;    /* 0x51 */
	char pad52[2];          /* 0x52 */
} EFFECT_PARTICLE;

typedef struct {
	char pad00[0x28];
	EFFECT_PARTICLE* particles; /* 0x28 */
	char** textures;            /* 0x2c */
	EFFECT_PARTICLE** visible;  /* 0x30 */
	char pad34[0xa4];
	int count;         /* 0xd8 */
	char* texture;     /* 0xdc */
	int texture_index; /* 0xe0 */
	char pade4[4];
	char matrix[0x214];  /* 0xe8 */
	unsigned char flags; /* 0x2fc */
	char pad2fd[0x13];
	char (*update)(void* effect, unsigned int ticks); /* 0x310 */
} EFFECT_OBJECT;

char* d3_FindTextureVariant(int texture_index, char animation_frame_index);

/* ADDRESS: GOLDTL 0x00452740 */
/* ADDRESS: GOLDDETL 0x00447ff0 */
void d3_UpdateAndRenderEffect(void* arg)
{
	int k;
	int cnt;
	EFFECT_OBJECT* obj;
	int emitted;
	EFFECT_PARTICLE* particle;
	int i;
	int cur;
	float matrix[16];
	char* texture;

	obj = arg;
	if (obj->update == 0 || obj->update(obj, (unsigned int) gm_GameTicks) == 0) {
		d3_FreeMeshObject((char*) obj);
		return;
	}
	d3_FrameFaceCount += obj->count * 2;
	d3_FrameVertexCount += obj->count * 4;
	cnt = 0;
	for (i = 0; i < obj->count; i++) {
		particle = obj->particles + i;
		if ((particle->flags & 1) && particle->color[3] > 0) {
			obj->textures[cnt++] = particle->variant > 0
									   ? (char*) d3_FindTextureVariant(obj->texture_index, particle->variant)
									   : obj->texture;
			obj->visible[cnt - 1] = particle;
		}
	}
	d3_ComposeObserverMatrix(obj->matrix, (obj->flags & 0x20) ? 0 : (char*) d3_ActiveCamera, 0, matrix);
	(*(int(__stdcall**)(void*, int, float*))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x94))(
		d3_Direct3DDevice8,
		0x100,
		matrix
	);
	for (k = 0; k < cnt; k++) {
		texture = obj->textures[k];
		if (texture != 0) {
			(*(int(__stdcall**)(void*, int, void*))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xf4))(
				d3_Direct3DDevice8,
				0,
				*(void**) (texture + 0x50)
			);
			d3_SetRenderMaterialState(
				*(unsigned char*) (texture + 0x58),
				*(unsigned char*) (texture + 0x5a) & 1,
				*(int*) (texture + 0x6c),
				(*(unsigned char*) (texture + 0x5a) >> 1) & 1,
				1
			);
			if (cnt - k > d3_RenderVertexBufferCapacity - d3_RenderVertexBufferCursor) {
				d3_RenderVertexBufferCursor = 0;
			}
			cur = d3_RenderVertexBufferCursor;
			emitted = 0;
			if ((unsigned char) d3_RenderVertexFvf & 0x20) {
				float* vertex;
				EFFECT_PARTICLE* p1;

				(*(int(__stdcall**)(void*, int, unsigned int, void**, int))(*(char**) tp_d3_RenderVertexBuffer + 0x2c))(
					tp_d3_RenderVertexBuffer,
					d3_RenderVertexStride* cur,
					(cnt - k) * d3_RenderVertexStride,
					(void**) &vertex,
					cur ? 0x1000 : 0x2000
				);
				for (i = k; i < cnt; i++) {
					if (obj->textures[i] == obj->textures[k]) {
						int a;

						p1 = obj->visible[i];
						vertex[0] = p1->x;
						vertex[1] = p1->y;
						vertex[2] = p1->z;
						vertex[3] = p1->size;
						if (texture[0x5a] & 1) {
							a = p1->color[3];
							((unsigned int*) vertex)[4] =
								((unsigned int) a << 24) | (((p1->color[2] * a) >> 8 & 0xff) << 16) |
								(((p1->color[1] * a) >> 8 & 0xff) << 8) | ((p1->color[0] * a) >> 8 & 0xff);
						}
						else {
							((unsigned int*) vertex)[4] = *(unsigned int*) p1->color;
						}
						vertex += 5;
						emitted++;
						if (i > k) {
							obj->textures[i] = 0;
						}
					}
				}
			}
			else {
				float* vertex2;
				EFFECT_PARTICLE* p2;
				float size;

				size = 0.0f;
				(*(int(__stdcall**)(void*, int, unsigned int, void**, int))(*(char**) tp_d3_RenderVertexBuffer + 0x2c))(
					tp_d3_RenderVertexBuffer,
					d3_RenderVertexStride* cur,
					(cnt - k) * d3_RenderVertexStride,
					(void**) &vertex2,
					cur ? 0x1000 : 0x2000
				);
				for (i = k; i < cnt; i++) {
					if (obj->textures[i] == obj->textures[k]) {
						int a;

						p2 = obj->visible[i];
						vertex2[0] = p2->x;
						vertex2[1] = p2->y;
						vertex2[2] = p2->z;
						size += p2->size;
						if (texture[0x5a] & 1) {
							a = p2->color[3];
							((unsigned int*) vertex2)[3] =
								((unsigned int) a << 24) | (((p2->color[2] * a) >> 8 & 0xff) << 16) |
								(((p2->color[1] * a) >> 8 & 0xff) << 8) | ((p2->color[0] * a) >> 8 & 0xff);
						}
						else {
							((unsigned int*) vertex2)[3] = *(unsigned int*) p2->color;
						}
						vertex2 += 4;
						emitted++;
						if (i > k) {
							obj->textures[i] = 0;
						}
					}
				}
				size /= emitted;
				(*(int(__stdcall**)(void*, int, int))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xc8))(
					d3_Direct3DDevice8,
					0x9a,
					*(int*) &size
				);
			}
			(*(int(__stdcall**)(void*))(*(char**) tp_d3_RenderVertexBuffer + 0x30))(tp_d3_RenderVertexBuffer);
			(*(int(__stdcall**)(void*, int, int, int))((char*) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0x118))(
				d3_Direct3DDevice8,
				1,
				d3_RenderVertexBufferCursor,
				emitted
			);
			d3_RenderVertexBufferCursor += cnt;
			obj->textures[k] = 0;
		}
	}
	d3_RenderedVertexCount += cnt;
	d3_RenderedFaceCount += cnt;
}

#endif
