/* clang-format off */
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_building_anim_slot.h"
#include <string.h>
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_mesh.h"
#include <math.h>
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_input.h"
#include "Develop/Units/d3/d3_d3d.h"
#include <stdio.h>
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/dd_vesa/dd_device.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/vfs/vfs.h"
#include <stdlib.h>
#include <windows.h>
#include "Develop/Units/d3/d3_triangle_neighbors.h"
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_draw_part_gold.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include "Develop/Units/d3/d3_draw_part_tl.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_sorted_triangles.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/Units/d3/scene_event_entry.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_floor_chunk.h"
#include "Develop/Units/d3/d3_floor_water.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_floor_spec.h"
#include "Develop/Units/d3/d3_floor.h"
/* clang-format on */

/* --- d3_RenderSortedTrianglesHW.c --- */
#if defined(REBREW_GOLD)
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_EndScene(void);
int d3d_GetVertexBufferStorage(void** out_ptr, int* out_count);
void d3d_DrawTriangleList(int a, int b, unsigned int c);
void d3d_SetBlendAndAlphaState(unsigned char blend, unsigned char additive, unsigned char test);

/* D3DTLVERTEX, SIZE 0x20 */
typedef struct D3_SCREEN_VERTEX {
	float x;
	float y;
	float depth;
	float reciprocal_w;
	int color;
	int specular;
	float u;
	float v;
} D3_SCREEN_VERTEX;

typedef int(__stdcall* D3D_SET_TEXTURE)(void*, unsigned int, void*);

extern void* d3d_Device;
extern int d3d_LastResult;
extern float d3_FrameMinDepth;
extern float g_fc5338;
extern unsigned int g_6334a0;
extern char d3_FogEnabled;
extern float d3_TextureScrollUOffsets[32];
extern float d3_TextureScrollVOffsets[32];
extern int d3_FrameTextureBytes;
extern unsigned char d3_TexturingDisabled;
extern float d3_DepthScale;
extern float d3_TriangleDepthOffset;
extern float d3_TriangleOffsetU;
extern float d3_TriangleOffsetV;

/* Writes one screen vertex with the texture coordinates at uv. Clobbers eax, edx, esi and edi. Asm because the original
 * is (docs/handwritten-asm.md). */
__inline static void d3_EmitVertex(D3_SCREEN_VERTEX* out, D3_QUEUE_VERTEX* vertex, float* uv)
{
#ifdef NOASM
	out->x = vertex->screen_x;
	out->y = vertex->screen_y;
	*(int*) &out->reciprocal_w = vertex->reciprocal_w;
	out->color = vertex->color;
	out->specular = vertex->status.specular;
	out->depth = (vertex->z + d3_TriangleDepthOffset) * d3_DepthScale;
	out->u = uv[0] + d3_TriangleOffsetU;
	out->v = uv[1] + d3_TriangleOffsetV;
#else
	/* clang-format off */
	__asm {
		mov edi, out
		mov esi, vertex
		mov edx, uv
		mov eax, [esi+16]    ; screen x and y
		mov [edi], eax
		mov eax, [esi+20]
		mov [edi+4], eax
		mov eax, [esi+28]    ; 1 / w
		mov [edi+12], eax
		mov eax, [esi+64]    ; color
		mov [edi+16], eax
		mov eax, [esi+76]    ; specular
		mov [edi+20], eax
		fld dword ptr [esi+8]
		fadd d3_TriangleDepthOffset
		fmul d3_DepthScale
		fstp dword ptr [edi+8]
		fld dword ptr [edx]
		fadd d3_TriangleOffsetU
		fstp dword ptr [edi+24]
		fld dword ptr [edx+4]
		fadd d3_TriangleOffsetV
		fstp dword ptr [edi+28]
	}
	/* clang-format on */
#endif
}

/* Draws the sorted queue from the first entry to the last, one batch per texture. */
/* ADDRESS: GOLD 0x0043a7d0 */
/* ADDRESS: GOLDDE 0x0043a7d0 */
void d3_RenderSortedTrianglesHW(void)
{
	/* Writes one screen vertex of a clipped triangle; vertex_ names a pointer variable. Clobbers eax, ecx, edx, esi
	 * and edi. Asm because the original is (docs/handwritten-asm.md). A macro because native reads the caller's
	 * variable, not a copy. Order: 1 / z starts, then u, v, screen x and y, color and specular move, then 1 / z and the
	 * depth are stored. */
#ifdef NOASM
#define D3_EMIT_CLIPPED_VERTEX(out_, vertex_)                                                                          \
	do {                                                                                                               \
		D3_SCREEN_VERTEX* out = (out_);                                                                                \
		out->reciprocal_w = 1.0f / (vertex_)->z;                                                                       \
		out->u = (vertex_)->clip_u;                                                                                    \
		out->v = (vertex_)->clip_v;                                                                                    \
		out->x = (vertex_)->screen_x;                                                                                  \
		out->y = (vertex_)->screen_y;                                                                                  \
		out->color = (vertex_)->color;                                                                                 \
		out->specular = (vertex_)->status.specular;                                                                    \
		out->depth = ((vertex_)->z + d3_TriangleDepthOffset) * d3_DepthScale;                                          \
	} while (0)
#else
	/* clang-format off */
#define D3_EMIT_CLIPPED_VERTEX(out_, vertex_) \
	do { \
		float* v = &(vertex_)->clip_v; \
		float* u = &(vertex_)->clip_u; \
		D3_SCREEN_VERTEX* out = (out_); \
		__asm { mov edi, out } \
		__asm { mov esi, vertex_ } \
		__asm { mov ecx, u } \
		__asm { mov edx, v } \
		__asm { fld1 } \
		__asm { fdiv dword ptr [esi+8] } \
		__asm { mov eax, [ecx] } \
		__asm { mov [edi+24], eax } \
		__asm { mov eax, [edx] } \
		__asm { mov [edi+28], eax } \
		__asm { mov eax, [esi+16] } \
		__asm { mov [edi], eax } \
		__asm { mov eax, [esi+20] } \
		__asm { mov [edi+4], eax } \
		__asm { mov eax, [esi+64] } \
		__asm { mov [edi+16], eax } \
		__asm { mov eax, [esi+76] } \
		__asm { mov [edi+20], eax } \
		__asm { fstp dword ptr [edi+12] } \
		__asm { fld dword ptr [esi+8] } \
		__asm { fadd d3_TriangleDepthOffset } \
		__asm { fmul d3_DepthScale } \
		__asm { fstp dword ptr [edi+8] } \
	} while (0)
/* clang-format on */
#endif

	D3_SCREEN_VERTEX fan;
	D3_SCREEN_VERTEX* second;
	D3_SCREEN_VERTEX* third;
	D3_SCREEN_VERTEX* next;
	D3_QUEUE_VERTEX** list;
	D3_QUEUE_VERTEX* vertex;
	D3_QUEUE_TRIANGLE* triangle;
	D3_QUEUE_TEXTURE* texture;
	D3_CLIP_PLANES* planes;
	void* surface;
	void* buffer;
	float* triangle_uv;
	float near_depth;
	float reciprocal;
	int storage;
	int limit;
	unsigned int count;
	unsigned int k;
	int i;
	unsigned char environment;

	environment = 0;
	surface = 0;
	texture = 0;
	d3_FrameTextureBytes = 0;
	d3_TextureSwitchCount = 0;
	near_depth = d3_FrameMinDepth > 0.0f ? d3_FrameMinDepth : 0.0f;
	d3_DepthScale = 1.0f / (g_fc5338 + 50.0f - near_depth);
	d3d_BeginScene(d3_FogEnabled, g_6334a0, 1);
	storage = d3d_GetVertexBufferStorage(&buffer, &limit);
	limit -= 0x80;
	next = (D3_SCREEN_VERTEX*) buffer;
	count = 0;
	for (i = 0; i < g_fc2dcc; i++) {
		triangle = g_fc2de0[i].triangle;
		planes = triangle->planes;
		triangle_uv = triangle->uv;
		if (texture != triangle->texture) {
			d3d_DrawTriangleList(storage, (int) buffer, count);
			storage = d3d_GetVertexBufferStorage(&buffer, &limit);
			limit -= 0x80;
			next = (D3_SCREEN_VERTEX*) buffer;
			count = 0;
			texture = triangle->texture;
			if (!d3_TexturingDisabled && texture != 0 && texture->surface != surface) {
				surface = texture->surface;
				d3d_LastResult = ((D3D_SET_TEXTURE) (*(void***) d3d_Device)[38])(d3d_Device, 0, surface);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d3\\d3_engine.c",
						0x4c3,
						"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, oldtext)"
					);
				}
				d3_TextureSwitchCount++;
				if (texture->flags & 8) {
					d3_FrameTextureBytes +=
						(unsigned int) (texture->bits_per_pixel * texture->width * texture->width) >> 3;
				}
				else {
					d3_FrameTextureBytes +=
						(int) ((unsigned int) (texture->bits_per_pixel * texture->width * texture->width) *
							   (1.0f / 6.0f));
				}
			}
			if (texture != 0) {
				environment = texture->flags & 1;
				d3d_SetBlendAndAlphaState(
					texture->opacity < 0xff,
					texture->blend_flags & 1,
					(texture->blend_flags >> 1) & 1
				);
			}
		}
		if (texture != 0) {
			float scroll;

			d3_TriangleOffsetU = d3_TextureScrollVOffsets[texture->scroll_u & 0x1f] + triangle->offset_u;
			scroll = d3_TextureScrollUOffsets[texture->scroll_v & 0x1f];
			d3_TriangleOffsetV = scroll + triangle->offset_v;
		}
		else {
			d3_TriangleOffsetV = 0.0f;
			d3_TriangleOffsetU = 0.0f;
		}
		d3_TriangleDepthOffset = triangle->depth_offset - near_depth;
		if (((triangle->vertices[0]->status.clip_flags | triangle->vertices[2]->status.clip_flags |
			  triangle->vertices[1]->status.clip_flags) &
			 0x3f) +
				planes->mirrored ==
			0) {
			if (environment) {
				d3_EmitVertex(next++, triangle->vertices[0], &triangle->vertices[0]->env_u);
				d3_EmitVertex(next++, triangle->vertices[1], &triangle->vertices[1]->env_u);
				d3_EmitVertex(next++, triangle->vertices[2], &triangle->vertices[2]->env_u);
			}
			else {
				d3_EmitVertex(next++, triangle->vertices[0], triangle_uv);
				d3_EmitVertex(next++, triangle->vertices[1], triangle_uv + 2);
				d3_EmitVertex(next++, triangle->vertices[2], triangle_uv + 4);
			}
			count += 3;
		}
		else {
			d3_ClipVertexLists[0][0] = triangle->vertices[0];
			d3_ClipVertexLists[0][1] = triangle->vertices[1];
			d3_ClipVertexLists[0][2] = triangle->vertices[2];
			if (environment) {
				vertex = triangle->vertices[0];
				vertex->clip_u = d3_TriangleOffsetU + vertex->env_u;
				vertex->clip_v = d3_TriangleOffsetV + vertex->env_v;
				vertex = triangle->vertices[1];
				vertex->clip_u = d3_TriangleOffsetU + vertex->env_u;
				vertex->clip_v = d3_TriangleOffsetV + vertex->env_v;
				vertex = triangle->vertices[2];
				vertex->clip_u = d3_TriangleOffsetU + vertex->env_u;
				vertex->clip_v = d3_TriangleOffsetV + vertex->env_v;
			}
			else {
				vertex = triangle->vertices[0];
				vertex->clip_u = d3_TriangleOffsetU + triangle_uv[0];
				vertex->clip_v = d3_TriangleOffsetV + triangle_uv[1];
				vertex = triangle->vertices[1];
				vertex->clip_u = d3_TriangleOffsetU + triangle_uv[2];
				vertex->clip_v = d3_TriangleOffsetV + triangle_uv[3];
				vertex = triangle->vertices[2];
				vertex->clip_u = d3_TriangleOffsetU + triangle_uv[4];
				vertex->clip_v = d3_TriangleOffsetV + triangle_uv[5];
			}
			d3_ClipInputCount = 3;
			list = (D3_QUEUE_VERTEX**) d3_ClipVertexList((unsigned int*) planes);
			if (d3_ClipOutputCount >= 3) {
				d3_ClippedTriangleCount += d3_ClipOutputCount - 3;
				for (k = 0; k < d3_ClipOutputCount; k++) {
					vertex = list[k];
					if ((vertex->status.clip_flags & 0x80) == 0) {
						reciprocal = 1.0f / vertex->z;
						vertex->screen_x = d3_ProjectionDist * vertex->x * reciprocal + d3_ViewportCenterX;
						vertex->screen_y = d3_ProjectionScaleY * vertex->y * reciprocal + d3_ViewportCenterY;
					}
				}
				vertex = list[0];
				D3_EMIT_CLIPPED_VERTEX(&fan, vertex);
				for (k = 1; k < d3_ClipOutputCount - 1; k++) {
					{
						int n;
						char* dst;
						char* src;
						n = sizeof(fan);
						src = (char*) &fan;
						dst = (char*) next++;
#ifdef NOASM
						{
							char* copy_dst_ = dst;
							const char* copy_src_ = src;
							int copy_len_ = (int) n;

							while (copy_len_-- > 0) {
								*copy_dst_++ = *copy_src_++;
							}
						}
#else
						/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
						 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx, esi
						 * and edi. Asm because the original likely used an inline asm copy macro,
						 * and no MSVC 6 memcpy spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
					}
					second = next;
					vertex = list[k];
					D3_EMIT_CLIPPED_VERTEX(next++, vertex);
					third = next;
					vertex = list[k + 1];
					D3_EMIT_CLIPPED_VERTEX(next++, vertex);
					count += 3;
					if ((int) (triangle->one_sided - triangle->reversed - planes->mirrored) == 1 &&
						(fan.y - third->y) * (fan.x - second->x) < (fan.y - second->y) * (fan.x - third->x)) {
						next -= 3;
						count -= 3;
					}
				}
			}
		}
		if (count >= (unsigned int) limit) {
			d3d_DrawTriangleList(storage, (int) buffer, count);
			storage = d3d_GetVertexBufferStorage(&buffer, &limit);
			limit -= 0x80;
			next = (D3_SCREEN_VERTEX*) buffer;
			count = 0;
		}
	}
	d3d_DrawTriangleList(storage, (int) buffer, count);
	d3d_EndScene();
}
#endif

/* --- d3_ApplyAnimDelta.c --- */

struct D3_ANIM_FRAME {
	char pad0[0x20];
	float position[3];
	float rotation[3];
	char pad38[0x88];
};
/* SIZE 0xc0 */

void d3_SetNodePosition(char* p, int* v);
void d3_SetObjectRotation(char* o, int* v);

#define D3_ANIM_FRAMES(anim) ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)

/* ADDRESS: GOLD 0x004315c0 */
/* ADDRESS: GOLDTL 0x004311a0 */
/* ADDRESS: GOLDDETL 0x0042a8b0 */
/* ADDRESS: GOLDDE 0x004315c0 */
void d3_ApplyAnimDelta(char* node, char* anim, int from_frame, int to_frame, int flags)
{
	float delta[4];
	float new_position[4];

	if ((flags & 1) == 1) {
		delta[0] = D3_ANIM_FRAMES(anim)[to_frame].position[0] - D3_ANIM_FRAMES(anim)[from_frame].position[0];
		delta[1] = D3_ANIM_FRAMES(anim)[to_frame].position[1] - D3_ANIM_FRAMES(anim)[from_frame].position[1];
		delta[2] = D3_ANIM_FRAMES(anim)[to_frame].position[2] - D3_ANIM_FRAMES(anim)[from_frame].position[2];
		new_position[0] = delta[2] * *(float*) (node + 0x1ac) + delta[1] * *(float*) (node + 0x19c) +
						  delta[0] * *(float*) (node + 0x18c);
		new_position[1] = delta[2] * *(float*) (node + 0x1b0) + delta[1] * *(float*) (node + 0x1a0) +
						  delta[0] * *(float*) (node + 0x190);
		new_position[2] = delta[2] * *(float*) (node + 0x1b4) + delta[1] * *(float*) (node + 0x1a4) +
						  delta[0] * *(float*) (node + 0x194);
		new_position[0] += *(float*) (node + 0x4c);
		new_position[1] += *(float*) (node + 0x50);
		new_position[2] += *(float*) (node + 0x54);
		d3_SetNodePosition(node, (int*) new_position);
	}
	if ((flags & 2) == 2) {
		delta[0] = D3_ANIM_FRAMES(anim)[to_frame].rotation[0] - D3_ANIM_FRAMES(anim)[from_frame].rotation[0];
		delta[1] = D3_ANIM_FRAMES(anim)[to_frame].rotation[1] - D3_ANIM_FRAMES(anim)[from_frame].rotation[1];
		delta[2] = D3_ANIM_FRAMES(anim)[to_frame].rotation[2] - D3_ANIM_FRAMES(anim)[from_frame].rotation[2];
		delta[0] += *(float*) (node + 0x84);
		delta[1] += *(float*) (node + 0x88);
		delta[2] += *(float*) (node + 0x8c);
		d3_SetObjectRotation(node, (int*) delta);
	}
}

/* --- d3_AccumulateAnimDelta.c --- */
struct AnimFrame {
	char pad0[4];
	int len;
	char pad8[0x18];
	float pos[3];
	char pad2c[0x94];
};
/* SIZE 0xc0 */

#define FRAMES_431330(an) (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))

/* ADDRESS: GOLDTL 0x00431330 */
/* ADDRESS: GOLDDETL 0x0042aa40 */
/* ADDRESS: GOLDDE 0x00431750 */
void d3_AccumulateAnimDelta(char* node, char* an, int t, int key, int flags)
{
	int cur;
	int curt;
	int keylen;
	int curlen;
	int i;
	float f;
	float d[4];
	float acc[4];

	keylen = FRAMES_431330(an)[key].len;
	cur = ((D3_BUILDING_ANIM_SLOT*) an)->f_c;
	curt = ((D3_BUILDING_ANIM_SLOT*) an)->f_10;
	curlen = FRAMES_431330(an)[cur].len;
	if (t == curt && key == cur) {
		return;
	}
	if ((flags & 1) == 1) {
		if (cur < key) {
			f = 1.0f - (float) curt / curlen;
			d[0] = FRAMES_431330(an)[cur + 1].pos[0] - FRAMES_431330(an)[cur].pos[0];
			d[1] = FRAMES_431330(an)[cur + 1].pos[1] - FRAMES_431330(an)[cur].pos[1];
			d[2] = FRAMES_431330(an)[cur + 1].pos[2] - FRAMES_431330(an)[cur].pos[2];
			acc[0] = d[0] * f;
			acc[1] = d[1] * f;
			acc[2] = d[2] * f;
		}
		else {
			acc[0] = 0.0f;
			acc[1] = 0.0f;
			acc[2] = 0.0f;
		}
		for (i = cur + 1; i < key; i++) {
			d[0] = FRAMES_431330(an)[i + 1].pos[0] - FRAMES_431330(an)[i].pos[0];
			d[1] = FRAMES_431330(an)[i + 1].pos[1] - FRAMES_431330(an)[i].pos[1];
			d[2] = FRAMES_431330(an)[i + 1].pos[2] - FRAMES_431330(an)[i].pos[2];
			acc[0] += d[0];
			acc[1] += d[1];
			acc[2] += d[2];
		}
		f = (cur == key ? (float) (t - curt) : (float) t) / keylen;
		d[0] = FRAMES_431330(an)[key + 1].pos[0] - FRAMES_431330(an)[key].pos[0];
		d[1] = FRAMES_431330(an)[key + 1].pos[1] - FRAMES_431330(an)[key].pos[1];
		d[2] = FRAMES_431330(an)[key + 1].pos[2] - FRAMES_431330(an)[key].pos[2];
		d[0] *= f;
		d[1] *= f;
		d[2] *= f;
		acc[0] += d[0];
		acc[1] += d[1];
		acc[2] += d[2];
		d[0] =
			acc[2] * *(float*) (node + 0x1ac) + acc[1] * *(float*) (node + 0x19c) + acc[0] * *(float*) (node + 0x18c);
		d[1] =
			acc[2] * *(float*) (node + 0x1b0) + acc[1] * *(float*) (node + 0x1a0) + acc[0] * *(float*) (node + 0x190);
		d[2] =
			acc[2] * *(float*) (node + 0x1b4) + acc[1] * *(float*) (node + 0x1a4) + acc[0] * *(float*) (node + 0x194);
		d[0] += *(float*) (node + 0x4c);
		d[1] += *(float*) (node + 0x50);
		d[2] += *(float*) (node + 0x54);
		d3_SetNodePosition(node, (int*) d);
	}
	((D3_BUILDING_ANIM_SLOT*) an)->f_c = key;
	((D3_BUILDING_ANIM_SLOT*) an)->f_10 = t;
}

/* --- d3_BindAnimTrackNodes.c --- */

/* Edition offsets verified against native track binding bodies. */
#if defined(REBREW_GOLD)
#define BIND_TRACK_RECORD_OFFSET 0x188
#define BIND_CHILD_LIST_OFFSET 0x1fc
#define BIND_SIBLING_LINK_OFFSET 0x1f0
#else
#define BIND_TRACK_RECORD_OFFSET 0x494
#define BIND_CHILD_LIST_OFFSET 0x200
#define BIND_SIBLING_LINK_OFFSET 0x1f4
#endif

/* ADDRESS: GOLDDE 0x004319e0 */
/* ADDRESS: GOLDTL 0x004315c0 */
/* ADDRESS: GOLDDETL 0x0042acd0 */
char d3_BindAnimTrackNodes(char* obj)
{
	char* child;
	char* rec;
	char* elem;
	char* node;
	char* ent;
	int n;
	int i;
	int j;

	n = 0;
	if (obj == 0) {
		return 0;
	}
	child = *(char**) (obj + 0x1ec);
	if (child == 0) {
		return 0;
	}
	rec = child + BIND_TRACK_RECORD_OFFSET;
	for (j = 0; j < 3; j++) {
		elem = *(char**) (rec - 0x10);
		if (elem != 0) {
			*(int*) rec = -1;
			n = 0;
			i = 0;
			ent = elem + 0x40;
			do {
				if (i >= *(int*) (elem + 0x144)) {
					break;
				}
				for (node = *(char**) (obj + BIND_CHILD_LIST_OFFSET); node != 0;
					 node = *(char**) (node + BIND_SIBLING_LINK_OFFSET)) {
					if (strcmp((char*) (*(int*) (node + 0x1ec) + 0xb4), ent) == 0) {
						*(n + rec) = i;
						n++;
					}
				}
				i++;
				ent += 0x40;
			} while (n < 4);
		}
		rec += 0x7c;
	}
	return 0;
}

/* --- d3_UpdateObjectAnimPose.c --- */

/* Field offsets that differ between the editions. */
#ifdef REBREW_GOLD
#define POSE_PLAN_NAMES 0x104
#define POSE_PLAN_ACTIVE 0x288
#define POSE_PLAN_SLOTS 0x110
#define POSE_NAME_COUNT 0x208
#define POSE_FIRST_CHILD 0x1fc
#define POSE_NEXT_CHILD 0x1f0
#else
#define POSE_PLAN_NAMES 0x40c
#define POSE_PLAN_ACTIVE 0x594
#define POSE_PLAN_SLOTS 0x41c
#define POSE_NAME_COUNT 0x2a0
#define POSE_FIRST_CHILD 0x200
#define POSE_NEXT_CHILD 0x1f4
#endif

typedef struct PathRec {
	char name[0x40];
	int flag;
	float target[4];
	float pos[4];
	float mat[3][4];
	char pad94[0x10];
} PathRec;
/* SIZE 0xa4 */

typedef struct Edge {
	int from;
	int to;
	int weight;
	char pad[0x34];
	float k;
	char pad44[0x24];
	int anim;
	char pad6c[0xc];
	unsigned char ids[4];
} Edge;
/* SIZE 0x7c */

typedef struct PoseState {
	char pad0[POSE_PLAN_SLOTS];
	Edge slots[3];
} PoseState;

/* forward decl removed: d3_SetNodePosition defined below */
/* forward decl removed: d3_SetObjectRotation defined below */
int strcmp(const char* a, const char* b);
char* strcpy(char* a, const char* b);

#pragma optimize("y", off)

/* Inferred name: blends bound object animation tracks into child poses. */
/* ADDRESS: GOLD 0x00431ae0 */
/* ADDRESS: GOLDDE 0x00431ae0 */
/* ADDRESS: GOLDTL 0x004316c0 */
/* ADDRESS: GOLDDETL 0x0042add0 */
void d3_UpdateObjectAnimPose(int obj)
{
	PathRec rec[4];
	float right[0x10];
	float left[0x10];
	float w;
	int* plan;
	unsigned char* cand;
	unsigned char* names;
	unsigned char* pose;
	Edge* edge;
	int child;
	int count;
	int lane;
	int i;
	int j;
	int k;
	int id;
	char* fd;
	int byte_count;

	if (obj == 0) {
		return;
	}
	plan = (int*) *(int*) (obj + 0x1ec);
	if (plan == 0) {
		return;
	}
	if (*(int*) ((char*) plan + POSE_PLAN_NAMES) == 0) {
		return;
	}
	count = 0;
	if (*((char*) plan + POSE_PLAN_ACTIVE) != 0) {
		fd = (char*) rec;
		byte_count = sizeof(rec);
		/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fd);
			int fill_len_ = (int) (byte_count);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, fd          ; edi = destination
			mov ebx, byte_count  ; ebx = byte count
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
#endif
		for (i = 0; i < 3; i++) {
			int nblock;
			float out[4];

			edge = &(*(PoseState**) (obj + 0x1ec))->slots[i];
			nblock = edge->anim;
			if (edge->anim != 0) {
				lane = 0;
				do {
					if (edge->ids[lane] < 0xff) {
						id = edge->ids[lane];
						cand = (unsigned char*) ((id + 1) * 0x40 + nblock);
						for (j = 0; j < count; j++) {
							if (strcmp(rec[j].name, (char*) cand) == 0) {
								break;
							}
						}
						if (j >= count) {
							if (count >= 4) {
								continue;
							}
							names = (unsigned char*) *(int*) (*(int*) (obj + 0x1ec) + POSE_PLAN_NAMES);
							strcpy(rec[count].name, (char*) cand);
							for (k = 0; k < names[POSE_NAME_COUNT]; k++) {
								if (strcmp((char*) names + 0x74 + k * 0x58, (char*) cand) == 0) {
									rec[count].pos[0] = *(float*) ((char*) names + k * 0x58 + 0xb4);
									rec[count].pos[1] = *(float*) ((char*) names + k * 0x58 + 0xb8);
									rec[count].pos[2] = *(float*) ((char*) names + k * 0x58 + 0xbc);
									break;
								}
							}
							w = (float) edge->weight / *(int*) (*(char**) (nblock + 0x15c) + edge->from * 0xc0 + 4);
							d3_LerpVec3(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x54),
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x54),
								w,
								out
							);
							out[0] -= rec[count].pos[0];
							out[1] -= rec[count].pos[1];
							out[2] -= rec[count].pos[2];
							rec[count].target[0] = (float) ((double) edge->k * out[0]);
							rec[count].target[1] = (float) ((double) edge->k * out[1]);
							rec[count].target[2] = (float) ((double) edge->k * out[2]);
							rec[count].target[0] = (float) ((double) rec[count].target[0] + rec[count].pos[0]);
							rec[count].target[1] = rec[count].pos[1] + rec[count].target[1];
							rec[count].target[2] += rec[count].pos[2];
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x60),
								left
							);
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x60),
								right
							);
							for (k = 0; k < 3; k++) {
								d3_LerpVec3(left + k * 4, right + k * 4, w, rec[count].mat[k]);
							}
							rec[count].flag = 1;
							count++;
						}
						else {
							w = (float) edge->weight / *(int*) (*(char**) (nblock + 0x15c) + edge->from * 0xc0 + 4);
							d3_LerpVec3(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x54),
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x54),
								w,
								out
							);
							out[0] -= rec[j].target[0];
							out[1] -= rec[j].target[1];
							out[2] -= rec[j].target[2];
							rec[j].target[0] = (float) ((double) edge->k * out[0] + rec[j].target[0]);
							rec[j].target[1] = (float) ((double) edge->k * out[1]) + rec[j].target[1];
							rec[j].target[2] += (double) edge->k * out[2];
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x60),
								left
							);
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x60),
								right
							);
							for (k = 0; k < 3; k++) {
								d3_LerpVec3(left + k * 4, right + k * 4, w, out);
								rec[j].mat[k][0] = out[0] + rec[j].mat[k][0];
								rec[j].mat[k][1] = out[1] + rec[j].mat[k][1];
								rec[j].mat[k][2] = out[2] + rec[j].mat[k][2];
							}
							rec[j].flag++;
						}
					}
				} while (++lane < 4);
			}
		}
	}
	if (count == 0) {
		pose = (unsigned char*) *(int*) (*(int*) (obj + 0x1ec) + POSE_PLAN_NAMES);
		for (child = *(int*) (obj + POSE_FIRST_CHILD); child != 0; child = *(int*) (child + POSE_NEXT_CHILD)) {
			cand = (unsigned char*) *(int*) (child + 0x1ec);
			if (cand == 0 || cand[0xb4] == 0) {
				continue;
			}
			for (k = 0; k < pose[POSE_NAME_COUNT]; k++) {
				if (strcmp((char*) pose + 0x74 + k * 0x58, (char*) cand + 0xb4) == 0) {
					break;
				}
			}
			if (k < pose[POSE_NAME_COUNT]) {
				d3_SetNodePosition((char*) child, (int*) (pose + k * 0x58 + 0xb4));
				d3_SetObjectRotation((char*) child, (int*) (pose + k * 0x58 + 0xc0));
			}
		}
	}
	else {
		for (i = 0; i < count; i++) {
			float q[3];

			w = 1.0f / (float) rec[i].flag;
			for (k = 0; k < 3; k++) {
				rec[i].mat[k][0] = w * rec[i].mat[k][0];
				rec[i].mat[k][1] = w * rec[i].mat[k][1];
				rec[i].mat[k][2] = w * rec[i].mat[k][2];
			}
			d3_MatrixToEulerAngles(rec[i].mat[0], q);
			for (child = *(int*) (obj + POSE_FIRST_CHILD); child != 0; child = *(int*) (child + POSE_NEXT_CHILD)) {
				if (*(int*) (child + 0x1ec) != 0 &&
					strcmp(rec[i].name, (char*) (*(int*) (child + 0x1ec) + 0xb4)) == 0) {
					d3_SetNodePosition((char*) child, (int*) rec[i].target);
					d3_SetObjectRotation((char*) child, (int*) q);
				}
			}
		}
	}
}
#pragma optimize("", on)

/* --- d3_GetAnimFrameOffset.c --- */
/* ADDRESS: GOLDTL 0x00431d70 */
void d3_GetAnimFrameOffset(char* obj, char* data, int idx, int unused, float* out)
{
	out[0] = *(float*) (*(char**) (*(char**) (data + 0x68) + 0x15c) + idx * 0xc0 + 0x2c) + *(float*) (obj + 0x84);
	out[1] = *(float*) (*(char**) (*(char**) (data + 0x68) + 0x15c) + idx * 0xc0 + 0x30) + *(float*) (obj + 0x88);
	out[2] = *(float*) (*(char**) (*(char**) (data + 0x68) + 0x15c) + idx * 0xc0 + 0x34) + *(float*) (obj + 0x8c);
}

/* --- d3_EvalAnimSlotPosition.c --- */

typedef struct D3_ANIMATION_CAMERA_STATE {
	char pad_00[0x4c];
	float position[3];
	char pad_58[0x20];
	float outputPositionOffset[3];
	char pad_84[0x108];
	float rotationBasis[3][4];
} D3_ANIMATION_CAMERA_STATE;

typedef struct D3_PATH_SEGMENT {
	int id;
	int segmentLength;
	char pad_08[0x18];
	float positionX;
	float positionY;
	float positionZ;
	char pad_2c[0x94];
} D3_PATH_SEGMENT;

typedef struct D3_ANIMATION_PATH_INFO {
	char pad_00[0x15c];
	D3_PATH_SEGMENT* segments;
	char pad_160[9];
	unsigned char pathActive;
} D3_ANIMATION_PATH_INFO;

typedef struct D3_ANIMATION_PATH_STATE {
	int startSegmentIndex;
	int endSegmentIndex;
	int segmentOffset;
	int currentSegmentIndex;
	int currentSegmentOffset;
	char pad_14[0x54];
	D3_ANIMATION_PATH_INFO* info;
} D3_ANIMATION_PATH_STATE;
#if defined(REBREW_GOLD)
/* Inferred name: evaluates animation displacement in object coordinates. */
/* ADDRESS: GOLD 0x00432190 */
/* ADDRESS: GOLDDE 0x00432190 */
void d3_EvaluateAnimationPosition(
	D3_ANIMATION_CAMERA_STATE* cam,
	D3_ANIMATION_PATH_STATE* ps,
	int segmentIndex,
	int segmentOffset,
	float* out
)
{

	int currentSegment;
	int currentOffset, currentLength, targetLength;
	D3_ANIMATION_PATH_INFO* info;
	int i;
	float t;
	float p[4];
	float d[4];

	info = ps->info;
	out[0] = 0.0f;
	out[1] = 0.0f;
	out[2] = 0.0f;
	if (info->pathActive != 0) {
		targetLength = info->segments[segmentIndex].segmentLength;
		currentSegment = ps->currentSegmentIndex;
		currentOffset = ps->currentSegmentOffset;
		currentLength = info->segments[currentSegment].segmentLength;
		if (segmentOffset == currentOffset && currentSegment == segmentIndex) {
			out[0] = cam->outputPositionOffset[0] + cam->position[0];
			out[1] = cam->outputPositionOffset[1] + cam->position[1];
			out[2] = cam->outputPositionOffset[2] + cam->position[2];
			return;
		}
		if (currentSegment < segmentIndex) {
			t = 1.0f - (float) currentOffset / (float) currentLength;
			p[0] = info->segments[currentSegment + 1].positionX - info->segments[currentSegment].positionX;
			p[1] = info->segments[currentSegment + 1].positionY - info->segments[currentSegment].positionY;
			p[2] = info->segments[currentSegment + 1].positionZ - info->segments[currentSegment].positionZ;
			d[0] = p[0] * t;
			d[1] = p[1] * t;
			d[2] = p[2] * t;
		}
		for (i = currentSegment + 1; i < segmentIndex; i++) {
			p[0] = info->segments[i + 1].positionX - info->segments[i].positionX;
			p[1] = info->segments[i + 1].positionY - info->segments[i].positionY;
			p[2] = info->segments[i + 1].positionZ - info->segments[i].positionZ;
			d[0] += p[0];
			d[1] += p[1];
			d[2] += p[2];
		}
		if (currentSegment == segmentIndex) {
			segmentOffset -= currentOffset;
			t = (float) segmentOffset / (float) targetLength;
		}
		else {
			t = (float) segmentOffset / (float) targetLength;
		}
		p[0] = info->segments[segmentIndex + 1].positionX - info->segments[segmentIndex].positionX;
		p[1] = info->segments[segmentIndex + 1].positionY - info->segments[segmentIndex].positionY;
		p[2] = info->segments[segmentIndex + 1].positionZ - info->segments[segmentIndex].positionZ;
		p[0] *= t;
		p[1] *= t;
		p[2] *= t;
		d[0] += p[0];
		d[1] += p[1];
		d[2] += p[2];
		p[0] = cam->rotationBasis[2][0] * d[2] + cam->rotationBasis[1][0] * d[1] + cam->rotationBasis[0][0] * d[0];
		p[1] = cam->rotationBasis[2][1] * d[2] + cam->rotationBasis[1][1] * d[1] + cam->rotationBasis[0][1] * d[0];
		p[2] = cam->rotationBasis[2][2] * d[2] + cam->rotationBasis[1][2] * d[1] + cam->rotationBasis[0][2] * d[0];
		out[0] = p[0] + cam->position[0];
		out[1] = p[1] + cam->position[1];
		out[2] = p[2] + cam->position[2];
	}
	else {
		p[0] = info->segments[ps->startSegmentIndex].positionX;
		p[1] = info->segments[ps->startSegmentIndex].positionY;
		p[2] = info->segments[ps->startSegmentIndex].positionZ;
		d[0] = info->segments[ps->endSegmentIndex].positionX - p[0];
		d[1] = info->segments[ps->endSegmentIndex].positionY - p[1];
		d[2] = info->segments[ps->endSegmentIndex].positionZ - p[2];
		t = (float) ps->segmentOffset / (float) info->segments[ps->startSegmentIndex].segmentLength;
		p[0] = d[0] * t + p[0];
		p[1] = d[1] * t + p[1];
		p[2] = d[2] * t + p[2];
		d[0] = cam->rotationBasis[2][0] * p[2] + cam->rotationBasis[1][0] * p[1] + cam->rotationBasis[0][0] * p[0];
		d[1] = cam->rotationBasis[2][1] * p[2] + cam->rotationBasis[1][1] * p[1] + cam->rotationBasis[0][1] * p[0];
		d[2] = cam->rotationBasis[2][2] * p[2] + cam->rotationBasis[1][2] * p[1] + cam->rotationBasis[0][2] * p[0];
		out[0] = d[0] + cam->position[0];
		out[1] = d[1] + cam->position[1];
		out[2] = d[2] + cam->position[2];
	}
	out[0] = cam->outputPositionOffset[0] + out[0];
	out[1] = cam->outputPositionOffset[1] + out[1];
	out[2] = cam->outputPositionOffset[2] + out[2];
}
#else
/* ADDRESS: GOLDTL 0x00431dd0 */
/* ADDRESS: GOLDDETL 0x0042b480 */
void d3_EvalAnimSlotPosition(D3_ANIMATION_CAMERA_STATE* cam, D3_ANIMATION_PATH_STATE* ps, int key, int t, float* out)
{
	D3_ANIMATION_PATH_INFO* info;
	D3_PATH_SEGMENT* frames;
	int cur;
	int curt;
	int keylen;
	int curlen;
	int i;
	float f;
	float d[4];
	float acc[4];

	info = ps->info;
	out[0] = 0.0f;
	out[1] = 0.0f;
	out[2] = 0.0f;
	if (info->pathActive != 0) {
		frames = info->segments;
		keylen = frames[key].segmentLength;
		cur = ps->currentSegmentIndex;
		curt = ps->currentSegmentOffset;
		curlen = frames[cur].segmentLength;
		if (t == curt && cur == key) {
			out[0] = cam->outputPositionOffset[0] + cam->position[0];
			out[1] = cam->outputPositionOffset[1] + cam->position[1];
			out[2] = cam->outputPositionOffset[2] + cam->position[2];
			return;
		}
		if (cur < key) {
			f = 1.0f - (float) curt / (float) curlen;
			d[0] = frames[cur + 1].positionX - frames[cur].positionX;
			d[1] = frames[cur + 1].positionY - frames[cur].positionY;
			d[2] = frames[cur + 1].positionZ - frames[cur].positionZ;
			acc[0] = d[0] * f;
			acc[1] = d[1] * f;
			acc[2] = d[2] * f;
		}
		for (i = cur + 1; i < key; i++) {
			d[0] = frames[i + 1].positionX - frames[i].positionX;
			d[1] = frames[i + 1].positionY - frames[i].positionY;
			d[2] = frames[i + 1].positionZ - frames[i].positionZ;
			acc[0] += d[0];
			acc[1] += d[1];
			acc[2] += d[2];
		}
		if (cur == key) {
			t -= curt;
			f = (float) t / (float) keylen;
		}
		else {
			f = (float) t / (float) keylen;
		}
		d[0] = frames[key + 1].positionX - frames[key].positionX;
		d[1] = frames[key + 1].positionY - frames[key].positionY;
		d[2] = frames[key + 1].positionZ - frames[key].positionZ;
		d[0] *= f;
		d[1] *= f;
		d[2] *= f;
		acc[0] += d[0];
		acc[1] += d[1];
		acc[2] += d[2];
		d[0] =
			acc[2] * cam->rotationBasis[2][0] + acc[1] * cam->rotationBasis[1][0] + acc[0] * cam->rotationBasis[0][0];
		d[1] =
			acc[2] * cam->rotationBasis[2][1] + acc[1] * cam->rotationBasis[1][1] + acc[0] * cam->rotationBasis[0][1];
		d[2] =
			acc[2] * cam->rotationBasis[2][2] + acc[1] * cam->rotationBasis[1][2] + acc[0] * cam->rotationBasis[0][2];
		out[0] = d[0] + cam->position[0];
		out[1] = d[1] + cam->position[1];
		out[2] = d[2] + cam->position[2];
	}
	else {
		frames = info->segments;
		d[0] = frames[ps->startSegmentIndex].positionX;
		d[1] = frames[ps->startSegmentIndex].positionY;
		d[2] = frames[ps->startSegmentIndex].positionZ;
		acc[0] = frames[ps->endSegmentIndex].positionX - d[0];
		acc[1] = frames[ps->endSegmentIndex].positionY - d[1];
		acc[2] = frames[ps->endSegmentIndex].positionZ - d[2];
		f = (float) ps->segmentOffset / (float) frames[ps->startSegmentIndex].segmentLength;
		d[0] += acc[0] * f;
		d[1] += acc[1] * f;
		d[2] += acc[2] * f;
		acc[0] = d[2] * cam->rotationBasis[2][0] + d[1] * cam->rotationBasis[1][0] + d[0] * cam->rotationBasis[0][0];
		acc[1] = d[2] * cam->rotationBasis[2][1] + d[1] * cam->rotationBasis[1][1] + d[0] * cam->rotationBasis[0][1];
		acc[2] = d[2] * cam->rotationBasis[2][2] + d[1] * cam->rotationBasis[1][2] + d[0] * cam->rotationBasis[0][2];
		out[0] = acc[0] + cam->position[0];
		out[1] = acc[1] + cam->position[1];
		out[2] = acc[2] + cam->position[2];
	}
	out[0] = cam->outputPositionOffset[0] + out[0];
	out[1] = cam->outputPositionOffset[1] + out[1];
	out[2] = cam->outputPositionOffset[2] + out[2];
}
#endif

/* --- d3_ReadAnimFramePose.c --- */
/* SIZE 0xc0 */
typedef struct Rec {
	int pad[8];
	int a[3];
	int b[3];
	int rest[34];
} Rec;

void d3_ReadAnimFramePose(int unused, char* obj, int idx, int* a, int* b)
{
	a[0] = (*(Rec**) (*(char**) (obj + 0x68) + 0x15c))[idx].a[0];
	a[1] = (*(Rec**) (*(char**) (obj + 0x68) + 0x15c))[idx].a[1];
	a[2] = (*(Rec**) (*(char**) (obj + 0x68) + 0x15c))[idx].a[2];
	b[0] = (*(Rec**) (*(char**) (obj + 0x68) + 0x15c))[idx].b[0];
	b[1] = (*(Rec**) (*(char**) (obj + 0x68) + 0x15c))[idx].b[1];
	b[2] = (*(Rec**) (*(char**) (obj + 0x68) + 0x15c))[idx].b[2];
}

/* --- d3_anim_frames.c --- */
/* The native callers 0x434970, 0x436A00 and 0x4339E0 keep live register state across calls to
 * 0x4321A0 (d3_StepAnimFrame), which MSVC 6 only emits when the callee is defined in the same
 * translation unit. The scene callback 0x432480 (Gold 0x432750) keeps edx across its call likewise.
 * The bodies live here in ascending VA order. */

void d3_CalculateAnimNormals(D3_ANIM*, D3_MESH*);
struct D3_MESH_INTERFACE;
struct D3_MESH_INTERFACE* d3_CreateObjectMesh(char*);
void d3_InvalidateSubTreeFlags(int, int);
void d3_FreeObjectAnimation(char*);

/* ADDRESS: GOLD 0x004324e0 */
/* ADDRESS: GOLDTL 0x004321a0 */
/* ADDRESS: GOLDDETL 0x0042b7d0 */
/* ADDRESS: GOLDDE 0x004324e0 */
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS flags, int v, int lo, int hi, int max)
{
	unsigned char f;

	f = flags.layer;
	if (f & 2) {
		if (v > lo) {
			return v - 1;
		}
		return lo + 1;
	}
	if (v >= hi) {
		if (f & 0x10) {
			v++;
			if (v > max - 1) {
				return max - 1;
			}
			return v;
		}
		if (f & 1) {
			return v - 1;
		}
		return lo;
	}
	return v + 1;
}

/* Inferred names. One tracked point of a building frame. */
typedef struct ANIM_TRACK {
	float unbekannt_00[3]; /* 0x00 */
	float position[3];     /* 0x0c */
} ANIM_TRACK;

/* SIZE 0xc0 */
typedef struct ANIM_FRAME {
	int unbekannt_00;        /* 0x00 */
	int duration;            /* 0x04 */
	char unbekannt_08[0x40]; /* 0x08 */
	ANIM_TRACK tracks[5];    /* 0x48 */
} ANIM_FRAME;

/* SIZE 0x7c */
typedef struct ANIM_SLOT {
	int frame;                    /* 0x00 */
	int next_frame;               /* 0x04 */
	int time;                     /* 0x08 */
	int start_frame;              /* 0x0c */
	int unbekannt_10;             /* 0x10 */
	int grab_frame;               /* 0x14 */
	int release_frame;            /* 0x18 */
	int track;                    /* 0x1c */
	float node_position[4];       /* 0x20 */
	char* node;                   /* 0x30 */
	unsigned int fade_start;      /* 0x34 */
	unsigned int fade_end;        /* 0x38 */
	unsigned int update_interval; /* 0x3c */
	float weight;                 /* 0x40 */
	float weight_from;            /* 0x44 */
	float weight_to;              /* 0x48 */
	float target[4];              /* 0x4c */
	float target_radius;          /* 0x5c */
	float speed;                  /* 0x60 */
	float time_rest;              /* 0x64 */
	D3_ANIM* anim;                /* 0x68 */
	D3_ANIMATION_OPTIONS options; /* 0x6c */
	int unbekannt_78;             /* 0x78 */
} ANIM_SLOT;

/* SIZE 0x58 */
typedef struct WALK_KEY {
	int duration;          /* 0x00 */
	float position[4];     /* 0x04 */
	float rotation[3];     /* 0x14 */
	float position_in[4];  /* 0x20 */
	float position_out[4]; /* 0x30 */
	float rotation_in[3];  /* 0x40 */
	float rotation_out[3]; /* 0x4c */
} WALK_KEY;

/* SIZE 0x44 */
typedef struct WALK_STATE {
	int count;                    /* 0x00 */
	int frame;                    /* 0x04 */
	int next_frame;               /* 0x08 */
	int time;                     /* 0x0c */
	unsigned int update_interval; /* 0x10 */
	float position[3];            /* 0x14 */
	float rotation[3];            /* 0x20 */
	D3_ANIMATION_OPTIONS options; /* 0x2c */
	float speed;                  /* 0x38 */
	float time_rest;              /* 0x3c */
	WALK_KEY* keys;               /* 0x40 */
} WALK_STATE;

/* options.layer */
#define OPT_PINGPONG 1
#define OPT_REVERSE 2
#define OPT_SPLINE 4
#define OPT_KEEP 8
#define OPT_STOP 0x10
#define OPT_DONE 0x20

/* Byte 8 of the options. */
#define OPT_STATUS(p) (*(unsigned char*) ((char*) &(p)->options + 8))
#define ST_ACTIVE 2
#define ST_TARGET 4
#define ST_REACHED 8
#define ST_FIRST_PASS 0x10
#define ST_ENDS_CLEARED 0x20
#define ST_ATTACHED 0x40

/* The two axis bits of the options as a signed field. */
#define OPT_AXES(p) ((*(int*) ((char*) &(p)->options + 4) << 30) >> 30)

#define OBJ_DATA(o) (*(char**) ((o) + 0x1ec))
#define OBJ_WALK(o) (*(WALK_STATE**) ((o) + 0x1d0))
#define OBJ_TICK(o) (*(unsigned int*) ((o) + 0x40))
#define OBJ_LAST_UPDATE(o) (*(unsigned int*) ((o) + 0x44))
#define OBJ_KIND(o) (*(int*) ((o) + 0x218))

/* Building parts: animation records at +0xf4 and three slots per part. */
#if defined(REBREW_GOLD)
#define PART_COUNT(data) (*(unsigned char*) ((data) + 0x96c))
#define PART_FLAGS(data) ((data)[0x96d])
#define PART_STRIDE 0x198
#define PART_SLOTS_OFFSET 0x110
#else
#define PART_COUNT(data) (*(unsigned char*) ((data) + 0x163c))
#define PART_FLAGS(data) ((data)[0x163d])
#define PART_STRIDE 0x4a4
#define PART_SLOTS_OFFSET 0x41c
#endif
#define PART_ANIMATIONS(data, i) ((data) + (i) * PART_STRIDE + 0xf4)
#define PART_SLOTS(data, i) ((ANIM_SLOT*) ((data) + (i) * PART_STRIDE + PART_SLOTS_OFFSET))
#define PART_SLOT_COUNT(data, i) ((data)[(i) * PART_STRIDE + PART_SLOTS_OFFSET + 0x178])
#define FRAMES(anim) ((ANIM_FRAME*) (anim)->frame_data)

/* forward decl removed: d3_SetNodePosition defined below */
/* forward decl removed: d3_SetObjectRotation defined below */
void d3_TransformDirection(char*, float*, float*);
typedef struct D3_SPLINE_KEY D3_SPLINE_KEY;
void d3_ComputeSplineTangents(D3_SPLINE_KEY*, D3_SPLINE_KEY*, D3_SPLINE_KEY*);
#if defined(REBREW_GOLD)
void d3_EvaluateAnimationPosition(D3_ANIMATION_CAMERA_STATE*, D3_ANIMATION_PATH_STATE*, int, int, float*);
void d3_UpdateAnimatedObjectLighting(char* object, char* morph_frame);
#define d3_EvalAnimSlotPosition d3_EvaluateAnimationPosition
#else
void d3_EvalAnimSlotPosition(
	D3_ANIMATION_CAMERA_STATE* cam,
	D3_ANIMATION_PATH_STATE* path,
	int frame,
	int time,
	float* out
);
#endif

/* Second argument of the scene walk: clock in milliseconds, top bit set = leave the textures alone. */
/* SIZE 0x4 */
typedef struct SCENE_CLOCK {
	unsigned int time : 31;
	unsigned int keep_textures : 1;
} SCENE_CLOCK;

#define CLOCK(ctx) (*(SCENE_CLOCK*) &(ctx))

/*
 * Scene walk callback: advances the building animation clocks and the walk
 * state of one object. Gold also refreshes its lighting when an update is
 * overdue.
 *
 * The millisecond stamp drives both halves. Half one walks the animation slots
 * of the drawing parts; half two walks the keyframe path at o+0x1d0. Both
 * carry the fraction of the clock into the whole-unit counter, move the frame
 * cursor through d3_StepAnimFrame, and finish by pushing the frame position
 * and rotation into the object.
 */
/* --- d3_ComputeSplineTangents.c --- */
#define K_6628A0 1.0f
#define K_6628CC 0.5f

typedef struct D3_SPLINE_KEY {
	int i;
	float f[21];
} D3_SPLINE_KEY;

/* ADDRESS: GOLDTL 0x004321f0 */
/* ADDRESS: GOLDDETL 0x0042b820 */
/* ADDRESS: GOLDDE 0x00432530 */
void d3_ComputeSplineTangents(D3_SPLINE_KEY* previous, D3_SPLINE_KEY* current, D3_SPLINE_KEY* next)
{
	float d[4];
	float e[4];
	float s;
	float n1;
	float n0;

	d[0] = current->f[0] - previous->f[0];
	d[1] = current->f[1] - previous->f[1];
	d[2] = current->f[2] - previous->f[2];
	s = K_6628A0 / (float) previous->i;
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	e[0] = next->f[0] - current->f[0];
	e[1] = next->f[1] - current->f[1];
	e[2] = next->f[2] - current->f[2];
	n1 = current->i;
	s = K_6628A0 / n1;
	e[0] *= s;
	e[1] *= s;
	e[2] *= s;
	d[0] = e[0] + d[0];
	d[1] = e[1] + d[1];
	d[2] = e[2] + d[2];
	d[0] = d[0] * K_6628CC;
	d[1] = d[1] * K_6628CC;
	d[2] = d[2] * K_6628CC;
	current->f[7] = n1 * d[0];
	current->f[8] = n1 * d[1];
	current->f[9] = n1 * d[2];
	n0 = previous->i;
	previous->f[11] = n0 * d[0];
	previous->f[12] = n0 * d[1];
	previous->f[13] = n0 * d[2];
	d[0] = current->f[4] - previous->f[4];
	d[1] = current->f[5] - previous->f[5];
	d[2] = current->f[6] - previous->f[6];
	s = K_6628A0 / n0;
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	e[0] = next->f[4] - current->f[4];
	e[1] = next->f[5] - current->f[5];
	e[2] = next->f[6] - current->f[6];
	n1 = current->i;
	s = K_6628A0 / n1;
	e[0] *= s;
	e[1] *= s;
	e[2] *= s;
	d[0] = e[0] + d[0];
	d[1] = e[1] + d[1];
	d[2] = e[2] + d[2];
	d[0] = d[0] * K_6628CC;
	d[1] = d[1] * K_6628CC;
	d[2] = d[2] * K_6628CC;
	current->f[15] = n1 * d[0];
	current->f[16] = n1 * d[1];
	current->f[17] = n1 * d[2];
	n0 = previous->i;
	previous->f[18] = n0 * d[0];
	previous->f[19] = n0 * d[1];
	previous->f[20] = n0 * d[2];
}

/* --- d3_FindAnimTrackIndex.c --- */

/* The record extent and argument roles are inferred from native accesses. */
/* ADDRESS: GOLDTL 0x00432410 */
int d3_FindAnimTrackIndex(void* object, const char* name)
{
	char* record;
	int count;
	int index;

	if (object && *(int*) ((char*) object + 0x15c)) {
		count = *(int*) ((char*) object + 0x144);
		index = 0;
		if (count > 0) {
			record = (char*) object + 0x40;
			do {
				if (!strcmp(name, record)) {
					return index;
				}
				++index;
				record += 0x40;
			} while (index < count);
		}
	}
	return -1;
}

/* ADDRESS: GOLD 0x00432750 */
/* ADDRESS: GOLDTL 0x00432480 */
/* ADDRESS: GOLDDETL 0x0042ba40 */
/* ADDRESS: GOLDDE 0x00432750 */
char d3_UpdateSceneObjectAnimCallback(char* o, void* ctx)
{
	unsigned int now;
	unsigned int delta;
	int max;
	int last;
	unsigned char keep_textures;
#if defined(REBREW_GOLD)
	unsigned char slot_expired;
	unsigned char walk_expired;
#endif
	char completed;
#if defined(REBREW_GOLD)
	char* morph_frame;
#endif
	float vec[4];
	float current;
	float next;
	int i;
	int j;
	WALK_STATE* walk;

	now = CLOCK(ctx).time;
	keep_textures = CLOCK(ctx).keep_textures;
	delta = now - OBJ_TICK(o);
	OBJ_TICK(o) = now;
	if (delta == 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	slot_expired = 0;
	walk_expired = 0;
	morph_frame = 0;
#endif
	if (OBJ_DATA(o) != 0) {
		if (!keep_textures && *(int*) (o + 0x1cc) != 0 && !(PART_FLAGS(OBJ_DATA(o)) & 0x40) && OBJ_KIND(o) == 4) {
			d3_UpdateAnimatedTextures(o, now);
		}
		for (i = 0; i < PART_COUNT(OBJ_DATA(o)); i++) {
			if (PART_SLOT_COUNT(OBJ_DATA(o), i) != 0) {
				for (j = 0; j < 3; j++) {
					ANIM_SLOT* slot;
					D3_ANIM* anim;
					unsigned char status;
#if defined(REBREW_GOLD)
					unsigned char removed;
#endif
					int lo;
					int hi;
					int time;

					slot = PART_SLOTS(OBJ_DATA(o), i) + j;
					anim = slot->anim;
					if (anim != 0 && (OPT_STATUS(slot) & ST_ACTIVE) > 0) {
#if defined(REBREW_GOLD)
						if (now - OBJ_LAST_UPDATE(o) > slot->update_interval) {
							slot_expired = 1;
						}
#endif
						lo = anim->first_frame;
						if (slot->options.layer & OPT_STOP) {
							hi = anim->frame_count - 1;
							if (anim->loop == 0) {
								slot->start_frame = 0;
							}
						}
						else {
							hi = anim->last_frame;
						}
						max = anim->frame_count;
						slot->options.layer &= ~OPT_DONE;
						anim->last_used_tick = d3_CurrentTick;
						d3_InvalidateSubTreeFlags((int) o, 1);

						completed = 0;
						if (slot->fade_start != slot->fade_end) {
							if (slot->fade_end <= now) {
								slot->fade_start = slot->fade_end = 0;
								slot->weight = slot->weight_to;
								if (slot->weight == 0.0) {
									completed = 1;
								}
							}
							else {
								slot->weight = slot->weight_from + (slot->weight_to - slot->weight_from) *
																	   ((float) (now - slot->fade_start) /
																		(float) (slot->fade_end - slot->fade_start));
							}
						}

						status = OPT_STATUS(slot);
						slot->time_rest = (float) ((status >> 1) & 1) * slot->speed * (float) delta + slot->time_rest;
						if (slot->options.layer & OPT_REVERSE) {
							slot->time -= (int) slot->time_rest;
						}
						else {
							slot->time += (int) slot->time_rest;
						}
						slot->time_rest -= (float) (int) slot->time_rest;

						do {
							if (slot->options.layer & OPT_REVERSE) {
								if (slot->time < 0) {
									if (slot->next_frame <= lo) {
										if (slot->options.layer & OPT_PINGPONG) {
											/* Both arms are equal in the native code. The test is inferred: it
											 * leaves no instruction, but native's registers need it. */
											if (lo < hi) { /* NOLINT(bugprone-branch-clone) */
												status &= ~ST_FIRST_PASS;
												OPT_STATUS(slot) = status;
												slot->time = -slot->time;
											}
											else {
												status &= ~ST_FIRST_PASS;
												OPT_STATUS(slot) = status;
												slot->time = -slot->time;
											}
											slot->options.layer &= ~OPT_REVERSE;
											slot->frame = lo;
											slot->next_frame = d3_StepAnimFrame(slot->options, lo, lo, hi, max);
											if (slot->options.mode > 0) {
												slot->options.mode--;
												if (slot->options.mode == 1) {
													slot->options.layer |= OPT_STOP;
												}
											}
										}
										else {
											status &= ~ST_FIRST_PASS;
											OPT_STATUS(slot) = status;
											if (slot->options.mode > 0) {
												slot->options.mode--;
												if (slot->options.mode == 1) {
													slot->options.layer |= OPT_STOP;
												}
											}
											slot->frame = hi;
											slot->time += FRAMES(anim)[slot->frame].duration;
											slot->next_frame =
												d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
										}
									}
									else {
										slot->frame--;
										slot->next_frame = d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
										slot->time += FRAMES(anim)[slot->next_frame].duration;
									}
								}
							}
							else if (slot->time >= FRAMES(anim)[slot->frame].duration) {
								if (slot->frame + 1 >= hi) {
									if (slot->options.layer & OPT_STOP) {
										completed = 1;
										last = hi;
										slot->time = FRAMES(anim)[slot->frame].duration - 1;
									}
									else if (slot->options.layer & OPT_PINGPONG) {
										slot->options.layer |= OPT_REVERSE;
										slot->time = FRAMES(anim)[slot->frame].duration - ((status >> 1) & 1) - 1;
										slot->frame = slot->next_frame;
										if (slot->options.mode > 0) {
											slot->options.mode--;
											if (slot->options.mode == 1) {
												slot->options.layer |= OPT_STOP;
											}
										}
									}
									else {
										status &= ~ST_FIRST_PASS;
										OPT_STATUS(slot) = status;
										if (slot->options.mode > 0) {
											slot->options.mode--;
											if (slot->options.mode == 1) {
												slot->options.layer |= OPT_STOP;
											}
										}
										slot->time -= FRAMES(anim)[slot->frame].duration;
										slot->frame = lo;
										if (anim->loop == 0) {
											d3_ApplyAnimDelta(o, (char*) slot, slot->start_frame, hi, OPT_AXES(slot));
										}
									}
								}
								else {
									slot->time -= FRAMES(anim)[slot->frame].duration;
									slot->frame++;
								}
								slot->next_frame = d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
							}

							status = OPT_STATUS(slot);
							if (status & ST_TARGET) {
								float position[4];

								time = FRAMES(anim)[slot->frame].duration / 2;
								if (slot->time >= 0 && slot->time < FRAMES(anim)[slot->frame].duration) {
									time = slot->time;
								}
								d3_EvalAnimSlotPosition(
									(D3_ANIMATION_CAMERA_STATE*) o,
									(D3_ANIMATION_PATH_STATE*) slot,
									slot->frame,
									time,
									position
								);
								if (fabs(position[0] - slot->target[0]) < slot->target_radius &&
									fabs(position[2] - slot->target[2]) < slot->target_radius) {
									slot->time = time;
									OPT_STATUS(slot) |= ST_REACHED;
									completed = 1;
								}
							}
						} while (!completed && (slot->time < 0 ||
												(slot->time >= FRAMES(anim)[slot->frame].duration &&
												 !(slot->options.layer & OPT_REVERSE)) ||
												(slot->time >= FRAMES(anim)[slot->next_frame].duration &&
												 (slot->options.layer & OPT_REVERSE))));

						if (anim->loop != 0) {
							d3_AccumulateAnimDelta(o, (char*) slot, slot->time, slot->frame, OPT_AXES(slot));
						}
						if (slot->grab_frame != -1 && slot->release_frame != -1 && slot->track != -1 &&
							slot->node != 0 && slot->frame >= slot->grab_frame) {
							char* node;
							float offset[4];

							node = slot->node;
							if (slot->frame >= slot->release_frame) {
								if (OPT_STATUS(slot) & ST_ATTACHED) {
									OPT_STATUS(slot) &= ~ST_ATTACHED;
									slot->node = 0;
									slot->grab_frame = slot->release_frame = slot->track = -1;
								}
							}
							else {
								float point[4];
								float world[4];
								float grab[4];

								if (!(OPT_STATUS(slot) & ST_ATTACHED)) {
									OPT_STATUS(slot) |= ST_ATTACHED;
									slot->node_position[0] = *(float*) (node + 0x4c);
									slot->node_position[1] = *(float*) (node + 0x50);
									slot->node_position[2] = *(float*) (node + 0x54);
								}
								d3_LerpVec3(
									FRAMES(anim)[slot->frame].tracks[slot->track].position,
									FRAMES(anim)[slot->next_frame].tracks[slot->track].position,
									(float) slot->time / (float) FRAMES(anim)[slot->frame].duration,
									point
								);
								grab[0] = FRAMES(anim)[slot->grab_frame].tracks[slot->track].position[0];
								grab[1] = FRAMES(anim)[slot->grab_frame].tracks[slot->track].position[1];
								grab[2] = FRAMES(anim)[slot->grab_frame].tracks[slot->track].position[2];
								offset[0] = grab[0] - point[0];
								offset[1] = grab[1] - point[1];
								offset[2] = grab[2] - point[2];
								d3_TransformDirection(o, offset, world);
								offset[0] = world[0] * *(float*) (node + 0x18c) + world[1] * *(float*) (node + 0x19c) +
											world[2] * *(float*) (node + 0x1ac);
								offset[1] = world[0] * *(float*) (node + 0x190) + world[1] * *(float*) (node + 0x1a0) +
											world[2] * *(float*) (node + 0x1b0);
								offset[2] = world[0] * *(float*) (node + 0x194) + world[1] * *(float*) (node + 0x1a4) +
											world[2] * *(float*) (node + 0x1b4);
								offset[0] += slot->node_position[0];
								offset[1] += slot->node_position[1];
								offset[2] += slot->node_position[2];
								d3_SetNodePosition(node, (int*) offset);
							}
						}
#if defined(REBREW_GOLD)
						removed = 0;
#endif
						if (completed) {
							OPT_STATUS(slot) &= ~ST_ACTIVE;
							if (!(slot->options.layer & OPT_KEEP)) {
#if defined(REBREW_GOLD)
								removed = 1;
#endif
								if (anim->loop == 0) {
									d3_ApplyAnimDelta(o, (char*) slot, slot->start_frame, last, OPT_AXES(slot));
								}
								d3_RemoveObjectAnimation(PART_ANIMATIONS(OBJ_DATA(o), i), (char*) anim);
							}
							else {
								slot->options.layer |= OPT_DONE;
							}
						}
#if defined(REBREW_GOLD)
						if (slot_expired && !removed) {
							ANIM_FRAME* frames;

							/* The null test is inferred: anim is set here, so it leaves no
							 * instruction, but native's registers need a test. */
							frames = anim != 0 ? FRAMES(slot->anim) : 0;
							morph_frame = (char*) &frames[slot->frame];
						}
#endif
					}
				}
			}
		}
	}

	d3_UpdateObjectAnimPose((int) o);
	walk = OBJ_WALK(o);
	if (walk != 0 && (OPT_STATUS(walk) & ST_ACTIVE)) {
		unsigned char reverse;
		int next_frame;

		max = walk->count;
		reverse = walk->options.layer & ~OPT_DONE;
		walk->options.layer = reverse;
		reverse = (reverse >> 1) & 1;
		if (reverse) {
			next = (float) walk->time / (float) walk->keys[walk->next_frame].duration;
			current = 1.0f - next;
		}
		else {
			current = (float) walk->time / (float) walk->keys[walk->frame].duration;
			next = 1.0f - current;
		}

		if (walk->options.layer & OPT_SPLINE) {
			if (reverse) {
				float in[4];
				float out[4];

				in[0] = -walk->keys[walk->next_frame].position_in[0];
				in[1] = -walk->keys[walk->next_frame].position_in[1];
				in[2] = -walk->keys[walk->next_frame].position_in[2];
				out[0] = -walk->keys[walk->next_frame].position_out[0];
				out[1] = -walk->keys[walk->next_frame].position_out[1];
				out[2] = -walk->keys[walk->next_frame].position_out[2];
				out[0] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[0],
					walk->keys[walk->next_frame].position[0],
					out[0],
					in[0],
					current
				);
				out[1] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[1],
					walk->keys[walk->next_frame].position[1],
					out[1],
					in[1],
					current
				);
				out[2] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[2],
					walk->keys[walk->next_frame].position[2],
					out[2],
					in[2],
					current
				);
				out[0] += walk->position[0];
				out[1] += walk->position[1];
				out[2] += walk->position[2];
				d3_SetNodePosition(o, (int*) out);
				if (OBJ_KIND(o) < 5) {
					in[0] = -walk->keys[walk->next_frame].rotation_in[0];
					in[1] = -walk->keys[walk->next_frame].rotation_in[1];
					in[2] = -walk->keys[walk->next_frame].rotation_in[2];
					out[0] = -walk->keys[walk->next_frame].rotation_out[0];
					out[1] = -walk->keys[walk->next_frame].rotation_out[1];
					out[2] = -walk->keys[walk->next_frame].rotation_out[2];
					out[0] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[0],
						walk->keys[walk->next_frame].rotation[0],
						out[0],
						in[0],
						current
					);
					out[1] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[1],
						walk->keys[walk->next_frame].rotation[1],
						out[1],
						in[1],
						current
					);
					out[2] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[2],
						walk->keys[walk->next_frame].rotation[2],
						out[2],
						in[2],
						current
					);
					out[0] += walk->rotation[0];
					out[1] += walk->rotation[1];
					out[2] += walk->rotation[2];
					d3_SetObjectRotation(o, (int*) out);
				}
			}
			else {
				vec[0] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[0],
					walk->keys[walk->next_frame].position[0],
					walk->keys[walk->frame].position_in[0],
					walk->keys[walk->frame].position_out[0],
					current
				);
				vec[1] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[1],
					walk->keys[walk->next_frame].position[1],
					walk->keys[walk->frame].position_in[1],
					walk->keys[walk->frame].position_out[1],
					current
				);
				vec[2] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[2],
					walk->keys[walk->next_frame].position[2],
					walk->keys[walk->frame].position_in[2],
					walk->keys[walk->frame].position_out[2],
					current
				);
				vec[0] += walk->position[0];
				vec[1] += walk->position[1];
				vec[2] += walk->position[2];
				d3_SetNodePosition(o, (int*) vec);
				if (OBJ_KIND(o) < 5) {
					vec[0] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[0],
						walk->keys[walk->next_frame].rotation[0],
						walk->keys[walk->frame].rotation_in[0],
						walk->keys[walk->frame].rotation_out[0],
						current
					);
					vec[1] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[1],
						walk->keys[walk->next_frame].rotation[1],
						walk->keys[walk->frame].rotation_in[1],
						walk->keys[walk->frame].rotation_out[1],
						current
					);
					vec[2] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[2],
						walk->keys[walk->next_frame].rotation[2],
						walk->keys[walk->frame].rotation_in[2],
						walk->keys[walk->frame].rotation_out[2],
						current
					);
					vec[0] += walk->rotation[0];
					vec[1] += walk->rotation[1];
					vec[2] += walk->rotation[2];
					d3_SetObjectRotation(o, (int*) vec);
				}
			}
		}
		else {
			float part[4];

			vec[0] = walk->keys[walk->frame].position[0] * next;
			vec[1] = walk->keys[walk->frame].position[1] * next;
			vec[2] = walk->keys[walk->frame].position[2] * next;
			part[0] = walk->keys[walk->next_frame].position[0] * current;
			part[1] = walk->keys[walk->next_frame].position[1] * current;
			part[2] = walk->keys[walk->next_frame].position[2] * current;
			vec[0] += part[0];
			vec[1] += part[1];
			vec[2] += part[2];
			if (!CompareVector3WithinTolerance(vec, (float*) d3_ZeroVec4, 0.0f)) {
				vec[0] += walk->position[0];
				vec[1] += walk->position[1];
				vec[2] += walk->position[2];
				d3_SetNodePosition(o, (int*) vec);
			}
			if (OBJ_KIND(o) < 5) {
				vec[0] = walk->keys[walk->frame].rotation[0] * next;
				vec[1] = walk->keys[walk->frame].rotation[1] * next;
				vec[2] = walk->keys[walk->frame].rotation[2] * next;
				part[0] = walk->keys[walk->next_frame].rotation[0] * current;
				part[1] = walk->keys[walk->next_frame].rotation[1] * current;
				part[2] = walk->keys[walk->next_frame].rotation[2] * current;
				vec[0] += part[0];
				vec[1] += part[1];
				vec[2] += part[2];
				vec[0] += walk->rotation[0];
				vec[1] += walk->rotation[1];
				vec[2] += walk->rotation[2];
				d3_SetObjectRotation(o, (int*) vec);
			}
		}

		completed = 0;
		if ((walk->options.layer & OPT_SPLINE) && (walk->options.layer & OPT_STOP) &&
			!(walk->options.layer & OPT_PINGPONG) && !(OPT_STATUS(walk) & ST_ENDS_CLEARED) &&
			walk->frame < walk->count - 1) {
			OPT_STATUS(walk) |= ST_ENDS_CLEARED;
			walk->keys[walk->count - 1].position_in[0] = 0;
			walk->keys[walk->count - 1].position_in[1] = 0;
			walk->keys[walk->count - 1].position_in[2] = 0;
			walk->keys[walk->count - 2].position_out[0] = 0;
			walk->keys[walk->count - 2].position_out[1] = 0;
			walk->keys[walk->count - 2].position_out[2] = 0;
			walk->keys[walk->count - 1].rotation_in[0] = 0;
			walk->keys[walk->count - 1].rotation_in[1] = 0;
			walk->keys[walk->count - 1].rotation_in[2] = 0;
			walk->keys[walk->count - 2].rotation_out[0] = 0;
			walk->keys[walk->count - 2].rotation_out[1] = 0;
			walk->keys[walk->count - 2].rotation_out[2] = 0;
		}

#if defined(REBREW_GOLD)
		if (now - OBJ_LAST_UPDATE(o) > walk->update_interval) {
			walk_expired = 1;
		}
#endif
		walk->time_rest = (float) ((OPT_STATUS(walk) >> 1) & 1) * walk->speed * (float) delta + walk->time_rest;
		if (walk->options.layer & OPT_REVERSE) {
			walk->time -= (int) walk->time_rest;
		}
		else {
			walk->time += (int) walk->time_rest;
		}
		walk->time_rest -= (float) (int) walk->time_rest;

		do {
			if (walk->options.layer & OPT_REVERSE) {
				if (walk->time >= 0) {
					continue;
				}
				next_frame = walk->next_frame;
				if (next_frame <= 0) {
					if (walk->options.layer & OPT_STOP) {
						walk->frame = 0;
						walk->time = 0;
						completed = 1;
					}
					else if (walk->options.layer & OPT_PINGPONG) {
						walk->time = -walk->time;
						OPT_STATUS(walk) &= ~ST_FIRST_PASS;
						walk->frame = 0;
						walk->options.layer &= ~OPT_REVERSE;
						if (walk->options.mode > 0) {
							walk->options.mode--;
							if (walk->options.mode == 1) {
								walk->options.layer |= OPT_STOP;
							}
						}
					}
					else {
						walk->frame = max - 1;
						walk->time += walk->keys[walk->frame].duration;
						OPT_STATUS(walk) &= ~ST_FIRST_PASS;
						if (walk->options.mode > 0) {
							walk->options.mode--;
							if (walk->options.mode == 1) {
								walk->options.layer |= OPT_STOP;
							}
						}
					}
				}
				else if (walk->frame - 1 == 0 && (walk->options.layer & OPT_STOP)) {
					completed = 1;
					walk->frame = 0;
					walk->time = 0;
				}
				else {
					OPT_STATUS(walk) &= ~ST_FIRST_PASS;
					walk->time += walk->keys[next_frame].duration;
					walk->frame--;
				}
				walk->next_frame = d3_StepAnimFrame(walk->options, walk->frame, 0, max - 1, max);
			}
			else {
				if (walk->time < walk->keys[walk->frame].duration) {
					continue;
				}
				if (walk->frame + 1 >= max - 1 && (walk->options.layer & OPT_PINGPONG)) {
					walk->options.layer |= OPT_REVERSE;
					walk->time = walk->keys[walk->frame].duration - ((OPT_STATUS(walk) >> 1) & 1) - 1;
					walk->frame = walk->next_frame;
				}
				else if (
					walk->frame < max - 1 && (walk->frame + 1 < max - 1 || !(walk->options.layer & OPT_STOP) ||
											  (walk->options.layer & OPT_PINGPONG))
				) {
					if ((OPT_STATUS(walk) & ST_FIRST_PASS) && !(walk->options.layer & (OPT_STOP | OPT_PINGPONG)) &&
						(walk->options.layer & OPT_SPLINE)) {
						d3_ComputeSplineTangents(
							(D3_SPLINE_KEY*) &walk->keys[walk->count - 1],
							(D3_SPLINE_KEY*) &walk->keys[0],
							(D3_SPLINE_KEY*) &walk->keys[1]
						);
						OPT_STATUS(walk) &= ~ST_FIRST_PASS;
					}
					walk->time -= walk->keys[walk->frame].duration;
					walk->frame++;
				}
				else if (walk->options.layer & OPT_STOP) {
					if (walk->options.layer & OPT_PINGPONG) {
					turn:
						walk->options.layer |= OPT_REVERSE;
						walk->time = walk->keys[walk->frame].duration - ((OPT_STATUS(walk) >> 1) & 1) - 1;
						walk->frame = walk->next_frame;
					}
					else {
						completed = 1;
						walk->frame = walk->count - 1;
						walk->time = walk->keys[walk->frame].duration - 1;
					}
				}
				else if (walk->options.layer & OPT_PINGPONG) {
					goto turn;
				}
				else {
					walk->time -= walk->keys[walk->frame].duration;
					walk->frame = 0;
					if (walk->options.mode > 0) {
						walk->options.mode--;
						if (walk->options.mode == 1) {
							walk->options.layer |= OPT_STOP;
						}
					}
				}
				walk->next_frame = d3_StepAnimFrame(walk->options, walk->frame, 0, max - 1, max);
			}
			if (completed) {
				vec[0] = walk->keys[walk->next_frame].position[0] + walk->position[0];
				vec[1] = walk->keys[walk->next_frame].position[1] + walk->position[1];
				vec[2] = walk->keys[walk->next_frame].position[2] + walk->position[2];
				d3_SetNodePosition(o, (int*) vec);
				vec[0] = walk->keys[walk->next_frame].rotation[0] + walk->rotation[0];
				vec[1] = walk->keys[walk->next_frame].rotation[1] + walk->rotation[1];
				vec[2] = walk->keys[walk->next_frame].rotation[2] + walk->rotation[2];
				d3_SetObjectRotation(o, (int*) vec);
				if (!(walk->options.layer & OPT_KEEP)) {
					d3_FreeObjectAnimation(o);
				}
				else {
					OPT_STATUS(walk) &= ~ST_ACTIVE;
					walk->options.layer |= OPT_DONE;
				}
#if !defined(REBREW_GOLD)
				return 1;
#else
				break;
#endif
			}
		} while (walk->time < 0 ||
				 (walk->time >= walk->keys[walk->frame].duration && !(walk->options.layer & OPT_REVERSE)) ||
				 (walk->time >= walk->keys[walk->next_frame].duration && (walk->options.layer & OPT_REVERSE)));
#if defined(REBREW_GOLD)
	}
	if ((walk_expired || slot_expired) && !keep_textures && OBJ_KIND(o) == 4 && OBJ_DATA(o) != 0 &&
		*(char**) (o + 0x1cc) != 0 && !(PART_FLAGS(OBJ_DATA(o)) & 0x40)) {
		if (morph_frame != 0) {
			ANIM_SLOT* base;

			base = (ANIM_SLOT*) d3_SelectBaseMorphSlot(*(char**) (o + 0x1cc));
			if (base != 0) {
				morph_frame = (char*) &FRAMES(base->anim)[base->frame];
			}
		}
		d3_UpdateAnimatedObjectLighting(o, morph_frame);
#endif
	}
	return 1;
}

/* forward decl removed: m_FreeTracked from m_alloc.h */

/* ADDRESS: GOLD 0x00433b10 */
/* ADDRESS: GOLDTL 0x00433780 */
/* ADDRESS: GOLDDETL 0x0042cd40 */
/* ADDRESS: GOLDDE 0x00433b10 */
void d3_FreeObjectAnimation(char* object)
{
	if (*(int*) ((char*) object + 0x1d0) != 0) {
		m_FreeTracked((void*) *(int*) ((char*) *(int*) ((char*) object + 0x1d0) + 0x40));
		*(int*) ((char*) *(int*) ((char*) object + 0x1d0) + 0x40) = 0;
		m_FreeTracked((void*) *(int*) ((char*) object + 0x1d0));
		*(int*) ((char*) object + 0x1d0) = 0;
	}
}

/* ADDRESS: GOLD 0x00433b50 */
/* ADDRESS: GOLDTL 0x004337c0 */
/* ADDRESS: GOLDDETL 0x0042cd80 */
/* ADDRESS: GOLDDE 0x00433b50 */
void d3_BuildAnimSplineTangents(WALK_STATE* walk)
{
	int i;

	if (walk == 0) {
		return;
	}
	if ((walk->options.layer & OPT_SPLINE) == 0) {
		return;
	}
	if (walk->count <= 2) {
		i = 0;
		if (walk->count > 0) {
			for (; i < walk->count; i++) {
				if ((OPT_STATUS(walk) & 1) != 0 && i < walk->count - 1) {
					d3_WrapEulerAnglesPi(
						walk->keys[i + 1].rotation,
						walk->keys[i].rotation,
						walk->keys[i + 1].rotation,
						walk->keys[i].rotation
					);
				}
				walk->keys[i].position_in[0] = 0;
				walk->keys[i].position_in[1] = 0;
				walk->keys[i].position_in[2] = 0;
				walk->keys[i].position_out[0] = 0;
				walk->keys[i].position_out[1] = 0;
				walk->keys[i].position_out[2] = 0;
				walk->keys[i].rotation_in[0] = 0;
				walk->keys[i].rotation_in[1] = 0;
				walk->keys[i].rotation_in[2] = 0;
				walk->keys[i].rotation_out[0] = 0;
				walk->keys[i].rotation_out[1] = 0;
				walk->keys[i].rotation_out[2] = 0;
			}
		}
	}
	else {
		for (i = 0; i < walk->count; i++) {
			if ((OPT_STATUS(walk) & 1) != 0 && i < walk->count - 1) {
				d3_WrapEulerAnglesPi(
					walk->keys[i + 1].rotation,
					walk->keys[i].rotation,
					walk->keys[i + 1].rotation,
					walk->keys[i].rotation
				);
			}
			if (i == 0) {
				walk->keys[0].position_in[0] = 0;
				walk->keys[0].position_in[1] = 0;
				walk->keys[0].position_in[2] = 0;
				walk->keys[0].rotation_in[0] = 0;
				walk->keys[0].rotation_in[1] = 0;
				walk->keys[0].rotation_in[2] = 0;
			}
			else if (i < walk->count - 1) {
				if (i == walk->count - 2) {
					if ((walk->options.layer & OPT_STOP) || (walk->options.layer & OPT_PINGPONG)) {
						walk->keys[i].position_out[0] = 0;
						walk->keys[i].position_out[1] = 0;
						walk->keys[i].position_out[2] = 0;
						walk->keys[i].rotation_out[0] = 0;
						walk->keys[i].rotation_out[1] = 0;
						walk->keys[i].rotation_out[2] = 0;
					}
				}
				d3_ComputeSplineTangents(
					(D3_SPLINE_KEY*) &walk->keys[i - 1],
					(D3_SPLINE_KEY*) &walk->keys[i],
					(D3_SPLINE_KEY*) &walk->keys[i + 1]
				);
			}
			else {
				if ((walk->options.layer & OPT_STOP) == 0 && (walk->options.layer & OPT_PINGPONG) == 0) {
					d3_ComputeSplineTangents(
						(D3_SPLINE_KEY*) &walk->keys[i - 1],
						(D3_SPLINE_KEY*) &walk->keys[i],
						(D3_SPLINE_KEY*) &walk->keys[0]
					);
				}
				else {
					walk->keys[i].position_in[0] = 0;
					walk->keys[i].position_in[1] = 0;
					walk->keys[i].position_in[2] = 0;
					walk->keys[i].position_out[0] = 0;
					walk->keys[i].position_out[1] = 0;
					walk->keys[i].position_out[2] = 0;
					walk->keys[i].rotation_in[0] = 0;
					walk->keys[i].rotation_in[1] = 0;
					walk->keys[i].rotation_in[2] = 0;
					walk->keys[i].rotation_out[0] = 0;
					walk->keys[i].rotation_out[1] = 0;
					walk->keys[i].rotation_out[2] = 0;
				}
			}
		}
	}
}

#if defined(REBREW_GOLD)
/* Gold also accepts object kind 4 at +0x21c. */
#define D3_OBJECT_TAKES_ANIMATION(object)                                                                              \
	(*(int*) ((object) + 0x218) == 4 || *(int*) ((object) + 0x218) == 3 || *(int*) ((object) + 0x21c) == 4)
#else
#define D3_OBJECT_TAKES_ANIMATION(object) (*(int*) ((object) + 0x218) == 4 || *(int*) ((object) + 0x218) == 3)
#endif

/* ADDRESS: GOLDTL 0x004339e0 */
/* ADDRESS: GOLD 0x00433d70 */
/* ADDRESS: GOLDDETL 0x0042cfa0 */
/* ADDRESS: GOLDDE 0x00433d70 */
int* d3_CreateObjectAnimation(char* object, D3_ANIMATION_OPTIONS flags, int frameCount, void* srcFrames)
{
	WALK_STATE* animation;
	WALK_KEY* frame_data;
	int last_frame;
	int i;
	int copy_count;

	animation = 0;
	if (OBJ_WALK(object) != 0) {
		d3_FreeObjectAnimation(object);
	}
	if (D3_OBJECT_TAKES_ANIMATION(object)) {
		animation = (WALK_STATE*) m_alloc(sizeof(WALK_STATE), "d3_int:CreateObjAnim");
		animation->count = frameCount;
		animation->options = flags;
		animation->update_interval = 100;
		animation->options.layer &= ~OPT_DONE;
		OPT_STATUS(animation) = OPT_STATUS(animation) & ~ST_ENDS_CLEARED | ST_FIRST_PASS;
		animation->speed = 1.0f;
		animation->time_rest = 0;
		frame_data = (WALK_KEY*) m_alloc(frameCount * sizeof(WALK_KEY), "d3_int:CrObjAnimFrameData");
		animation->keys = frame_data;
		copy_count = animation->count * sizeof(WALK_KEY);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (frame_data);
			const char* copy_src_ = (const char*) (srcFrames);
			int copy_len_ = (int) (copy_count);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, frame_data   ; edi = destination
			mov esi, srcFrames    ; esi = source
			mov ebx, copy_count   ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L_copy_tail ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		L_copy_tail:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
#endif
		animation->keys[animation->count - 1].duration = animation->keys[animation->count - 2].duration;
		for (i = 0; i < animation->count; i++) {
			animation->keys[i].duration *= 3;
		}
		animation->position[0] = *(float*) (object + 0x4c);
		animation->position[1] = *(float*) (object + 0x50);
		animation->position[2] = *(float*) (object + 0x54);
		animation->rotation[0] = *(float*) (object + 0x84);
		animation->rotation[1] = *(float*) (object + 0x88);
		animation->rotation[2] = *(float*) (object + 0x8c);
		if ((animation->options.layer & OPT_REVERSE) == 0) {
			animation->frame = 0;
			animation->time = 0;
			animation->next_frame = 1;
		}
		else {
			last_frame = animation->count - 1;
			animation->frame = last_frame;
			animation->time = animation->keys[last_frame].duration - 1;
			animation->next_frame = d3_StepAnimFrame(animation->options, last_frame, 0, last_frame, last_frame);
		}
		d3_BuildAnimSplineTangents(animation);
	}
	OBJ_WALK(object) = animation;
	OBJ_TICK(object) = gm_GameTicks;
	return (int*) animation;
}

#if defined(REBREW_GOLD)
/* d3_AttachAnimationToContext (GOLD 0x00435550) is placed after d3_CalculateAnimNormals below. */
#endif

/* --- d3_FindAnimByName.c --- */
extern char* d3_AnimListHead;
#if defined(REBREW_GOLD)
extern char d3_AnimListSentinel[356];
#include <stdlib.h>
#include <string.h>

/* ADDRESS: GOLD 0x00433f40 */
/* ADDRESS: GOLDDE 0x00433f40 */
char* d3_FindAnimByName(const char* name)
{
	char* node;

	node = d3_AnimListHead;
	while (node != (char*) d3_AnimListSentinel) {
		if (stricmp(name, node) == 0) {
			return node;
		}
		node = *(char**) (node + 0x160);
	}
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDTL 0x00433ba0 */
/* ADDRESS: GOLDDETL 0x0042d160 */
char* d3_FindAnimByName(const char* name)
{
	char* p;

	for (p = d3_AnimListHead; p != d3_AnimListSentinel; p = *(char**) (p + 0x160)) {
		if (strcmpi(name, p) == 0) {
			return p;
		}
	}
	return 0;
}
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

extern char* d3_AnimListTail;

#define MORPH_MIN(a, b) ((a) < (b) ? (a) : (b))
#define MORPH_MAX(a, b) ((a) > (b) ? (a) : (b))

/* Inferred name; C-only recovery of the native morph transition builder. */
/* ADDRESS: GOLD 0x00433f80 */
/* ADDRESS: GOLDDE 0x00433f80 */
char* d3_CreateMorphAnimation(
	char* source_mesh,
	char* source_attachment_animation,
	char* source_frame,
	char* target_attachment_animation,
	char* target_frame,
	char* target_mesh,
	char* name,
	int transition_ticks
)
{
	char* animation;
	float* points;
	int i;
	int j;
	float min_v[4];
	float max_v[4];
	float range[4];

	animation = 0;
	if (source_frame != 0 && source_mesh != 0 &&
		(target_mesh != 0 || (target_attachment_animation != 0 && target_frame != 0)) && transition_ticks > 1) {
		animation = m_alloc(0x16c, "d3_anim:CreateMorphAnim");
		*(int*) (animation + 0x140) = *(int*) (source_mesh + 0x44);
		*(int*) (animation + 0x148) = 2;
		strcpy(animation, name);

		*(char**) (animation + 0x15c) = m_alloc(*(int*) (animation + 0x148) * 0xc0, "d3_anim:CreateMorphAnimFrame");
		**(int**) (animation + 0x15c) = 0;
		*(int*) (*(int*) (animation + 0x15c) + 4) = transition_ticks * 3;
		*(int*) (*(int*) (animation + 0x15c) + 0x20) = *(int*) (source_frame + 0x20);
		*(int*) (*(int*) (animation + 0x15c) + 0x24) = *(int*) (source_frame + 0x24);
		*(int*) (*(int*) (animation + 0x15c) + 0x28) = *(int*) (source_frame + 0x28);
		*(int*) (*(int*) (animation + 0x15c) + 0x2c) = *(int*) (source_frame + 0x2c);
		*(int*) (*(int*) (animation + 0x15c) + 0x30) = *(int*) (source_frame + 0x30);
		*(int*) (*(int*) (animation + 0x15c) + 0x34) = *(int*) (source_frame + 0x34);
		if (*(int*) (source_frame + 0xbc) != 0) {
			int n;
			char* src;
			char* dst;
			*(char**) (*(int*) (animation + 0x15c) + 0xbc) =
				m_alloc(*(int*) (animation + 0x140) * 0xc, "d3_anim:CreateMorphAnimPoints0");
			n = *(int*) (animation + 0x140) * 0xc;
			src = *(char**) (source_frame + 0xbc);
			dst = *(char**) (*(int*) (animation + 0x15c) + 0xbc);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
			*(char**) (*(int*) (animation + 0x15c) + 0x17c) =
				m_alloc(*(int*) (animation + 0x140) * 0xc, "d3_anim:CreateMorphAnimPoints1");
		}
		if (*(int*) (source_frame + 0xb4) != 0) {
			int n;
			char* src;
			char* dst;
			*(char**) (*(int*) (animation + 0x15c) + 0xb4) =
				m_alloc(*(int*) (animation + 0x140) * 3, "d3_anim:CreateMorphAnimWPoints0");
			n = *(int*) (animation + 0x140) * 3;
			src = *(char**) (source_frame + 0xb4);
			dst = *(char**) (*(int*) (animation + 0x15c) + 0xb4);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
			*(int*) (*(int*) (animation + 0x15c) + 8) = *(int*) (source_frame + 8);
			*(int*) (*(int*) (animation + 0x15c) + 0xc) = *(int*) (source_frame + 0xc);
			*(int*) (*(int*) (animation + 0x15c) + 0x10) = *(int*) (source_frame + 0x10);
			*(int*) (*(int*) (animation + 0x15c) + 0x14) = *(int*) (source_frame + 0x14);
			*(int*) (*(int*) (animation + 0x15c) + 0x18) = *(int*) (source_frame + 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x1c) = *(int*) (source_frame + 0x1c);
			*(char**) (*(int*) (animation + 0x15c) + 0x174) =
				m_alloc(*(int*) (animation + 0x140) * 3, "d3_anim:CreateMorphAnimWPoints1");
		}
		*(int*) (*(int*) (animation + 0x15c) + 0xc0) = transition_ticks;
		*(int*) (*(int*) (animation + 0x15c) + 0xc4) = transition_ticks * 3;
		*(int*) (animation + 0x144) = *(int*) (source_attachment_animation + 0x144);
		for (i = 0; i < *(int*) (animation + 0x144); i++) {
			strcpy(animation + 0x40 + i * 0x40, source_attachment_animation + 0x40 + i * 0x40);
			*(int*) (*(int*) (animation + 0x15c) + 0x54 + i * 0x18) = *(int*) (source_frame + 0x54 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x58 + i * 0x18) = *(int*) (source_frame + 0x58 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x5c + i * 0x18) = *(int*) (source_frame + 0x5c + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x60 + i * 0x18) = *(int*) (source_frame + 0x60 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x64 + i * 0x18) = *(int*) (source_frame + 0x64 + i * 0x18);
			*(int*) (*(int*) (animation + 0x15c) + 0x68 + i * 0x18) = *(int*) (source_frame + 0x68 + i * 0x18);
		}
		if (target_mesh != 0) {
			for (i = 0; i < *(int*) (animation + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(animation + 0x40 + i * 0x40, target_mesh + 0x74 + j * 0x58) == 0) {
						char* anim = animation;
						*(int*) (*(int*) (anim + 0x15c) + 0x114 + i * 0x18) = *(int*) (target_mesh + 0xb4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x118 + i * 0x18) = *(int*) (target_mesh + 0xb8 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x11c + i * 0x18) = *(int*) (target_mesh + 0xbc + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x120 + i * 0x18) = *(int*) (target_mesh + 0xc0 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x124 + i * 0x18) = *(int*) (target_mesh + 0xc4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x128 + i * 0x18) = *(int*) (target_mesh + 0xc8 + j * 0x58);
					}
				}
			}
			*(float*) (*(int*) (animation + 0x15c) + 0xe0) =
				*(float*) (target_mesh + 0x50) - *(float*) (source_mesh + 0x50);
			*(float*) (*(int*) (animation + 0x15c) + 0xe4) =
				*(float*) (target_mesh + 0x54) - *(float*) (source_mesh + 0x54);
			*(float*) (*(int*) (animation + 0x15c) + 0xe8) =
				*(float*) (target_mesh + 0x58) - *(float*) (source_mesh + 0x58);
			*(int*) (*(int*) (animation + 0x15c) + 0xe4) = 0;
			*(float*) (*(int*) (animation + 0x15c) + 0xec) =
				*(float*) (target_mesh + 0x5c) - *(float*) (source_mesh + 0x5c);
			*(float*) (*(int*) (animation + 0x15c) + 0xf0) =
				*(float*) (target_mesh + 0x60) - *(float*) (source_mesh + 0x60);
			*(float*) (*(int*) (animation + 0x15c) + 0xf4) =
				*(float*) (target_mesh + 0x64) - *(float*) (source_mesh + 0x64);
			if (*(int*) (source_frame + 0xbc) != 0) {
				for (i = 0; i < *(int*) (animation + 0x140); i++) {
					*(float*) (*(int*) (*(int*) (animation + 0x15c) + 0x17c) + i * 0xc) =
						*(float*) (*(int*) (target_mesh + 0x40) + i * 0x18) -
						*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18);
					*(float*) (*(int*) (*(int*) (animation + 0x15c) + 0x17c) + i * 0xc + 4) =
						*(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 4) -
						*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 4);
					*(float*) (*(int*) (*(int*) (animation + 0x15c) + 0x17c) + i * 0xc + 8) =
						*(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 8) -
						*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 8);
				}
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				points = (float*) m_alloc(*(int*) (animation + 0x140) << 4, "d3_anim:CreateMorph(TempWPoints)");
				min_v[0] = 1e10f;
				min_v[1] = 1e10f;
				min_v[2] = 1e10f;
				max_v[0] = -1e10f;
				max_v[1] = -1e10f;
				max_v[2] = -1e10f;
				for (i = 0; i < *(int*) (animation + 0x140); i++) {
					points[i * 4 + 0] = *(float*) (*(int*) (target_mesh + 0x40) + i * 0x18) -
										*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18);
					points[i * 4 + 1] = *(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 4) -
										*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 4);
					points[i * 4 + 2] = *(float*) (*(int*) (target_mesh + 0x40) + i * 0x18 + 8) -
										*(float*) (*(int*) (source_mesh + 0x40) + i * 0x18 + 8);
					min_v[0] = MORPH_MIN(min_v[0], points[i * 4 + 0]);
					min_v[1] = MORPH_MIN(min_v[1], points[i * 4 + 1]);
					min_v[2] = MORPH_MIN(min_v[2], points[i * 4 + 2]);
					max_v[0] = MORPH_MAX(max_v[0], points[i * 4 + 0]);
					max_v[1] = MORPH_MAX(max_v[1], points[i * 4 + 1]);
					max_v[2] = MORPH_MAX(max_v[2], points[i * 4 + 2]);
				}
				*(float*) (*(int*) (animation + 0x15c) + 0xc8) = min_v[0];
				*(float*) (*(int*) (animation + 0x15c) + 0xcc) = min_v[1];
				*(float*) (*(int*) (animation + 0x15c) + 0xd0) = min_v[2];
				range[0] = max_v[0] - min_v[0];
				range[1] = max_v[1] - min_v[1];
				range[2] = max_v[2] - min_v[2];
				*(float*) (*(int*) (animation + 0x15c) + 0xd4) = range[0] * 0.003921568859368563f;
				*(float*) (*(int*) (animation + 0x15c) + 0xd8) = range[1] * 0.003921568859368563f;
				*(float*) (*(int*) (animation + 0x15c) + 0xdc) = range[2] * 0.003921568859368563f;
				for (i = 0; i < *(int*) (animation + 0x140); i++) {
					float delta[4];
					float scaled;
					delta[0] = points[i * 4 + 0] - min_v[0];
					delta[1] = points[i * 4 + 1] - min_v[1];
					delta[2] = points[i * 4 + 2] - min_v[2];
					scaled = delta[0] * 255.0f;
					scaled /= range[0];
					*(unsigned char*) (*(int*) (*(int*) (animation + 0x15c) + 0x174) + i * 3) = scaled;
					scaled = delta[1] * 255.0f;
					scaled /= range[1];
					*(unsigned char*) (*(int*) (*(int*) (animation + 0x15c) + 0x174) + i * 3 + 1) = scaled;
					scaled = delta[2] * 255.0f;
					scaled /= range[2];
					*(unsigned char*) (*(int*) (*(int*) (animation + 0x15c) + 0x174) + i * 3 + 2) = scaled;
				}
				m_FreeTracked(points);
			}
		}
		else {
			for (i = 0; i < *(int*) (animation + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(animation + 0x40 + i * 0x40, target_attachment_animation + 0x40 + j * 0x40) == 0) {
						*(int*) (*(int*) (animation + 0x15c) + 0x114 + i * 0x18) =
							*(int*) (target_frame + 0x54 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x118 + i * 0x18) =
							*(int*) (target_frame + 0x58 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x11c + i * 0x18) =
							*(int*) (target_frame + 0x5c + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x120 + i * 0x18) =
							*(int*) (target_frame + 0x60 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x124 + i * 0x18) =
							*(int*) (target_frame + 0x64 + j * 0x18);
						*(int*) (*(int*) (animation + 0x15c) + 0x128 + i * 0x18) =
							*(int*) (target_frame + 0x68 + j * 0x18);
					}
				}
			}
			*(int*) (*(int*) (animation + 0x15c) + 0xe0) = *(int*) (target_frame + 0x20);
			*(int*) (*(int*) (animation + 0x15c) + 0xe4) = *(int*) (target_frame + 0x24);
			*(int*) (*(int*) (animation + 0x15c) + 0xe8) = *(int*) (target_frame + 0x28);
			*(int*) (*(int*) (animation + 0x15c) + 0xec) = *(int*) (target_frame + 0x2c);
			*(int*) (*(int*) (animation + 0x15c) + 0xf0) = *(int*) (target_frame + 0x30);
			*(int*) (*(int*) (animation + 0x15c) + 0xf4) = *(int*) (target_frame + 0x34);
			if (*(int*) (source_frame + 0xbc) != 0) {
				int n;
				char* src;
				char* dst;
				n = *(int*) (animation + 0x140) * 0xc;
				src = *(char**) (target_frame + 0xbc);
				dst = *(char**) (*(int*) (animation + 0x15c) + 0x17c);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because
				 * the original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
#endif
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				int n;
				char* src;
				char* dst;
				n = *(int*) (animation + 0x140) * 3;
				src = *(char**) (target_frame + 0xb4);
				dst = *(char**) (*(int*) (animation + 0x15c) + 0x174);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because
				 * the original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
#endif
				*(int*) (*(int*) (animation + 0x15c) + 0xc8) = *(int*) (target_frame + 8);
				*(int*) (*(int*) (animation + 0x15c) + 0xcc) = *(int*) (target_frame + 0xc);
				*(int*) (*(int*) (animation + 0x15c) + 0xd0) = *(int*) (target_frame + 0x10);
				*(int*) (*(int*) (animation + 0x15c) + 0xd4) = *(int*) (target_frame + 0x14);
				*(int*) (*(int*) (animation + 0x15c) + 0xd8) = *(int*) (target_frame + 0x18);
				*(int*) (*(int*) (animation + 0x15c) + 0xdc) = *(int*) (target_frame + 0x1c);
			}
		}
		((D3_ANIM*) animation)->previous = d3_AnimListTail;
		d3_AnimListTail = animation;
		((D3_ANIM*) animation)->next = d3_AnimListSentinel;
		*(char**) (((D3_ANIM*) animation)->previous + 0x160) = animation;
	}
	return animation;
}

#endif

unsigned int d3_AnimCacheBudget = 0x400000;

/* --- d3_CreateMorphAnimation.c --- */
#if !defined(REBREW_GOLD)

#pragma intrinsic(memcpy, strcpy, strcmp)

/* forward decl removed: m_alloc from m_alloc.h */
void m_FreeTracked(void* p);
int _ftol(void);

extern char* d3_AnimListTail;
static char str_d3_anim_CreateMorph_TempWPoints[] = "d3_anim:CreateMorph(TempWPoints)";
static char str_d3_anim_CreateMorphAnimFrame[] = "d3_anim:CreateMorphAnimFrame";
static char str_d3_anim_CreateMorphAnimWPoints0[] = "d3_anim:CreateMorphAnimWPoints0";
static char str_d3_anim_CreateMorphAnimWPoints1[] = "d3_anim:CreateMorphAnimWPoints1";

/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00433be0 */
/* ADDRESS: GOLDDETL 0x0042d1a0 */
char* d3_CreateMorphAnimation(
	char* source_model,
	char* source_animation,
	char* source_frame,
	char* target_animation,
	char* target_frame,
	char* target_model,
	char* name,
	int end_frame
)
{
	char* p;
	float* points;
	int i;
	int j;
	struct {
		float x, y, z, w;
	} D3C_11_bounds_min;
	struct {
		float x, y, z, w;
	} D3C_11_bounds_max;
	struct {
		float x, y, z, w;
	} size;

	p = 0;
	if (source_frame != 0 && source_model != 0 && (target_model != 0 || (target_animation != 0 && target_frame != 0)) &&
		end_frame > 1) {
		p = m_alloc(0x16c, "d3_anim:CreateMorphAnim");
		*(int*) (p + 0x140) = *(int*) (source_model + 0x44);
		*(int*) (p + 0x148) = 2;
		strcpy(p, name);

		*(char**) (p + 0x15c) = m_alloc(*(int*) (p + 0x148) * 0xc0, str_d3_anim_CreateMorphAnimFrame);
		**(int**) (p + 0x15c) = 0;
		*(int*) (*(int*) (p + 0x15c) + 4) = end_frame * 3;
		*(int*) (*(int*) (p + 0x15c) + 0x20) = *(int*) (source_frame + 0x20);
		*(int*) (*(int*) (p + 0x15c) + 0x24) = *(int*) (source_frame + 0x24);
		*(int*) (*(int*) (p + 0x15c) + 0x28) = *(int*) (source_frame + 0x28);
		*(int*) (*(int*) (p + 0x15c) + 0x2c) = *(int*) (source_frame + 0x2c);
		*(int*) (*(int*) (p + 0x15c) + 0x30) = *(int*) (source_frame + 0x30);
		*(int*) (*(int*) (p + 0x15c) + 0x34) = *(int*) (source_frame + 0x34);
		if (*(int*) (source_frame + 0xbc) != 0) {
			int copy_len;
			char* copy_src;
			char* copy_dst;
			*(char**) (*(int*) (p + 0x15c) + 0xbc) =
				m_alloc(*(int*) (p + 0x140) * 0xc, "d3_anim:CreateMorphAnimPoints0");
			copy_len = *(int*) (p + 0x140) * 0xc;
			copy_src = *(char**) (source_frame + 0xbc);
			copy_dst = *(char**) (*(int*) (p + 0x15c) + 0xbc);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copy_dst);
				const char* copy_src_ = (const char*) (copy_src);
				int copy_len_ = (int) (copy_len);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, copy_dst     ; edi = destination
			mov esi, copy_src     ; esi = source
			mov ebx, copy_len     ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short copy_done_1 ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		copy_done_1:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
#endif
			*(char**) (*(int*) (p + 0x15c) + 0x17c) =
				m_alloc(*(int*) (p + 0x140) * 0xc, "d3_anim:CreateMorphAnimPoints1");
		}
		if (*(int*) (source_frame + 0xb4) != 0) {
			int copy_len;
			char* copy_src;
			char* copy_dst;
			*(char**) (*(int*) (p + 0x15c) + 0xb4) =
				m_alloc(*(int*) (p + 0x140) * 3, str_d3_anim_CreateMorphAnimWPoints0);
			copy_len = *(int*) (p + 0x140) * 3;
			copy_src = *(char**) (source_frame + 0xb4);
			copy_dst = *(char**) (*(int*) (p + 0x15c) + 0xb4);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copy_dst);
				const char* copy_src_ = (const char*) (copy_src);
				int copy_len_ = (int) (copy_len);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, copy_dst     ; edi = destination
			mov esi, copy_src     ; esi = source
			mov ebx, copy_len     ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short copy_done_2 ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		copy_done_2:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
#endif
			*(int*) (*(int*) (p + 0x15c) + 8) = *(int*) (source_frame + 8);
			*(int*) (*(int*) (p + 0x15c) + 0xc) = *(int*) (source_frame + 0xc);
			*(int*) (*(int*) (p + 0x15c) + 0x10) = *(int*) (source_frame + 0x10);
			*(int*) (*(int*) (p + 0x15c) + 0x14) = *(int*) (source_frame + 0x14);
			*(int*) (*(int*) (p + 0x15c) + 0x18) = *(int*) (source_frame + 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x1c) = *(int*) (source_frame + 0x1c);
			*(char**) (*(int*) (p + 0x15c) + 0x174) =
				m_alloc(*(int*) (p + 0x140) * 3, str_d3_anim_CreateMorphAnimWPoints1);
		}
		*(int*) (*(int*) (p + 0x15c) + 0xc0) = end_frame;
		*(int*) (*(int*) (p + 0x15c) + 0xc4) = end_frame * 3;
		*(int*) (p + 0x144) = *(int*) (source_animation + 0x144);
		for (i = 0; i < *(int*) (p + 0x144); i++) {
			strcpy(p + 0x40 + i * 0x40, source_animation + 0x40 + i * 0x40);
			*(int*) (*(int*) (p + 0x15c) + 0x54 + i * 0x18) = *(int*) (source_frame + 0x54 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x58 + i * 0x18) = *(int*) (source_frame + 0x58 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x5c + i * 0x18) = *(int*) (source_frame + 0x5c + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x60 + i * 0x18) = *(int*) (source_frame + 0x60 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x64 + i * 0x18) = *(int*) (source_frame + 0x64 + i * 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0x68 + i * 0x18) = *(int*) (source_frame + 0x68 + i * 0x18);
		}
		if (target_model != 0) {
			for (i = 0; i < *(int*) (p + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(p + 0x40 + i * 0x40, target_model + 0x74 + j * 0x58) == 0) {
						char* anim = p;
						*(int*) (*(int*) (anim + 0x15c) + 0x114 + i * 0x18) = *(int*) (target_model + 0xb4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x118 + i * 0x18) = *(int*) (target_model + 0xb8 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x11c + i * 0x18) = *(int*) (target_model + 0xbc + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x120 + i * 0x18) = *(int*) (target_model + 0xc0 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x124 + i * 0x18) = *(int*) (target_model + 0xc4 + j * 0x58);
						*(int*) (*(int*) (anim + 0x15c) + 0x128 + i * 0x18) = *(int*) (target_model + 0xc8 + j * 0x58);
					}
				}
			}
			*(float*) (*(int*) (p + 0x15c) + 0xe0) = *(float*) (target_model + 0x50) - *(float*) (source_model + 0x50);
			*(float*) (*(int*) (p + 0x15c) + 0xe4) = *(float*) (target_model + 0x54) - *(float*) (source_model + 0x54);
			*(float*) (*(int*) (p + 0x15c) + 0xe8) = *(float*) (target_model + 0x58) - *(float*) (source_model + 0x58);
			*(int*) (*(int*) (p + 0x15c) + 0xe4) = 0;
			*(float*) (*(int*) (p + 0x15c) + 0xec) = *(float*) (target_model + 0x5c) - *(float*) (source_model + 0x5c);
			*(float*) (*(int*) (p + 0x15c) + 0xf0) = *(float*) (target_model + 0x60) - *(float*) (source_model + 0x60);
			*(float*) (*(int*) (p + 0x15c) + 0xf4) = *(float*) (target_model + 0x64) - *(float*) (source_model + 0x64);
			if (*(int*) (source_frame + 0xbc) != 0) {
				for (i = 0; i < *(int*) (p + 0x140); i++) {
					*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc) =
						*(float*) (*(int*) (target_model + 0x27c) + i * 0xc) -
						*(float*) (*(int*) (source_model + 0x27c) + i * 0xc);
					*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc + 4) =
						*(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 4) -
						*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 4);
					*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc + 8) =
						*(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 8) -
						*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 8);
				}
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				points = (float*) m_alloc(*(int*) (p + 0x140) << 4, str_d3_anim_CreateMorph_TempWPoints);
				D3C_11_bounds_min.x = 1e10f;
				D3C_11_bounds_min.y = 1e10f;
				D3C_11_bounds_min.z = 1e10f;
				D3C_11_bounds_max.x = -1e10f;
				D3C_11_bounds_max.y = -1e10f;
				D3C_11_bounds_max.z = -1e10f;
				for (i = 0; i < *(int*) (p + 0x140); i++) {
					points[i * 4 + 0] = *(float*) (*(int*) (target_model + 0x27c) + i * 0xc) -
										*(float*) (*(int*) (source_model + 0x27c) + i * 0xc);
					points[i * 4 + 1] = *(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 4) -
										*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 4);
					points[i * 4 + 2] = *(float*) (*(int*) (target_model + 0x27c) + i * 0xc + 8) -
										*(float*) (*(int*) (source_model + 0x27c) + i * 0xc + 8);
					if (!(points[i * 4 + 0] > D3C_11_bounds_min.x)) {
						D3C_11_bounds_min.x = (i, points[i * 4 + 0]);
					}
					if (!(points[i * 4 + 1] > D3C_11_bounds_min.y)) {
						D3C_11_bounds_min.y = (i, points[i * 4 + 1]);
					}
					D3C_11_bounds_min.z =
						D3C_11_bounds_min.z < points[i * 4 + 2] ? D3C_11_bounds_min.z : points[i * 4 + 2];
					if (!(points[i * 4 + 0] < D3C_11_bounds_max.x)) {
						D3C_11_bounds_max.x = (i, points[i * 4 + 0]);
					}
					if (!(points[i * 4 + 1] < D3C_11_bounds_max.y)) {
						D3C_11_bounds_max.y = (i, points[i * 4 + 1]);
					}
					D3C_11_bounds_max.z =
						D3C_11_bounds_max.z > points[i * 4 + 2] ? D3C_11_bounds_max.z : points[i * 4 + 2];
				}
				*(float*) (*(int*) (p + 0x15c) + 0xc8) = D3C_11_bounds_min.x;
				*(float*) (*(int*) (p + 0x15c) + 0xcc) = D3C_11_bounds_min.y;
				*(float*) (*(int*) (p + 0x15c) + 0xd0) = D3C_11_bounds_min.z;
				size.x = D3C_11_bounds_max.x - D3C_11_bounds_min.x;
				size.y = D3C_11_bounds_max.y - D3C_11_bounds_min.y;
				size.z = D3C_11_bounds_max.z - D3C_11_bounds_min.z;
				*(float*) (*(int*) (p + 0x15c) + 0xd4) = size.x * 0.003921568859368563f;
				*(float*) (*(int*) (p + 0x15c) + 0xd8) = size.y * 0.003921568859368563f;
				*(float*) (*(int*) (p + 0x15c) + 0xdc) = size.z * 0.003921568859368563f;
				for (i = 0; i < *(int*) (p + 0x140); i++) {
					struct {
						float x, y, z, w;
					} D3C_11_delta;
					D3C_11_delta.x = points[i * 4 + 0] - D3C_11_bounds_min.x;
					D3C_11_delta.y = points[i * 4 + 1] - D3C_11_bounds_min.y;
					D3C_11_delta.z = points[i * 4 + 2] - D3C_11_bounds_min.z;
					*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3) =
						((float) (D3C_11_delta.x * 255.0f) / size.x);
					*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3 + 1) =
						((float) (D3C_11_delta.y * 255.0f) / size.y);
					*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3 + 2) =
						((float) (D3C_11_delta.z * 255.0f) / size.z);
				}
				m_FreeTracked(points);
			}
		}
		else {
			for (i = 0; i < *(int*) (p + 0x144); i++) {
				for (j = 0; j < 4; j++) {
					if (strcmp(p + 0x40 + i * 0x40, target_animation + 0x40 + j * 0x40) == 0) {
						*(int*) (*(int*) (p + 0x15c) + 0x114 + i * 0x18) = *(int*) (target_frame + 0x54 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x118 + i * 0x18) = *(int*) (target_frame + 0x58 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x11c + i * 0x18) = *(int*) (target_frame + 0x5c + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x120 + i * 0x18) = *(int*) (target_frame + 0x60 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x124 + i * 0x18) = *(int*) (target_frame + 0x64 + j * 0x18);
						*(int*) (*(int*) (p + 0x15c) + 0x128 + i * 0x18) = *(int*) (target_frame + 0x68 + j * 0x18);
					}
				}
			}
			*(int*) (*(int*) (p + 0x15c) + 0xe0) = *(int*) (target_frame + 0x20);
			*(int*) (*(int*) (p + 0x15c) + 0xe4) = *(int*) (target_frame + 0x24);
			*(int*) (*(int*) (p + 0x15c) + 0xe8) = *(int*) (target_frame + 0x28);
			*(int*) (*(int*) (p + 0x15c) + 0xec) = *(int*) (target_frame + 0x2c);
			*(int*) (*(int*) (p + 0x15c) + 0xf0) = *(int*) (target_frame + 0x30);
			*(int*) (*(int*) (p + 0x15c) + 0xf4) = *(int*) (target_frame + 0x34);
			if (*(int*) (source_frame + 0xbc) != 0) {
				int copy_len;
				char* copy_src;
				char* copy_dst;
				copy_len = *(int*) (p + 0x140) * 0xc;
				copy_src = *(char**) (target_frame + 0xbc);
				copy_dst = *(char**) (*(int*) (p + 0x15c) + 0x17c);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (copy_dst);
					const char* copy_src_ = (const char*) (copy_src);
					int copy_len_ = (int) (copy_len);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
			__asm {
				mov edi, copy_dst     ; edi = destination
				mov esi, copy_src     ; esi = source
				mov ebx, copy_len     ; ebx = byte count
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short copy_done_3 ; too short for the aligned path: do it all bytewise
				rep movsb             ; copy one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep movsd             ; copy four bytes at a time
			copy_done_3:
				add ecx, ebx          ; ecx = remaining bytes
				rep movsb             ; copy one byte at a time
			}
#endif
			}
			if (*(int*) (source_frame + 0xb4) != 0) {
				int copy_len;
				char* copy_src;
				char* copy_dst;
				copy_len = *(int*) (p + 0x140) * 3;
				copy_src = *(char**) (target_frame + 0xb4);
				copy_dst = *(char**) (*(int*) (p + 0x15c) + 0x174);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (copy_dst);
					const char* copy_src_ = (const char*) (copy_src);
					int copy_len_ = (int) (copy_len);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
			__asm {
				mov edi, copy_dst     ; edi = destination
				mov esi, copy_src     ; esi = source
				mov ebx, copy_len     ; ebx = byte count
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short copy_done_4 ; too short for the aligned path: do it all bytewise
				rep movsb             ; copy one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep movsd             ; copy four bytes at a time
			copy_done_4:
				add ecx, ebx          ; ecx = remaining bytes
				rep movsb             ; copy one byte at a time
			}
#endif
				*(int*) (*(int*) (p + 0x15c) + 0xc8) = *(int*) (target_frame + 8);
				*(int*) (*(int*) (p + 0x15c) + 0xcc) = *(int*) (target_frame + 0xc);
				*(int*) (*(int*) (p + 0x15c) + 0xd0) = *(int*) (target_frame + 0x10);
				*(int*) (*(int*) (p + 0x15c) + 0xd4) = *(int*) (target_frame + 0x14);
				*(int*) (*(int*) (p + 0x15c) + 0xd8) = *(int*) (target_frame + 0x18);
				*(int*) (*(int*) (p + 0x15c) + 0xdc) = *(int*) (target_frame + 0x1c);
			}
		}
		*(char**) (p + 0x164) = d3_AnimListTail;
		d3_AnimListTail = p;
		*(char**) (p + 0x160) = d3_AnimListSentinel;
		*(char**) (*(char**) (p + 0x164) + 0x160) = p;
	}
	return p;
}
#pragma optimize("", on)
#endif

/* --- d3_GetAnimSize.c --- */
/* ADDRESS: GOLDTL 0x004346f0 */
/* ADDRESS: GOLDDETL 0x0042dcb0 */
/* ADDRESS: GOLDDE 0x00434a80 */
int d3_GetAnimSize(char* o)
{
	int r = 0;
	char* m;

	if (o == 0 || (m = *(char**) (o + 0x15c)) == 0) {
		return -1;
	}
	if (*(int*) (m + 0xbc) != 0) {
		r = *(int*) (o + 0x140) * 12;
	}
	if (*(int*) (m + 0xb4) != 0) {
		r += *(int*) (o + 0x140) * 3;
	}
	if (*(int*) (m + 0xb8) != 0) {
		r += *(int*) (o + 0x140) * 3;
	}
	return (r + 0xc0) * *(int*) (o + 0x148) + 0x16c;
}

/* --- d3_ReleaseAnim.c (TL order: before d3_ReleaseUnusedAnimations) --- */

/* Drops a reference to an animation; an unreferenced one stays cached
 * while the cache has room, otherwise it is unlinked and freed. */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00434760 */
/* ADDRESS: GOLDDETL 0x0042dd20 */
void d3_ReleaseAnim(char* a, char force)
{
	char* e;
	unsigned int n;
	unsigned int size;

	while (--((D3_ANIM*) a)->reference_count <= 0) {
		n = 0;
		if (force) {
			*(char**) (((D3_ANIM*) a)->next + 0x164) = ((D3_ANIM*) a)->previous;
			*(char**) (((D3_ANIM*) a)->previous + 0x160) = ((D3_ANIM*) a)->next;
			for (; (int) n < ((D3_ANIM*) a)->frame_count; n++) {
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) = 0;
				}
			}
			m_FreeTracked(((D3_ANIM*) a)->frame_data);
			((D3_ANIM*) a)->frame_data = 0;
			m_FreeTracked(a);
			return;
		}
		((D3_ANIM*) a)->reference_count = 0;
		for (e = *(char**) ((char*) &d3_AnimListHead); e != d3_AnimListSentinel; e = *(char**) (e + 0x160)) {
			if (*(int*) (e + 0x14c) == 0) {
				n += d3_GetAnimSize(e);
			}
		}
		size = d3_GetAnimSize(a);
		if (size + n <= d3_AnimCacheBudget) {
			return;
		}
		if (d3_ReleaseUnusedAnimations(d3_AnimCacheBudget - size, n)) {
			return;
		}
		force = 1;
	}
}
#else
void d3_ReleaseAnim(char* a, char force);
#endif

/* --- d3_ReleaseUnusedAnimations.c --- */

/* ADDRESS: GOLDDETL 0x0042deb0 */
/* ADDRESS: GOLDDE 0x00434af0 */
char d3_ReleaseUnusedAnimations(int cache_budget, int cached_bytes)
{
	char* animation;
	char* oldest_unused;
	unsigned int oldest_tick;

	if (cache_budget < 0) {
		return 0;
	}
	while (cached_bytes > cache_budget) {
		oldest_unused = 0;
		oldest_tick = (*(unsigned int*) &d3_CurrentTick);
		for (animation = d3_AnimListHead; animation != d3_AnimListSentinel; animation = ((D3_ANIM*) animation)->next) {
			if (((D3_ANIM*) animation)->reference_count == 0 &&
				(unsigned int) ((D3_ANIM*) animation)->last_used_tick <= oldest_tick) {
				oldest_tick = (unsigned int) ((D3_ANIM*) animation)->last_used_tick;
				oldest_unused = animation;
			}
		}
		if (oldest_unused == 0) {
			return 0;
		}
		cached_bytes -= d3_GetAnimSize(oldest_unused);
		d3_ReleaseAnim(oldest_unused, 1);
	}
	return 1;
}

/* --- d3_ReleaseAnim.c (GOLD order: after d3_ReleaseUnusedAnimations) --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00434b70 */
/* ADDRESS: GOLDDE 0x00434b70 */
void d3_ReleaseAnim(char* a, char force)
{
	char* e;
	unsigned int n;
	unsigned int size;

	while (--((D3_ANIM*) a)->reference_count <= 0) {
		n = 0;
		if (force) {
			*(char**) (((D3_ANIM*) a)->next + 0x164) = ((D3_ANIM*) a)->previous;
			*(char**) (((D3_ANIM*) a)->previous + 0x160) = ((D3_ANIM*) a)->next;
			for (; (int) n < ((D3_ANIM*) a)->frame_count; n++) {
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xbc) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb4) = 0;
				}
				if (*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) != 0) {
					m_FreeTracked(*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8));
					*(void**) (((D3_ANIM*) a)->frame_data + n * 0xc0 + 0xb8) = 0;
				}
			}
			m_FreeTracked(((D3_ANIM*) a)->frame_data);
			((D3_ANIM*) a)->frame_data = 0;
			m_FreeTracked(a);
			return;
		}
		((D3_ANIM*) a)->reference_count = 0;
		for (e = d3_AnimListHead; e != (char*) d3_AnimListSentinel; e = *(char**) (e + 0x160)) {
			if (*(int*) (e + 0x14c) == 0) {
				n += d3_GetAnimSize(e);
			}
		}
		size = d3_GetAnimSize(a);
		if (size + n <= d3_AnimCacheBudget) {
			return;
		}
		if (d3_ReleaseUnusedAnimations(d3_AnimCacheBudget - size, n)) {
			return;
		}
		force = 1;
	}
}
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_mesh.h"

/* Claims the first free animation slot of the context, fills it from the
 * named animation and the 12-byte options block, and returns the slot. */
/* ADDRESS: GOLDTL 0x00434970 */
/* ADDRESS: GOLDDETL 0x0042df30 */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options)
{
	D3_ANIM* object;
	char* base;
	char* entry;
	char* scan;
	int slot;
	int table;

	if (context != 0) {
		object = (D3_ANIM*) d3_FindAnimByName(name);
		for (slot = 0, scan = context + 0x390; slot < 3; slot++, scan += 0x7c) {
			if (*(int*) scan == 0) {
				break;
			}
		}
		if (object != 0) {
			if (object->vertex_count == *(int*) (context + 0x310)) {
				if (slot < 3) {
					d3_SceneRenderLock++;
					entry = context + 0x328 + slot * 0x7c;
					table = *(int*) (context + 0x320);
					base = (char*) table;
					*(int*) (table + 0x40) = gm_GameTicks;
					context[0x4a0] = 1;
					*(char**) (entry + 0x68) = (char*) object;
					*(float*) (entry + 0x60) = 1.0f;
					*(int*) (entry + 0x64) = 0;
					*(int*) (entry + 0x3c) = 100;
					object->reference_count += 1;
					object->last_used_tick = d3_CurrentTick;
					if (object->normals_calculated == 0) {
						if (*(int*) (context + 0x318) != 0) {
							d3_CalculateAnimNormals((D3_ANIM*) object, *(D3_MESH**) (context + 0x318));
							object->normals_calculated = 1;
						}
					}
					*(D3_ANIMATION_OPTIONS*) (entry + 0x6c) = options;
					*(unsigned char*) (entry + 0x6d) &= 0xdf;
					*(unsigned char*) (entry + 0x74) = (*(unsigned char*) (entry + 0x74) & 0xb7) | 0x10;
					if (options.mode == 1) {
						*(unsigned char*) (entry + 0x6d) |= 0x10;
					}
					*(int*) (entry + 0x1c) = -1;
					*(int*) (entry + 0x18) = -1;
					*(int*) (entry + 0x14) = -1;
					*(int*) (entry + 0x30) = 0;
					*(int*) (entry + 0x38) = 0;
					*(int*) (entry + 0x34) = 0;
					*(float*) (entry + 0x48) = 1.0f;
					*(float*) (entry + 0x44) = 1.0f;
					*(float*) (entry + 0x40) = 1.0f;
					*(int*) (entry + 0x10) = 0;
					if (object->loop != 0) {
						*(int*) (entry + 0xc) = 0;
					}
					else {
						*(int*) (entry + 0xc) = object->first_frame;
					}
					if (*(unsigned char*) (entry + 0x6d) & 2) {
						*(int*) entry = object->frame_count - 1;
						*(int*) (entry + 8) = *(int*) (object->frame_data + *(int*) entry * 0xc0 + 4) - 1;
						*(int*) (entry + 4) = d3_StepAnimFrame(
							*(D3_ANIMATION_OPTIONS*) (entry + 0x6c),
							*(int*) entry,
							object->first_frame,
							object->last_frame,
							object->frame_count
						);
					}
					else {
						*(int*) (entry + 8) = 0;
						*(int*) entry = 0;
						*(int*) (entry + 4) = 1;
					}
					if (*(int*) (context + 0x318) != 0) {
						table = *(int*) (context + 0x318);
						if (((D3_MESH*) table)->originalMesh != 0) {
							if (((D3_MESH*) table)->flags & 2) {
								if (((D3_MESH*) table)->blendedMesh == 0) {
									((D3_MESH*) *(int*) (context + 0x318))->blendedMesh =
										(void*) d3_CreateObjectMesh(*(char**) (context + 0x318));
								}
							}
						}
					}

					d3_BindAnimTrackNodes(base);
					d3_UpdateObjectAnimPose((int) base);
					d3_SceneRenderLock--;
					return entry;
				}
			}
		}
	}
	return 0;
}
#endif

/* --- d3_CalculateAnimNormals.c --- */

/* SIZE 0x10 */
typedef struct D3_DISTANCE_VERTEX {
	float x;
	float y;
	float z;
	float w;
} D3_DISTANCE_VERTEX;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00434d00 */
float d3_GetMaxVertexDistance(D3_DISTANCE_VERTEX* vertices, int vertex_count)
{
	float max_distance_squared;
	float distance_squared;
	int vertex_index;

	max_distance_squared = (-1.0f);
	for (vertex_index = 0; vertex_index < vertex_count; vertex_index++) {
		distance_squared = vertices[vertex_index].x * vertices[vertex_index].x +
						   vertices[vertex_index].z * vertices[vertex_index].z +
						   vertices[vertex_index].y * vertices[vertex_index].y;
		if (!(max_distance_squared > distance_squared)) {
			max_distance_squared = distance_squared;
		}
	}
	return sqrt(max_distance_squared);
}
#else
float d3_GetMaxVertexDistance(D3_DISTANCE_VERTEX* v, int n);
#endif

/* Vertex and triangle records of a mesh. */
#ifdef REBREW_GOLD
typedef int MESH_INDEX;
#define MESH_VERTICES f_40
#define MESH_VERTEX_SIZE 0x18
#define MESH_TRIANGLES f_48
#define MESH_TRIANGLE_SIZE 0x38
#define MESH_TRIANGLE_INDEX(i) (0x18 + (i) * 4)
#else
typedef unsigned short MESH_INDEX;
#define MESH_VERTICES vertexPositions
#define MESH_VERTEX_SIZE 12
#define MESH_TRIANGLES triangleIndices
#define MESH_TRIANGLE_SIZE 6
#define MESH_TRIANGLE_INDEX(i) ((i) * 2)
#endif

/* ADDRESS: GOLD 0x00434d60 */
/* ADDRESS: GOLDTL 0x00434ba0 */
/* ADDRESS: GOLDDETL 0x0042e160 */
/* ADDRESS: GOLDDE 0x00434d60 */
void d3_CalculateAnimNormals(D3_ANIM* anim, D3_MESH* mesh)
{
	float* points;
	float* normals;
	float* frame_bounds;
	char* frame;
	struct {
		float x, y, z, w;
	} D3C_15_bounds_min;
	struct {
		float x, y, z, w;
	} D3C_15_bounds_max;
	float working_vector[4];
	int frame_index;
	int vertex_or_face_index;
	int adjacent_face_index;
	int frame_size;

	points = m_alloc(mesh->vertexCount << 4, "d3_anim:CalculateAnimNormals(points)");
	normals = m_alloc(mesh->triangleCount << 4, "d3_anim:CalculateAnimNormals(normals)");
	frame_size = 0xc0;
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		frame = anim->frame_data + frame_index * frame_size;
		*(int*) (frame + 0xb8) = (int) m_alloc(mesh->vertexCount * 3, "d3_anim:CalculateAnimNormals");
		if (*(int*) (frame + 0xbc) != 0) {
			for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
				points[vertex_or_face_index * 4 + 0] =
					*(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12);
				points[vertex_or_face_index * 4 + 1] =
					*(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 4) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 4);
				points[vertex_or_face_index * 4 + 2] =
					*(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 8) +
					*(float*) (*(int*) (frame + 0xbc) + vertex_or_face_index * 12 + 8);
			}
		}
		else {
			for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
				working_vector[0] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + vertex_or_face_index * 3) *
										*(float*) (frame + 0x14) +
									*(float*) (frame + 0x08);
				working_vector[1] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + vertex_or_face_index * 3 + 1) *
										*(float*) (frame + 0x18) +
									*(float*) (frame + 0x0c);
				working_vector[2] = (float) *(unsigned char*) (*(int*) (frame + 0xb4) + vertex_or_face_index * 3 + 2) *
										*(float*) (frame + 0x1c) +
									*(float*) (frame + 0x10);
				points[vertex_or_face_index * 4 + 0] =
					working_vector[0] + *(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE);
				points[vertex_or_face_index * 4 + 1] =
					working_vector[1] + *(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 4);
				points[vertex_or_face_index * 4 + 2] =
					working_vector[2] + *(float*) (mesh->MESH_VERTICES + vertex_or_face_index * MESH_VERTEX_SIZE + 8);
			}
		}
		*(float*) (frame + 0x38) =
			mesh->f_1d4 - d3_GetMaxVertexDistance((D3_DISTANCE_VERTEX*) points, mesh->vertexCount);
		for (vertex_or_face_index = 0; vertex_or_face_index < mesh->triangleCount; vertex_or_face_index++) {
			d3_CalculateTriangleNormal(
				points + *(MESH_INDEX*) (mesh->MESH_TRIANGLES + vertex_or_face_index * MESH_TRIANGLE_SIZE +
										 MESH_TRIANGLE_INDEX(0)) *
							 4,
				points + *(MESH_INDEX*) (mesh->MESH_TRIANGLES + vertex_or_face_index * MESH_TRIANGLE_SIZE +
										 MESH_TRIANGLE_INDEX(1)) *
							 4,
				points + *(MESH_INDEX*) (mesh->MESH_TRIANGLES + vertex_or_face_index * MESH_TRIANGLE_SIZE +
										 MESH_TRIANGLE_INDEX(2)) *
							 4,
				normals + vertex_or_face_index * 4
			);
		}
		D3C_15_bounds_min.x = 1e+10f;
		D3C_15_bounds_min.y = 1e+10f;
		D3C_15_bounds_min.z = 1e+10f;
		D3C_15_bounds_max.x = -1e+10f;
		D3C_15_bounds_max.y = -1e+10f;
		D3C_15_bounds_max.z = -1e+10f;
		for (vertex_or_face_index = 0; vertex_or_face_index < anim->vertex_count; vertex_or_face_index++) {
			if (!(points[vertex_or_face_index * 4 + 0] > D3C_15_bounds_min.x)) {
				D3C_15_bounds_min.x = (points[vertex_or_face_index * 4 + 0]);
			}
			if (!(points[vertex_or_face_index * 4 + 1] > D3C_15_bounds_min.y)) {
				D3C_15_bounds_min.y = (points[vertex_or_face_index * 4 + 1]);
			}
			if (!(points[vertex_or_face_index * 4 + 2] > D3C_15_bounds_min.z)) {
				D3C_15_bounds_min.z = (points[vertex_or_face_index * 4 + 2]);
			}
			if (!(points[vertex_or_face_index * 4 + 0] < D3C_15_bounds_max.x)) {
				D3C_15_bounds_max.x = (points[vertex_or_face_index * 4 + 0]);
			}
			if (!(points[vertex_or_face_index * 4 + 1] < D3C_15_bounds_max.y)) {
				D3C_15_bounds_max.y = (points[vertex_or_face_index * 4 + 1]);
			}
			if (!(points[vertex_or_face_index * 4 + 2] < D3C_15_bounds_max.z)) {
				D3C_15_bounds_max.z = (points[vertex_or_face_index * 4 + 2]);
			}
			working_vector[0] = 0.0f;
			working_vector[1] = 0.0f;
			working_vector[2] = 0.0f;
			for (adjacent_face_index = 0; adjacent_face_index < mesh->triangleCount; adjacent_face_index++) {
				if (*(MESH_INDEX*) (mesh->MESH_TRIANGLES + adjacent_face_index * MESH_TRIANGLE_SIZE +
									MESH_TRIANGLE_INDEX(0)) == vertex_or_face_index ||
					*(MESH_INDEX*) (mesh->MESH_TRIANGLES + adjacent_face_index * MESH_TRIANGLE_SIZE +
									MESH_TRIANGLE_INDEX(1)) == vertex_or_face_index ||
					*(MESH_INDEX*) (mesh->MESH_TRIANGLES + adjacent_face_index * MESH_TRIANGLE_SIZE +
									MESH_TRIANGLE_INDEX(2)) == vertex_or_face_index) {
					working_vector[0] = working_vector[0] + normals[adjacent_face_index * 4 + 0];
					working_vector[1] = working_vector[1] + normals[adjacent_face_index * 4 + 1];
					working_vector[2] = working_vector[2] + normals[adjacent_face_index * 4 + 2];
				}
			}
			d3_NormalizeVector(working_vector);
			working_vector[0] = working_vector[0] + 1.0f;
			working_vector[1] = working_vector[1] + 1.0f;
			working_vector[2] = working_vector[2] + 1.0f;
			*(char*) (*(int*) (frame + 0xb8) + vertex_or_face_index * 3 + 0) = (working_vector[0] * 127.5);
			*(char*) (*(int*) (frame + 0xb8) + vertex_or_face_index * 3 + 1) = (working_vector[1] * 127.5);
			*(char*) (*(int*) (frame + 0xb8) + vertex_or_face_index * 3 + 2) = (working_vector[2] * 127.5);
		}
		*(float*) (frame + 0x3c) = D3C_15_bounds_min.x;
		*(float*) (frame + 0x40) = D3C_15_bounds_min.y;
		*(float*) (frame + 0x44) = D3C_15_bounds_min.z;
		*(float*) (frame + 0x48) = D3C_15_bounds_max.x;
		*(float*) (frame + 0x4c) = D3C_15_bounds_max.y;
		*(float*) (frame + 0x50) = D3C_15_bounds_max.z;
	}
	m_FreeTracked(normals);
	m_FreeTracked(points);
	frame_bounds = m_alloc(anim->frame_count << 5, "d3_anim:CalculateAnimNormals(bbox_points)");
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		frame_bounds[frame_index * 8 + 0] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x3c);
		frame_bounds[frame_index * 8 + 1] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x40);
		frame_bounds[frame_index * 8 + 2] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x44);
		frame_bounds[frame_index * 8 + 4] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x48);
		frame_bounds[frame_index * 8 + 5] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x4c);
		frame_bounds[frame_index * 8 + 6] = *(float*) (anim->frame_data + frame_index * 0xc0 + 0x50);
	}
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		if (frame_index > 0) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (anim->frame_data + frame_index * 0xc0 - 0x84)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (anim->frame_data + frame_index * 0xc0 - 0x84);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x80)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x80);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x7c)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x7c);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x78)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x78);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x74)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x74);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size - 0x70)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (anim->frame_data + frame_index * frame_size - 0x70);
		}
		if (frame_index < anim->frame_count - 1) {
			frame_bounds[frame_index * 8 + 0] =
				(double) frame_bounds[frame_index * 8 + 0] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0xfc)
					? frame_bounds[frame_index * 8 + 0]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0xfc);
			frame_bounds[frame_index * 8 + 1] =
				(double) frame_bounds[frame_index * 8 + 1] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x100)
					? frame_bounds[frame_index * 8 + 1]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x100);
			frame_bounds[frame_index * 8 + 2] =
				(double) frame_bounds[frame_index * 8 + 2] <
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x104)
					? frame_bounds[frame_index * 8 + 2]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x104);
			frame_bounds[frame_index * 8 + 4] =
				(double) frame_bounds[frame_index * 8 + 4] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x108)
					? frame_bounds[frame_index * 8 + 4]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x108);
			frame_bounds[frame_index * 8 + 5] =
				(double) frame_bounds[frame_index * 8 + 5] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x10c)
					? frame_bounds[frame_index * 8 + 5]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x10c);
			frame_bounds[frame_index * 8 + 6] =
				(double) frame_bounds[frame_index * 8 + 6] >
						(double) *(float*) (anim->frame_data + frame_index * frame_size + 0x110)
					? frame_bounds[frame_index * 8 + 6]
					: *(float*) (anim->frame_data + frame_index * frame_size + 0x110);
		}
	}
	for (frame_index = 0; frame_index < anim->frame_count; frame_index++) {
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x3c) = frame_bounds[frame_index * 8 + 0];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x40) = frame_bounds[frame_index * 8 + 1];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x44) = frame_bounds[frame_index * 8 + 2];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x48) = frame_bounds[frame_index * 8 + 4];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x4c) = frame_bounds[frame_index * 8 + 5];
		*(float*) (anim->frame_data + frame_index * 0xc0 + 0x50) = frame_bounds[frame_index * 8 + 6];
	}

	m_FreeTracked(frame_bounds);
}

/* --- d3_GetMaxVertexDistance.c --- */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0042e970 */
float d3_GetMaxVertexDistance(D3_DISTANCE_VERTEX* vertices, int vertex_count)
{
	float max_distance_squared;
	float distance_squared;
	int vertex_index;

	max_distance_squared = (-1.0f);
	for (vertex_index = 0; vertex_index < vertex_count; vertex_index++) {
		distance_squared = vertices[vertex_index].x * vertices[vertex_index].x +
						   vertices[vertex_index].z * vertices[vertex_index].z +
						   vertices[vertex_index].y * vertices[vertex_index].y;
		if (!(max_distance_squared > distance_squared)) {
			max_distance_squared = distance_squared;
		}
	}
	return sqrt(max_distance_squared);
}
#endif

/* --- d3_CreateObjectMesh.c --- */
#if !defined(REBREW_GOLD)
typedef struct D3_MESH_INTERFACE D3_MESH_INTERFACE;

/* SIZE 0x60 */
typedef struct {
	void* entries[24];
} D3_MESH_VTABLE;

struct D3_MESH_INTERFACE {
	D3_MESH_VTABLE* vtable;
};

typedef long(__stdcall* D3_MESH_LOCK_METHOD)(D3_MESH_INTERFACE* m, int flags, void** out);
typedef long(__stdcall* D3_MESH_UNLOCK_METHOD)(D3_MESH_INTERFACE* m);

long __stdcall D3DXCreateMeshFVF(int nfaces, int nverts, int opts, int fvf, void* dev, D3_MESH_INTERFACE** out);

/* ADDRESS: GOLDDETL 0x0042e9d0 */
D3_MESH_INTERFACE* d3_CreateObjectMesh(char* e)
{
	D3_MESH_INTERFACE* m;
	void* vb;
	void* ib;
	void* src;
	int n;
	int n2;
	void* src2;

	D3DXCreateMeshFVF(*(int*) (e + 0x4c), *(int*) (e + 0x290), 0x6c0, 0x112, d3_Direct3DDevice8, &m);
	if (((D3_MESH_LOCK_METHOD) m->vtable->entries[22])(m, 0, &ib) >= 0) {
		n = *(int*) (e + 0x4c) * 4;
		src = ((D3_MESH*) e)->faceTextureIndices;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (ib);
			const char* copy_src_ = (const char*) (src);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, ib          ; edi = destination
			mov esi, src         ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		((D3_MESH_UNLOCK_METHOD) m->vtable->entries[23])(m);
	}
	if (((D3_MESH_LOCK_METHOD) m->vtable->entries[16])(m, 0, &vb) >= 0) {
		n2 = *(int*) (e + 0x4c) * 6;
		src2 = ((D3_MESH*) e)->meshVertexData;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (vb);
			const char* copy_src_ = (const char*) (src2);
			int copy_len_ = (int) (n2);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, vb          ; edi = destination
			mov esi, src2        ; esi = source
			mov ebx, n2          ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		((D3_MESH_UNLOCK_METHOD) m->vtable->entries[17])(m);
	}
	return m;
}
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00435550 */
/* ADDRESS: GOLDDE 0x00435550 */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options)
{
	D3_ANIM* object;
	char* base;
	char* entry;
	char* scan;
	int slot;
	int table;

	if (context != 0) {
		object = (D3_ANIM*) d3_FindAnimByName(name);
		for (slot = 0, scan = context + 0x84; slot < 3; slot++, scan += 0x7c) {
			if (*(int*) scan == 0) {
				break;
			}
		}
		if (object != 0) {
			if (object->vertex_count == *(int*) (context + 0x8)) {
				if (slot < 3) {
					d3_SceneRenderLock++;
					entry = context + 0x1c + slot * 0x7c;
					table = *(int*) (context + 0x18);
					base = (char*) table;
					*(int*) (table + 0x40) = gm_GameTicks;
					context[0x194] = 1;
					*(char**) (entry + 0x68) = (char*) object;
					*(float*) (entry + 0x60) = 1.0f;
					*(int*) (entry + 0x64) = 0;
					*(int*) (entry + 0x3c) = 100;
					object->reference_count += 1;
					object->last_used_tick = d3_CurrentTick;
					if (object->normals_calculated == 0) {
						if (*(int*) (context + 0x10) != 0) {
							d3_CalculateAnimNormals((D3_ANIM*) object, *(D3_MESH**) (context + 0x10));
							object->normals_calculated = 1;
						}
					}
					*(D3_ANIMATION_OPTIONS*) (entry + 0x6c) = options;
					*(unsigned char*) (entry + 0x6d) &= 0xdf;
					*(unsigned char*) (entry + 0x74) = (*(unsigned char*) (entry + 0x74) & 0xb7) | 0x10;
					if (options.mode == 1) {
						*(unsigned char*) (entry + 0x6d) |= 0x10;
					}
					*(int*) (entry + 0x1c) = -1;
					*(int*) (entry + 0x18) = -1;
					*(int*) (entry + 0x14) = -1;
					*(int*) (entry + 0x30) = 0;
					*(int*) (entry + 0x38) = 0;
					*(int*) (entry + 0x34) = 0;
					*(float*) (entry + 0x48) = 1.0f;
					*(float*) (entry + 0x44) = 1.0f;
					*(float*) (entry + 0x40) = 1.0f;
					*(int*) (entry + 0x10) = 0;
					if (object->loop != 0) {
						*(int*) (entry + 0xc) = 0;
					}
					else {
						*(int*) (entry + 0xc) = object->first_frame;
					}
					if (*(unsigned char*) (entry + 0x6d) & 2) {
						*(int*) entry = object->frame_count - 1;
						*(int*) (entry + 8) = *(int*) (object->frame_data + *(int*) entry * 0xc0 + 4) - 1;
						*(int*) (entry + 4) = d3_StepAnimFrame(
							*(D3_ANIMATION_OPTIONS*) (entry + 0x6c),
							*(int*) entry,
							object->first_frame,
							object->last_frame,
							object->frame_count
						);
					}
					else {
						*(int*) (entry + 8) = 0;
						*(int*) entry = 0;
						*(int*) (entry + 4) = 1;
					}
					d3_BindAnimTrackNodes(base);
					d3_UpdateObjectAnimPose((int) base);
					d3_SceneRenderLock--;
					return entry;
				}
			}
		}
	}
	return 0;
}
#endif

/* --- d3_RemoveObjectAnimation.c --- */

/* SIZE 0x7c */
typedef struct D3C_18_Slot {
	char* name;
	int a;
	int b;
	unsigned char bit0 : 1;
	unsigned char active : 1;
	int rest[27];
} D3C_18_Slot;

void d3_UpdateObjectAnimPose(int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00435740 */
/* ADDRESS: GOLDDE 0x00435740 */
void d3_RemoveObjectAnimation(char* o, char* name)
{
	int h;
	D3C_18_Slot* slots;
	int i;

	if (o == 0) {
		return;
	}
	h = *(int*) (o + 0x18);
	slots = (D3C_18_Slot*) (o + 0x84);
	for (i = 0; i < 3; i++) {
		if (slots[i].name != 0 && strcmp(name, slots[i].name) == 0) {
			slots[i].active = 0;
			d3_ReleaseAnim(slots[i].name, 0);
			slots[i].name = 0;
		}
	}
	for (i = 0; i < 3; i++) {
		if (slots[i].name != 0) {
			break;
		}
	}
	if (i == 3) {
		o[0x194] = 0;
	}
	d3_BindAnimTrackNodes((char*) h);
	d3_UpdateObjectAnimPose(h);
}

#else
/* ADDRESS: GOLDDETL 0x0042eac0 */
void d3_RemoveObjectAnimation(char* o, char* name)
{
	int h;
	D3C_18_Slot* slots;
	int i;

	if (o == 0) {
		return;
	}
	h = *(int*) (o + 0x320);
	slots = (D3C_18_Slot*) (o + 0x390);
	for (i = 0; i < 3; i++) {
		if (slots[i].name != 0 && strcmp(name, slots[i].name) == 0) {
			slots[i].active = 0;
			d3_ReleaseAnim(slots[i].name, 0);
			slots[i].name = 0;
		}
	}
	for (i = 0; i < 3; i++) {
		if (slots[i].name != 0) {
			break;
		}
	}
	if (i == 3) {
		o[0x4a0] = 0;
	}
	d3_BindAnimTrackNodes((char*) h);
	d3_UpdateObjectAnimPose(h);
}

#endif

/* --- d3_DeactivateObjectAnimation.c --- */

#define D3_ANIMATION_SLOT_COUNT 3

typedef struct Ent7c {
	int f0;
	int f4;
	char pad8[0x5c];
	char* name;
	int f68;
	int f6c;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	char pad71[0xb];
} Ent7c;
/* SIZE 0x7c */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00435810 */
/* ADDRESS: GOLDDE 0x00435810 */
void d3_DeactivateObjectAnimation(char* sceneObject, char* animationName)
{
	char* animationSlot;
	char* slotName;
	int slotIndex;

	if (sceneObject == 0) {
		return;
	}
	animationSlot = sceneObject + 0x90;
	for (slotIndex = D3_ANIMATION_SLOT_COUNT; slotIndex != 0; slotIndex--, animationSlot += 0x7c) {
		slotName = *(char**) (animationSlot - 0xc);
		if (slotName != 0 && strcmp(animationName, slotName) == 0) {
			*animationSlot &= 0xfd;
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x004355d0 */
/* ADDRESS: GOLDDETL 0x0042eb90 */
void d3_DeactivateObjectAnimation(char* sceneObject, const char* animationName)
{
	int slotIndex;
	Ent7c* animationSlot;

	if (sceneObject != 0) {
		animationSlot = (Ent7c*) (sceneObject + 0x32c);
		for (slotIndex = D3_ANIMATION_SLOT_COUNT; slotIndex != 0; slotIndex--) {
			if (animationSlot->name != 0 && strcmp(animationName, animationSlot->name) == 0) {
				animationSlot->b1 = 0;
			}
			animationSlot++;
		}
	}
}
#endif

/* --- d3_SetObjectAnimationActive.c --- */

/* SIZE 0x7c */
typedef struct D3C_20_Slot {
	char* name;
	int a;
	int b;
	unsigned char bit0 : 1;
	unsigned char active : 1;
	int rest[27];
} D3C_20_Slot;

#if defined(REBREW_GOLD)
extern volatile int gm_GameTicks;

/* ADDRESS: GOLD 0x00435870 */
/* ADDRESS: GOLDDE 0x00435870 */
void d3_SetObjectAnimationActive(char* obj, char* name, unsigned char bit)
{
	char* rec;
	char* clock_base;
	int n;

	if (obj == 0) {
		return;
	}
	clock_base = *(char**) (obj + 0x18);
	*(int*) (clock_base + 0x40) = gm_GameTicks;
	rec = obj + 0x90;
	n = 3;
	do {
		if (*(char**) (rec - 0xc) != 0 && strcmp(name, *(char**) (rec - 0xc)) == 0) {
			*rec = ((*rec & ~2) | ((bit & 1) << 1));
		}
		rec += 0x7c;
		n--;
	} while (n != 0);
}
#else
extern volatile int gm_GameTicks;

/* ADDRESS: GOLDTL 0x00435630 */
/* ADDRESS: GOLDDETL 0x0042ebf0 */
void d3_SetObjectAnimationActive(char* obj, char* name, unsigned char bit)
{
	D3C_20_Slot* slots;
	int i;
	char* clock_base;

	if (obj == 0) {
		return;
	}
	clock_base = *(char**) (obj + 0x320);
	*(int*) (clock_base + 0x40) = gm_GameTicks;
	slots = (D3C_20_Slot*) (obj + 0x390);
	for (i = 0; i < 3; i++) {
		if (slots[i].name != 0 && strcmp(name, slots[i].name) == 0) {
			slots[i].active = bit;
		}
	}
}
#endif

/* --- d3_SelectBaseMorphSlot.c --- */
extern float flt_0_0;

/* ADDRESS: GOLDTL 0x004356c0 */
/* ADDRESS: GOLDDETL 0x0042ec80 */
/* ADDRESS: GOLDDE 0x00435900 */
char* d3_SelectBaseMorphSlot(char* a)
{
	float best;
	char* res;
	char* e;
	int i;

	best = flt_0_0;
	res = 0;
#ifdef REBREW_GOLD
	if (a[0x194] != 0) {
		e = a + 0x154;
#else
	if (a[0x4a0] != 0) {
		e = a + 0x460;
#endif
		for (i = 3; i != 0; i--) {
			if (*(int*) (e + 0x28) != 0 && *(float*) e > best) {
				best = *(float*) e;
				res = e - 0x40;
			}
			e -= 0x7c;
		}
	}
	return res;
}

/* --- d3_StartAnimWeightBlend.c --- */

void d3_StartAnimWeightBlend(char* o, float a, float b, unsigned int t0, unsigned int t1)
{
	unsigned int now = (*(unsigned int*) &gm_GameTicks);
	float f;

	if (o == 0 || *(int*) (o + 0x68) == 0 || t0 > t1) {
		return;
	}
	*(float*) (o + 0x44) = a;
	*(float*) (o + 0x48) = b;
	*(unsigned int*) (o + 0x34) = t0;
	*(unsigned int*) (o + 0x38) = t1;
	if (now < t1) {
		if (now < t0) {
			f = 0.0f;
		}
		else {
			f = (float) (now - t0) / (t1 - t0);
		}
		*(float*) (o + 0x40) = (b - a) * f + a;
	}
	else {
		*(float*) (o + 0x40) = b;
	}
}

/* --- d3_BlendMeshVertices.c --- */
/* Blend visible morph layers (3 layers x cur/next byte pos/normal frames) into vertex buffer;
 * d3_SelectBaseMorphSlot provides slot 0 and output normals; vertices duplicate per UV pair.
 * Keep d3_CalcMorphFrameWeights above caller so MSVC6 knows layer fields survive the call. */

/* SIZE 0xc0 */
typedef struct MORPH_FRAME {
	char unbekannt_00[4];
	int length;      /* 0x04 */
	float offset[3]; /* 0x08 */
	float scale[3];  /* 0x14 */
	char unbekannt_20[0x18];
	float radius; /* 0x38 */
	char unbekannt_3c[0x78];
	unsigned char* positions; /* 0xb4 */
	unsigned char* normals;   /* 0xb8 */
	char unbekannt_bc[4];
} MORPH_FRAME;

typedef struct MORPH_ANIM {
	char unbekannt_000[0x148];
	int count; /* 0x148 */
	char unbekannt_14c[0x10];
	MORPH_FRAME* frames; /* 0x15c */
} MORPH_ANIM;

/* SIZE 0x7c */
typedef struct MORPH_LAYER {
	int frame;      /* 0x00 */
	int next_frame; /* 0x04 */
	int time;       /* 0x08 */
	char unbekannt_0c[0x34];
	float weight; /* 0x40 */
	char unbekannt_44[0x20];
	float time_rest;  /* 0x64 */
	MORPH_ANIM* anim; /* 0x68 */
	char unbekannt_6c;
	unsigned char flags; /* 0x6d */
	char unbekannt_6e[0xe];
} MORPH_LAYER;

/* SIZE 0x20 */
typedef struct MORPH_VERTEX {
	float x;
	float y;
	float z;
	float nx;
	float ny;
	float nz;
	int u;
	int v;
} MORPH_VERTEX;

typedef struct MORPH_POINT {
	float x;
	float y;
	float z;
} MORPH_POINT;

#define OBJ_POINT_COUNT(o) (*(int*) ((char*) (o) + 0x310))
#define OBJ_MESH(o) (*(D3_MESH**) ((char*) (o) + 0x318))
#define OBJ_LAYERS(o) ((MORPH_LAYER*) ((char*) (o) + 0x328))

/* Scale vector v by f into o. */
#define SCALE_VEC(o, v, f) ((o)[0] = (v)[0] * (f), (o)[1] = (v)[1] * (f), (o)[2] = (v)[2] * (f))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#if !defined(REBREW_GOLD)
char* d3_SelectBaseMorphSlot(char* a);
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004357b0 */
/* ADDRESS: GOLDDETL 0x0042ecd0 */
void d3_CalcMorphFrameWeights(MORPH_LAYER* layer, float* next_weight, float* weight)
{
	MORPH_ANIM* an;
	float step;
	float f;
	float a;
	float c;

	an = layer->anim;
	if (layer->flags & 2) {
		step = 1.0f / an->frames[layer->next_frame].length;
		f = layer->time * step;
		if (layer->flags & 4) {
			if (an->count <= 2) {
				if (layer->next_frame <= 0) {
					f = 1.0f - ((float) cos(f * 3.1415927f) + 1.0f) * 0.5f;
				}
				else if (layer->frame >= an->count - 1) {
					f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
				}
			}
			else {
				if (layer->next_frame <= 0) {
					f = 1.0f - (float) cos(f * 1.5707964f);
				}
				else if (layer->frame >= an->count - 1) {
					f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
				}
			}
		}
		c = f - step * layer->time_rest;
		a = 1.0f - c;
	}
	else {
		step = 1.0f / an->frames[layer->frame].length;
		f = layer->time * step;
		if (layer->flags & 4) {
			if (an->count <= 2 && layer->frame + 1 >= an->count - 1) {
				f = 1.0f - ((float) cos(f * 3.1415927f) + 1.0f) * 0.5f;
			}
			else if (layer->next_frame >= an->count - 1) {
				f = 1.0f - ((float) cos((f + 1.0f) * 1.5707964f) + 1.0f);
			}
			else if (layer->frame <= 0) {
				f = 1.0f - (float) cos(f * 1.5707964f);
			}
		}
		a = f + step * layer->time_rest;
		c = 1.0f - a;
	}
	*next_weight = a;
	*weight = c;
}
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00435910 */
/* ADDRESS: GOLDDETL 0x0042ee30 */
void d3_BlendMeshVertices(int object, int* copies, MORPH_VERTEX* vertex, float* radius)
{
	float offset[3][2][3];
	float scale[3][2][3];
	unsigned char* normal[3][2];
	float weight[3][2];
	unsigned char* position[3][2];
	MORPH_LAYER* base;
	MORPH_LAYER* layer;
	D3_MESH* mesh;
	int* uv;
	int count;
	int i;

	base = (MORPH_LAYER*) d3_SelectBaseMorphSlot((char*) object);
	mesh = OBJ_MESH(object);
	uv = (int*) mesh->vertexIdPairs;
	count = 1;
	/*
	 * The binary shows that the layer is read both through the object and through
	 * the pointer. Which field takes which path is inferred: several mixtures give
	 * the same bytes.
	 */
	for (i = 0; i < 3; i++) {
		layer = &OBJ_LAYERS(object)[i];
		if (OBJ_LAYERS(object)[i].anim != 0 && OBJ_LAYERS(object)[i].weight != 0.0f) {
			int index;
			MORPH_ANIM* anim;
			int n;

			index = base == layer ? 0 : count;
			anim = OBJ_LAYERS(object)[i].anim;
			n = OBJ_LAYERS(object)[i].frame;
			SCALE_VEC(scale[index][0], anim->frames[n].scale, OBJ_LAYERS(object)[i].weight);
			SCALE_VEC(offset[index][0], anim->frames[n].offset, OBJ_LAYERS(object)[i].weight);
			SCALE_VEC(scale[index][1], anim->frames[layer->next_frame].scale, layer->weight);
			SCALE_VEC(offset[index][1], anim->frames[layer->next_frame].offset, layer->weight);
			d3_CalcMorphFrameWeights(layer, &weight[index][1], &weight[index][0]);
			SCALE_VEC(scale[index][0], scale[index][0], weight[index][0]);
			SCALE_VEC(offset[index][0], offset[index][0], weight[index][0]);
			SCALE_VEC(scale[index][1], scale[index][1], weight[index][1]);
			SCALE_VEC(offset[index][1], offset[index][1], weight[index][1]);
			position[index][0] = anim->frames[n].positions;
			position[index][1] = anim->frames[layer->next_frame].positions;
			normal[index][0] = anim->frames[n].normals;
			normal[index][1] = anim->frames[layer->next_frame].normals;
			if (radius != 0) {
				*radius = MAX(*radius, MAX(anim->frames[n].radius, anim->frames[layer->next_frame].radius));
			}
			if (index > 0) {
				count++;
			}
		}
	}

	switch (count) {
	case 1:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			MORPH_VERTEX* first;
			int k;

			first = vertex;
			vertex->x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
						offset[0][0][0] + scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][1][0];
			vertex->y = ((MORPH_POINT*) mesh->vertexPositions)[i].y +
						scale[0][0][1] * (float) position[0][0][i * 3 + 1] + offset[0][0][1] +
						scale[0][1][1] * (float) position[0][1][i * 3 + 1] + offset[0][1][1];
			vertex->z = ((MORPH_POINT*) mesh->vertexPositions)[i].z +
						scale[0][0][2] * (float) position[0][0][i * 3 + 2] + offset[0][0][2] +
						scale[0][1][2] * (float) position[0][1][i * 3 + 2] + offset[0][1][2];
			vertex->nx = ((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1];
			vertex->nx *= 0.007843138f;
			vertex->ny = ((float) normal[0][0][i * 3 + 1] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 1] - 128.0f) * weight[0][1];
			vertex->ny *= 0.007843138f;
			vertex->nz = ((float) normal[0][0][i * 3 + 2] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 2] - 128.0f) * weight[0][1];
			vertex->nz *= 0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = first->x;
				vertex->y = first->y;
				vertex->z = first->z;
				vertex->nx = first->nx;
				vertex->ny = first->ny;
				vertex->nz = first->nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	case 2:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			MORPH_VERTEX* first;
			int k;

			first = vertex;
			vertex->x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
						offset[0][0][0] + scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][1][0] +
						scale[1][0][0] * (float) position[1][0][i * 3] + offset[1][0][0] +
						scale[1][1][0] * (float) position[1][1][i * 3] + offset[1][1][0];
			vertex->y = ((MORPH_POINT*) mesh->vertexPositions)[i].y +
						scale[0][0][1] * (float) position[0][0][i * 3 + 1] + offset[0][0][1] +
						scale[0][1][1] * (float) position[0][1][i * 3 + 1] + offset[0][1][1] +
						scale[1][0][1] * (float) position[1][0][i * 3 + 1] + offset[1][0][1] +
						scale[1][1][1] * (float) position[1][1][i * 3 + 1] + offset[1][1][1];
			vertex->z = ((MORPH_POINT*) mesh->vertexPositions)[i].z +
						scale[0][0][2] * (float) position[0][0][i * 3 + 2] + offset[0][0][2] +
						scale[0][1][2] * (float) position[0][1][i * 3 + 2] + offset[0][1][2] +
						scale[1][0][2] * (float) position[1][0][i * 3 + 2] + offset[1][0][2] +
						scale[1][1][2] * (float) position[1][1][i * 3 + 2] + offset[1][1][2];
			vertex->nx = ((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1];
			vertex->nx *= 0.007843138f;
			vertex->ny = ((float) normal[0][0][i * 3 + 1] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 1] - 128.0f) * weight[0][1];
			vertex->ny *= 0.007843138f;
			vertex->nz = ((float) normal[0][0][i * 3 + 2] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 2] - 128.0f) * weight[0][1];
			vertex->nz *= 0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = first->x;
				vertex->y = first->y;
				vertex->z = first->z;
				vertex->nx = first->nx;
				vertex->ny = first->ny;
				vertex->nz = first->nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	case 3:
		for (i = 0; i < OBJ_POINT_COUNT(object); i++) {
			MORPH_VERTEX* first;
			int k;

			first = vertex;
			vertex->x = ((MORPH_POINT*) mesh->vertexPositions)[i].x + scale[0][0][0] * (float) position[0][0][i * 3] +
						offset[0][0][0] + scale[0][1][0] * (float) position[0][1][i * 3] + offset[0][1][0] +
						scale[1][0][0] * (float) position[1][0][i * 3] + offset[1][0][0] +
						scale[1][1][0] * (float) position[1][1][i * 3] + offset[1][1][0] +
						scale[2][0][0] * (float) position[2][0][i * 3] + offset[2][0][0] +
						scale[2][1][0] * (float) position[2][1][i * 3] + offset[2][1][0];
			vertex->y = ((MORPH_POINT*) mesh->vertexPositions)[i].y +
						scale[0][0][1] * (float) position[0][0][i * 3 + 1] + offset[0][0][1] +
						scale[0][1][1] * (float) position[0][1][i * 3 + 1] + offset[0][1][1] +
						scale[1][0][1] * (float) position[1][0][i * 3 + 1] + offset[1][0][1] +
						scale[1][1][1] * (float) position[1][1][i * 3 + 1] + offset[1][1][1] +
						scale[2][0][1] * (float) position[2][0][i * 3 + 1] + offset[2][0][1] +
						scale[2][1][1] * (float) position[2][1][i * 3 + 1] + offset[2][1][1];
			vertex->z = ((MORPH_POINT*) mesh->vertexPositions)[i].z +
						scale[0][0][2] * (float) position[0][0][i * 3 + 2] + offset[0][0][2] +
						scale[0][1][2] * (float) position[0][1][i * 3 + 2] + offset[0][1][2] +
						scale[1][0][2] * (float) position[1][0][i * 3 + 2] + offset[1][0][2] +
						scale[1][1][2] * (float) position[1][1][i * 3 + 2] + offset[1][1][2] +
						scale[2][0][2] * (float) position[2][0][i * 3 + 2] + offset[2][0][2] +
						scale[2][1][2] * (float) position[2][1][i * 3 + 2] + offset[2][1][2];
			vertex->nx = ((float) normal[0][0][i * 3] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3] - 128.0f) * weight[0][1];
			vertex->nx *= 0.007843138f;
			vertex->ny = ((float) normal[0][0][i * 3 + 1] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 1] - 128.0f) * weight[0][1];
			vertex->ny *= 0.007843138f;
			vertex->nz = ((float) normal[0][0][i * 3 + 2] - 128.0f) * weight[0][0] +
						 ((float) normal[0][1][i * 3 + 2] - 128.0f) * weight[0][1];
			vertex->nz *= 0.007843138f;
			if (copies[i] > 0) {
				vertex->u = uv[0];
				vertex->v = uv[1];
				uv += 2;
			}
			vertex++;
			for (k = 1; k < copies[i]; k++) {
				vertex->x = first->x;
				vertex->y = first->y;
				vertex->z = first->z;
				vertex->nx = first->nx;
				vertex->ny = first->ny;
				vertex->nz = first->nz;
				vertex->u = uv[0];
				vertex->v = uv[1];
				vertex++;
				uv += 2;
			}
		}
		break;
	}
}
#endif

/* --- d3_GetObjectMesh.c --- */
#if !defined(REBREW_GOLD)

typedef struct D3_MESH_VERTEX_INTERFACE D3_MESH_VERTEX_INTERFACE;

typedef struct {
	void* methods[14];
	long(__stdcall* LockVertexBuffer)(D3_MESH_VERTEX_INTERFACE* mesh, int flags, void** data); /* 0x38 */
	long(__stdcall* UnlockVertexBuffer)(D3_MESH_VERTEX_INTERFACE* mesh);                       /* 0x3c */
} D3_MESH_VERTEX_METHODS;

struct D3_MESH_VERTEX_INTERFACE {
	D3_MESH_VERTEX_METHODS* methods;
};

#define OBJECT_MESH(object) (*(D3_MESH**) ((object) + 0x318))

D3_MESH_INTERFACE* d3_CreateObjectMesh(char* e);
/* forward decl removed: d3_BlendMeshVertices defined above */

/* Returns the mesh to draw: the blended copy when the object is morphed, else the original. */
/* ADDRESS: GOLDTL 0x00436930 */
/* ADDRESS: GOLDDETL 0x0042fe50 */
void* d3_GetObjectMesh(char* sceneObject, int* out)
{
	D3_MESH* mesh;
	D3_MESH_VERTEX_INTERFACE* result;
	int vertices;

	result = 0;
	if (out != 0) {
		*out = 0;
	}
	if (sceneObject == 0) {
		goto done;
	}
	mesh = OBJECT_MESH(sceneObject);
	if (mesh == 0) {
		goto done;
	}
	if (sceneObject[0x4a0] != 0) {
		if (mesh->originalMesh != 0 && (mesh->flags & 2) != 0 && mesh->blendedMesh == 0) {
			OBJECT_MESH(sceneObject)->blendedMesh = (char*) d3_CreateObjectMesh((char*) mesh);
		}
		if (sceneObject[0x4a0] != 0) {
			if (OBJECT_MESH(sceneObject)->blendedMesh != 0) {
				mesh = OBJECT_MESH(sceneObject);
				result = (D3_MESH_VERTEX_INTERFACE*) mesh->blendedMesh;
				if (result->methods->LockVertexBuffer(result, 0x2000, (void**) &vertices) >= 0) {
					d3_BlendMeshVertices(
						(int) sceneObject,
						(int*) mesh->cellVertexCounts,
						(MORPH_VERTEX*) vertices,
						(float*) out
					);
					result->methods->UnlockVertexBuffer(result);
				}
				goto done;
			}
		}
	}
	result = (D3_MESH_VERTEX_INTERFACE*) OBJECT_MESH(sceneObject)->originalMesh;
done:
	return result;
}
#endif

/* ADDRESS: GOLD 0x00435950 */
/* ADDRESS: GOLDTL 0x00436a00 */
/* ADDRESS: GOLDDETL 0x0042ff20 */
/* ADDRESS: GOLDDE 0x00435950 */
void d3_SetAnimFrame(int object, char* animState, int index)
{
	char* owner;
	int count;

	if (animState != 0 && (owner = *(char**) (animState + 0x68)) != 0) {
		count = *(int*) (owner + 0x154);
		if (index >= count) {
			index = count - 1;
		}
		if (index < 0) {
			index = count - 1;
		}
		if (index + 1 >= count) {
			*(int*) (animState + 8) = *(int*) (*(char**) (owner + 0x15c) + index * 0xc0 + 4) - 1;
		}
		else {
			*(int*) (animState + 8) = 0;
		}
		*(int*) animState = index;
		*(int*) (animState + 4) = d3_StepAnimFrame(
			*(D3_ANIMATION_OPTIONS*) (animState + 0x6c),
			index,
			*(int*) (owner + 0x150),
			*(int*) (owner + 0x154),
			*(int*) (owner + 0x148)
		);
		d3_InvalidateSubTreeFlags(object, 1);
	}
}

/* --- d3_d3d.c --- */

#if defined(REBREW_GOLD)
#define OPTION_STATE(state, value, line, expression)                                                                   \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_OPTION_STATE) (*(void***) d3d_Device)[22])(d3d_Device, (state), (value));               \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)
#define OPTION_STAGE(state, value, line, expression)                                                                   \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_OPTION_STAGE) (*(void***) d3d_Device)[40])(d3d_Device, 0, (state), (value));            \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)
#define SET_BLEND_STATE(state, value, line, expression)                                                                \
	do {                                                                                                               \
		d3d_LastResult = ((D3D_BLEND_METHOD) (*(void***) d3d_Device)[22])(d3d_Device, (state), (value));               \
		if (d3d_LastResult != 0)                                                                                       \
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", (line), (char*) (expression));                      \
	} while (0)
#define TEX_VTBL(t) (*(int**) (t))
#endif

#if defined(REBREW_GOLD)
/* Same 16-byte GUID view as d3_ParseGuid.c. */
typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;

typedef struct Vec4Words {
	int a;
	int b;
	int c;
	int d;
} Vec4Words;

typedef int(__stdcall* ObjFn)(void*, int, Vec4Words*, int, int, float, int);

typedef int(__stdcall* D3D_OPTION_STATE)(void*, unsigned int, unsigned int);

typedef int(__stdcall* D3D_OPTION_STAGE)(void*, unsigned int, unsigned int, unsigned int);

/* D3DVIEWPORT2 (DirectX 6), SIZE 0x2c. */
typedef struct D3D_VIEWPORT2 {
	unsigned int size;
	unsigned int x;
	unsigned int y;
	unsigned int width;
	unsigned int height;
	float clipX;
	float clipY;
	float clipWidth;
	float clipHeight;
	float minZ;
	float maxZ;
} D3D_VIEWPORT2;

typedef int(__stdcall* D3D_SET_VIEWPORT2)(void*, D3D_VIEWPORT2*);

typedef int(__stdcall* D3D_SET_TRANSFORM)(void*, int, float (*)[4]);

typedef int(__stdcall* D3D_BEGIN_METHOD)(void*);

typedef int(__stdcall* D3D_STATE_METHOD)(void*, int, int);

typedef int(__stdcall* D3D_BLEND_METHOD)(void*, unsigned int, unsigned int);

#endif

#if !defined(REBREW_GOLD)
struct D3D_DEV_CTX;

struct D3D_DEV_CTX_VTBL {
	char pad0[0x94];
	long(__stdcall* SetTransform)(struct D3D_DEV_CTX*, int, const float*);
	char pad98[0xa0 - 0x98];
	long(__stdcall* SetViewport)(struct D3D_DEV_CTX*, const void*);
};

struct D3D_DEV_CTX {
	struct D3D_DEV_CTX_VTBL* vtbl;
};

struct D3D_VIEWPORT8 {
	unsigned long x;
	unsigned long y;
	unsigned long width;
	unsigned long height;
	float min_z;
	float max_z;
};

typedef int(__stdcall* Fn3)(void* self, int a, int b);

/* SIZE 0xc */
struct D3DTexture8ComVtbl {
	long(__stdcall* QueryInterface)(struct D3DTexture8Com*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct D3DTexture8Com*);
	unsigned long(__stdcall* Release)(struct D3DTexture8Com*);
};

/* SIZE 0x4 */
struct D3DTexture8Com {
	struct D3DTexture8ComVtbl* vtbl;
};

typedef int(__stdcall* D3_TEXTURE_RELEASE_FN)(void* self);

typedef long(__stdcall* D3_SCENE_METHOD_FN)(D3D_DEVICE_VIEW*);

typedef long(__stdcall* D3_TEXTURE_SET_FN)(D3D_DEVICE_VIEW*, int, int);

typedef int(__stdcall* Fn1)(void* self);

typedef int(__stdcall* Fn4)(void* self, int a, int b, int c);

#endif

#if defined(REBREW_GOLD)
extern unsigned char dd_BlueBits;
extern unsigned char dd_GreenBits;
extern unsigned char dd_RedBits;
extern int __stdcall dd_EnumDevicesCallback(
	void* guid,
	char* description,
	char* name,
	unsigned char* capsA,
	unsigned char* capsB,
	int depth
);
char d3_ParseGuid(const char*, Guid*);
int io_ReadRegistryString(HKEY, const char*, char*);
#endif

#if !defined(REBREW_GOLD)
float* __stdcall D3DXMatrixPerspectiveFovLH(float*, float, float, float, float);
void __stdcall D3DXFilterTexture(void*, int, int, int);
extern unsigned long d3_LastReleaseRefCount;
int vfs_ReadData(char* buf, int size, int count, char* stream);
long __stdcall D3DXCreateTextureFromFileInMemoryEx(
	void*,
	void*,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned int,
	unsigned long,
	int,
	int,
	unsigned long,
	unsigned long,
	unsigned long,
	void*,
	void*,
	struct D3DTexture8Com**
);
long __stdcall D3DXCreateTexture(
	void* device,
	int width,
	int height,
	int mip_levels,
	int usage,
	int format,
	int pool,
	void** texture_out
);
void io_WriteRegistryDword(int, const char*, int);
int io_ReadRegistryString(int h, const char* name, char* out);
D3_DISPLAY_CONFIG d3_RenderQualityFlags;
#endif

/* Flag bits, fill mode and, in Gold, the largest mip filter (D3D_RENDER_OPTIONS). */
#ifdef REBREW_GOLD
int d3_DefaultRenderStateFlags[3] = {350, 3, 2};
#else
int d3_DefaultRenderStateFlags[2] = {7, 3};
#endif

/* The smallest edge of a mip level; the Transform and Lighting version no longer uses it. */
/* ADDRESS: GOLD 0x005f942c */
unsigned int d3d_MinMipSize = 4;

#if defined(REBREW_GOLD)
/* Viewport last sent to the device. */
float d3d_ViewportWidth = -1.0f;
float d3d_ViewportHeight = -1.0f;
float d3d_ViewportX = -1.0f;
float d3d_ViewportY = -1.0f;
float d3d_ViewportNearClip = -1.0f;
float d3d_ViewportFarClip = -1.0f;
/* Set while a scene writes depth; blending then turns depth writes off. */
unsigned char d3d_BlendDisablesZWrite = 1;
#endif

#if !defined(REBREW_GOLD)
/* Viewport and projection last sent to the device. */
float d3_CachedViewportWidth = -1.0f;
float d3_CachedViewportHeight = -1.0f;
float d3_CachedViewportX = -1.0f;
float d3_CachedViewportY = -1.0f;
float d3_CachedProjZNear = -1.0f;
float d3_CachedProjZFar = -1.0f;
float d3_CachedProjFov = -1.0f;
float d3_CachedProjAspect = -1.0f;
char d3_LightingEnabled = 1;
#endif
const D3_TRIANGLE_NEIGHBORS d3_TriangleVertexNeighbors[3] = {{1, 2}, {2, 0}, {0, 1}};

#if defined(REBREW_GOLD)
void* d3d_VertexBuffer = 0;
void* d3d_D3D = 0;
void* d3d_Device = 0;
void* d3d_Viewport = 0;
void* d3d_ZBuffer = 0;
#endif
/* No function of any client names these 8 bytes; type, number and names are unknown. */
int d3d_Unused1 = 0;
int d3d_Unused2 = 0;
unsigned char d3_TextureMipSkip = 0;
unsigned char d3_WBufferEnabled = 0;

#if defined(REBREW_GOLD)
/* Render state last sent to the device. */
unsigned char d3d_balpha = 0;
unsigned char d3d_AdditiveBlend = 0;
unsigned char d3d_ColorKeyMode = 0;
unsigned char d3d_ColorKeyEnabled = 0;
unsigned char d3d_AlternateBlend = 0;
unsigned char d3d_OptionsCached = 0;
unsigned char d3d_HasMultitexture = 0;
#endif

#if !defined(REBREW_GOLD)
/* Render state last sent to the device. */
char d3_RenderAmbientOnly = 0;
unsigned char d3_AdditiveBlendActive = 0;
unsigned char d3_AlphaTestActive = 0;
unsigned char d3_ScenePassFogActive = 0;
unsigned char d3_CullDisabled = 0;
unsigned char d3_SphereEnvMapActive = 0;
char d3_ReflectionPassActive = 0;
unsigned char d3_AnisotropicFilterEnabled = 0;
#endif

#if defined(REBREW_GOLD)
int d3d_ZBufferMemoryCaps;
D3D_TEX_FORMATS d3d_UsedZBufferFormat;
D3D_RENDER_OPTIONS d3d_AppliedOptions;
DD_DEVICE d3d_UsedCard;
D3D_TEX_FORMATS d3d_UsedTexFormat;
D3D_TL_VERTEX d3d_PrecacheBuffer[3];
#endif

#if !defined(REBREW_GOLD)
float d3_CachedMaterialAlpha;
int d3_CachedMaterialColor;
char d3_D3DViewport[sizeof(struct D3D_VIEWPORT8)];
float d3_ProjectionMatrix[16];
char d3_CachedMaterialFlags;
#endif

#if defined(REBREW_GOLD)
/* Inferred inline helpers of d3d_SelectTexturePixelFormat. */
__inline static int d3d_BitsDistance(unsigned int bits, unsigned int wanted)
{
	int difference = bits - wanted;

	return abs(difference);
}

__inline static unsigned int d3d_SumMasks(unsigned int red, unsigned int green, unsigned int blue)
{
	return red + green + blue;
}

__inline static void d3d_CountMaskBits(unsigned int mask, unsigned char* count)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (mask & 1) {
			(*count)++;
		}
		mask >>= 1;
	}
}

/* Inferred name: native Direct3D pixel-format enumeration callback (RET 8). */
/* ADDRESS: GOLD 0x004359f0 */
/* ADDRESS: GOLDDE 0x004359f0 */
int __stdcall d3d_SelectTexturePixelFormat(D3D_PIXEL_FORMAT* format, D3D_TEX_FORMATS* selection)
{
	unsigned int bits = format->bits;
	unsigned char redBits = 0;
	unsigned char greenBits = 0;
	unsigned char blueBits = 0;

	if (!selection->fourcc_found && (format->flags & 4) && selection->fourcc != 0 &&
		format->fourcc == selection->fourcc) {
		selection->fourcc_found = 1;
		selection->bits = format->bits;
		{
			int bytes = sizeof *format;
			char* dst = (char*) &selection->format;

#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = bytes;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, format      ; esi = source
				mov ebx, bytes       ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
	}
	if ((format->flags & 3) || bits < 8) {
		return 1;
	}
	if (bits == 8 && !(format->flags & 0x20)) {
		return 1;
	}
	if (bits > 8 && !(format->flags & 0x40)) {
		return 1;
	}
	if (!selection->fourcc_found &&
		(selection->format.bits == 0 ||
		 (bits >= selection->bits &&
		  d3d_BitsDistance(bits, selection->bits) < d3d_BitsDistance(selection->format.bits, selection->bits)) ||
		 (bits == selection->format.bits &&
		  d3d_SumMasks(format->red_mask, format->green_mask, format->blue_mask) >
			  d3d_SumMasks(selection->format.red_mask, selection->format.green_mask, selection->format.blue_mask)))) {
		{
			int bytes = sizeof *format;
			char* dst = (char*) &selection->format;

#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = bytes;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, format      ; esi = source
				mov ebx, bytes       ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
	}
	d3d_CountMaskBits(format->red_mask, &redBits);
	d3d_CountMaskBits(format->green_mask, &greenBits);
	d3d_CountMaskBits(format->blue_mask, &blueBits);
	if (selection->alpha_format.bits == 0 ||
		(bits >= selection->alpha_bits && d3d_BitsDistance(bits, selection->alpha_bits) <
											  d3d_BitsDistance(selection->alpha_format.bits, selection->alpha_bits)) ||
		(bits == selection->alpha_format.bits &&
		 d3d_SumMasks(format->red_mask, format->green_mask, format->blue_mask) > d3d_SumMasks(
																					 selection->alpha_format.red_mask,
																					 selection->alpha_format.green_mask,
																					 selection->alpha_format.blue_mask
																				 ) &&
		 !d3d_UsedTexFormat.alpha_matches_screen)) {
		if (redBits == dd_RedBits && greenBits == dd_GreenBits && blueBits == dd_BlueBits) {
			d3d_UsedTexFormat.alpha_matches_screen = 1;
		}
		{
			int bytes = sizeof *format;
			char* dst = (char*) &selection->alpha_format;

#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) (format);
				int copy_len_ = bytes;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, format      ; esi = source
				mov ebx, bytes       ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L3         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L3:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
	}
	return 1;
}

/* Inferred name: enumerates and publishes the selected texture pixel formats. */
/* ADDRESS: GOLD 0x00435c50 */
/* ADDRESS: GOLDDE 0x00435c50 */
void d3d_ChooseTextureFormats(unsigned int bits, unsigned int fourCC, unsigned int secondaryBits)
{
	{
		int bytes = sizeof d3d_UsedTexFormat;

#ifdef NOASM
		{
			char* fill_dst_ = (char*) &d3d_UsedTexFormat;
			int fill_len_ = bytes;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, offset d3d_UsedTexFormat ; edi = destination
			mov ebx, bytes       ; ebx = byte count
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
#endif
	}
	d3d_UsedTexFormat.bits = bits;
	d3d_UsedTexFormat.fourcc = fourCC;
	d3d_UsedTexFormat.alpha_bits = secondaryBits;
	d3d_UsedTexFormat.fourcc_found = 0;
	d3d_UsedTexFormat.alpha_matches_screen = 0;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*))(
		*(void***) d3d_Device
	)[8])(d3d_Device, (void*) d3d_SelectTexturePixelFormat, &d3d_UsedTexFormat);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xc3,
			"d3d_Device->lpVtbl->EnumTextureFormats(d3d_Device, d3d_EnumTextureFormatsCallback, &d3d_UsedTexFormat)"
		);
	}
	if (d3d_UsedTexFormat.fourcc != 0 && !d3d_UsedTexFormat.fourcc_found) {
		d3d_UsedTexFormat.fourcc = 0;
	}
	d3d_UsedTexFormat.bits = d3d_UsedTexFormat.format.bits;
	if (d3d_UsedTexFormat.fourcc == 0x31545844) { /* DXT1 */
		d3d_UsedTexFormat.bits = 4;
	}
	d3d_UsedTexFormat.alpha_bits = d3d_UsedTexFormat.alpha_format.bits;
	d3d_UsedTexFormat.same_format = d3d_UsedTexFormat.format.bits == d3d_UsedTexFormat.alpha_format.bits &&
									d3d_UsedTexFormat.format.red_mask == d3d_UsedTexFormat.alpha_format.red_mask &&
									d3d_UsedTexFormat.format.green_mask == d3d_UsedTexFormat.alpha_format.green_mask &&
									d3d_UsedTexFormat.format.blue_mask == d3d_UsedTexFormat.alpha_format.blue_mask;
}

/* Inferred name: selects an enumerated Direct3D device and publishes its caps. */
/* ADDRESS: GOLD 0x00435d70 */
/* ADDRESS: GOLDDE 0x00435d70 */
char d3d_SelectRenderDevice(int bits, HWND owner, int dialogOption)
{
	void* object;
	int selected;
	int i;
	int key;
	char needPrompt;
	char prompted;
	char buffer[256];
	Guid guid;

	object = dd_DD;
	if (object == 0) {
		return 0;
	}
	d3d_LastResult =
		((int(__stdcall*)(void*, const void*, void**))(*(void***) object)[0])(object, &IID_IDirect3D3, &d3d_D3D);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xe4,
			"dd_DD->lpVtbl->QueryInterface(dd_DD, &IID_IDirect3D3, &d3d_D3D)"
		);
	}
	if (d3d_LastResult != 0) {
		return 0;
	}
	object = d3d_D3D;
	dd_DeviceCount = 0;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*))(
		*(void***) object
	)[3])(object, (void*) dd_EnumDevicesCallback, (void*) bits);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0xe9,
			"d3d_D3D->lpVtbl->EnumDevices(d3d_D3D, d3d_EnumDeviceCallback, (void *)bitplanes)"
		);
	}
	if (d3d_LastResult != 0 || dd_DeviceCount == 0) {
		return 0;
	}
	for (selected = 0; selected < dd_DeviceCount; ++selected) {
		if (!dd_Devices[selected].info.software) {
			break;
		}
	}
	if (selected >= dd_DeviceCount) {
		selected = 0;
	}
	if (dd_DeviceCount > 1) {
		needPrompt = 1;
		prompted = 0;
		for (;;) {
			if (prompted) {
				needPrompt = 0;
			}
			key = io_OpenRegistryKey("dd_vesa", 1);
			if (key != -1) {
				if (io_ReadRegistryString((HKEY) key, "d3d_Guid", buffer) && d3_ParseGuid(buffer, &guid)) {
					for (i = 0; i < dd_DeviceCount; ++i) {
						if (memcmp(&guid, &dd_Devices[i].guid, 16) == 0) {
							needPrompt = 0;
							selected = i;
						}
					}
				}
				io_CloseRegistryKey(key);
			}
			if (!needPrompt) {
				break;
			}
			dd_ShowDeviceSelectionDialog(bits, dialogOption, owner, 1, (int) d3d_D3D);
			prompted = 1;
		}
	}
	{
		int bytes = sizeof d3d_UsedCard;
		char* src = (char*) &dd_Devices[selected];

#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3d_UsedCard;
			const char* copy_src_ = src;
			int copy_len_ = bytes;

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
		 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
		 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
		 * sequence (docs/handwritten-asm.md). */
		__asm {
			mov edi, offset d3d_UsedCard ; edi = destination
			mov esi, src         ; esi = source
			mov ebx, bytes       ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
	}
	d3d_HasMultitexture = d3d_UsedCard.info.mipfilter > 1;
	d3d_ZBufferMemoryCaps = d3d_UsedCard.info.software ? 0x800 : 0x6000;
	return 1;
}

/* ADDRESS: GOLD 0x00435fb0 */
/* ADDRESS: GOLDDE 0x00435fb0 */
void d3_ClearViewport(void)
{
	int mr[4];
	unsigned char first;
	unsigned char second;
	unsigned int flags;

	first = dd_BackBufferPresented;
	second = dd_BackBufferCleared;
	if (first != 0 && second != 0) {
		return;
	}

	flags = 0;
	if (d3d_ZBuffer != 0 && first == 0) {
		flags = 2;
	}
	if (dd_BackBuffer != 0 && second == 0) {
		flags |= 1;
	}

	if (flags != 0) {
		mr[0] = d3_ViewportRect[0];
		mr[1] = d3_ViewportRect[1];
		mr[2] = d3_ViewportRect[2];
		mr[3] = d3_ViewportRect[3];

		if ((d3d_LastResult = ((int(__stdcall*)(void*, int, int*, int, int, float, int))(
				 *(void***) d3d_Viewport
			 )[20])(d3d_Viewport, 1, mr, flags, d3_FogColor, 1.0f, 0)) != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x145,
				"d3d_Viewport->lpVtbl->Clear2(d3d_Viewport, 1, &mr, fl, d3_fog_color.col, 1.0f, 0)"
			);
		}
	}

	dd_BackBufferCleared = 1;
	dd_BackBufferPresented = 1;
}

/* Inferred name: native depth-format enumeration callback, RET 8. */
/* ADDRESS: GOLD 0x00436070 */
/* ADDRESS: GOLDDE 0x00436070 */
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection)
{
	unsigned int type;
	unsigned int count;
	unsigned int last;
	unsigned char* dst;

	type = format[1];
	last = format[3];
	if (type != 0x400) {
		return 1;
	}

	count = selection[5];
	if (count != 0) {
		type = selection[0];
		if (last < type) {
			return 1;
		}
		count = count - type;
		last = last - type;
		if (last > count) {
			return 1;
		}
	}

	{
		int n;
		n = 32;
		dst = (unsigned char*) (selection + 2);
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (dst);
			const char* copy_src_ = (const char*) (format);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
		 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
		 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this
		 * sequence (docs/handwritten-asm.md). */
		__asm {
			mov edi, dst         ; edi = destination
			mov esi, format      ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
	}

	return 1;
}

/* ADDRESS: GOLD 0x004360e0 */
/* ADDRESS: GOLDDE 0x004360e0 */
void d3_PrecacheTexture(void* texture)
{
	if (texture != 0) {
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(int**) d3d_Device)[0x98 / 4])(d3d_Device, 0, texture);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x167,
				"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t)"
			);
		}
		d3d_LastResult = ((int(__stdcall*)(void*, int, int, void*, int, int))(
			*(int**) d3d_Device
		)[0x70 / 4])(d3d_Device, 4, 0x1c4, d3d_PrecacheBuffer, 3, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x168,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, "
				"(void*)d3d_PrecacheBuffer, 3, 0)"
			);
		}
	}
}

/* Inferred name: creates Gold's depth surface, device and current viewport. */
/* ADDRESS: GOLD 0x00436160 */
/* ADDRESS: GOLDDE 0x00436160 */
char d3d_CreateRenderDevice(unsigned int bits, unsigned int fourCC, unsigned int secondaryBits, int depthBits)
{
	unsigned int desc[31];
	void* object;
	int i;

	d3_WBufferEnabled = 0;
	d3d_MinMipSize = 4;
	d3_TextureMipSkip = 0;
	d3d_balpha = 0;
	d3d_AdditiveBlend = 0;
	d3d_ColorKeyMode = 0;
	d3d_ColorKeyEnabled = 0;
	d3d_AlternateBlend = 0;
	d3d_BlendDisablesZWrite = 1;
	d3d_ViewportY = -1.0f;
	d3d_ViewportX = -1.0f;
	d3d_ViewportHeight = -1.0f;
	d3d_ViewportWidth = -1.0f;
	d3d_ViewportFarClip = -1.0f;
	d3d_ViewportNearClip = -1.0f;
	if (d3d_UsedCard.info.zBuffer) {
		d3d_UsedZBufferFormat.bits = depthBits;
		object = d3d_D3D;
		d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, void*))(
			*(void***) object
		)[10])(object, &d3d_UsedCard.guid, (void*) d3d_SelectDepthPixelFormat, &d3d_UsedZBufferFormat);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x18d,
				"d3d_D3D->lpVtbl->EnumZBufferFormats(d3d_D3D, &d3d_UsedCard.Guid, d3d_EnumZBufferFormatsCallback, "
				"(void *) &d3d_UsedZBufferFormat)"
			);
		}
		{
			int n = sizeof desc;
			char* dst = (char*) desc;

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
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
#endif
		}
		desc[0] = 124;
		desc[1] = 0x1007;
		desc[26] = d3d_ZBufferMemoryCaps | 0x20000;
		desc[3] = d3_ScreenWidth;
		desc[2] = d3_ScreenHeight;
		{
			int n2 = sizeof(D3D_PIXEL_FORMAT);
			char* dst2 = (char*) &desc[18];

#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst2);
				const char* copy_src_ = (const char*) &d3d_UsedZBufferFormat.format;
				int copy_len_ = (int) (n2);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst2        ; edi = destination
				mov esi, offset d3d_UsedZBufferFormat + 8 ; esi = source
				mov ebx, n2          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
		object = dd_DD;
		d3d_LastResult =
			((int(__stdcall*)(void*, void*, void**, void*))(*(void***) object)[6])(object, desc, &d3d_ZBuffer, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x195,
				"dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, &d3d_ZBuffer, NULL)"
			);
			if (d3d_LastResult != 0) {
				return 0;
			}
		}
		dd_SetSurfaceStringTag(d3d_ZBuffer, "d3d_ZBuffer", 0);
		object = dd_BackBuffer;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[3])(object, d3d_ZBuffer);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x199,
				"dd_BackBuffer->lpVtbl->AddAttachedSurface(dd_BackBuffer, d3d_ZBuffer)"
			);
			if (d3d_LastResult != 0) {
				return 0;
			}
		}
	}
	object = d3d_D3D;
	d3d_LastResult = ((int(__stdcall*)(void*, void*, void*, void**, void*))(
		*(void***) object
	)[8])(object, &d3d_UsedCard.guid, dd_BackBuffer, &d3d_Device, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x19d,
			"d3d_D3D->lpVtbl->CreateDevice(d3d_D3D, &d3d_UsedCard.Guid, dd_BackBuffer, &d3d_Device, NULL)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	object = d3d_D3D;
	d3d_LastResult = ((int(__stdcall*)(void*, void**, void*))(*(void***) object)[6])(object, &d3d_Viewport, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x1a1,
			"d3d_D3D->lpVtbl->CreateViewport(d3d_D3D, &d3d_Viewport, NULL)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	object = d3d_Device;
	d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[5])(object, d3d_Viewport);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x1a4,
			"d3d_Device->lpVtbl->AddViewport(d3d_Device, d3d_Viewport)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	object = d3d_Device;
	d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[12])(object, d3d_Viewport);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x1a7,
			"d3d_Device->lpVtbl->SetCurrentViewport(d3d_Device, d3d_Viewport)"
		);
		if (d3d_LastResult != 0) {
			return 0;
		}
	}
	for (i = 0; i < 3; ++i) {
		d3d_PrecacheBuffer[i].x = (float) i;
		d3d_PrecacheBuffer[i].y = (float) i;
		d3d_PrecacheBuffer[i].z = 0.0f;
		d3d_PrecacheBuffer[i].rhw = 1.0f;
		d3d_PrecacheBuffer[i].color = 0xffffffff;
		d3d_PrecacheBuffer[i].u = (float) i;
		d3d_PrecacheBuffer[i].v = (float) i;
	}
	d3d_VertexBuffer = m_alloc(0x10000, "d3d:VertexBuffer");
	d3d_OptionsCached = 0;
	d3d_ChooseTextureFormats(bits, fourCC, secondaryBits);
	return 1;
}

/* ADDRESS: GOLD 0x004364f0 */
/* ADDRESS: GOLDDE 0x004364f0 */
int d3d_GetVertexBufferStorage(void** out_ptr, int* out_count)
{
	*out_ptr = d3d_VertexBuffer;
	*out_count = 0x800;
	return 0;
}

/* ADDRESS: GOLD 0x00436510 */
/* ADDRESS: GOLDDE 0x00436510 */
void d3d_DrawTriangleList(int a, int b, unsigned int c)
{
	void* obj;
	int result;

	(void) a;
	if (c > 2) {
		obj = d3d_Device;
		result = ((int(__stdcall*)(void*, int, int, int, unsigned int, int))(
			*(void***) obj
		)[0x70 / 4])(obj, 4, 0x1c4, b, c, 0x1c);
		d3d_LastResult = result;
		if (result) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x1f0,
				"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLELIST, D3D_VERTEX_STRUCT, buf, num, "
				"D3DDP_DONOTUPDATEEXTENTS | D3DDP_DONOTCLIP | D3DDP_DONOTLIGHT)"
			);
		}
	}
}

/* Inferred name: initializes or updates the native 12-byte render-option cache. */
/* ADDRESS: GOLD 0x00436560 */
/* ADDRESS: GOLDDE 0x00436560 */
void d3d_ApplyRenderOptions(D3D_RENDER_OPTIONS* options)
{
	int level;

	if (d3d_OptionsCached) {
		OPTION_STATE(
			7,
			d3d_UsedCard.info.zmode,
			0x203,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)")
		);
		if (d3d_AppliedOptions.fillmode != options->fillmode) {
			OPTION_STATE(
				8,
				options->fillmode,
				0x205,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FILLMODE, c->fillmode)")
			);
		}
		if (d3d_AppliedOptions.mipfilter != options->mipfilter) {
			level = d3d_UsedCard.info.mipfilter;
			if (options->mipfilter < level) {
				level = options->mipfilter;
			}
			OPTION_STAGE(
				0x12,
				level,
				0x20c,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MIPFILTER, mipfilter)")
			);
		}
		if (d3d_AppliedOptions.perspective != options->perspective) {
			if (d3d_UsedCard.info.perspective && options->perspective) {
				OPTION_STATE(
					4,
					1,
					0x212,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE)")
				);
			}
			else {
				OPTION_STATE(
					4,
					0,
					0x214,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, FALSE)")
				);
			}
		}
		if (d3d_AppliedOptions.linear != options->linear && d3d_UsedCard.info.linear) {
			if (options->linear) {
				OPTION_STAGE(
					0x10,
					2,
					0x21b,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_LINEAR)")
				);
				OPTION_STAGE(
					0x11,
					2,
					0x21c,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_LINEAR)")
				);
			}
			else {
				OPTION_STAGE(
					0x10,
					1,
					0x220,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_POINT)")
				);
				OPTION_STAGE(
					0x11,
					1,
					0x221,
					((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_POINT)")
				);
			}
		}
		if (d3d_AppliedOptions.antialias != options->antialias && d3d_UsedCard.info.antialias) {
			if (options->antialias) {
				OPTION_STATE(
					2,
					2,
					0x228,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, "
						   "D3DANTIALIAS_SORTINDEPENDENT)")
				);
			}
			else {
				OPTION_STATE(
					2,
					0,
					0x22a,
					((
						int
					) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE)")
				);
			}
		}
		if (options->dither != d3d_AppliedOptions.dither && d3d_UsedCard.info.dither) {
			OPTION_STATE(
				0x1a,
				options->dither,
				0x22e,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DITHERENABLE, c->dither)")
			);
		}
		if (options->subpixel != d3d_AppliedOptions.subpixel && d3d_UsedCard.info.subpixel) {
			OPTION_STATE(
				0x1f,
				options->subpixel,
				0x231,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SUBPIXEL, c->subpixel)")
			);
		}
		{
			int bytes = sizeof d3d_AppliedOptions;

#ifdef NOASM
			{
				char* copy_dst_ = (char*) &d3d_AppliedOptions;
				const char* copy_src_ = (const char*) options;
				int copy_len_ = bytes;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, offset d3d_AppliedOptions ; edi = destination
				mov esi, options     ; esi = source
				mov ebx, bytes       ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
	}
	else {
		OPTION_STATE(
			7,
			d3d_UsedCard.info.zmode,
			0x238,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)")
		);
		OPTION_STATE(
			0x17,
			4,
			0x239,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL)")
		);
		OPTION_STATE(
			0x16,
			1,
			0x23a,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE)")
		);
		OPTION_STAGE(
			1,
			4,
			0x23b,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE)")
		);
		OPTION_STATE(
			8,
			options->fillmode,
			0x23c,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FILLMODE, c->fillmode)")
		);
		OPTION_STAGE(
			1,
			4,
			0x23e,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE)")
		);
		OPTION_STAGE(
			2,
			2,
			0x23f,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE)")
		);
		OPTION_STAGE(
			3,
			0,
			0x240,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE)")
		);
		OPTION_STAGE(
			4,
			4,
			0x242,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE)")
		);
		OPTION_STAGE(
			5,
			2,
			0x243,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE)")
		);
		OPTION_STAGE(
			6,
			0,
			0x244,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE)")
		);
		if (d3d_UsedCard.info.perspective && options->perspective) {
			OPTION_STATE(
				4,
				1,
				0x249,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE)")
			);
		}
		else {
			OPTION_STATE(
				4,
				0,
				0x24b,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_TEXTUREPERSPECTIVE, FALSE)")
			);
		}
		level = d3d_UsedCard.info.mipfilter;
		if (options->mipfilter < level) {
			level = options->mipfilter;
		}
		OPTION_STAGE(
			0x12,
			level,
			0x250,
			((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MIPFILTER, mipfilter)")
		);
		if (d3d_UsedCard.info.linear && options->linear) {
			OPTION_STAGE(
				0x11,
				2,
				0x254,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_LINEAR)")
			);
			OPTION_STAGE(
				0x10,
				2,
				0x255,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_LINEAR)")
			);
		}
		else {
			OPTION_STAGE(
				0x11,
				1,
				0x259,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MINFILTER, D3DTFG_POINT)")
			);
			OPTION_STAGE(
				0x10,
				1,
				0x25a,
				((int) "d3d_Device->lpVtbl->SetTextureStageState(d3d_Device, 0, D3DTSS_MAGFILTER, D3DTFG_POINT)")
			);
		}
		d3d_LastResult = ((D3D_OPTION_STATE) (*(void***) d3d_Device)[24])(d3d_Device, 4, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x25d,
				"d3d_Device->lpVtbl->SetLightState(d3d_Device, D3DLIGHTSTATE_FOGMODE, D3DFOG_NONE)"
			);
		}
		OPTION_STATE(
			0x23,
			0,
			0x25e,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGTABLEMODE, D3DFOG_NONE)")
		);
		if (options->antialias && d3d_UsedCard.info.antialias) {
			OPTION_STATE(
				2,
				2,
				0x261,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, "
					   "D3DANTIALIAS_SORTINDEPENDENT)")
			);
		}
		else {
			OPTION_STATE(
				2,
				0,
				0x263,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE)")
			);
		}
		if (options->dither && d3d_UsedCard.info.dither) {
			OPTION_STATE(
				0x1a,
				1,
				0x266,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DITHERENABLE, TRUE)")
			);
		}
		if (options->subpixel && d3d_UsedCard.info.subpixel) {
			OPTION_STATE(
				0x1f,
				options->subpixel,
				0x269,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SUBPIXEL, c->subpixel)")
			);
		}
		d3d_OptionsCached = 1;
		{
			int bytes = sizeof d3d_AppliedOptions;

#ifdef NOASM
			{
				char* copy_dst_ = (char*) &d3d_AppliedOptions;
				const char* copy_src_ = (const char*) options;
				int copy_len_ = bytes;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, offset d3d_AppliedOptions ; edi = destination
				mov esi, options     ; esi = source
				mov ebx, bytes       ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
	}
}

/* Inferred name: updates the native viewport and cached projection transforms. */
/* ADDRESS: GOLD 0x00436de0 */
/* ADDRESS: GOLDDE 0x00436de0 */
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip)
{
	if (d3d_Device == 0 || d3d_Viewport == 0) {
		return;
	}
	if (width != d3d_ViewportWidth || height != d3d_ViewportHeight || x != d3d_ViewportX || y != d3d_ViewportY) {
		D3D_VIEWPORT2 viewport;

		{
			int bytes = sizeof viewport;
			char* dst = (char*) &viewport;

#ifdef NOASM
			{
				char* fill_dst_ = dst;
				int fill_len_ = bytes;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov ebx, bytes       ; ebx = byte count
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
#endif
		}
		viewport.size = sizeof viewport;
		viewport.x = x;
		viewport.y = y;
		viewport.width = width;
		viewport.height = height;
		viewport.clipX = -1.0f;
		viewport.clipY = height / width;
		viewport.clipWidth = 2.0f;
		viewport.clipHeight = viewport.clipY * 2.0f;
		viewport.minZ = 0.0f;
		viewport.maxZ = 1.0f;
		d3d_LastResult = ((D3D_SET_VIEWPORT2) (*(void***) d3d_Viewport)[17])(d3d_Viewport, &viewport);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x294,
				"d3d_Viewport->lpVtbl->SetViewport2(d3d_Viewport, &viewData)"
			);
		}
		d3d_ViewportWidth = width;
		d3d_ViewportHeight = height;
		d3d_ViewportX = x;
		d3d_ViewportY = y;
	}
	if (nearClip != d3d_ViewportNearClip || farClip != d3d_ViewportFarClip) {
		float matrix[4][4];

		{
			int bytes = sizeof matrix;
			char* dst = (char*) matrix;

#ifdef NOASM
			{
				char* fill_dst_ = dst;
				int fill_len_ = bytes;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov ebx, bytes       ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L2         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L2:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
#endif
		}
		matrix[0][0] = matrix[1][1] = matrix[2][2] = matrix[3][3] = 1.0f;
		d3d_LastResult = ((D3D_SET_TRANSFORM) (*(void***) d3d_Device)[25])(d3d_Device, 1, matrix);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2a1,
				"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_WORLD, &mat)"
			);
		}
		d3d_LastResult = ((D3D_SET_TRANSFORM) (*(void***) d3d_Device)[25])(d3d_Device, 2, matrix);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2a2,
				"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_VIEW, &mat)"
			);
		}
		matrix[2][2] = nearClip / (farClip - nearClip) + 1.0f;
		matrix[2][3] = 1.0f;
		matrix[3][3] = nearClip;
		d3d_LastResult = ((D3D_SET_TRANSFORM) (*(void***) d3d_Device)[25])(d3d_Device, 3, matrix);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2a6,
				"d3d_Device->lpVtbl->SetTransform(d3d_Device, D3DTRANSFORMSTATE_PROJECTION, &mat)"
			);
		}
		d3d_ViewportNearClip = nearClip;
		d3d_ViewportFarClip = farClip;
	}
}

/* ADDRESS: GOLD 0x00437060 */
/* ADDRESS: GOLDDE 0x00437060 */
void d3_SetZEnable(unsigned char mode)
{
	if (d3d_Device != 0 && d3d_ZBuffer != 0 && d3d_UsedCard.info.wBuffer && mode != d3_WBufferEnabled) {
		d3d_UsedCard.info.zmode = (mode != 0) + 1;
		d3d_LastResult =
			((int(__stdcall*)(void*, int, int))(*(int**) d3d_Device)[0x58 / 4])(d3d_Device, 7, d3d_UsedCard.info.zmode);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2bb,
				"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, d3d_UsedCard.info.zmode)"
			);
		}
		d3_WBufferEnabled = mode;
	}
}

/* ADDRESS: GOLD 0x004370d0 */
/* ADDRESS: GOLDDE 0x004370d0 */
unsigned char main_ReturnTrue8000(void)
{
	return 1;
}

/* Inferred name: releases Gold's depth surface, viewport and rendering device. */
/* ADDRESS: GOLD 0x004370e0 */
/* ADDRESS: GOLDDE 0x004370e0 */
void d3d_ReleaseRenderDevice(void)
{
	void* object;

	m_FreeTracked(d3d_VertexBuffer);
	object = d3d_ZBuffer;
	d3d_VertexBuffer = 0;
	if (object != 0) {
		if (dd_BackBuffer != 0) {
			void* surf = dd_BackBuffer;
			d3d_LastResult = ((int(__stdcall*)(void*, int, void*))(*(void***) surf)[8])(surf, 0, object);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x2e1,
					"dd_BackBuffer->lpVtbl->DeleteAttachedSurface(dd_BackBuffer, 0, d3d_ZBuffer)"
				);
			}
			object = d3d_ZBuffer;
		}
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_ZBuffer = 0;
	}
	if (d3d_Viewport != 0) {
		object = d3d_Device;
		d3d_LastResult = ((int(__stdcall*)(void*, void*))(*(void***) object)[6])(object, d3d_Viewport);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x2e6,
				"d3d_Device->lpVtbl->DeleteViewport(d3d_Device, d3d_Viewport)"
			);
		}
		object = d3d_Viewport;
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_Viewport = 0;
	}
	object = d3d_Device;
	if (object != 0) {
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_Device = 0;
	}
	object = d3d_D3D;
	if (object != 0) {
		dd_ComResult = ((int(__stdcall*)(void*))(*(void***) object)[2])(object);
		d3d_D3D = 0;
	}
	d3_WBufferEnabled = 0;
}

/* ADDRESS: GOLD 0x004371d0 */
/* ADDRESS: GOLDDE 0x004371d0 */
void d3_BuildTextureMipMaps(void* tex, unsigned int* back)
{
	unsigned int ddsd_back[31];
	unsigned int ddsd2[31];
	unsigned int caps[4];
	void* tex2;
	unsigned char locked;
	locked = 0;
	if (tex == 0) {
		return;
	}
	caps[0] = 0x401000;
	if (((int(__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(tex)[12])(tex, caps, &tex2) != 0) {
		return;
	}
	if (back == 0) {
		{
			int back_local;
			char* x8;
			back_local = 0x7c;
			x8 = (char*) ddsd_back;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (x8);
				int fill_len_ = (int) (back_local);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
		__asm {
			mov edi, x8          ; edi = destination
			mov ebx, back_local        ; ebx = byte count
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
#endif
		}
		ddsd_back[0] = 0x7c;
		d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(tex)[25])(tex, 0, ddsd_back, 1, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x30e,
				"tex->lpVtbl->Lock(tex, 0, &ddsd_back, DDLOCK_WAIT, NULL)"
			);
		}
		back = ddsd_back;
		locked = 1;
	}
	{
		int x8;
		char* xc;
		x8 = 0x7c;
		xc = (char*) ddsd2;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (xc);
			int fill_len_ = (int) (x8);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, xc          ; edi = destination
		mov ebx, x8          ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
	}
	ddsd2[0] = 0x7c;
	d3d_LastResult = ((int(__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(tex2)[25])(tex2, 0, ddsd2, 1, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x316,
			"tex2->lpVtbl->Lock(tex2, 0, &ddsd2, DDLOCK_WAIT, NULL)"
		);
	}
	d3_ScaleSurface(ddsd2, back);
	d3_BuildTextureMipMaps(tex2, ddsd2);
	d3d_LastResult = ((int(__stdcall*)(void*, int)) TEX_VTBL(tex2)[32])(tex2, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x31b, "tex2->lpVtbl->Unlock(tex2, NULL)");
	}
	if (locked) {
		d3d_LastResult = ((int(__stdcall*)(void*, int)) TEX_VTBL(tex)[32])(tex, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x31e, "tex->lpVtbl->Unlock(tex, NULL)");
		}
	}
}

/* Inferred name; uploads BMP pixels and attached mip levels to DirectDraw textures. */
/* ADDRESS: GOLD 0x00437390 */
/* ADDRESS: GOLDDE 0x00437390 */
void d3d_LoadTextureResources(
	char* bitmap_path,
	int* pixel_format_or_resize_desc,
	int* surface_output_or_tag_delta,
	int* texture_output_or_desc_size,
	unsigned char mipmap_limit_or_level,
	unsigned int width,
	unsigned int height
)
{
	unsigned int extent;
	int remaining_extent;
	int palette_index;
	int mipmap_level_count;
	int mipmap_level;
	unsigned char rgba[1024];
	unsigned char rgb[768];
	unsigned int sourceDesc[31];
	unsigned int nextDesc[31];
	unsigned int resizeDesc[31];
	/* Grouped so the main descriptor, caps and level text stay adjacent in the frame. */
	struct {
		unsigned int mainDesc[31];
		unsigned int attached_surface_caps[4];
		char mipmap_level_text[12];
	} mip;
	int* texture;
	int* palette;
	unsigned int key[2];
	int* loadt;

	key[0] = 0;
	key[1] = 0;
	loadt = NULL;
	if (d3d_HasMultitexture == 0) {
		mipmap_limit_or_level = 0;
	}
	if (*surface_output_or_tag_delta != 0) {
		int* old_surface = (int*) *surface_output_or_tag_delta;

		dd_ComResult = (**(int(__stdcall**)(int*))(*old_surface + 8))(old_surface);
		*surface_output_or_tag_delta = 0;
	}
	if (*texture_output_or_desc_size != 0) {
		int* old_texture = (int*) *texture_output_or_desc_size;

		dd_ComResult = (**(int(__stdcall**)(int*))(*old_texture + 8))(old_texture);
		*texture_output_or_desc_size = 0;
	}
	{
		int n6;
		char* dst4;
		n6 = (int) (sizeof(rgb));
		dst4 = (char*) rgb;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst4);
			int fill_len_ = (int) (n6);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, dst4        ; edi = destination
			mov ebx, n6          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L6         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L6:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
#endif
	}
	{
		int n5;
		char* dst_mainDesc;
		n5 = (int) (sizeof(mip.mainDesc));
		dst_mainDesc = (char*) mip.mainDesc;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst_mainDesc);
			int fill_len_ = (int) (n5);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, dst_mainDesc; edi = destination
			mov ebx, n5          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L5         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L5:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
#endif
	}
	mip.mainDesc[0] = 0x7c;
	mip.mainDesc[26] = 0x1000;
	memcpy(mip.mainDesc + 18, pixel_format_or_resize_desc, 32);
	mip.mainDesc[1] = 0x1007;
	extent = width >> (*(unsigned int*) &d3_TextureMipSkip & 0xff);
	if (extent > d3d_UsedCard.info.maxTextureWidth) {
		mip.mainDesc[3] = d3d_UsedCard.info.maxTextureWidth;
	}
	else {
		mip.mainDesc[3] = d3d_UsedCard.info.minTextureWidth;
		if (extent >= d3d_UsedCard.info.minTextureWidth) {
			mip.mainDesc[3] = extent;
		}
	}
	extent = height >> (*(unsigned int*) &d3_TextureMipSkip & 0xff);
	if (extent > d3d_UsedCard.info.maxTextureHeight) {
		mip.mainDesc[2] = d3d_UsedCard.info.maxTextureHeight;
	}
	else {
		mip.mainDesc[2] = d3d_UsedCard.info.minTextureHeight;
		if (extent >= d3d_UsedCard.info.minTextureHeight) {
			mip.mainDesc[2] = extent;
		}
	}
	if (pixel_format_or_resize_desc[1] & 0x20) {
		{
			int n4;
			char* dst_sourceDesc;
			n4 = (int) (sizeof(sourceDesc));
			dst_sourceDesc = (char*) sourceDesc;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst_sourceDesc);
				int fill_len_ = (int) (n4);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst_sourceDesc; edi = destination
				mov ebx, n4          ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L4         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L4:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
#endif
		}
		sourceDesc[0] = 0x7c;
		sourceDesc[1] = 0x1007;
		sourceDesc[2] = height;
		sourceDesc[26] = 0x840;
		sourceDesc[3] = width;
		sourceDesc[18] = 0x20;
		sourceDesc[19] = 0x60;
		sourceDesc[21] = 8;
		{
			int n;
			char* src;
			char* dst;
			n = (int) (sizeof(resizeDesc));
			src = (char*) sourceDesc;
			dst = (char*) resizeDesc;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst);
				const char* copy_src_ = (const char*) (src);
				int copy_len_ = (int) (n);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
			dd_DD,
			sourceDesc,
			&loadt,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x368,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &loadddsd, &loadt, NULL)")
			);
		}
		dd_SetSurfaceStringTag(loadt, ("loadt8"), 0);
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
			loadt,
			0,
			sourceDesc,
			0x801,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x36a,
				("loadt->lpVtbl->Lock(loadt, 0, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL)")
			);
		}
		vfs_LoadBmpBuffer(bitmap_path, (char*) sourceDesc[9], (char*) rgb, 7);
	}
	else {
		{
			int n3;
			char* dst3;
			n3 = (int) (sizeof(sourceDesc));
			dst3 = (char*) sourceDesc;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst3);
				int fill_len_ = (int) (n3);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst3        ; edi = destination
				mov ebx, n3          ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L3         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L3:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
#endif
		}
		sourceDesc[0] = 0x7c;
		sourceDesc[1] = 0x1007;
		sourceDesc[2] = height;
		sourceDesc[3] = width;
		sourceDesc[26] = 0x840;
		sourceDesc[18] = 0x20;
		sourceDesc[19] = 0x40;
		sourceDesc[21] = 0x18;
		sourceDesc[22] = 0xff;
		sourceDesc[23] = 0xff00;
		sourceDesc[24] = 0xff0000;
		{
			int n8;
			char* src4;
			char* dst6;
			n8 = (int) (sizeof(resizeDesc));
			src4 = (char*) sourceDesc;
			dst6 = (char*) resizeDesc;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst6);
				const char* copy_src_ = (const char*) (src4);
				int copy_len_ = (int) (n8);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst6        ; edi = destination
				mov esi, src4        ; esi = source
				mov ebx, n8          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L8         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L8:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
			dd_DD,
			sourceDesc,
			&loadt,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x37c,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &loadddsd, &loadt, NULL)")
			);
		}
		dd_SetSurfaceStringTag(loadt, ("loadt24"), 0);
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
			loadt,
			0,
			sourceDesc,
			0x801,
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x37e,
				("loadt->lpVtbl->Lock(loadt, 0, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL)")
			);
		}
		vfs_LoadBmpBuffer(bitmap_path, (char*) sourceDesc[9], (char*) rgb, 9);
	}
	if (width != mip.mainDesc[2] || height != mip.mainDesc[2]) {
		resizeDesc[2] = mip.mainDesc[2];
		resizeDesc[3] = mip.mainDesc[3];
		resizeDesc[26] = 0x840;
		d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
			dd_DD,
			resizeDesc,
			&(*(int**) &height),
			0
		);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x388,
				("dd_DD->lpVtbl->CreateSurface(dd_DD, &dest, &stretcht, NULL)")
			);
		}
		dd_SetSurfaceStringTag((*(int**) &height), ("stretcht"), 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*(*(int**) &height) + 100))(
				(*(int**) &height),
				0,
				resizeDesc,
				0x821,
				0
			);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x38a,
				("stretcht->lpVtbl->Lock(stretcht, 0, &dest, DDLOCK_WAIT | DDLOCK_NOSYSLOCK | DDLOCK_WRITEONLY, NULL)")
			);
		}
		d3_ScaleSurface(resizeDesc, sourceDesc);
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
		if (d3d_LastResult) {
			d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x38c, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
		}
		dd_ComResult = (**(int(__stdcall**)(int*))(*loadt + 8))(loadt);
		loadt = (*(int**) &height);
		{
			int n7;
			char* src3;
			char* dst5;
			n7 = (int) (sizeof(sourceDesc));
			src3 = (char*) resizeDesc;
			dst5 = (char*) sourceDesc;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (dst5);
				const char* copy_src_ = (const char*) (src3);
				int copy_len_ = (int) (n7);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst5        ; edi = destination
				mov esi, src3        ; esi = source
				mov ebx, n7          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L7         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L7:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
#endif
		}
	}
	d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
	if (d3d_LastResult) {
		d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x391, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
	}
	if (((mip.mainDesc[2] > mip.mainDesc[3] ? mip.mainDesc[2] : mip.mainDesc[3]) >> mipmap_limit_or_level) >=
		d3d_MinMipSize) {
		mipmap_level_count = mipmap_limit_or_level + 1;
	}
	else {
		remaining_extent = mip.mainDesc[2] > mip.mainDesc[3] ? mip.mainDesc[2] : mip.mainDesc[3];
		mipmap_level_count = 0;
		while (remaining_extent >= d3d_MinMipSize) {
			remaining_extent >>= 1;
			mipmap_level_count++;
		}
	}
	if (mipmap_level_count > 1) {
		mip.mainDesc[26] |= 0x400008;
		mip.mainDesc[1] |= 0x20000;
		mip.mainDesc[6] = mipmap_level_count;
	}
	mip.mainDesc[27] = 0x10;
	d3d_LastResult = (**(int(__stdcall**)(int*, void*, int*, unsigned int))(*(int*) dd_DD + 0x18))(
		dd_DD,
		&mip.mainDesc[0],
		surface_output_or_tag_delta,
		0
	);
	if (d3d_LastResult) {
		d3d_LogResultError(
			("D:\\develop\\Units\\d3\\d3_d3d.c"),
			0x3a3,
			("dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, surf, NULL)")
		);
	}
	/* The two text buffers belong to this block: their scope decides the frame slots. */
	{
		char error_message[512];
		char mipmap_surface_tag[512];

		if (*surface_output_or_tag_delta == 0) {
			sprintf(error_message, ("Could not load create surface for %s"), bitmap_path);
			ReportMessage(error_message);
			return;
		}
		texture = (int*) *surface_output_or_tag_delta;
		dd_SetSurfaceStringTag(texture, bitmap_path, 0);
		d3d_LastResult =
			(**(int(__stdcall**)(int*, const GUID*, int*)) *
			 texture)(texture, &IID_IDirect3DTexture2, texture_output_or_desc_size);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3b0,
				("texture->lpVtbl->QueryInterface(texture, &IID_IDirect3DTexture2, (LPVOID *)surftext)")
			);
		}
		for (palette_index = 0; palette_index < 256; ++palette_index) {
			rgba[palette_index * 4 + 3] = 255;
			rgba[palette_index * 4] = rgb[palette_index * 3];
			rgba[palette_index * 4 + 1] = rgb[palette_index * 3 + 1];
			rgba[palette_index * 4 + 2] = rgb[palette_index * 3 + 2];
		}
		rgba[3] = 0;
		if ((unsigned int) pixel_format_or_resize_desc[3] <= 8 && (pixel_format_or_resize_desc[1] & 0x20)) {
			palette = NULL;
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, void*, void*, unsigned int))(*(int*) dd_DD + 0x14))(
					dd_DD,
					0x444,
					rgba,
					&palette,
					0
				);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3bd,
					("dd_DD->lpVtbl->CreatePalette(dd_DD, DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_ALPHA, adw, "
					 "&Palette, "
					 "NULL)")
				);
			}
			d3d_LastResult = (**(int(__stdcall**)(int*, int*))(*texture + 0x7c))(texture, palette);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3be,
					("texture->lpVtbl->SetPalette(texture, Palette)")
				);
			}
			dd_ComResult = (**(int(__stdcall**)(int*))(*palette + 8))(palette);
			palette = NULL;
		}
		else {
			key[0] = (((rgb[0] << 8) | rgb[1]) << 8) | rgb[2];
			key[1] = key[0];
		}
		d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*loadt + 0x74))(loadt, 8, &key[0]);
		if (d3d_LastResult) {
			d3d_LogResultError(
				("D:\\develop\\Units\\d3\\d3_d3d.c"),
				0x3c7,
				("loadt->lpVtbl->SetColorKey(loadt, DDCKEY_SRCBLT, &ddk)")
			);
		}
		if (pixel_format_or_resize_desc[1] & 4) {
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, int*, unsigned int, unsigned int, unsigned int))(*texture + 0x14))(
					texture,
					0,
					loadt,
					0,
					0x1000000,
					0
				);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3ca,
					("texture->lpVtbl->Blt(texture, NULL, loadt, NULL, DDBLT_WAIT, NULL)")
				);
			}
		}
		else {
			d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*texture + 0x74))(texture, 8, &key[0]);
			if (d3d_LastResult) {
				d3d_LogResultError(
					("D:\\develop\\Units\\d3\\d3_d3d.c"),
					0x3cd,
					("texture->lpVtbl->SetColorKey(texture, DDCKEY_SRCBLT, &ddk)")
				);
			}
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
					loadt,
					0,
					sourceDesc,
					0x811,
					0
				);
			if ((d3d_LastResult) && (d3d_LogResultError(
										 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
										 0x3ce,
										 ("loadt->lpVtbl->Lock(loadt, NULL, &loadddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK "
										  "| DDLOCK_READONLY, NULL)")
									 ),
									 d3d_LastResult)) {
				goto build_attached_mipmaps;
			}
			d3d_LastResult =
				(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*texture + 100))(
					texture,
					0,
					&mip.mainDesc[0],
					0x821,
					0
				);
			if ((!d3d_LastResult) ||
				(d3d_LogResultError(
					 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
					 0x3d1,
					 ("texture->lpVtbl->Lock(texture, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK | "
					  "DDLOCK_WRITEONLY, NULL)")
				 ),
				 !d3d_LastResult)) {
				d3_ConvertSurfaceFormat(&mip.mainDesc[0], 0, sourceDesc, rgba);
				d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*texture + 0x80))(texture, 0);
				if (d3d_LastResult) {
					d3d_LogResultError(
						("D:\\develop\\Units\\d3\\d3_d3d.c"),
						0x3d5,
						("texture->lpVtbl->Unlock(texture, NULL)")
					);
				}
			}
			d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
			if (d3d_LastResult) {
				d3d_LogResultError(("D:\\develop\\Units\\d3\\d3_d3d.c"), 0x3d7, ("loadt->lpVtbl->Unlock(loadt, NULL)"));
			}
		}
	build_attached_mipmaps:
		if (mipmap_level_count > 1) {
			mip.attached_surface_caps[0] = 0x401000;
			d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*))(*texture + 0x30))(
				texture,
				mip.attached_surface_caps,
				&texture
			);
			if ((!d3d_LastResult) || (d3d_LogResultError(
										  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
										  0x3e0,
										  ("texture->lpVtbl->GetAttachedSurface(texture, &ddscaps2, &texture)")
									  ),
									  !d3d_LastResult)) {
				(**(void(__stdcall**)(int*))(*texture + 8))(texture);
			}
			{
				for (mipmap_level = 1; mipmap_level < mipmap_level_count; mipmap_level++) {
					itoa(mipmap_level, mip.mipmap_level_text, 10);
					strcpy(mipmap_surface_tag, bitmap_path);
					strcat(mipmap_surface_tag, "_");
					strcat(mipmap_surface_tag, mip.mipmap_level_text);
					dd_SetSurfaceStringTag(texture, mipmap_surface_tag, 0);
					{
						int n2;
						char* src2;
						char* dst2;
						n2 = (int) (sizeof(nextDesc));
						src2 = (char*) resizeDesc;
						dst2 = (char*) nextDesc;
#ifdef NOASM
						{
							char* copy_dst_ = (char*) (dst2);
							const char* copy_src_ = (const char*) (src2);
							int copy_len_ = (int) (n2);

							while (copy_len_-- > 0) {
								*copy_dst_++ = *copy_src_++;
							}
						}
#else
						/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
						 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx, esi
						 * and edi. Asm because the original likely used an inline asm copy macro,
						 * and no MSVC 6 memcpy spelling emits this sequence
						 * (docs/handwritten-asm.md). */
					__asm {
						mov edi, dst2        ; edi = destination
						mov esi, src2        ; esi = source
						mov ebx, n2          ; ebx = byte count
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L2         ; too short for the aligned path: do it all bytewise
						rep movsb            ; copy one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep movsd            ; copy four bytes at a time
					L2:
						add ecx, ebx         ; ecx = remaining bytes
						rep movsb            ; copy one byte at a time
					}
#endif
					}
					nextDesc[3] = sourceDesc[3] >> mipmap_level;
					nextDesc[2] = sourceDesc[2] >> mipmap_level;
					nextDesc[26] = 0x840;
					d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*, unsigned int))(*(int*) dd_DD + 0x18))(
						dd_DD,
						nextDesc,
						&(*(int**) &height),
						0
					);
					if (d3d_LastResult) {
						d3d_LogResultError(
							("D:\\develop\\Units\\d3\\d3_d3d.c"),
							0x3f5,
							("dd_DD->lpVtbl->CreateSurface(dd_DD, &tempddsd, &tempt, NULL)")
						);
					}
					dd_SetSurfaceStringTag((*(int**) &height), ("tempt(mipmap)"), 0);
					d3d_LastResult =
						(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*loadt + 100))(
							loadt,
							0,
							sourceDesc,
							0x811,
							0
						);
					if ((!d3d_LastResult) || (d3d_LogResultError(
												  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
												  0x3f8,
												  ("loadt->lpVtbl->Lock(loadt, NULL, &loadddsd, DDLOCK_WAIT | "
												   "DDLOCK_NOSYSLOCK | DDLOCK_READONLY, NULL)")
											  ),
											  !d3d_LastResult)) {
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*(*(int**) &height) + 100))(
								(*(int**) &height),
								0,
								nextDesc,
								0x821,
								0
							);
						if ((!d3d_LastResult) || (d3d_LogResultError(
													  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
													  0x3fb,
													  ("tempt->lpVtbl->Lock(tempt, NULL, &tempddsd, DDLOCK_WAIT | "
													   "DDLOCK_NOSYSLOCK | DDLOCK_WRITEONLY, NULL)")
												  ),
												  !d3d_LastResult)) {
							d3_ScaleSurface(nextDesc, sourceDesc);
							d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*(*(int**) &height) + 0x80))(
								(*(int**) &height),
								0
							);
							if (d3d_LastResult) {
								d3d_LogResultError(
									("D:\\develop\\Units\\d3\\d3_d3d.c"),
									0x3ff,
									("tempt->lpVtbl->Unlock(tempt, NULL)")
								);
							}
						}
						d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*loadt + 0x80))(loadt, 0);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x401,
								("loadt->lpVtbl->Unlock(loadt, NULL)")
							);
						}
					}
					d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int, void*))(*(*(int**) &height) + 0x74))(
						(*(int**) &height),
						8,
						&key[0]
					);
					if (d3d_LastResult) {
						d3d_LogResultError(
							("D:\\develop\\Units\\d3\\d3_d3d.c"),
							0x403,
							("tempt->lpVtbl->SetColorKey(tempt, DDCKEY_SRCBLT, &ddk)")
						);
					}
					if ((mip.mainDesc + 18)[2]) {
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, int*, unsigned int, unsigned int, unsigned int))(*texture + 0x14))(
								texture,
								0,
								(*(int**) &height),
								0,
								0x1000000,
								0
							);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x405,
								("texture->lpVtbl->Blt(texture, NULL, tempt, NULL, DDBLT_WAIT, NULL)")
							);
						}
					}
					else {
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, void*))(*texture + 0x74))(texture, 8, &key[0]);
						if (d3d_LastResult) {
							d3d_LogResultError(
								("D:\\develop\\Units\\d3\\d3_d3d.c"),
								0x408,
								("texture->lpVtbl->SetColorKey(texture, DDCKEY_SRCBLT, &ddk)")
							);
						}
						d3d_LastResult =
							(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*texture + 100))(
								texture,
								0,
								&mip.mainDesc[0],
								0x821,
								0
							);
						if ((!d3d_LastResult) || (d3d_LogResultError(
													  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
													  0x409,
													  ("texture->lpVtbl->Lock(texture, NULL, &ddsd, DDLOCK_WAIT | "
													   "DDLOCK_NOSYSLOCK | DDLOCK_WRITEONLY, NULL)")
												  ),
												  !d3d_LastResult)) {
							d3d_LastResult =
								(**(int(__stdcall**)(int*, unsigned int, void*, unsigned int, unsigned int))(*(*(int**) &height) + 100))(
									(*(int**) &height),
									0,
									nextDesc,
									0x811,
									0
								);
							if ((!d3d_LastResult) || (d3d_LogResultError(
														  ("D:\\develop\\Units\\d3\\d3_d3d.c"),
														  0x40c,
														  ("tempt->lpVtbl->Lock(tempt, NULL, &tempddsd, DDLOCK_WAIT | "
														   "DDLOCK_NOSYSLOCK | DDLOCK_READONLY, NULL)")
													  ),
													  !d3d_LastResult)) {
								d3_ConvertSurfaceFormat(&mip.mainDesc[0], 0, nextDesc, rgba);
								d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*(*(int**) &height) + 0x80))(
									(*(int**) &height),
									0
								);
								if (d3d_LastResult) {
									d3d_LogResultError(
										("D:\\develop\\Units\\d3\\d3_d3d.c"),
										0x410,
										("tempt->lpVtbl->Unlock(tempt, NULL)")
									);
								}
							}
							d3d_LastResult = (**(int(__stdcall**)(int*, unsigned int))(*texture + 0x80))(texture, 0);
							if (d3d_LastResult) {
								d3d_LogResultError(
									("D:\\develop\\Units\\d3\\d3_d3d.c"),
									0x412,
									("texture->lpVtbl->Unlock(texture, NULL)")
								);
							}
						}
					}
					dd_ComResult = (**(int(__stdcall**)(int*))(*(*(int**) &height) + 8))((*(int**) &height));
					(*(int**) &height) = NULL;
					if (mipmap_level < mipmap_level_count - 1) {
						mip.attached_surface_caps[0] = 0x401000;
						d3d_LastResult = (**(int(__stdcall**)(int*, void*, void*))(*texture + 0x30))(
							texture,
							mip.attached_surface_caps,
							&texture
						);
						if ((!d3d_LastResult) ||
							(d3d_LogResultError(
								 ("D:\\develop\\Units\\d3\\d3_d3d.c"),
								 0x41e,
								 ("texture->lpVtbl->GetAttachedSurface(texture, &ddscaps2, &texture)")
							 ),
							 !d3d_LastResult)) {
							(**(void(__stdcall**)(int*))(*texture + 8))(texture);
						}
					}
				}
			}
		}
		dd_ComResult = (**(int(__stdcall**)(int*))(*loadt + 8))(loadt);
	}
}

/* Inferred name; applies an RGB palette and color key throughout a mip chain. */
/* ADDRESS: GOLD 0x00438180 */
/* ADDRESS: GOLDDE 0x00438180 */
void d3d_SetTexturePaletteAndColorKey(unsigned int* desc, void* surface, unsigned int count, unsigned char* rgb)
{
	unsigned int localDesc[31];
	unsigned char rgba[1024];
	unsigned int key[2];
	unsigned int caps[4];
	unsigned int i;
	void* palette;
	void* dd;

	key[0] = 0;
	key[1] = 0;
	if (surface == 0) {
		return;
	}
	if (desc == 0) {
		localDesc[0] = 124;
		d3d_LastResult = ((int(__stdcall*)(void*, unsigned int*)) TEX_VTBL(surface)[22])(surface, localDesc);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x441,
				"surf->lpVtbl->GetSurfaceDesc(surf, &ddsd_back)"
			);
		}
		desc = localDesc;
	}
	if (count != 0 && desc[21] <= 8 && (desc[19] & 0x20) != 0) {
		{
			int n;
			char* dst;
			n = (int) (sizeof(rgba));
			dst = (char*) rgba;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (dst);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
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
#endif
		}
		for (i = 0; i < count; ++i) {
			rgba[i * 4 + 3] = 255;
			rgba[i * 4] = rgb[i * 3];
			rgba[i * 4 + 1] = rgb[i * 3 + 1];
			rgba[i * 4 + 2] = rgb[i * 3 + 2];
		}
		dd = dd_DD;
		rgba[3] = 0;
		d3d_LastResult =
			((int(__stdcall*)(void*, int, void*, void**, int)) TEX_VTBL(dd)[5])(dd, 0x444, rgba, &palette, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x452,
				"dd_DD->lpVtbl->CreatePalette(dd_DD, DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_ALPHA, adw, &Palette, "
				"NULL)"
			);
		}
		d3d_LastResult = ((int(__stdcall*)(void*, void*)) TEX_VTBL(surface)[31])(surface, palette);
		if (d3d_LastResult != 0) {
			d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x453, "surf->lpVtbl->SetPalette(surf, Palette)");
		}
		dd_ComResult = ((int(__stdcall*)(void*)) TEX_VTBL(palette)[2])(palette);
	}
	while (surface != 0) {
		d3d_LastResult = ((int(__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x45c,
				"surf->lpVtbl->SetColorKey(surf, DDCKEY_SRCBLT, NULL)"
			);
		}
		if (desc[21] <= 8 && (desc[19] & 0x20) != 0) {
			if (count != 0) {
				d3d_LastResult = ((int(__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, key);
				if (d3d_LastResult != 0) {
					d3d_LogResultError(
						"D:\\develop\\Units\\d3\\d3_d3d.c",
						0x460,
						"surf->lpVtbl->SetColorKey(surf, DDCKEY_SRCBLT, &ddk)"
					);
				}
			}
		}
		else {
			key[0] = 0;
			key[1] = 0;
			d3d_LastResult = ((int(__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, key);
			if (d3d_LastResult != 0) {
				d3d_LogResultError(
					"D:\\develop\\Units\\d3\\d3_d3d.c",
					0x466,
					"surf->lpVtbl->SetColorKey(surf, DDCKEY_SRCBLT, &ddk)"
				);
			}
		}
		caps[0] = 0x401000;
		if (((int(__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(surface)[12])(surface, caps, &surface) != 0) {
			break;
		}
		((int(__stdcall*)(void*)) TEX_VTBL(surface)[2])(surface);
	}
}

/* Inferred name; creates a square DirectDraw texture with optional mip levels. */
/* ADDRESS: GOLD 0x004383d0 */
/* ADDRESS: GOLDDE 0x004383d0 */
void d3d_CreateSquareTexture(
	unsigned int size,
	unsigned int* format,
	void** surface,
	void** texture,
	unsigned int paletteCount,
	unsigned char* rgb,
	unsigned int requestedLevels
)
{
	unsigned int desc[31];
	unsigned int dimension;
	int levels;
	int remaining;
	void* dd;

	if (*surface != 0) {
		dd_ComResult = ((int(__stdcall*)(void*)) TEX_VTBL(*surface)[2])(*surface);
		*surface = 0;
	}
	if (*texture != 0) {
		dd_ComResult = ((int(__stdcall*)(void*)) TEX_VTBL(*texture)[2])(*texture);
		*texture = 0;
	}
	if (d3d_HasMultitexture == 0) {
		*(unsigned char*) &requestedLevels = 0;
	}
	if ((format[1] & 4) != 0) {
		ReportMessage("Bad dynamic pixel format...");
	}
	{
		int n;
		char* dst;
		n = (int) (sizeof(desc));
		dst = (char*) desc;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, dst         ; edi = destination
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
#endif
	}
	desc[0] = 124;
	if (size > d3d_UsedCard.info.maxTextureWidth) {
		desc[2] = desc[3] = d3d_UsedCard.info.maxTextureWidth;
	}
	else if (size < d3d_UsedCard.info.minTextureWidth) {
		desc[3] = d3d_UsedCard.info.minTextureWidth;
		desc[2] = d3d_UsedCard.info.minTextureWidth;
	}
	else {
		desc[2] = desc[3] = size;
	}
	desc[1] = 0x1007;
	memcpy(desc + 18, format, 32);
	desc[26] = 0x1000;
	dimension = desc[2] > desc[3] ? desc[2] : desc[3];
	levels = requestedLevels & 255;
	if ((int) (dimension >> (levels)) > 0) {
		++levels;
	}
	else {
		remaining = (desc[2] > desc[3] ? desc[2] : desc[3]);
		levels = 0;
		while (remaining > 0) {
			remaining >>= 1;
			++levels;
		}
	}
	if (levels > 1) {
		desc[26] = 0x401008;
		desc[1] = 0x21007;
		desc[6] = levels;
		desc[27] = 0x10;
	}
	else {
		desc[27] = 0x14;
	}
	dd = dd_DD;
	d3d_LastResult = ((int(__stdcall*)(void*, unsigned int*, void**, int)) TEX_VTBL(dd)[6])(dd, desc, surface, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4b8,
			"dd_DD->lpVtbl->CreateSurface(dd_DD, &ddsd, surf, NULL)"
		);
	}
	dd_SetSurfaceStringTag(*surface, "texture(createtexture(dyn))", 0);
	d3d_SetTexturePaletteAndColorKey(desc, *surface, paletteCount, rgb);
	d3d_LastResult = ((int(__stdcall*)(void*, const GUID*, void**))
						  TEX_VTBL(*surface)[0])(*surface, &IID_IDirect3DTexture2, texture);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4bb,
			"(*surf)->lpVtbl->QueryInterface(*surf, &IID_IDirect3DTexture2, (LPVOID *) surftext)"
		);
	}
}

/* ADDRESS: GOLD 0x004385a0 */
/* ADDRESS: GOLDDE 0x004385a0 */
void d3d_BeginScene(unsigned char fog, int color, unsigned char light)
{
	void* device;
	int result;
	int state;

	device = d3d_Device;
	result = ((D3D_BEGIN_METHOD) (*(int**) device)[9])(device);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x4cb, "d3d_Device->lpVtbl->BeginScene(d3d_Device)");
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[38])(device, 0, 0);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4cc,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, NULL)"
		);
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x18, 0xbf);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4cd,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAREF, 0xbf)"
		);
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x19, 5);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4ce,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATER)"
		);
	}

	if (fog) {
		device = d3d_Device;
		result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x22, color);
		d3d_LastResult = result;
		if (result != 0) {
			d3d_LogResultError(
				"D:\\develop\\Units\\d3\\d3_d3d.c",
				0x4d1,
				"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGCOLOR, fogcol)"
			);
		}
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0x1c, fog);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d2,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, fog)"
		);
	}

	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 7, light ? d3d_UsedCard.info.zmode : 0);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d4,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, zbuffer ? d3d_UsedCard.info.zmode "
			": D3DZB_FALSE)"
		);
	}

	state = light && !d3d_balpha;
	device = d3d_Device;
	result = ((D3D_STATE_METHOD) (*(int**) device)[22])(device, 0xe, state);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_d3d.c",
			0x4d5,
			"d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, zbuffer && !d3d_balpha)"
		);
	}

	d3d_BlendDisablesZWrite = light;
	d3d_AlternateBlend = fog;
}

/* ADDRESS: GOLD 0x00438780 */
/* ADDRESS: GOLDDE 0x00438780 */
void d3d_EndScene(void)
{
	int result;
	void* device;

	device = d3d_Device;
	result = ((int(__stdcall*)(void*))(*(void***) device)[10])(device);
	d3d_LastResult = result;
	if (result != 0) {
		d3d_LogResultError("D:\\develop\\Units\\d3\\d3_d3d.c", 0x4f0, "d3d_Device->lpVtbl->EndScene(d3d_Device)");
	}
}

/* Inferred name: preserves Gold's cached blending and alpha-test transitions. */
/* ADDRESS: GOLD 0x004387b0 */
/* ADDRESS: GOLDDE 0x004387b0 */
void d3d_SetBlendAndAlphaState(unsigned char blend, unsigned char additive, unsigned char test)
{
	int enabled;

	if (blend || additive) {
		if (d3d_balpha == 0) {
			SET_BLEND_STATE(
				0x2f,
				0x10,
				0x505,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZBIAS, 16)")
			);
			if (d3d_BlendDisablesZWrite) {
				SET_BLEND_STATE(
					0xe,
					0,
					0x507,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, FALSE)")
				);
			}
			SET_BLEND_STATE(
				0x1b,
				1,
				0x508,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE)")
			);
			if (d3d_UsedCard.info.stippleOnly) {
				SET_BLEND_STATE(
					0x21,
					1,
					0x50a,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_STIPPLEDALPHA, TRUE)")
				);
			}
			d3d_balpha = 1;
		}
		if (additive) {
			if (d3d_AdditiveBlend == 0) {
				SET_BLEND_STATE(
					0x14,
					d3d_UsedCard.info.glow_destblend,
					0x50f,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, "
						   "d3d_UsedCard.info.glow_destblend)")
				);
				SET_BLEND_STATE(
					0x13,
					d3d_UsedCard.info.glow_srcblend,
					0x510,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, "
						   "d3d_UsedCard.info.glow_srcblend)")
				);
				if (d3d_AlternateBlend) {
					SET_BLEND_STATE(
						0x1c,
						0,
						0x512,
						((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, FALSE)")
					);
				}
				d3d_AdditiveBlend = 1;
			}
		}
		else {
			SET_BLEND_STATE(
				0x14,
				d3d_UsedCard.info.trans_destblend,
				0x517,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, "
					   "d3d_UsedCard.info.trans_destblend)")
			);
			SET_BLEND_STATE(
				0x13,
				d3d_UsedCard.info.trans_srcblend,
				0x518,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, "
					   "d3d_UsedCard.info.trans_srcblend)")
			);
			if (d3d_AlternateBlend) {
				SET_BLEND_STATE(
					0x1c,
					1,
					0x51a,
					((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, TRUE)")
				);
			}
			d3d_AdditiveBlend = 0;
		}
	}
	else if (d3d_balpha != 0) {
		SET_BLEND_STATE(
			0x2f,
			0,
			0x520,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZBIAS, 0)")
		);
		if (d3d_BlendDisablesZWrite) {
			SET_BLEND_STATE(
				0xe,
				1,
				0x522,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, TRUE)")
			);
		}
		SET_BLEND_STATE(
			0x1b,
			0,
			0x523,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHABLENDENABLE, FALSE)")
		);
		if (d3d_UsedCard.info.stippleOnly) {
			SET_BLEND_STATE(
				0x21,
				0,
				0x525,
				((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_STIPPLEDALPHA, FALSE)")
			);
		}
		SET_BLEND_STATE(
			0x14,
			1,
			0x526,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_ZERO)")
		);
		SET_BLEND_STATE(
			0x13,
			2,
			0x527,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE)")
		);
		d3d_balpha = 0;
		d3d_AdditiveBlend = 0;
	}
	if (test != d3d_ColorKeyMode) {
		SET_BLEND_STATE(
			0x29,
			test,
			0x52c,
			((int) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_COLORKEYENABLE, colorkey)")
		);
		d3d_ColorKeyMode = test;
	}
	enabled = test != 0 && d3d_balpha == 0;
	if (enabled != d3d_ColorKeyEnabled) {
		SET_BLEND_STATE(
			0xf,
			test != 0 && d3d_balpha == 0,
			0x531,
			((
				int
			) "d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHATESTENABLE, colorkey && !d3d_balpha)")
		);
		if (test != 0) {
			unsigned char blending;

			blending = d3d_balpha;
			d3d_ColorKeyEnabled = 1;
			if (blending != 0) {
				d3d_ColorKeyEnabled = 0;
			}
		}
		else {
			d3d_ColorKeyEnabled = 0;
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00436aa0 */
/* ADDRESS: GOLDDETL 0x0042ffc0 */
void d3_ResetRenderStates(unsigned char* flags)
{
	float m[16];
	int copy_size;
	float f;

	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8e, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1a, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9c, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9d, 1);
	f = 0.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9e, *(int*) &f);
	f = 0.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9f, *(int*) &f);
	f = 1.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0xa0, *(int*) &f);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x30, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8c, 3);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x19, 5);
	if ((flags != 0 && (*flags & 2) != 0) || d3_AnisotropicFilterEnabled != 0) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 3);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x15, d3d_CapsMaxAnisotropy);
	}
	else {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 1);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 2);
	}
	if (flags != 0) {
		d3_AnisotropicFilterEnabled = ((*flags >> 1) & 1);
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 4, 3);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 5, 2);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 6, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 1, 4);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 2, 2);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 3, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1b, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 2);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0xf, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0xb, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x18, 0);
	d3_RenderAmbientOnly = 0;
	d3_AdditiveBlendActive = 0;
	d3_AlphaTestActive = 0;
	d3_ScenePassFogActive = 0;
	d3_SphereEnvMapActive = 0;
	m[0] = 0.5f;
	m[1] = 0.0f;
	m[2] = 0.0f;
	m[3] = 0.0f;
	m[4] = 0.0f;
	m[5] = 0.5f;
	m[6] = 0.0f;
	m[7] = 0.0f;
	m[8] = 0.0f;
	m[9] = 0.0f;
	m[10] = 1.0f;
	m[11] = 0.0f;
	m[12] = 0.5f;
	m[13] = 0.5f;
	m[14] = 0.0f;
	m[15] = 1.0f;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x10, m);
	if (flags == 0) {
		return;
	}
	copy_size = 8;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (&d3_RenderQualityFlags);
		const char* copy_src_ = (const char*) (flags);
		int copy_len_ = (int) (copy_size);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
        mov edi, offset d3_RenderQualityFlags ; edi = destination
        mov esi, flags                        ; esi = source
        mov ebx, copy_size                    ; ebx = byte count
        lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
        and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx                          ; bytes left after the head
        jle short L436aa0copy                 ; too short for the aligned path: do it all bytewise
        rep movsb                             ; copy one byte at a time
        mov ecx, ebx                          ; ecx = bytes after the head
        and ebx, 3                            ; ebx = tail bytes
        shr ecx, 2                            ; ecx = whole dwords
        rep movsd                             ; copy four bytes at a time
    L436aa0copy:
        add ecx, ebx                          ; ecx = remaining bytes
        rep movsb                             ; copy one byte at a time
    }
#endif
}
#pragma optimize("", on)

/* Sets the viewport and the perspective projection, skipping whichever of
 * the two did not change since the last call. */
/* ADDRESS: GOLDTL 0x00436df0 */
/* ADDRESS: GOLDDETL 0x00430310 */
void d3_SetViewportAndProjection(
	float fov,
	float aspect,
	float width,
	float height,
	float x,
	float y,
	float znear,
	float zfar
)
{
	struct D3D_DEV_CTX* dev;

	dev = (d3_Direct3DDevice8);
	if (dev == 0) {
		return;
	}
	if (width != d3_CachedViewportWidth || height != d3_CachedViewportHeight || x != d3_CachedViewportX ||
		y != d3_CachedViewportY) {
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->width = width;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->height = height;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->min_z = 0.0f;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->max_z = 1.0f;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->x = x;
		((struct D3D_VIEWPORT8*) d3_D3DViewport)->y = y;
		dev->vtbl->SetViewport(dev, d3_D3DViewport);
		d3_CachedViewportWidth = width;
		d3_CachedViewportHeight = height;
		d3_CachedViewportX = x;
		d3_CachedViewportY = y;
	}
	if (fov != d3_CachedProjFov || aspect != d3_CachedProjAspect || znear != d3_CachedProjZNear ||
		zfar != d3_CachedProjZFar) {
		D3DXMatrixPerspectiveFovLH(d3_ProjectionMatrix, fov, aspect, znear, zfar);
		((struct D3D_DEV_CTX*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 3, d3_ProjectionMatrix);
		d3_CachedProjZNear = znear;
		d3_CachedProjZFar = zfar;
		d3_CachedProjAspect = aspect;
		d3_CachedProjFov = fov;
	}
}

/* ADDRESS: GOLDTL 0x00436f70 */
/* ADDRESS: GOLDDETL 0x00430490 */
void d3_SetZEnableMode(char on)
{
	if (((void**) d3_Direct3DDevice8) != 0 && (d3d_CapsRasterCaps & 0x40000) != 0 &&
		on != (*(char*) &d3_WBufferEnabled)) {
		((Fn3) ((void**) *((void**) d3_Direct3DDevice8))[0xc8 / 4])(((void**) d3_Direct3DDevice8), 7, (on != 0) + 1);
		(*(char*) &d3_WBufferEnabled) = on;
	}
}

/* ADDRESS: GOLDTL 0x00436fb0 */
char d3_GetDefaultRenderResult(void)
{
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#pragma optimize("g", off)
#ifdef NOASM
/* ADDRESS: GOLDTL 0x00436fc0 */
void d3_ShutdownFinalNoop(void)
{
}
#else
/* ADDRESS: GOLDTL 0x00436fc0 */
__declspec(naked) void d3_ShutdownFinalNoop(void)
{
	__asm { ret }
}
#endif
#pragma optimize("", on)

#endif

/* ADDRESS: GOLDTL 0x00436fd0 */
/* ADDRESS: GOLDDETL 0x004304d0 */
void d3_FilterTextureMipMaps(void* p)
{
	D3DXFilterTexture(p, 0, -1, -1);
}

/* Loads a texture file through the VFS into a managed Direct3D texture,
 * scaled down by the texture detail shift. */
/* ADDRESS: GOLDTL 0x00436ff0 */
/* ADDRESS: GOLDDETL 0x004304f0 */
void d3_LoadTextureFromFile(
	char* name,
	int format,
	struct D3DTexture8Com** tex,
	unsigned char mips,
	unsigned int width,
	unsigned int height
)
{
	char* buf;
	int size;
	int read;
	void* f;
	char msg[0x100];

	if (*tex != 0) {
		d3_LastReleaseRefCount = (*tex)->vtbl->Release(*tex);
		*tex = 0;
	}
	size = width * height * 4 + 0x1036;
	buf = m_alloc(size, "d3d:LoadTexture");
	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f != 0) {
		read = vfs_ReadData(buf, size, 1, f);
		if (read >= size) {
			sprintf(msg, "Memory size estimate for \"%s\" is too small!", name);
			ReportMessage(msg);
		}
		CloseVfsStream(f);
	}
	D3DXCreateTextureFromFileInMemoryEx(
		d3_Direct3DDevice8,
		buf,
		read,
		width >> (unsigned char) (*(unsigned int*) &d3_TextureMipSkip),
		height >> (unsigned char) (*(unsigned int*) &d3_TextureMipSkip),
		mips,
		0,
		format,
		1,
		0xffffffff,
		0xffffffff,
		0xff000000,
		0,
		0,
		tex
	);
	m_FreeTracked(buf);
}

/* ADDRESS: GOLDTL 0x00437110 */
/* ADDRESS: GOLDDETL 0x00430610 */
int d3_CreateDeviceTexture(
	int edge_length,
	int format,
	int usage,
	void** texture_out,
	unsigned char additional_mip_levels
)
{
	if (*texture_out != 0) {
		(*(int*) &d3_LastReleaseRefCount) = ((D3_TEXTURE_RELEASE_FN) (*(void***) *texture_out)[2])(*texture_out);
		*texture_out = 0;
	}
	return D3DXCreateTexture(
		d3_Direct3DDevice8,
		edge_length,
		edge_length,
		additional_mip_levels + 1,
		usage,
		format,
		~usage & 1,
		texture_out
	);
}

/* ADDRESS: GOLDTL 0x00437160 */
/* ADDRESS: GOLDDETL 0x00430660 */
void d3_BeginScenePass(unsigned char fog, int color, char light)
{
	((D3_SCENE_METHOD_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->unk_00[34])((d3_Direct3DDevice8));
	((D3_TEXTURE_SET_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_texture_stage_state[10])((d3_Direct3DDevice8), 0, 0);
	d3_SetScaledMaterial(1.0f, (float*) &(*(char*) &d3_SceneAmbientColor), 0, 0);
	d3_CachedMaterialAlpha = 1.0f;
	d3_CachedMaterialColor = 0;
	d3_CachedMaterialFlags = 0;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1c, fog);
	if (fog) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x22, color);
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		->vtbl->SetRenderState((d3_Direct3DDevice8), 7, light ? ((*(char*) &d3_WBufferEnabled) != 0) + 1 : 0);
	if (light) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((d3_Direct3DDevice8), 0xe, light && d3_RenderAmbientOnly == 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, d3_RenderAmbientOnly ? 0x10 : 0);
	}
	d3_ScenePassFogActive = fog;
	d3_LightingEnabled = light;
}

/* ADDRESS: GOLDTL 0x00437270 */
/* ADDRESS: GOLDDETL 0x00430770 */
void d3_EndScenePass(void)
{
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xc8 / 4])(((void**) d3_Direct3DDevice8), 0x1c, 0);
	(*(char*) &d3_ScenePassFogActive) = 0;
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(((void**) d3_Direct3DDevice8), 0, 0);
	((Fn3) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x154 / 4])(((void**) d3_Direct3DDevice8), 0, 0);
	((Fn4) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x14c / 4])(((void**) d3_Direct3DDevice8), 0, 0, 0);
	((Fn1) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x8c / 4])(((void**) d3_Direct3DDevice8));
}

/* ADDRESS: GOLDTL 0x004372d0 */
/* ADDRESS: GOLDDETL 0x004307d0 */
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
)
{
	float f;
	unsigned char b;

	f = (float) alpha * (1.0f / 255.0f);
	if (alpha < 0xff || (flags & 1) != 0) {
		if (d3_RenderAmbientOnly == 0) {
			if (d3_LightingEnabled) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x2f, 0x10);
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xe, 0);
			}
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1b, 1);
			d3_RenderAmbientOnly = 1;
		}
		if ((flags & 1) != 0 && d3_AdditiveBlendActive == 0) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 2);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 2);
			if (d3_ScenePassFogActive) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1c, 0);
			}
			d3_AdditiveBlendActive = 1;
		}
		else if ((flags & 1) == 0) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 6);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 5);
			if (d3_ScenePassFogActive) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1c, 1);
			}
			d3_AdditiveBlendActive = 0;
		}
	}
	else if (d3_RenderAmbientOnly != 0) {
		if (d3_LightingEnabled) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x2f, 0);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xe, 1);
		}
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1b, 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 1);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 2);
		d3_RenderAmbientOnly = 0;
		d3_AdditiveBlendActive = 0;
	}
	if (f != d3_CachedMaterialAlpha || color != d3_CachedMaterialColor) {
		d3_SetScaledMaterial((float) alpha * (1.0f / 255.0f), (float*) &d3_SceneAmbientColor, color, flags & 1);
		d3_CachedMaterialAlpha = f;
		d3_CachedMaterialFlags = flags;
		d3_CachedMaterialColor = color;
	}
	if (test != d3_AlphaTestActive) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xf, test);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 4, test ? 4 : 3);
		d3_AlphaTestActive = test;
	}
	if (test) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState(d3_Direct3DDevice8, 0x18, d3_RenderAmbientOnly ? 0 : 0xbf);
	}
	if (cull != d3_CullDisabled) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState(d3_Direct3DDevice8, 0x16, cull ? 1 : (d3_ReflectionPassActive ? 2 : 3));
		d3_CullDisabled = cull;
	}
	b = (flags >> 1) & 1;
	if (b != d3_SphereEnvMapActive) {
		d3_SphereEnvMapActive = b;
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 0xb, b ? 0x30000 : 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 0x18, d3_SphereEnvMapActive ? 2 : 0);
	}
}

/* Writes the Direct3D display options to the registry. */
/* ADDRESS: GOLDTL 0x004375e0 */
void d3_SaveDisplayOptions(unsigned char flags, int fill, const char* key)
{
	int h;
	char mode[0x100];

	h = io_OpenRegistryKey(key, 2);
	if (h == -1) {
		return;
	}
	io_WriteRegistryDword(h, "d3d_beautiful", (flags >> 1) & 1);
	switch (fill) {
	case 1:
		strcpy(mode, "D3DFILL_POINT");
		break;
	case 2:
		strcpy(mode, "D3DFILL_WIREFRAME");
		break;
	case 3:
		strcpy(mode, "D3DFILL_SOLID");
		break;
	default:
		strcpy(mode, "");
		break;
	}
	io_WriteRegistryString(h, (int) "d3d_fillmode", mode);
	io_WriteRegistryDword(h, "d3_mirrors", flags & 1);
	io_WriteRegistryDword(h, "d3d_shadows", (flags >> 2) & 7);
	io_WriteRegistryDword(h, "d3d_registry_version", 3);
	io_CloseRegistryKey(h);
}

/* Reads the Direct3D display options from the registry over the defaults. */
/* ADDRESS: GOLDTL 0x00437710 */
char d3_LoadDisplayConfigFromRegistry(D3_DISPLAY_CONFIG* cfg, const char* key, D3_DISPLAY_CONFIG* def)
{
	int v;
	int n;
	int h;
	char mode[0x100];

	if (cfg != def) {
		n = sizeof(D3_DISPLAY_CONFIG);
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C fill/copy probes did not emit the prelude
		 * (archived docs/msvc6-allocator.md Finding 19).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (cfg);
			const char* copy_src_ = (const char*) (def);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, cfg         ; edi = destination
			mov esi, def         ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
	}
	h = io_OpenRegistryKey(key, 1);
	if (h != -1) {
		v = io_ReadRegistryDword(h, (int) "d3d_registry_version");
		if (v != 3) {
			io_CloseRegistryKey(h);
		}
		else {
			if (io_TryReadRegistryDword(h, (int) "d3d_beautiful", &v) != 0) {
				cfg->beautiful = v;
			}
			if (io_ReadRegistryString(h, "d3d_fillmode", mode) != 0) {
				if (strcmpi(mode, "D3DFILL_POINT") == 0) {
					cfg->fill = 1;
				}
				else if (strcmpi(mode, "D3DFILL_WIREFRAME") == 0) {
					cfg->fill = 2;
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				else if (strcmpi(mode, "D3DFILL_SOLID") == 0) {
					cfg->fill = 3;
				}
				else {
					cfg->fill = 3;
				}
			}
			if (io_TryReadRegistryDword(h, (int) "d3_mirrors", &v) != 0) {
				cfg->mirrors = v;
			}
			if (io_TryReadRegistryDword(h, (int) "d3d_shadows", &v) != 0) {
				cfg->shadows = v;
			}
			io_CloseRegistryKey(h);
			return 1;
		}
	}
	return 0;
}

#endif

/* --- d3_each.c --- */

/* Offsets of the links to the next, the parent and the first child object and of the flags */
#if defined(REBREW_GOLD)
#define OBJECT_NEXT 0x1f0
#define OBJECT_PARENT 0x1f8
#define OBJECT_CHILD 0x1fc
#define OBJECT_LIST_FLAGS 0x210
#else
#undef OBJECT_NEXT
#define OBJECT_NEXT 0x1f4
#define OBJECT_PARENT 0x1fc
#define OBJECT_CHILD 0x200
#undef OBJECT_LIST_FLAGS
#define OBJECT_LIST_FLAGS 0x214
#endif

/* ADDRESS: GOLD 0x00438c30 */
/* ADDRESS: GOLDTL 0x00437890 */
/* ADDRESS: GOLDDETL 0x00430ae0 */
/* ADDRESS: GOLDDE 0x00438c30 */
char* d3_GetNextSceneNode(char* node)
{
	int mode;

	mode = *(int*) (node + OBJECT_PARENT);
	node = *(char**) (node + OBJECT_NEXT);
	if (mode == 0) {
		while (node != 0 && (node[OBJECT_LIST_FLAGS] & 1) == 0) {
			node = *(char**) (node + OBJECT_NEXT);
		}
	}
	return node;
}

/* ADDRESS: GOLD 0x00438c60 */
/* ADDRESS: GOLDTL 0x004378c0 */
/* ADDRESS: GOLDDETL 0x00430b10 */
/* ADDRESS: GOLDDE 0x00438c60 */
char d3_MatchObjectTypeMask(int which, unsigned int flags)
{
	switch (which) {
	case 0:
		return (flags & 0x20) == 0x20;
	case d3_OBJECT_CAMERA:
		return (flags & 1) == 1;
	case d3_OBJECT_MODEL:
		return (flags & 0x40) == 0x40;
	case d3_OBJECT_HIDDEN:
		return (flags & 0x80) == 0x80;
	case 2:
		return (flags & 0x100) == 0x100;
	case 5:
		return (flags & 2) == 2;
	case 6:
		return (flags & 4) == 4;
	case 7:
		return (flags & 8) == 8;
	case 8:
		return (flags & 0x10) == 0x10;
	}
	return 0;
}

/* Walks a scene subtree and calls cb(node, ctx) for every node whose type
 * matches the flags; stops and returns 0 when cb returns 0. */
/* ADDRESS: GOLD 0x00438d40 */
/* ADDRESS: GOLDTL 0x004379a0 */
/* ADDRESS: GOLDDETL 0x00430bf0 */
/* ADDRESS: GOLDDE 0x00438d40 */
char(d3_VisitSceneObjects)(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx)
{
	char* n;
	char ok;

	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			ok = 1;
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				ok = cb(node, ctx);
				if (!ok) {
					return 0;
				}
			}
			if (*(char**) (node + OBJECT_CHILD) != 0 && (ok & 0x80) == 0) {
				ok = d3_VisitSceneObjects(scene, *(char**) (node + OBJECT_CHILD), flags & ~0x200, cb, ctx);
			}
			if (!ok) {
				return 0;
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + OBJECT_NEXT);
			if (node == 0) {
				break;
			}
		} while (!(node[OBJECT_LIST_FLAGS] & 1));
	}
	else {
		if (scene == (char*) d3_ActiveScene) {
			*(int*) (scene + 0x80) = *(int*) &d3_ObjectListHead;
			*(int*) (scene + 0x84) = *(int*) &d3_SceneRootSentinelTail;
			*(int*) (scene + 0xa4) = *(int*) &d3_SceneRenderListHead;
			*(int*) (scene + 0xa8) = *(int*) &d3_SceneRenderListTail;
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_SceneRootSentinel; n = *(char**) (n + OBJECT_NEXT)) {
			if (!d3_VisitSceneObjects(scene, n, flags, cb, ctx)) {
				return 0;
			}
		}
	}
	return 1;
}

/* Walks a scene subtree and calls cb for every node whose type matches the
 * flags; flag 0x200 limits the walk to the given node. */
/* ADDRESS: GOLDTL 0x00437ac0 */
/* ADDRESS: GOLDDETL 0x00430d10 */
/* ADDRESS: GOLD 0x00438e60 */
/* ADDRESS: GOLDDE 0x00438e60 */
char d3_TraverseSceneObjects(char* scene, char* node, unsigned int flags, void (*cb)(char*))
{
	char* n;

	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				cb(node);
			}
			if (*(char**) (node + OBJECT_CHILD) != 0) {
				d3_TraverseSceneObjects(scene, *(char**) (node + OBJECT_CHILD), flags & ~0x200, cb);
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + OBJECT_NEXT);
			if (node == 0) {
				break;
			}
		} while (!(node[OBJECT_LIST_FLAGS] & 1));
	}
	else {
		if (scene == ((char*) d3_ActiveScene)) {
			*(int*) (scene + 0x80) = (*(int*) &d3_ObjectListHead);
			*(int*) (scene + 0x84) = (*(int*) &d3_SceneRootSentinelTail);
			*(int*) (scene + 0xa4) = (*(int*) &d3_SceneRenderListHead);
			*(int*) (scene + 0xa8) = (*(int*) &d3_SceneRenderListTail);
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_SceneRootSentinel; n = *(char**) (n + OBJECT_NEXT)) {
			d3_TraverseSceneObjects(scene, n, flags, cb);
		}
	}
	return 1;
}

/* --- d3_ProjectObjectVertices.c --- */
#if defined(REBREW_GOLD)
extern char d3_FogEnabled;
extern unsigned char g_633450;
extern volatile float g_fc294c;
extern float d3_FogInvRange;
extern float d3_FogStart;
extern float d3_FogStartSquared;
extern float d3_ProjectionScaleY;
extern float d3_ProjectionDist;
extern float d3_ViewportCenterY;

/* ADDRESS: GOLD 0x00438f60 */
/* ADDRESS: GOLDDE 0x00438f60 */
void d3_ProjectObjectVertices(char* object)
{
	char* mesh;
	char* vertex;
	char* face;
	char* b;
	char* c;
	unsigned int count;
	unsigned int i;
	unsigned int color;
	unsigned char flags;
	double inverse;
	double fog;

	mesh = *(char**) (object + 0x1cc);
	count = *(unsigned int*) (mesh + 8);
	if (g_633450) {
		if (d3_FogEnabled) {
			vertex = *(char**) mesh;
			for (i = count; i > 0; --i, vertex += 0x50) {
				if ((vertex[0x4c] & 0x80) == 0) {
					continue;
				}
				inverse = 1.0f / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = d3_ProjectionDist * *(float*) vertex * inverse + d3_ViewportCenterX;
				*(float*) (vertex + 0x14) =
					*(volatile float*) &d3_ProjectionScaleY * *(float*) (vertex + 4) * inverse + d3_ViewportCenterY;
				*(int*) (vertex + 0x40) = *(int*) (vertex + 0x44);
				*(float*) (vertex + 0x1c) = inverse;
				fog = *(float*) (vertex + 8);
				g_fc294c =
					*(float*) (vertex + 4) * *(float*) (vertex + 4) + *(float*) vertex * *(float*) vertex + fog * fog;
				if (g_fc294c > d3_FogStartSquared) {
					fog = (sqrt(g_fc294c) - d3_FogStart) * *(float*) &d3_FogInvRange;
					if (255.0 < fog) {
						fog = 255.0;
					}
					fog = 255.0 - fog;
				}
				else {
					fog = 255.0;
				}
				*(unsigned char*) (vertex + 0x4f) = (int) fog;
			}
		}
		else {
			vertex = *(char**) mesh;
			for (i = count; i > 0; --i, vertex += 0x50) {
				if ((vertex[0x4c] & 0x80) == 0) {
					continue;
				}
				inverse = 1.0f / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = d3_ProjectionDist * *(float*) vertex * inverse + d3_ViewportCenterX;
				*(float*) (vertex + 0x14) =
					*(volatile float*) &d3_ProjectionScaleY * *(float*) (vertex + 4) * inverse + d3_ViewportCenterY;
				*(int*) (vertex + 0x40) = *(int*) (vertex + 0x44);
				*(float*) (vertex + 0x1c) = inverse;
			}
		}
		if (*(int*) (object + 0x218) >= 5) {
			if (*(int*) (object + 0x218) == 8) {
				color = 0x1f1fff;
			}
			else {
				color = ((unsigned int) (unsigned char) (int) *(float*) (object + 0x5c) << 16) |
						((unsigned int) (unsigned char) (int) *(float*) (object + 0x60) << 8) |
						(unsigned char) (int) *(float*) (object + 0x64);
			}
			mesh = *(char**) (object + 0x1cc);
			vertex = *(char**) mesh;
			for (; count > 0; --count, vertex += 0x50) {
				*(unsigned int*) (vertex + 0x40) = color;
			}
		}
	}
	else {
		vertex = *(char**) mesh;
		for (i = count; i > 0; --i, vertex += 0x50) {
			if ((vertex[0x4c] & 0x80) == 0) {
				continue;
			}
			inverse = 1.0f / *(float*) (vertex + 8);
			vertex[0x42] = (unsigned char) vertex[0x46] >> 2;
			*(float*) (vertex + 0x10) = d3_ProjectionDist * *(float*) vertex * inverse + d3_ViewportCenterX;
			*(float*) (vertex + 0x14) =
				*(volatile float*) &d3_ProjectionScaleY * *(float*) (vertex + 4) * inverse + d3_ViewportCenterY;
			*(float*) (vertex + 0x1c) = inverse;
		}
	}
	mesh = *(char**) (object + 0x1cc);
	i = *(unsigned int*) (mesh + 0xc);
	face = *(char**) (mesh + 4);
	for (; i > 0; --i, face += 0x28) {
		flags = face[0x24];
		if (flags & 0x80) {
			vertex = *(char**) face;
			b = *(char**) (face + 4);
			c = *(char**) (face + 8);
			if (flags & 0x10) {
				flags |= 0x40;
			}
			else {
				if (!((*(float*) (vertex + 0x14) - *(float*) (c + 0x14)) *
						  (*(float*) (vertex + 0x10) - *(float*) (b + 0x10)) <
					  (*(float*) (vertex + 0x10) - *(float*) (c + 0x10)) *
						  (*(float*) (vertex + 0x14) - *(float*) (b + 0x14))) ||
					(face[0x26] & 4)) {
					continue;
				}
				flags &= 0x7f;
			}
			face[0x24] = flags;
		}
	}
}
#endif

/* --- d3_view_frustum.c --- */
#if defined(REBREW_GOLD)
extern float d3_FrustumCornerRays[20];
extern float d3_FrustumPlanes[24];
extern float d3_FrameMinDepth;
#include <math.h>

/* ADDRESS: GOLD 0x004391d0 */
/* ADDRESS: GOLDDE 0x004391d0 */
void d3_UpdateViewFrustum(void)
{
	typedef struct FrustumPlaneSet {
		int count;
		char flag;
		char pad05[3];
		float planes[6][4];
	} FrustumPlaneSet;
	extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
	double angle_x;
	double angle_y;
	double D3C_27_s;
	double c;
	float fc;
	float a[3];
	float m[16];
	unsigned int mask;
	unsigned int bits;
	int count;
	int n;
	FrustumPlaneSet* entry;

	angle_x = atan2((d3_ViewportHalfWidth), (d3_ProjectionDist));
	(d3_FrustumHalfFovX) = angle_x;
	D3C_27_s = sin(angle_x);
	c = cos(angle_x);
	fc = c;
	d3_FrustumPlanes[0] = fc;
	d3_FrustumPlanes[1] = 0.0f;
	d3_FrustumPlanes[2] = D3C_27_s;
	d3_FrustumPlanes[3] = (-2e-6f);
	fc = -c;
	d3_FrustumPlanes[4] = fc;
	d3_FrustumPlanes[5] = 0.0f;
	d3_FrustumPlanes[6] = D3C_27_s;
	d3_FrustumPlanes[7] = 2e-6f;
	angle_y = atan2((d3_ViewportHalfHeight), -(d3_ProjectionScaleY));
	(d3_FrustumHalfFovY) = angle_y;
	d3_FrustumPlanes[8] = 0.0f;
	D3C_27_s = sin(angle_y);
	c = cos(angle_y);
	fc = c;
	d3_FrustumPlanes[9] = fc;
	d3_FrustumPlanes[10] = D3C_27_s;
	d3_FrustumPlanes[11] = 2e-6f;
	d3_FrustumPlanes[12] = 0.0f;
	fc = -c;
	d3_FrustumPlanes[13] = fc;
	d3_FrustumPlanes[14] = D3C_27_s;
	d3_FrustumPlanes[15] = (-2e-6f);
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[0] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[1] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[2] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[4] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[5] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[6] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[8] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[9] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[10] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[12] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[13] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[14] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	d3_FrustumCornerRays[16] = 0.0f;
	d3_FrustumCornerRays[17] = 0.0f;
	d3_FrustumCornerRays[18] = 1.0f;
	d3_FrustumPlanes[16] = 0.0f;
	d3_FrustumPlanes[17] = 0.0f;
	d3_FrustumPlanes[18] = 1.0f;
	d3_FrustumPlanes[19] = (d3_ViewportZNear);
	fc = -d3_ViewportZFar;
	d3_FrustumPlanes[20] = 0.0f;
	d3_FrustumPlanes[21] = 0.0f;
	d3_FrustumPlanes[22] = -1.0f;
	d3_FrustumPlanes[23] = fc;

	for (mask = 0; mask < 64; ++mask) {
		entry = (FrustumPlaneSet*) &d3_FrustumPlaneSets[mask];
		count = 0;
		for (bits = mask; bits > 0; bits >>= 1) {
			if (bits & 1) {
				++count;
			}
		}
		entry->count = count;
		entry->flag = 0;
		n = 0;
		if (mask & 1) {
			entry->planes[n][0] = d3_FrustumPlanes[0];
			entry->planes[n][1] = d3_FrustumPlanes[1];
			entry->planes[n][2] = d3_FrustumPlanes[2];
			entry->planes[n][3] = d3_FrustumPlanes[3];
			++n;
		}
		if (mask & 2) {
			entry->planes[n][0] = d3_FrustumPlanes[4];
			entry->planes[n][1] = d3_FrustumPlanes[5];
			entry->planes[n][2] = d3_FrustumPlanes[6];
			entry->planes[n][3] = d3_FrustumPlanes[7];
			++n;
		}
		if (mask & 4) {
			entry->planes[n][0] = d3_FrustumPlanes[8];
			entry->planes[n][1] = d3_FrustumPlanes[9];
			entry->planes[n][2] = d3_FrustumPlanes[10];
			entry->planes[n][3] = d3_FrustumPlanes[11];
			++n;
		}
		if (mask & 8) {
			entry->planes[n][0] = d3_FrustumPlanes[12];
			entry->planes[n][1] = d3_FrustumPlanes[13];
			entry->planes[n][2] = d3_FrustumPlanes[14];
			entry->planes[n][3] = d3_FrustumPlanes[15];
			++n;
		}
		if (mask & 16) {
			entry->planes[n][0] = d3_FrustumPlanes[16];
			entry->planes[n][1] = d3_FrustumPlanes[17];
			entry->planes[n][2] = d3_FrustumPlanes[18];
			entry->planes[n][3] = d3_FrustumPlanes[19];
			++n;
		}
		if (mask & 32) {
			entry->planes[n][0] = d3_FrustumPlanes[20];
			entry->planes[n][1] = d3_FrustumPlanes[21];
			entry->planes[n][2] = d3_FrustumPlanes[22];
			entry->planes[n][3] = d3_FrustumPlanes[23];
			++n;
		}
	}
}

/* ADDRESS: GOLD 0x00439650 */
/* ADDRESS: GOLDDE 0x00439650 */
unsigned char d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
{
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} D3C_27_s;
	} f;
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} D3C_27_s;
	} common;
	union {
		unsigned char b;
		struct {
			unsigned char b0 : 1;
			unsigned char b1 : 1;
			unsigned char b2 : 1;
			unsigned char b3 : 1;
			unsigned char b4 : 1;
			unsigned char b5 : 1;
			unsigned char b6 : 1;
			unsigned char b7 : 1;
		} D3C_27_s;
	} flags;
	float lo;
	float hi;
	int i;
	float* q;

	flags.b = 0;
	common.b = 0x3f;
	q = p + 2;
	for (i = 8; i != 0; --i) {
		f.b = (q[0] * d3_FrustumPlanes[2] + q[-2] * d3_FrustumPlanes[0] + q[-1] * d3_FrustumPlanes[1] <
			   d3_FrustumPlanes[3]) &
			  1;
		f.D3C_27_s.b1 = q[0] * d3_FrustumPlanes[6] + q[-2] * d3_FrustumPlanes[4] + q[-1] * d3_FrustumPlanes[5] <
						d3_FrustumPlanes[7];
		f.D3C_27_s.b2 = q[0] * d3_FrustumPlanes[10] + q[-2] * d3_FrustumPlanes[8] + q[-1] * d3_FrustumPlanes[9] <
						d3_FrustumPlanes[11];
		f.D3C_27_s.b3 = q[0] * d3_FrustumPlanes[14] + q[-2] * d3_FrustumPlanes[12] + q[-1] * d3_FrustumPlanes[13] <
						d3_FrustumPlanes[15];
		f.D3C_27_s.b4 = (q[0] < d3_ViewportZNear);
		f.D3C_27_s.b5 = (q[0] > d3_ViewportZFar);
		flags.b |= f.b;
		common.b &= f.b;
		q += 0x14;
	}
	flags.D3C_27_s.b6 = (common.b != 0);
	if ((flags.b & 0x40) == 0) {
		lo = 1e10f;
		hi = -1e10f;
		q = p + 2;
		for (i = 8; i != 0; --i) {
			if (!(q[0] > lo)) {
				double z = q[0];
				lo = (float) z;
			}
			if (!((double) q[0] < hi)) {
				hi = (double) q[0];
			}
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(d3_FrameMinDepth < lo)) {
				d3_FrameMinDepth = lo;
			}
		}
		if (pmax) {
			*pmax = hi;
			d3_FrameMaxDepth = d3_FrameMaxDepth > hi ? d3_FrameMaxDepth : hi;
		}
	}
	return flags.b;
}

#else
#include <math.h>

double atan2(double, double);
double sin(double);
double cos(double);

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float d3_FrustumCornerRays[19];

typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} MaskBits;

typedef union {
	unsigned char b;
	MaskBits D3C_27_s;
} Mask;

/* Rebuilds the view frustum: the four side planes from the half-angles of the
 * viewport, the four corner rays and the near and far planes. */
/* ADDRESS: GOLDTL 0x00437bc0 */
/* ADDRESS: GOLDDETL 0x00430e10 */
void d3_UpdateViewFrustum(void)
{
	double angle_x;
	double angle_y;
	double D3C_27_s;
	double c;
	float fc;
	float a[3];
	float m[16];

	angle_x = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	d3_FrustumHalfFovX = angle_x;
	D3C_27_s = sin(angle_x);
	c = cos(angle_x);
	fc = c;
	d3_FrustumPlanes[0] = fc;
	d3_FrustumPlanes[1] = 0.0f;
	d3_FrustumPlanes[2] = D3C_27_s;
	d3_FrustumPlanes[3] = -1e-7f;
	fc = -c;
	d3_FrustumPlanes[4] = fc;
	d3_FrustumPlanes[5] = 0.0f;
	d3_FrustumPlanes[6] = D3C_27_s;
	d3_FrustumPlanes[7] = 1e-7f;
	angle_y = atan2(d3_ViewportHalfHeight, -d3_ProjectionScaleY);
	d3_FrustumHalfFovY = angle_y;
	d3_FrustumPlanes[8] = 0.0f;
	D3C_27_s = sin(angle_y);
	c = cos(angle_y);
	fc = c;
	d3_FrustumPlanes[9] = fc;
	d3_FrustumPlanes[10] = D3C_27_s;
	d3_FrustumPlanes[11] = 1e-7f;
	d3_FrustumPlanes[12] = 0.0f;
	fc = -c;
	d3_FrustumPlanes[13] = fc;
	d3_FrustumPlanes[14] = D3C_27_s;
	d3_FrustumPlanes[15] = -1e-7f;
	a[0] = -angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[0] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[1] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[2] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = -angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[4] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[5] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[6] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = -angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[8] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[9] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[10] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	a[0] = angle_y;
	a[1] = angle_x;
	a[2] = 0.0f;
	d3_BuildEulerRotationMatrix(a, m);
	d3_FrustumCornerRays[16] = 0.0f;
	d3_FrustumCornerRays[17] = 0.0f;
	d3_FrustumCornerRays[18] = 1.0f;
	d3_FrustumPlanes[16] = 0.0f;
	d3_FrustumPlanes[17] = 0.0f;
	d3_FrustumPlanes[18] = 1.0f;
	d3_FrustumPlanes[19] = d3_ViewportZNear;
	d3_FrustumPlanes[20] = 0.0f;
	d3_FrustumCornerRays[12] = m[0] * 0.0f + m[4] * 0.0f + m[8];
	d3_FrustumCornerRays[13] = m[1] * 0.0f + m[5] * 0.0f + m[9];
	d3_FrustumCornerRays[14] = m[2] * 0.0f + m[6] * 0.0f + m[10];
	d3_FrustumPlanes[23] = -d3_ViewportZFar;
	d3_FrustumPlanes[21] = 0.0f;
	d3_FrustumPlanes[22] = -1.0f;
}

/* Tests the eight corner rays against the four side planes and the near/far
 * depths. Returns the plane mask; bit 6 marks a corner outside every plane.
 * When the ray set is not culled, stores the extreme depths. */
/* ADDRESS: GOLDTL 0x00437ee0 */
/* ADDRESS: GOLDDETL 0x00431130 */
unsigned char d3_TestBoxAgainstFrustum(float* p, float* pmin, float* pmax)
{
	Mask f;
	Mask common;
	Mask flags;
	float lo;
	float hi;
	float* q;
	int i;

	flags.b = 0;
	common.b = 0x3f;
	q = p + 2;
	for (i = 0; i < 8; i++) {
		f.b = (d3_FrustumPlanes[0] * q[-2] + d3_FrustumPlanes[1] * q[-1] + d3_FrustumPlanes[2] * q[0] <
			   d3_FrustumPlanes[3]) &
			  1;
		f.D3C_27_s.b1 =
			(d3_FrustumPlanes[4] * q[-2] + d3_FrustumPlanes[5] * q[-1] + d3_FrustumPlanes[6] * q[0] <
			 d3_FrustumPlanes[7]);
		f.D3C_27_s.b2 =
			(d3_FrustumPlanes[8] * q[-2] + d3_FrustumPlanes[9] * q[-1] + d3_FrustumPlanes[10] * q[0] <
			 d3_FrustumPlanes[11]);
		f.D3C_27_s.b3 =
			(d3_FrustumPlanes[12] * q[-2] + d3_FrustumPlanes[13] * q[-1] + d3_FrustumPlanes[14] * q[0] <
			 d3_FrustumPlanes[15]);
		f.D3C_27_s.b4 = (q[0] < d3_ViewportZNear);
		f.D3C_27_s.b5 = (q[0] > d3_ViewportZFar);
		flags.b |= f.b;
		common.b &= f.b;
		q += 0x14;
	}
	flags.D3C_27_s.b6 = (common.b != 0);
	if ((flags.b & 0x40) == 0) {
		lo = 1e10f;
		hi = -1e10f;
		q = p + 2;
		for (i = 0; i < 8; i++) {
			if (!(q[0] > lo)) {
				double z = q[0];
				lo = (float) z;
			}
			if (!((double) q[0] < hi)) {
				hi = (double) q[0];
			}
			q += 0x14;
		}
		if (pmin) {
			*pmin = lo;
			if (!(d3_FrameMinDepth < lo)) {
				d3_FrameMinDepth = lo;
			}
		}
		if (pmax) {
			*pmax = hi;
			d3_FrameMaxDepth = d3_FrameMaxDepth > hi ? d3_FrameMaxDepth : hi;
		}
	}
	return flags.b;
}

#endif

/* --- d3_UpdateObjectCameraTransform.c --- */
void d3_BuildViewMatrix(char* object, int a, int b, float* output);
void d3_ComposeObserverMatrix(char* obj, char* a, int b, char* m);
float* __stdcall D3DXMatrixMultiply(float* out, const float* a, const float* b);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00439870 */
/* ADDRESS: GOLDDE 0x00439870 */
void d3_UpdateObjectCameraTransform(char* object, char* parent, int force)
{
	float matrix[16];
	char* source;
	char* destination;
	char* source2;
	char* destination2;
	if (!(object[0x212] & 0x80) || (char) force != 0) {
		d3_BuildViewMatrix(object, 0, 0, (float*) (*(char**) (object + 0x1ec) + 8));
		object[0x212] |= 0x80;
	}
	if ((object[0x213] & 1) && (char) force == 0 && *(char**) (*(char**) (object + 0x1ec) + 4) == parent) {
		return;
	}
	if (parent != 0 && !(object[0x210] & 0x80)) {
		force = 0x40;
		source = *(char**) (object + 0x1ec) + 8;
		destination = (char*) matrix;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (destination);
			const char* copy_src_ = (const char*) (source);
			int copy_len_ = (int) (force);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, destination     ; edi = destination
			mov esi, source          ; esi = source
			mov ebx, force           ; ebx = byte count
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short first_copy_end ; too short for the aligned path: do it all bytewise
			rep movsb                ; copy one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep movsd                ; copy four bytes at a time
		first_copy_end:
			add ecx, ebx             ; ecx = remaining bytes
			rep movsb                ; copy one byte at a time
		}
#endif
		matrix[12] = matrix[12] - *(float*) (parent + 0x4c);
		matrix[13] = matrix[13] - *(float*) (parent + 0x50);
		matrix[14] = matrix[14] - *(float*) (parent + 0x54);
		matrix[12] = matrix[12] - *(float*) (parent + 0x78);
		matrix[13] = matrix[13] - *(float*) (parent + 0x7c);
		matrix[14] = matrix[14] - *(float*) (parent + 0x80);
		d3_MultiplyAffineMatrices(matrix, (float*) (parent + 0x18c), (float*) (*(char**) (object + 0x1ec) + 0x48));
	}
	else {
		force = 0x40;
		source2 = *(char**) (object + 0x1ec) + 8;
		destination2 = *(char**) (object + 0x1ec) + 0x48;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (destination2);
			const char* copy_src_ = (const char*) (source2);
			int copy_len_ = (int) (force);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, destination2     ; edi = destination
			mov esi, source2          ; esi = source
			mov ebx, force            ; ebx = byte count
			lea ecx, [edi+edi*2]      ; ecx = 3 * destination
			and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx              ; bytes left after the head
			jle short second_copy_end ; too short for the aligned path: do it all bytewise
			rep movsb                 ; copy one byte at a time
			mov ecx, ebx              ; ecx = bytes after the head
			and ebx, 3                ; ebx = tail bytes
			shr ecx, 2                ; ecx = whole dwords
			rep movsd                 ; copy four bytes at a time
		second_copy_end:
			add ecx, ebx              ; ecx = remaining bytes
			rep movsb                 ; copy one byte at a time
		}
#endif
	}
	*(char**) (*(char**) (object + 0x1ec) + 4) = parent;
	object[0x213] |= 1;
}
#else
/* ADDRESS: GOLDTL 0x00438100 */
/* ADDRESS: GOLDDETL 0x00431350 */
void d3_UpdateObjectCameraTransform(char* obj, char* cam, char force)
{
	float m[16];
	int n;
	char* s;
	float* d;
	int n2;
	char* s2;
	char* d2;

	if (!(obj[0x216] & 0x20) || force) {
		d3_ComposeObserverMatrix(obj, 0, 0, *(char**) (obj + 0x1ec) + 8);
		obj[0x216] |= 0x20;
	}
	if ((obj[0x216] & 0x40) && !force && *(char**) (*(char**) (obj + 0x1ec) + 4) == cam) {
		return;
	}
	if (cam != 0 && !(obj[0x214] & 0x20)) {
		n = 0x40;
		s = *(char**) (obj + 0x1ec) + 8;
		d = m;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d);
			const char* copy_src_ = (const char*) (s);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		m[12] -= *(float*) (cam + 0x4c);
		m[13] -= *(float*) (cam + 0x50);
		m[14] -= *(float*) (cam + 0x54);
		m[12] -= *(float*) (cam + 0x78);
		m[13] -= *(float*) (cam + 0x7c);
		m[14] -= *(float*) (cam + 0x80);
		D3DXMatrixMultiply((float*) (*(char**) (obj + 0x1ec) + 0x48), m, (float*) (cam + 0x18c));
	}
	else {
		n2 = 0x40;
		s2 = *(char**) (obj + 0x1ec) + 8;
		d2 = *(char**) (obj + 0x1ec) + 0x48;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (d2);
			const char* copy_src_ = (const char*) (s2);
			int copy_len_ = (int) (n2);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, d2          ; edi = destination
			mov esi, s2          ; esi = source
			mov ebx, n2          ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
	}
	*(char**) (*(char**) (obj + 0x1ec) + 4) = cam;
	obj[0x216] |= 0x40;
}
#endif

/* --- d3_TestObjectFrustum.c --- */
#if defined(REBREW_GOLD)
typedef struct D3C_29_Res {
	unsigned char lo : 6;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} D3C_29_Res;

/* forward decl removed: d3_UpdateObjectCameraTransform defined above */
unsigned char d3_TestBoxAgainstFrustum(float*, float*, float*);
typedef float* (*GOLD_BOUNDS_QUERY)(char*, char*, char*);

/* ADDRESS: GOLD 0x004399e0 */
/* ADDRESS: GOLDDE 0x004399e0 */
D3C_29_Res d3_CalcObjectFrustumMask(char* object, char* model, int context)
{
	D3C_29_Res r;
	char* methods;
	float* corners;

	d3_UpdateObjectCameraTransform(object, (char*) context, 0);
	if (object[0x211] & 0x20) {
		r.lo = 0x3f;
		r.b6 = 0;
		return r;
	}
	corners = 0;
	if (model != 0 && (methods = *(char**) (model + 0x10)) != 0) {
		corners = (*(GOLD_BOUNDS_QUERY*) (methods + 0x1f4))(object, model, *(char**) (object + 0x1ec) + 0x48);
	}
	if (corners == 0) {
		r.b6 = 1;
		return r;
	}
	{
		unsigned char mask = d3_TestBoxAgainstFrustum(
			corners,
			(float*) (*(char**) (object + 0x1ec) + 0x88),
			(float*) (*(char**) (object + 0x1ec) + 0x8c)
		);
		return *(D3C_29_Res*) &mask;
	}
}
#else

/* SIZE 0x1 */
typedef struct D3C_29_Res {
	unsigned char lo : 6;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} D3C_29_Res;

typedef int (*D3_BBOX_QUERY_FN)(char*, char*, int);

unsigned char d3_TestBoxAgainstFrustum(float*, float*, float*);

/* ADDRESS: GOLDDETL 0x004314c0 */
D3C_29_Res d3_TestObjectFrustum(char* a, char* b, int c)
{
	D3C_29_Res r;
	char* t;
	int v;

	if ((a[0x215] & 0x10) != 0) {
		r.lo = 0x3f;
		r.b6 = 0;
		return r;
	}
	v = 0;
	if (b != 0 && (t = *(char**) (b + 0x318)) != 0) {
		v = (*(D3_BBOX_QUERY_FN*) (t + 0x1f0))(a, b, c);
	}
	if (v == 0) {
		r.b6 = 1;
		return r;
	}
	{
		unsigned char mask = d3_TestBoxAgainstFrustum(
			(float*) v,
			(float*) (*(char**) (a + 0x1ec) + 0x88),
			(float*) (*(char**) (a + 0x1ec) + 0x8c)
		);
		return *(D3C_29_Res*) &mask;
	}
}

#endif

#ifdef REBREW_GOLD
extern char d3_ClipVertices[];
typedef struct D3_CLIP_VERTEX {
	float x;
	float y;
	float z;
	float w;
	char pad10[0x1c];
	float f2c;
	char pad30[0x10];
	unsigned char b40;
	unsigned char b41;
	unsigned char b42;
	unsigned char b43;
	char pad44[0xb];
	unsigned char b4f;
} D3_CLIP_VERTEX;

/* --- d3_ClassifyMeshClipFlags.c --- */
#if defined(REBREW_GOLD)
typedef struct ClipVertex {
	float x;
	float y;
	float z;
	char pad[0x40];
	unsigned char outside_left : 1;
	unsigned char outside_right : 1;
	unsigned char outside_negative_y : 1;
	unsigned char outside_positive_y : 1;
	unsigned char outside_near : 1;
	unsigned char outside_far : 1;
	unsigned char unknown_bit_6 : 1;
	unsigned char accepted : 1;
	char pad2[3];
} ClipVertex;

typedef struct ClipVtx {
	char pad[0x4c];
	unsigned char flags;
	char pad2[3];
} ClipVtx;

typedef struct ClipFace {
	ClipVtx* vertices[3];
	char pad[0x18];
	unsigned char flags;
	char pad1;
	unsigned char flags2;
	char pad2;
} ClipFace;

/* ADDRESS: GOLD 0x00439a60 */
/* ADDRESS: GOLDDE 0x00439a60 */
void d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count)
{
	ClipVertex* vertex;
	ClipFace* face;
	ClipVtx* first_vertex;
	ClipVtx* second_vertex;
	ClipVtx* third_vertex;

	vertex = (ClipVertex*) vertices;
	while (vertex_count > 0) {
		*((char*) vertex + 0x4c) = 0;
		if (mask & 1) {
			vertex->outside_left =
				d3_FrustumPlanes[0] * vertex->x + d3_FrustumPlanes[2] * vertex->z < d3_FrustumPlanes[3];
		}
		if ((mask >> 1) & 1) {
			vertex->outside_right =
				d3_FrustumPlanes[4] * vertex->x + d3_FrustumPlanes[6] * vertex->z < d3_FrustumPlanes[7];
		}
		if ((mask >> 2) & 1) {
			vertex->outside_negative_y =
				d3_FrustumPlanes[9] * vertex->y + d3_FrustumPlanes[10] * vertex->z < d3_FrustumPlanes[11];
		}
		if ((mask >> 3) & 1) {
			vertex->outside_positive_y =
				d3_FrustumPlanes[13] * vertex->y + d3_FrustumPlanes[14] * vertex->z < d3_FrustumPlanes[15];
		}
		if ((mask >> 4) & 1) {
			vertex->outside_near = vertex->z < d3_ViewportZNear;
		}
		if ((mask >> 5) & 1) {
			vertex->outside_far = vertex->z > d3_ViewportZFar;
		}
		vertex++;
		vertex_count--;
	}
	face = (ClipFace*) faces;
	while (face_count > 0) {
		first_vertex = face->vertices[0];
		face->flags = 0;
		if (first_vertex != 0 && !(face->flags2 & 2)) {
			second_vertex = face->vertices[1];
			third_vertex = face->vertices[2];
			if (!(first_vertex->flags & second_vertex->flags & third_vertex->flags & 0x3f)) {
				face->flags = ((first_vertex->flags | second_vertex->flags | third_vertex->flags) & 0x3f) | 0x80;
				first_vertex->flags |= 0x80;
				second_vertex->flags |= 0x80;
				third_vertex->flags |= 0x80;
			}
		}
		face++;
		face_count--;
	}
}
#endif

/* Clips the vertex list in the first list buffer against the planes of planes
 * (Sutherland-Hodgman), alternating the two list buffers at 0xfc4c60. */
/* ADDRESS: GOLD 0x00439c90 */
/* ADDRESS: GOLDDE 0x00439c90 */
int d3_ClipVertexList(unsigned int* planes)
{
	float t;
	unsigned int k;
	float* pl;
	D3_CLIP_VERTEX* tmp;
	D3_CLIP_VERTEX** cur;
	D3_CLIP_VERTEX** out;
	D3_CLIP_VERTEX* v;
	D3_CLIP_VERTEX* n;
	unsigned int pi;
	float dn;
	float delta[4];
	float alpha_delta;
	int inside;
	int next_inside;
	int channel;
	int* r1;
	int* r2;
	int* r3;
	int* r4;
	int* r5;
	float dc;

	*(int*) &d3_ClipOutputCount = 0;
	if (((unsigned int) planes + 8 | *planes | (unsigned int) planes) == 0) {
		return 0;
	}
	tmp = (D3_CLIP_VERTEX*) d3_ClipVertices;
	pi = 0;
	if (pi < *planes) {
		pl = (float*) &planes[3];
		do {
			*(int*) &d3_ClipOutputCount = 0;
			cur = (D3_CLIP_VERTEX**) ((pi & 1) * 0x200 + ((int) d3_ClipVertexLists));
			v = cur[0];
			dc = v->z * pl[1] + v->y * pl[0] + v->x * pl[-1];
			cur[*(int*) &d3_ClipInputCount] = v;
			out = (D3_CLIP_VERTEX**) (((pi - 1) & 1) * 0x200 + ((int) d3_ClipVertexLists));
			inside = dc >= pl[2];
			k = 0;
			if (k < d3_ClipInputCount) {
				do {
					v = cur[0];
					n = cur[1];
					dn = (n->y) * pl[0] + (n->x * (pl[-1]) + (n->z) * pl[1]);
					next_inside = dn >= pl[2] ? 1 : 0;
					if (inside) {
						*out++ = v;
						*(int*) &d3_ClipOutputCount = *(int*) &d3_ClipOutputCount + 1;
					}
					if (inside != next_inside) {
						t = (pl[2] - dc) / (dn - dc);
						delta[0] = (n->x) - (v->x);
						delta[1] = (n->y) - v->y;
						delta[2] = (n->z) - (v->z);
						delta[3] = (n->w) - (v->w);
						tmp->x = delta[0] * t + v->x;
						tmp->y = delta[1] * t + v->y;
						tmp->z = delta[2] * t + v->z;
						tmp->w = delta[3] * t + v->w;
						tmp->f2c = (n->f2c - v->f2c) * t + v->f2c;
						delta[0] = (float) ((int) n->b40 - (int) v->b40);
						delta[1] = (float) ((int) n->b41 - (int) v->b41);
						delta[2] = (float) ((int) n->b42 - (int) v->b42);
						delta[3] = (float) ((int) n->b43 - (int) v->b43);
						alpha_delta = (float) ((int) n->b4f - (int) v->b4f);
						r1 = &channel;
						d3_FloatToInt(r1, delta[0] * t + v->b40);
						tmp->b40 = (unsigned char) channel;
						r2 = &channel;
						d3_FloatToInt(r2, delta[1] * t + v->b41);
						tmp->b41 = (unsigned char) channel;
						r3 = &channel;
						d3_FloatToInt(r3, delta[2] * t + v->b42);
						tmp->b42 = (unsigned char) channel;
						r4 = &channel;
						d3_FloatToInt(r4, delta[3] * t + v->b43);
						tmp->b43 = (unsigned char) channel;
						r5 = &channel;
						d3_FloatToInt(r5, alpha_delta * t + v->b4f);
						tmp->b4f = (unsigned char) channel;
						*out++ = tmp;
						*(int*) &d3_ClipOutputCount = *(int*) &d3_ClipOutputCount + 1;
						tmp++;
					}
					dc = dn;
					inside = next_inside;
					k++;
					cur++;
				} while (k < d3_ClipInputCount);
			}
			*(int*) &d3_ClipInputCount = *(int*) &d3_ClipOutputCount;
			pi++;
			pl += 4;
		} while (pi < *planes);
	}
	return ((pi & 1) * 0x200 + ((int) d3_ClipVertexLists));
}
#endif

/* --- d3_SelectObjectLod.c --- */

extern float d3_InvViewportZFar;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043a000 */
/* ADDRESS: GOLDDE 0x0043a000 */
char* d3_SelectObjectLod(D3_OBJECT_VIEW_GOLD* object)
{
	int count;
	char* page;
	char* model;

	page = 0;
	model = object->f_1ec.p;
	if (model != 0 && *(unsigned char*) (model + 0x96c) > 0) {
		if ((object->f_213.u8 & 0x30) == 0 && d3_ActiveCamera != 0) {
			struct {
				float x;
				float y;
				float z;
				float w;
			} D3C_30_delta;
			float lod_count;
			float level;
			int index;

			D3C_30_delta.x = *(float*) (((char*) object) + 0x4c);
			D3C_30_delta.y = *(float*) (((char*) object) + 0x50);
			D3C_30_delta.z = *(float*) (((char*) object) + 0x54);
			D3C_30_delta.x -= *(float*) (d3_ActiveCamera + 0x4c);
			D3C_30_delta.y -= *(float*) (d3_ActiveCamera + 0x50);
			D3C_30_delta.z -= *(float*) (d3_ActiveCamera + 0x54);
			count = *(unsigned char*) (object->f_1ec.p + 0x96c);
			lod_count = (float) count;
			level = (float) sqrt(
				D3C_30_delta.z * D3C_30_delta.z + D3C_30_delta.y * D3C_30_delta.y + D3C_30_delta.x * D3C_30_delta.x
			);
			level *= lod_count;
			level *= d3_InvViewportZFar;
			index = (int) level;
			if (index >= count) {
				level = lod_count - 1.0f;
			}
			else if (level < flt_0_0) {
				level = flt_0_0;
			}
			index = (int) level;
			page = model + 0xf4 + index * 0x198;
		}
		else {
			int selected;
			int index;

			selected = ((object->f_213.u8 >> 4) & 3) - 1;
			index = __max(0, __min(*(unsigned char*) (model + 0x96c) - 1, selected));
			page = model + 0xf4 + index * 0x198;
		}
		if (*(int*) (page + 8) == 0 || *(int*) (page + 0xc) == 0) {
			page = 0;
		}
		else if (page != object->f_1cc.p || d3_LightingUpdatePending) {
			object->f_210.c |= 0x40;
			return page;
		}
	}
	return page;
}
#else
/* ADDRESS: GOLDTL 0x004382e0 */
/* ADDRESS: GOLDDETL 0x00431530 */
int d3_SelectObjectLod(D3_OBJECT_VIEW_TL* obj)
{
	int count;
	char* entry;
	char* ext;

	entry = 0;
	ext = obj->zeichendaten.p;
	if (ext != 0 && *(unsigned char*) (ext + 0x163c) > 0) {
		if (*(unsigned char*) (ext + 0x163c) == 1) {
			entry = ext + 0xf4;
		}
		else if (((obj->rest2.u8 & 0xc) == 0) && (d3_ActiveCamera != 0)) {
			struct {
				float x;
				float y;
				float z;
				float w;
			} vec;
			float lod_count;
			float dist;
			int idx;

			vec.x = obj->positionX.f32;
			vec.y = obj->positionY.f32;
			vec.z = obj->positionZ.f32;
			vec.x -= *(float*) (d3_ActiveCamera + 0x4c);
			vec.y -= *(float*) (d3_ActiveCamera + 0x50);
			vec.z -= *(float*) (d3_ActiveCamera + 0x54);
			count = *(unsigned char*) (obj->zeichendaten.p + 0x163c);
			lod_count = (float) count;
			dist = sqrt(vec.z * vec.z + vec.y * vec.y + vec.x * vec.x);
			dist *= lod_count;
			dist *= d3_InvViewportZFar;
			idx = (int) dist;
			if (idx >= count) {
				dist = lod_count - 1.0f;
			}
			else if (dist < flt_0_0) {
				dist = flt_0_0;
			}
			idx = (int) dist;
			entry = ext + 0xf4 + idx * 0x4a4;
		}
		else {
			int max_idx;
			int idx;

			max_idx = (((obj->rest2.u8 >> 2) & 3) - 1);
			idx = __max(0, __min(*(unsigned char*) (ext + 0x163c) - 1, max_idx));
			entry = ext + 0xf4 + idx * 0x4a4;
		}
		if (*(int*) (entry + 0x310) == 0 || *(int*) (entry + 0x314) == 0) {
			entry = 0;
		}
		else if (entry != obj->kontext.p) {
			obj->flags0.u8 |= 0x10;
			return (int) entry;
		}
	}
	return (int) entry;
}
#endif

/* --- d3_RenderSceneObject.c --- */
#if defined(REBREW_GOLD)
extern int d3s_ShadowsDrawn;
extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];

#define SHADOWS_DRAWN (*(unsigned int*) &d3s_ShadowsDrawn)
#define MATERIAL_STATES ((char*) d3_FrustumPlaneSets)

/* The state bits at object +0x210. */
typedef struct OBJECT_STATE_BITS {
	unsigned char bits01 : 2;
	unsigned char dirty : 1;
	unsigned char was_dirty : 1;
	unsigned char mirrored : 1;
	unsigned char bit5 : 1;
	unsigned char lod_switched : 1;
	unsigned char bit7 : 1;
} OBJECT_STATE_BITS;

#define OBJECT_FLAGS(o) ((OBJECT_STATE_BITS*) ((o) + 0x210))

char d3_UpdateObjectLighting(char* object);
void d3_UpdateObjectShadowMaps(char* object);
void d3_PrepareObjectMaterialClipPlane(char* object, char* context);

extern char* d3_ActiveCamera;
extern float d3_FrameMinDepth;
extern float d3_InvViewportZFar;
extern int d3_MaxLightingUpdateVerts;
extern int d3_MaxGeometryUpdateVerts;
extern int d3_FrameUpdatedObjectCount;
extern unsigned char g_633450;
extern int g_633494;
extern int g_633498;
extern int d3_SineTableReady;
extern char g_fb9900[];
extern int g_fc2dc4;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fc7b60;
extern int g_fe73f8;
extern int g_fe75b0;

/* ADDRESS: GOLD 0x0043a160 */
/* ADDRESS: GOLDDE 0x0043a160 */
char d3_RenderSceneObject(char* object, void* context)
{
	char* mesh;
	char* bounds;
	char* face;
	char* resource;
	unsigned char lod_changed;
	unsigned char mask;
	int count;
	int sort_base;
	float depth;
	float scale;

	g_633494++;
	mesh = (char*) d3_SelectObjectLod((D3_OBJECT_VIEW_GOLD*) object);
	if (mesh) {
		bounds = *(char**) (object + 0x1ec);
		g_fc7b60 += *(int*) (mesh + 0xc);
		g_fc2dc4 += *(int*) (mesh + 8);
		OBJECT_FLAGS(object)->mirrored = 0;
		lod_changed = OBJECT_FLAGS(object)->dirty;
		OBJECT_FLAGS(object)->was_dirty = lod_changed;
		OBJECT_FLAGS(object)->dirty = 0;
		if (*(unsigned int*) (bounds + 0xb0) == d3_CurrentTick) {
			bounds[0x96d] |= 0x40;
		}
		else if (lod_changed || OBJECT_FLAGS(object)->lod_switched) {
			D3C_29_Res frustum_mask = d3_CalcObjectFrustumMask(object, mesh, (int) d3_ActiveCamera);
			bounds[0x96d] = *(unsigned char*) &frustum_mask;
		}
		mask = bounds[0x96d];
		if (!(mask & 0x40)) {
			g_fe75b0 += *(int*) (mesh + 8);
			g_633498++;
			sort_base = 1;
			if (OBJECT_FLAGS(object)->lod_switched) {
				*(char**) (object + 0x1cc) = mesh;
				lod_changed = 1;
				OBJECT_FLAGS(object)->dirty = lod_changed;
				if (*(int*) (object + 0x218) == 4 && object != d3_FrameVertexCount &&
					(*(unsigned int*) (*(char**) (object + 0x1ec) + 0x95c) < (unsigned int) LightingUpdateCount ||
					 d3_LightingUpdatePending)) {
					d3_UpdateObjectLighting(object);
				}
				OBJECT_FLAGS(object)->lod_switched = 0;
			}
			else if (!OBJECT_FLAGS(object)->dirty) {
				if (!(*(float*) (bounds + 0x88) > d3_FrameMinDepth)) {
					depth = *(float*) (bounds + 0x88);
					d3_FrameMinDepth = depth;
				}
				if (!(*(float*) (bounds + 0x8c) < d3_FrameMaxDepth)) {
					depth = *(float*) (bounds + 0x8c);
					d3_FrameMaxDepth = depth;
				}
			}
			if (((unsigned char) object[0x211] >> 2) & g_633450 & d3d_AppliedOptions.shadows & 1) {
				SHADOWS_DRAWN = 0;
				d3_UpdateObjectShadowMaps(object);
				if (SHADOWS_DRAWN > 0) {
					goto project;
				}
			}
			if (lod_changed || mesh[0x194]) {
			project:
				if (*(char**) (mesh + 0x10)) {
					(*(void (**)(char*, char*, char*))(*(char**) (mesh + 0x10) + 0x1f0))(object, mesh, bounds + 0x48);
				}
				else {
					d3_BlendObjectMorphVertices(object, mesh, (float*) (bounds + 0x48));
				}
				d3_ClassifyMeshClipFlags(
					mask,
					*(char**) mesh,
					*(int*) (mesh + 8),
					*(char**) (mesh + 4),
					*(int*) (mesh + 0xc)
				);
				d3_ProjectObjectVertices(object);
			}
			if (object != d3_FrameVertexCount && *(int*) (object + 0x218) == 4 &&
				*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
				(unsigned int) d3_FrameUpdatedObjectCount < (unsigned int) d3_MaxLightingUpdateVerts) {
				d3_FrameUpdatedObjectCount += *(int*) (mesh + 8);
				d3_UpdateObjectLighting(object);
			}
			d3_PrepareObjectMaterialClipPlane(object, g_fb9900);
			if (object == d3_FrameVertexCount || (unsigned char) mesh[0x190] < 0xff || (mesh[0x192] & 1)) {
				sort_base = 0x4000;
			}
			count = g_fe73f8 - g_fc2dcc;
			if (*(int*) (mesh + 0xc) < count) {
				count = *(int*) (mesh + 0xc);
			}
			if (g_633450) {
				face = *(char**) (mesh + 4);
				for (; count > 0; count--, face += 0x28) {
					if (!(face[0x24] & 0x80)) {
						continue;
					}
					resource = *(char**) (face + 0x14);
					g_fc2dc8[1] = (int) face;
					if (resource) {
						*g_fc2dc8 = ((SCENE_RESOURCE*) resource - d3_TextureBank) + sort_base;
						*(unsigned int*) (resource + 0x54) = d3_CurrentTick;
					}
					else {
						*g_fc2dc8 = 0;
					}
					*(char**) (face + 0xc) = MATERIAL_STATES + (face[0x24] & 0x3f) * 0x68;
					g_fc2dc8 += 2;
					g_fc2dcc++;
				}
			}
			else {
				face = *(char**) (mesh + 4);
				for (; count > 0; count--, face += 0x28) {
					if (!(face[0x24] & 0x80)) {
						continue;
					}
					g_fc2dc8[1] = (int) face;
					depth = *(float*) (*(char**) face + 8);
					if (depth < *(float*) (*(char**) (face + 4) + 8)) {
						depth = *(float*) (*(char**) (face + 4) + 8);
					}
					if (depth < *(float*) (*(char**) (face + 8) + 8)) {
						depth = *(float*) (*(char**) (face + 8) + 8);
					}
					scale = d3_InvViewportZFar * 16777216.0f;
					d3_FloatToInt(g_fc2dc8, scale * depth * 3.0f);
					resource = *(char**) (face + 0x14);
					if (resource) {
						*(unsigned int*) (resource + 0x54) = d3_CurrentTick;
					}
					*(char**) (face + 0xc) = MATERIAL_STATES + (face[0x24] & 0x3f) * 0x68;
					g_fc2dc8 += 2;
					g_fc2dcc++;
				}
			}
			return 1;
		}
		if ((((unsigned char) object[0x213] >> 1) | lod_changed) & ((unsigned char) object[0x211] >> 2) &
			d3d_AppliedOptions.shadows & g_633450 & 1) {
			SHADOWS_DRAWN = 0;
			if (lod_changed) {
				d3_ProjectNodeShadows(object);
			}
			else {
				d3_UpdateObjectShadowMaps(object);
			}
		}
		if (object != d3_FrameVertexCount && *(int*) (object + 0x218) == 4 &&
			*(unsigned int*) (bounds + 0x95c) < (unsigned int) LightingUpdateCount &&
			(unsigned int) d3_SineTableReady < (unsigned int) d3_MaxGeometryUpdateVerts) {
			d3_SineTableReady += *(int*) (mesh + 8);
			object[0x210] |= 4;
			d3_UpdateObjectLighting(object);
		}
	}
	return 1;
}
#endif

/* --- d3_UpdateSceneObjectLodAndBounds.c --- */

/* Object flag byte at +0x214. */
typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char moved : 1;
	unsigned char moved_last : 1;
	unsigned char force : 1;
	unsigned char rest : 3;
} ObjFlags214;

#if !defined(REBREW_GOLD)
/* forward decls removed: d3_SelectObjectLod and d3_UpdateObjectCameraTransform defined above */
D3C_29_Res d3_TestObjectFrustum(char* a0, char* a1, int a2);

/* ADDRESS: GOLDTL 0x00438450 */
/* ADDRESS: GOLDDETL 0x004316a0 */
unsigned char d3_UpdateSceneObjectLodAndBounds(char* o)
{
	unsigned char result;
	unsigned char sel;
	int transformObject;
	int p;
	int i;

	/* result is never initialized: the native ORs 0x40 into the low byte of
	   the argument slot the compiler homes it in. */
	result |= 0x40;
	d3_FrameUpdatedObjectCount = d3_FrameUpdatedObjectCount + 1;
	transformObject = d3_SelectObjectLod((D3_OBJECT_VIEW_TL*) o);
	if (transformObject != 0) {
		p = *(int*) (o + 0x1ec);
		d3_FrameFaceCount = d3_FrameFaceCount + ((D3_DRAW_PART_TL*) transformObject)->f_314;
		d3_FrameVertexCount = d3_FrameVertexCount + ((D3_DRAW_PART_TL*) transformObject)->f_310;
		sel = ((ObjFlags214*) (o + 0x214))->moved;
		*(int*) (o + 0x1cc) = transformObject;
		((ObjFlags214*) (o + 0x214))->moved_last = sel;
		((ObjFlags214*) (o + 0x214))->moved = 0;
		if (*(int*) (p + 0xb0) == d3_CurrentTick) {
			*(unsigned char*) (p + 0x163d) |= 0x40;
		}
		else if (sel != 0 || ((ObjFlags214*) (o + 0x214))->force != 0) {
			d3_UpdateObjectCameraTransform((char*) o, d3_ActiveCamera, 0);
			{
				D3C_29_Res fr = d3_TestObjectFrustum(o, (char*) transformObject, *(int*) (o + 0x1ec) + 0x48);
				*(unsigned char*) (p + 0x163d) = *(unsigned char*) &fr;
			}
			((D3_DRAW_PART_TL*) transformObject)->f_300.f32 = 0.0f;
			((D3_DRAW_PART_TL*) transformObject)->f_304.f32 = 0.0f;
			((D3_DRAW_PART_TL*) transformObject)->f_308.f32 = 0.0f;
			for (i = 0; i < 8; i++) {
				((float*) (transformObject + 0x284))[i * 4] = ((float*) (transformObject + 4))[i * 20];
				((float*) (transformObject + 0x280))[i * 4] = ((float*) transformObject)[i * 20];
				((float*) (transformObject + 0x288))[i * 4] = ((float*) (transformObject + 8))[i * 20];
				((D3_DRAW_PART_TL*) transformObject)->f_300.f32 += ((float*) (transformObject + 0x280))[i * 4];
				((D3_DRAW_PART_TL*) transformObject)->f_304.f32 += ((float*) (transformObject + 0x284))[i * 4];
				((D3_DRAW_PART_TL*) transformObject)->f_308.f32 += ((float*) (transformObject + 0x288))[i * 4];
			}
			((D3_DRAW_PART_TL*) transformObject)->f_300.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_300.f32 * 0.125f;
			((D3_DRAW_PART_TL*) transformObject)->f_304.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_304.f32 * 0.125f;
			((D3_DRAW_PART_TL*) transformObject)->f_308.f32 = ((D3_DRAW_PART_TL*) transformObject)->f_308.f32 * 0.125f;
		}
		return *(unsigned char*) (p + 0x163d);
	}
	return result;
}
#endif

/* --- d3_RenderRootSceneObjects.c --- */
#if !defined(REBREW_GOLD)
/* Builds one renderable particle per visible entity slot: allocates the
 * pool record, fills its transform and colour fields and links it into the
 * active list, or re-submits an already lit slot through the device. */
/* The device methods this function calls. */
typedef struct D3_DEVICE_VIEW D3_DEVICE_VIEW;
typedef struct D3_DEVICE_VTABLE {
	void* methods00[37];
	long(__stdcall* SetTransform)(D3_DEVICE_VIEW*, unsigned int, void*);
	void* methods98[23];
	long(__stdcall* SetTexture)(D3_DEVICE_VIEW*, unsigned int, void*);
} D3_DEVICE_VTABLE;

struct D3_DEVICE_VIEW {
	D3_DEVICE_VTABLE* vtbl;
};

extern void* d3_Direct3DDevice8;
#define D3_DEVICE ((D3_DEVICE_VIEW*) d3_Direct3DDevice8)
extern int d3_RenderedRootObjectCount;
extern void* d3_PlanarReflectionTarget;
extern int d3_RenderedVertexCount, d3_RenderedFaceCount;
typedef struct {
	char pad0[0x1dc];
	float f1dc;
	int pad1e0;
	int count;
	char pad1e8[0x7c];
	int f264;
	int f268;
	char pad26c[0x35];
	unsigned char f2a1;
} Mesh4385e0;
typedef struct {
	char pad0[0x280];
	char f280[0x90];
	int f310;
	int f314;
	Mesh4385e0* mesh;
	int* f31c;
	int pad320;
	int f324;
	char pad328[0x174];
	int f49c;
} Obj4385e0;
typedef struct {
	int f00;
	int f04;
	int f08;
	int f0c;
	float f10;
	float f14;
	int f18;
	int f1c;
	int f20;
	int f24;
	int f28;
} Particle4385e0;
/* forward decl removed: d3_GetObjectMesh defined above */
void d3_SelectActiveObjectLights(float a, float b, char* c, void* d, void* e);

/* ADDRESS: GOLDTL 0x004385e0 */
/* ADDRESS: GOLDDETL 0x00431830 */
unsigned char d3_RenderRootSceneObjects(int scene_object)
{
	Obj4385e0* render_object;
	Mesh4385e0* m;
	int drawable_mesh;
	int alpha_chain_anchor;
	int slotIndex;
	float light_radius;
	float light_scale;
	int* rec;
	Particle4385e0* p;
	unsigned char flag;
	extern int d3_RenderedRootObjectCount;

	render_object = *(Obj4385e0**) (scene_object + 0x1cc);
	if (render_object->mesh == 0 || render_object->mesh->f264 == 0 || *(int*) (scene_object + 0x1ec) == 0) {
		goto tail;
	}
	drawable_mesh = (int) d3_GetObjectMesh((char*) render_object, (int*) &light_radius);
	alpha_chain_anchor = 0;
	flag = 0;
	if (render_object->mesh->f2a1 & 4) {
		*(int*) &d3_PlanarReflectionTarget = scene_object;
	}
	m = render_object->mesh;
	light_radius = light_radius + m->f1dc;
	light_scale = *(float*) (*(int*) (scene_object + 0x1ec) + 0x15f8);
	if (((D3_OBJECT*) scene_object)->scene_kind == 1) {
		light_scale = -light_scale;
	}
	for (slotIndex = 0; slotIndex < m->count; slotIndex++, m = render_object->mesh) {
		rec = (int*) render_object->f31c[m->count + slotIndex];
		if (drawable_mesh != m->f268 &&
			(*(unsigned char*) ((char*) rec + 0x58) < 0xff || (*(unsigned char*) ((char*) rec + 0x5a) & 1))) {
			p = m_PoolAlloc(&d3_RenderNodePool, 0x2c, 0x10);
			p->f00 = scene_object;
			p->f04 = *(int*) (scene_object + 0x1ec) + 0x48;
			p->f08 = drawable_mesh;
			p->f0c = (int) rec;
			p->f10 = light_radius;
			p->f14 = light_scale;
			p->f18 = slotIndex;
			p->f1c =
				(*(unsigned char*) (scene_object + 0x215) & 0x20) ? render_object->f49c : *(int*) ((char*) rec + 0x58);
			p->f20 = *(int*) ((char*) rec + 0x6c) | render_object->f324;
			p->f24 = alpha_chain_anchor;
			if (alpha_chain_anchor != 0) {
				p->f28 = *(int*) (alpha_chain_anchor + 0x28);
				alpha_chain_anchor = (int) p;
			}
			else {
				p->f28 = (int) d3_AlphaRenderListHead;
				d3_AlphaRenderListHead = p;
			}
		}
		else {
			if (!flag) {
				d3_SelectActiveObjectLights(light_radius, light_scale, render_object->f280, 0, 0);
				D3_DEVICE->vtbl->SetTransform(D3_DEVICE, 0x100, (void*) (*(int*) (scene_object + 0x1ec) + 0x48));
				flag = 1;
			}
			D3_DEVICE->vtbl->SetTexture(D3_DEVICE, 0, (void*) rec[0x14]);
			d3_SetRenderMaterialState(
				*(unsigned char*) ((char*) rec + 0x58),
				(*(unsigned char*) ((char*) rec + 0x54) & 1) * 2 | (*(unsigned char*) ((char*) rec + 0x5a) & 1),
				*(int*) ((char*) rec + 0x6c) | render_object->f324,
				(*(unsigned char*) ((char*) rec + 0x5a) >> 1) & 1,
				(*(unsigned char*) ((char*) rec + 0x54) >> 3) & 1
			);
			(*(void(__stdcall**)(int, int))(*(int*) drawable_mesh + 0xc))(drawable_mesh, slotIndex);
		}
	}
tail:
	d3_RenderedVertexCount += render_object->f310;
	d3_RenderedFaceCount += render_object->f314;
	d3_RenderedRootObjectCount++;
	return 1;
}
#endif

/* --- d3_fog.c --- */

void d3_SetViewport(float, float, float, float, float, float, float, int, int);
void d3_InvalidateSceneRenderCache(unsigned char);
typedef long(__stdcall* FloatRenderStateFn)(D3D_DEVICE_VIEW*, int, float);

/* ADDRESS: GOLD 0x0043a610 */
/* ADDRESS: GOLDTL 0x00438840 */
/* ADDRESS: GOLDDETL 0x00431a90 */
/* ADDRESS: GOLDDE 0x0043a610 */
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
			*(int*) &d3_ViewportScreenWidth,
			*(int*) &d3_ViewportScreenHeight
		);
	}
	d3_InvalidateSceneRenderCache(0);
}

#if defined(REBREW_GOLD)
extern unsigned char g_633450;
#include "Develop/Units/dd_vesa/dd_device.h"

/* ADDRESS: GOLD 0x0043a6f0 */
/* ADDRESS: GOLDDE 0x0043a6f0 */
void d3_SetFog(float fog_start, float fog_end, int fog_color)
{
	char on;

	if (g_633450 == 0 || !d3d_UsedCard.info.vertexFog) {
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
				*(int*) &d3_ViewportScreenWidth,
				*(int*) &d3_ViewportScreenHeight
			);
		}
		d3_SceneFogStart = fog_start;
		d3_SceneFogEnd = fog_end;
	}
	d3_FogEnabled = on;
	d3_FogColor = fog_color;
}
#else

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
				*(int*) &d3_ViewportScreenWidth,
				*(int*) &d3_ViewportScreenHeight
			);
		}
		d3_SceneFogStart = fog_start;
		d3_SceneFogEnd = fog_end;
	}
	d3_FogEnabled = on;
	d3_FogColor = fog_color;
}
#endif

/* --- d3_RenderSortedTrianglesSW.c --- */
#if defined(REBREW_GOLD)
/* Rasterizer by mode; the renderer uses 3 for blended textures and 4 otherwise. */
extern void (*d3_SoftwareRasterizers[6])(D3_QUEUE_TRIANGLE* triangle);

char dd_LockDrawingBufferWithWait(void);
void dd_UnlockDrawingBuffer(void);

/* Draws the sorted queue from the last entry to the first. */
/* ADDRESS: GOLD 0x0043b080 */
/* ADDRESS: GOLDDE 0x0043b080 */
void d3_RenderSortedTrianglesSW(void)
{
	float clip_uv[14];
	D3_QUEUE_TRIANGLE clipped;
	D3_QUEUE_TRIANGLE* triangle;
	D3_QUEUE_TEXTURE* texture;
	D3_CLIP_PLANES* planes;
	D3_QUEUE_VERTEX** list;
	D3_QUEUE_VERTEX* vertex;
	float* uv;
	float reciprocal;
	unsigned int k;
	unsigned char environment;
	unsigned char clip_flags;
	int mode;
	int i;

	d3_TextureSwitchCount = 0;
	dd_LockDrawingBufferWithWait();
	for (i = g_fc2dcc - 1; i >= 0; i--) {
		mode = 4;
		triangle = g_fc2de0[i].triangle;
		environment = 0;
		texture = triangle->texture;
		planes = triangle->planes;
		uv = triangle->uv;
		if (texture != 0) {
			if (texture->opacity - (texture->blend_flags & 1) < 0xff) {
				mode = 3;
			}
			environment = texture->flags & 1;
		}
		clip_flags = triangle->vertices[0]->status.clip_flags | triangle->vertices[1]->status.clip_flags |
					 triangle->vertices[2]->status.clip_flags;
		if ((clip_flags & 0x3f) == 0 && planes->mirrored == 0) {
			if (environment) {
				vertex = triangle->vertices[0];
				uv[0] = vertex->env_u;
				uv[1] = vertex->env_v;
				vertex = triangle->vertices[1];
				uv[2] = vertex->env_u;
				uv[3] = vertex->env_v;
				vertex = triangle->vertices[2];
				uv[4] = vertex->env_u;
				uv[5] = vertex->env_v;
			}
			d3_SoftwareRasterizers[mode](triangle);
			continue;
		}
		d3_ClipVertexLists[0][0] = triangle->vertices[0];
		d3_ClipVertexLists[0][1] = triangle->vertices[1];
		d3_ClipVertexLists[0][2] = triangle->vertices[2];
		if (environment) {
			vertex = triangle->vertices[0];
			vertex->clip_u = vertex->env_u;
			vertex->clip_v = vertex->env_v;
			vertex = triangle->vertices[1];
			vertex->clip_u = vertex->env_u;
			vertex->clip_v = vertex->env_v;
			vertex = triangle->vertices[2];
			vertex->clip_u = vertex->env_u;
			vertex->clip_v = vertex->env_v;
		}
		else {
			vertex = triangle->vertices[0];
			vertex->clip_u = uv[0];
			vertex->clip_v = uv[1];
			vertex = triangle->vertices[1];
			vertex->clip_u = uv[2];
			vertex->clip_v = uv[3];
			vertex = triangle->vertices[2];
			vertex->clip_u = uv[4];
			vertex->clip_v = uv[5];
		}
		d3_ClipInputCount = 3;
		list = (D3_QUEUE_VERTEX**) d3_ClipVertexList((unsigned int*) planes);
		if (d3_ClipOutputCount < 3) {
			continue;
		}
		d3_ClippedTriangleCount += d3_ClipOutputCount - 3;
		for (k = 0; k < d3_ClipOutputCount; k++) {
			vertex = list[k];
			if ((vertex->status.clip_flags & 0x80) == 0) {
				reciprocal = 1.0f / vertex->z;
				vertex->screen_x = vertex->x * (d3_ProjectionDist * reciprocal) + d3_ViewportCenterX;
				vertex->screen_y = d3_ProjectionScaleY * vertex->y * reciprocal + d3_ViewportCenterY;
			}
		}
		{
			int n;
			char* dst;
			n = sizeof(clipped);
			dst = (char*) &clipped;
#ifdef NOASM
			{
				char* copy_dst_ = dst;
				const char* copy_src_ = (const char*) triangle;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi. Asm because the
			 * original likely used an inline asm copy macro, and no MSVC 6 memcpy spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, triangle    ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		vertex = list[0];
		clipped.vertices[0] = vertex;
		clipped.uv = clip_uv;
		clip_uv[0] = vertex->clip_u;
		clip_uv[1] = vertex->clip_v;
		for (k = 0; k < d3_ClipOutputCount - 2; k++) {
			vertex = list[k + 1];
			clipped.vertices[1] = vertex;
			clip_uv[2] = vertex->clip_u;
			clip_uv[3] = vertex->clip_v;
			vertex = list[k + 2];
			clipped.vertices[2] = vertex;
			clip_uv[4] = vertex->clip_u;
			clip_uv[5] = vertex->clip_v;
			d3_SoftwareRasterizers[mode](&clipped);
		}
	}
	dd_UnlockDrawingBuffer();
}
#endif

/* --- d3_RadixSortRenderEntries.c --- */
#if defined(REBREW_GOLD)
extern unsigned char* d3_RadixSource;
extern unsigned int d3_RadixHistogram[256];
extern void* d3_PolyList1;
extern void* d3_PolyList2;
extern unsigned char* d3_RadixDestination;

/* ADDRESS: GOLD 0x0043b300 */
/* ADDRESS: GOLDDE 0x0043b300 */
void d3_RadixSortRenderEntries(unsigned int count, unsigned char short_keys)
{
	if (count <= 1) {
		return;
	}
	d3_RadixSource = d3_PolyList1;
	d3_RadixDestination = d3_PolyList2;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 0;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count1:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count1
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum1:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum1
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place1:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place1
		}
		/* clang-format on */
#endif
	}
	d3_RadixSource = d3_PolyList2;
	d3_RadixDestination = d3_PolyList1;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 1;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count2:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count2
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum2:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum2
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place2:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place2
		}
		/* clang-format on */
#endif
	}
	if (short_keys) {
		return;
	}
	d3_RadixSource = d3_PolyList1;
	d3_RadixDestination = d3_PolyList2;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 2;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count3:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count3
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum3:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum3
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place3:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place3
		}
		/* clang-format on */
#endif
	}
	d3_RadixSource = d3_PolyList2;
	d3_RadixDestination = d3_PolyList1;
	{
		int n = sizeof(d3_RadixHistogram);

#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_RadixHistogram;
			int fill_len_ = (int) n;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset d3_RadixHistogram ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short Fill4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		Fill4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int digit = 3;

#ifdef NOASM
		{
			unsigned int k;
			unsigned char* source = d3_RadixSource;
			unsigned int* from = (unsigned int*) d3_RadixSource;
			unsigned int* to = (unsigned int*) d3_RadixDestination;

			for (k = 0; k < count; k++) {
				d3_RadixHistogram[source[k * 8 + digit]]++;
			}
			for (k = 0; k < 255; k++) {
				d3_RadixHistogram[k + 1] += d3_RadixHistogram[k];
			}
			for (k = count; k-- > 0;) {
				unsigned int slot = --d3_RadixHistogram[source[k * 8 + digit]];

				to[slot * 2] = from[k * 2];
				to[slot * 2 + 1] = from[k * 2 + 1];
			}
		}
#else
		/* One radix pass over the 8 byte entries, sorted by byte `digit` of the key: count the byte values, sum the counts,
		 * then place the entries from the last to the first. Clobbers eax, ebx, ecx, edx, esi and edi. Asm because the
		 * original is (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov ecx, count                        ; ecx = entries left
			mov edi, digit                        ; edi = byte of the key
			xor eax, eax                          ; upper bytes of the index
			mov esi, d3_RadixSource
			add esi, edi                          ; esi = key byte of the first entry
		Count4:
			mov al, [esi]
			lea ebx, d3_RadixHistogram[eax*4]
			inc dword ptr [ebx]                   ; one more entry with this value
			add esi, 8
			dec ecx
			jnz Count4
			mov ecx, 255
			lea ebx, d3_RadixHistogram
		Sum4:
			mov eax, [ebx]
			add [ebx+4], eax                      ; entries with this value or a lower one
			add ebx, 4
			dec ecx
			jnz Sum4
			mov ecx, count
			dec ecx                               ; ecx = last entry
			mov esi, d3_RadixSource
			mov edx, esi                          ; edx = entries
			add esi, edi                          ; esi = key bytes
			mov edi, d3_RadixDestination
			xor eax, eax
		Place4:
			mov al, [esi+ecx*8]
			lea ebx, d3_RadixHistogram[eax*4]
			dec dword ptr [ebx]
			mov ebx, [ebx]                        ; ebx = place of the entry
			mov eax, [edx+ecx*8]
			mov [edi+ebx*8], eax
			mov eax, [edx+ecx*8+4]
			mov [edi+ebx*8+4], eax
			xor eax, eax
			dec ecx
			jns Place4
		}
		/* clang-format on */
#endif
	}
}
#endif

/* --- d3_FlushRenderQueues.c --- */
#if defined(REBREW_GOLD)
extern unsigned char g_633450;
extern int d3_SoftwareVertexCount;
extern int g_fc2dcc;
extern int g_fc7b60;
extern int g_fc2dc4;
extern int g_fe75b0;
extern int* g_fc2dc8;

/* ADDRESS: GOLD 0x0043b600 */
/* ADDRESS: GOLDDE 0x0043b600 */
void d3_FlushRenderQueues(void)
{
	unsigned char flag = g_633450;

	d3_SoftwareVertexCount = 0;
	if (flag != 0) {
		d3_RadixSortRenderEntries(g_fc2dcc, 1);
		d3_RenderSortedTrianglesHW();
	}
	else {
		d3_RadixSortRenderEntries(g_fc2dcc, 0);
		d3_RenderSortedTrianglesSW();
	}
	g_fc2dcc = 0;
	g_fc7b60 = 0;
	g_fc2dc4 = 0;
	g_fe75b0 = 0;
	g_fc2dc8 = (int*) g_fc2de0;
}
#endif

/* --- d3_GetLastRenderedFaceCount.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int d3_LastRenderedFaceCount;
/* ADDRESS: GOLDTL 0x00438a10 */
int d3_GetLastRenderedFaceCount(void)
{
	return d3_LastRenderedFaceCount;
}

/* --- d3_GetLastFrameFaceCount.c --- */
extern int d3_LastFrameFaceCount;

/* ADDRESS: GOLDTL 0x00438a20 */
int d3_GetLastFrameFaceCount(void)
{
	return d3_LastFrameFaceCount;
}

/* --- d3_GetAuxiliaryFrameStatistic.c --- */
extern int d3_AuxiliaryFrameStat;
/* ADDRESS: GOLDTL 0x00438a30 */
int d3_GetAuxiliaryFrameStatistic(void)
{
	return d3_AuxiliaryFrameStat;
}

/* --- d3_GetLastRenderedVertexCount.c --- */
extern int d3_LastRenderedVertexCount;
/* ADDRESS: GOLDTL 0x00438a40 */
int d3_GetLastRenderedVertexCount(void)
{
	return d3_LastRenderedVertexCount;
}

/* --- d3_GetLastFrameStats.c --- */
extern int d3_LastFramePolyCount;
extern int d3_LastSceneAuxStat;
extern int d3_LastSceneStat;
/* ADDRESS: GOLDTL 0x00438a50 */
int d3_GetLastFramePolyCount(void)
{
	return d3_LastFramePolyCount;
}

/* ADDRESS: GOLDTL 0x00438a60 */
int d3_GetLastSceneAuxiliaryStatistic(void)
{
	return d3_LastSceneAuxStat;
}

/* ADDRESS: GOLDTL 0x00438a70 */
int d3_GetLastSceneStatistic(void)
{
	return d3_LastSceneStat;
}
#endif

/* --- d3_InvalidateNodeRenderCacheCallback.c --- */
/* Flag bytes of an object: the cache is stale, and the two flags of a valid cache. */
#ifdef REBREW_GOLD
#define OBJECT_FLAGS_OFF 0x210
#define OBJECT_CACHE_FLAG_OFF 0x212
#define OBJECT_CACHE_FLAG 0x80
#define OBJECT_CACHE_FLAG2_OFF 0x213
#define OBJECT_CACHE_FLAG2 0x01
#else
#define OBJECT_FLAGS_OFF 0x214
#define OBJECT_CACHE_FLAG_OFF 0x216
#define OBJECT_CACHE_FLAG 0x20
#define OBJECT_CACHE_FLAG2_OFF 0x216
#define OBJECT_CACHE_FLAG2 0x40
#endif

/* ADDRESS: GOLD 0x0043b670 */
/* ADDRESS: GOLDTL 0x00438a80 */
/* ADDRESS: GOLDDETL 0x00431c60 */
/* ADDRESS: GOLDDE 0x0043b670 */
char d3_InvalidateNodeRenderCacheCallback(char* object, char clearBit)
{
	*(unsigned char*) (object + OBJECT_FLAGS_OFF) |= 4;
	if (clearBit != 0) {
		*(unsigned char*) (object + OBJECT_CACHE_FLAG_OFF) &= ~OBJECT_CACHE_FLAG;
	}
	*(unsigned char*) (object + OBJECT_CACHE_FLAG2_OFF) &= ~OBJECT_CACHE_FLAG2;
	return 1;
}

/* --- d3_InvalidateSubTreeFlags.c --- */
#ifdef REBREW_GOLD
char d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
#define CAMERA_HELPER_LIST ((int) &d3_ActiveScene)
#define CAMERA_HELPER_CALLBACK ((int) d3_InvalidateNodeRenderCacheCallback)
#else
extern int d3_ActiveScene;
char d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
#define CAMERA_HELPER_LIST &d3_ActiveScene
#define CAMERA_HELPER_CALLBACK (int) d3_InvalidateNodeRenderCacheCallback
#endif

#if !defined(REBREW_GOLD)
/* forward decl removed: d3_VisitSceneObjects defined above */
#endif
extern int d3_ActiveScene;

/* ADDRESS: GOLDDETL 0x00431ca0 */
/* ADDRESS: GOLDDE 0x0043b6b0 */
void d3_InvalidateSubTreeFlags(int node, int clearBit)
{
	d3_VisitSceneObjects(
		*(char**) CAMERA_HELPER_LIST,
		(char*) node,
		0x1ff,
		(char (*)(char*, void*)) CAMERA_HELPER_CALLBACK,
		(void*) (clearBit & 0xff)
	);
}

/* --- d3_InvalidateSceneRenderCache.c --- */
extern int d3_FrameVertexCount;
extern int d3s_BuildingPointCount;
extern int d3s_BuildingPolyCount;
#ifdef REBREW_GOLD
/* forward decl removed: d3_VisitSceneObjects defined above */
char d3_InvalidateNodeRenderCacheCallback(char* a, char b);
/* forward decl removed: d3_ResetSkyDomeNormals from d3_object.h */
/* ADDRESS: GOLD 0x0043b6e0 */
/* ADDRESS: GOLDDE 0x0043b6e0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(
		*(char**) &d3_ActiveScene,
		0,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateNodeRenderCacheCallback,
		(void*) (unsigned int) a
	);
	if (*(void**) &d3_ActiveSky != 0) {
		d3_InvalidateSkyGrid(*(void**) &d3_ActiveSky, 0);
	}
	if (*(char**) &d3_CurrentFloor != 0) {
		(*(D3_FLOOR_GOLD**) &d3_CurrentFloor)->renderFlags.c |= 1;
	}
	if (*(char**) &d3_FrameVertexCount != 0 && *(char**) (*(char**) &d3_FrameVertexCount + 0x1ec) != 0) {
		*(int*) (*(char**) (*(char**) &d3_FrameVertexCount + 0x1ec) + 0x100) = 0;
		*(int*) (*(char**) (*(char**) &d3_FrameVertexCount + 0x1ec) + 0xfc) = 0;
		(*(unsigned char**) &d3_FrameVertexCount)[0x210] |= 4;
		(*(unsigned char**) &d3_FrameVertexCount)[0x213] &= 0xfe;
		d3s_BuildingPolyCount = 0;
		d3s_BuildingPointCount = 0;
	}
}
#else

/* forward decl removed: d3_InvalidateNodeRenderCacheCallback defined above */
/* forward decl removed: d3_VisitSceneObjects defined above */
/* forward decl removed: d3_ResetSkyDomeNormals from d3_object.h */

/* ADDRESS: GOLDTL 0x00438af0 */
/* ADDRESS: GOLDDETL 0x00431cd0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		0,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateNodeRenderCacheCallback,
		(void*) (unsigned int) a
	);
	if (d3_ActiveSky != 0) {
		d3_InvalidateSkyGrid((char*) d3_ActiveSky, 0);
	}
	if (((char*) d3_CurrentFloor) != 0) {
		((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags |= 1;
	}
}

#endif

/* --- d3_SetNodePosition.c --- */

void d3_InvalidateSceneRenderCache(unsigned char a);
/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDTL 0x00438b40 */
/* ADDRESS: GOLDDETL 0x00431d20 */
/* ADDRESS: GOLDDE 0x0043b790 */
void d3_SetNodePosition(char* p, int* v)
{
	if (p == (d3_ActiveCamera)) {
		d3_InvalidateSceneRenderCache(1);
	}
	else {
		d3_InvalidateSubTreeFlags((int) p, 1);
	}
	d3_TraverseSceneObjects((char*) d3_ActiveScene, p, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	*(int*) (p + 0x4c) = v[0];
	*(int*) (p + 0x50) = v[1];
	*(int*) (p + 0x54) = v[2];
}

/* --- d3_SetNodePositionXYZ.c --- */
/* forward decl removed: d3_SetNodePosition defined above */

/* ADDRESS: GOLD 0x0043b7f0 */
/* ADDRESS: GOLDTL 0x00438ba0 */
/* ADDRESS: GOLDDETL 0x00431d80 */
/* ADDRESS: GOLDDE 0x0043b7f0 */
void d3_SetNodePositionXYZ(int node, int x, int y, int z)
{
	int pos[4];
	pos[0] = x;
	pos[1] = y;
	pos[2] = z;
	d3_SetNodePosition((char*) node, pos);
}

/* --- d3_SetNodeScale.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDTL 0x00438bd0 */
void d3_SetNodeScale(char* p, int* v)
{
	d3_InvalidateSubTreeFlags((int) p, 1);
	d3_TraverseSceneObjects((char*) d3_ActiveScene, p, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	*(int*) (p + 0x6c) = v[0];
	*(int*) (p + 0x70) = v[1];
	*(int*) (p + 0x74) = v[2];
}

/* --- d3_SetNodeScaleXYZ.c --- */

void d3_SetNodeScaleXYZ(int scene_node, int scale_x, int scale_y, int scale_z)
{
	int scale_xyz[4];

	scale_xyz[0] = scale_x;
	scale_xyz[1] = scale_y;
	scale_xyz[2] = scale_z;
	d3_SetNodeScale((char*) scene_node, scale_xyz);
}

/* --- d3_SetObjectPosition.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDDETL 0x00431db0 */
/* ADDRESS: GOLDDE 0x0043b820 */
void d3_SetObjectOffset(char* o, int* v)
{
	d3_InvalidateSubTreeFlags((int) o, 1);
	d3_TraverseSceneObjects((char*) d3_ActiveScene, o, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	*(int*) (o + 0x78) = v[0];
	*(int*) (o + 0x7c) = v[1];
	*(int*) (o + 0x80) = v[2];
}

/* --- d3_SetObjectPositionXYZ.c --- */
typedef struct {
	int a;
	int b;
	int c;
	int d;
} D3_OBJ_POS_ARG;

/* ADDRESS: GOLDTL 0x00438c80 */
void d3_SetObjectPositionXYZ(int a, int b, int c, int d)
{
	D3_OBJ_POS_ARG t;

	t.a = b;
	t.b = c;
	t.c = d;
	d3_SetObjectOffset((char*) a, (int*) &t);
}

/* --- d3_SetObjectRotation.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
void d3_InvalidateSceneRenderCache(unsigned char);
/* forward decl removed: d3_BuildEulerRotationMatrix defined above */
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_ClearAuxSlotState from header */

/* ADDRESS: GOLDDETL 0x00431df0 */
/* ADDRESS: GOLDDE 0x0043b860 */
void d3_SetObjectRotation(char* o, int* v)
{
	float n[4];
	float* p;

	d3_InvalidateSubTreeFlags((int) o, 1);
	p = (float*) (o + 0x84);
	*(int*) p = v[0];
	*(int*) (o + 0x88) = v[1];
	*(int*) (o + 0x8c) = v[2];
	if (*(int*) (o + 0x218) != 3) {
		d3_BuildEulerRotationMatrix(p, (float*) (o + 0x18c));
		d3_TraverseSceneObjects((char*) d3_ActiveScene, o, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
		return;
	}
	if (o == (d3_ActiveCamera)) {
		d3_InvalidateSceneRenderCache(0);
	}
	n[0] = -p[0];
	n[1] = -*(float*) (o + 0x88);
	n[2] = -*(float*) (o + 0x8c);
	d3_BuildEulerRotationMatrix(n, (float*) (o + 0x18c));
}

/* --- d3_SetObjectEulerRotation.c --- */
/* forward decl removed: d3_SetObjectRotation defined below */

/* ADDRESS: GOLDDETL 0x00431eb0 */
/* ADDRESS: GOLDDE 0x0043b920 */
void d3_SetObjectEulerRotation(int object, int x, int y, int z)
{
	int buf[3];

	buf[0] = x;
	buf[1] = y;
	buf[2] = z;
	d3_SetObjectRotation((char*) object, (int*) buf);
}

/* --- d3_SetViewport.c --- */
#ifdef REBREW_GOLD
extern float d3_ViewportWidthF;
extern float d3_ViewportHeightF;
extern int d3_ViewportRect[4];
extern float d3_ProjectionDist;
extern float d3_ViewportZNear;
extern float d3_ViewportZFar;
extern char d3_HardwareAvailable;
extern float d3_ViewportHalfWidth;
extern float d3_ViewportCenterX;
extern int d3_ViewportBottomFixed16;
extern float d3_ViewportHalfHeight;
extern float d3_ViewportCenterY;
extern float d3_InvViewportZFar;
extern char g_631222;
extern char g_631223;
extern float d3_ProjectionScaleY;
extern float d3_ViewportX;
extern float d3_ViewportY;
extern float g_fc2ddc;

void d3d_SetViewportProjection(float, float, float, float, float, float);
void d3_UpdateViewFrustum(void);
/* forward decl removed: d3_InvalidateSceneRenderCache defined above */
/* ADDRESS: GOLD 0x0043b950 */
/* ADDRESS: GOLDDE 0x0043b950 */
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
	int left;
	int top;
	int right;
	int bottom;

	if (d3_ViewportWidthF == w && d3_ViewportHeightF == h && d3_ViewportRect[0] == x && d3_ViewportRect[1] == y &&
		d3_ProjectionDist == dist && d3_ViewportZNear == znear && d3_ViewportZFar == zfar &&
		*(int*) &d3_ViewportScreenWidth == sw && *(int*) &d3_ViewportScreenHeight == sh) {
		return;
	}

	if (d3_HardwareAvailable) {
		d3d_SetViewportProjection(w, h, x, y, znear, zfar);
	}

	*(int*) &d3_ViewportScreenWidth = sw;
	*(int*) &d3_ViewportScreenHeight = sh;
	d3_ViewportWidthF = w;
	d3_ViewportHeightF = h;
	d3_ViewportCenterX = (d3_ViewportHalfWidth = w * 0.5f) + x;
	d3_ViewportBottomFixed16 = (int) ((h + y) * 65536.0f);
	d3_ViewportZNear = znear;
	d3_ViewportZFar = zfar;
	d3_ViewportCenterY = (d3_ViewportHalfHeight = h * 0.5f) + y;
	d3_InvViewportZFar = 1.0f / zfar;
	left = (int) (x + 0.5f);
	top = (int) (y + 0.5f);
	right = (int) (w + x);
	bottom = (int) (h + y);
	if (left != d3_ViewportRect[0] || right != d3_ViewportRect[2] || top != d3_ViewportRect[1] ||
		bottom != d3_ViewportRect[3]) {
		d3_ViewportRect[0] = left;
		d3_ViewportRect[1] = top;
		d3_ViewportRect[2] = right;
		d3_ViewportRect[3] = bottom;
		g_631222 = 0;
		g_631223 = 0;
	}
	d3_ViewportX = x;
	d3_ViewportY = y;
	g_fc2ddc = 1.0f;
	d3_ProjectionScaleY = dist * -1.0f;
	d3_ProjectionDist = dist;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

void d3_InvalidateSceneRenderCache(unsigned char);

/* Sets the 3D viewport (size, origin, depth range, view distance, screen
 * mode) and rebuilds the projection when anything changed. */
/* ADDRESS: GOLDTL 0x00438da0 */
/* ADDRESS: GOLDDETL 0x00431ee0 */
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh)
{
	int left;
	int top;
	int right;
	int bottom;

	if (d3_ViewportWidthF == w && d3_ViewportHeightF == h && d3_ViewportLeft == x && d3_ViewportTop == y &&
		d3_ProjectionDist == dist && d3_ViewportZNear == znear && d3_ViewportZFar == zfar &&
		(*(int*) &d3_ViewportScreenWidth) == sw && (*(int*) &d3_ViewportScreenHeight) == sh) {
		return;
	}
	(*(int*) &d3_ViewportScreenWidth) = sw;
	(*(int*) &d3_ViewportScreenHeight) = sh;
	d3_ViewportWidthF = w;
	d3_ViewportHeightF = h;
	d3_ViewportZNear = znear;
	d3_ViewportZFar = zfar;
	d3_ViewportCenterX = (d3_ViewportHalfWidth = w * 0.5f) + x;
	d3_ViewportX = x;
	d3_ViewportY = y;
	d3_ViewportCenterY = (d3_ViewportHalfHeight = h * 0.5f) + y;
	d3_InvViewportZFar = 1.0f / zfar;
	d3_ViewportAspectRatio = sh * 4.0f / (sw * 3.0f);
	d3_ProjectionDist = dist;
	d3_ProjectionScaleY = d3_ViewportAspectRatio * dist * -1.0f;
	left = (x + 0.5f);
	top = (y + 0.5f);
	right = (w + x);
	bottom = (h + y);
	if (left != d3_ViewportLeft || right != d3_ViewportRight || top != d3_ViewportTop || bottom != d3_ViewportBottom) {
		d3_ViewportLeft = left;
		d3_ViewportTop = top;
		d3_ViewportRight = right;
		d3_ViewportBottom = bottom;
	}
	d3_UpdateViewFrustum();
	d3_SetViewportAndProjection(d3_FrustumHalfFovY + d3_FrustumHalfFovY, w / h, w, h, x, y, znear, zfar);
	d3_InvalidateSceneRenderCache(0);
}
#endif

/* --- d3_SetProjectionDistance.c --- */
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* forward decl removed: d3_InvalidateSceneRenderCache defined above */

/* ADDRESS: GOLDTL 0x00438fc0 */
void d3_SetProjectionDistance(float v)
{
	register float t;

	if (!(v > 0.0)) {
		return;
	}
	if (v == d3_ProjectionDist) {
		return;
	}
	t = d3_ViewportAspectRatio;
	d3_ProjectionDist = v;
	t *= v;
	d3_ProjectionScaleY = t * -1.0f;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
#endif

/* --- d3_SetHardwareRendering.c --- */
#if defined(REBREW_GOLD)
extern unsigned char g_633450;

extern char d3_HardwareAvailable;
extern char d3_Initialized;

void d3_ResetFloorTileCache(void);
void d3_InvalidateSkyGrid(char*, char);
void UpdateSceneLighting(unsigned char);

/* Inferred name; switches between hardware and software scene rendering. */
/* ADDRESS: GOLD 0x0043bb70 */
/* ADDRESS: GOLDDE 0x0043bb70 */
void d3_SetHardwareRendering(int enabled)
{
	unsigned int old;
	unsigned char active;

	old = *(unsigned int*) &g_633450 & 255;
	if (d3_HardwareAvailable != 0 && enabled != 0) {
		active = d3_Initialized;
		g_633450 = 1;
		if (active != 0) {
			d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0x40, (void (*)(char*)) d3_CleanupObjectAuxSlots);
		}
		d3_ResetFloorTileCache();
		if (d3_ActiveSky != 0) {
			d3_InvalidateSkyGrid((char*) d3_ActiveSky, 1);
		}
	}
	else {
		g_633450 = 0;
	}
	if (old != (*(unsigned int*) &g_633450 & 255) && d3_Initialized != 0) {
		d3_InvalidateSceneRenderCache(0);
		d3_ReloadAllTextures(1, 0);
		UpdateSceneLighting(1);
	}
}
#endif

/* --- d3_Init.c --- */
#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3_ClipVertices[];
extern char d3_AnimListTailSentinel[360];
extern int d3_SceneBackgroundColor;
extern unsigned int d3s_ShadowCellCount;
extern void* d3_PolyList1;
extern void* d3_PolyList2;
extern int g_fc2dcc;
extern int* g_fc2dc8;
extern unsigned char dd_BlueBits;
extern unsigned char dd_GreenBits;
extern unsigned char dd_RedBits;
double atan2(double, double);
#pragma intrinsic(atan2)

/* Gold renderer configuration block (0x60 bytes). */
typedef struct {
	unsigned int w;
	unsigned int h;
	int driver;
	int mode;
	int useD3D;
	unsigned char b14;
	char pad15[3];
	int polyCount;
	int texA;
	int f20;
	int texB;
	int f28;
	int f2c;
	unsigned char b30;
	char pad31[3];
	int tileShift;
	unsigned char b38;
	char pad39[3];
	unsigned char b3c;
	char pad3d[3];
	int shadowBpp;
	float x;
	float y;
	float cw;
	float ch;
	float f54;
	float f58;
	float f5c;
} D3C_52_D3_INIT_CONFIG;
/* SIZE 0x60 */

extern D3C_52_D3_INIT_CONFIG d3_InitConfig;
extern char d3_Universes[64][992];
extern char d3_HardwareAvailable;
#define GOLD_SHADOW_OBJECT (*(char**) &d3_FrameVertexCount)

void d2_NoOp(void);
int rand(void);
char dd_SelectDirectDrawDriver(int mode, int driver, int a2, int a3);
/* forward decl removed: d3d_SelectRenderDevice defined above */
char dd_InitDisplayMode(unsigned int w, unsigned int h, int driver, int mode, int a2, int a3, unsigned char flags);
void dd_SetSoftwareClipRect(int x0, int y0, int x1, int y1);
/* forward decl removed: m_alloc from m_alloc.h */
void d3_InitSineTable(int count, int lights);
/* forward decl removed: d3d_CreateRenderDevice defined above */
/* forward decl removed: d3_SetZEnable defined above */
void d3_InitFloorTileRenderer(int a, unsigned int b, unsigned char c, unsigned char d);
void d3_InitShadowSystem(int bpp, int a, int b, int c, int d, int e, int f);
#ifdef REBREW_GOLD
void d3_AddObjectDrawData(D3_OBJECT_VIEW_GOLD* o);
#else
void d3_AddObjectDrawData(D3_OBJECT_VIEW_TL* o);
#endif
void d3_AllocObjectGeometry(char* geometry);
void d3_SetHardwareRendering(int on);
void d3_SetViewport(float, float, float, float, float, float, float, int, int);
void d3_ResetRenderGeometryScratch(void);

extern char d3_SceneRootSentinel[];
extern char d3_AnimListSentinel[];
extern char d3_ModelListSentinel[];
extern char d3_ModelListTailSentinel[];
extern int d3_ObjectBasePathDir;
#else
#include "Develop/Units/m_alloc/m_alloc.h"
double atan2(double, double);
#pragma intrinsic(atan2)

typedef struct {
	unsigned int w;
	unsigned int h;
	char pad8[0x18 - 8];
	int a18;
	int a1c;
	char pad20[0x28 - 0x20];
	unsigned char b28;
	char pad29[0x30 - 0x29];
	unsigned char b30;
	char pad31[3];
	unsigned char b34;
	char pad35[3];
	int bpp;
	float x;
	float y;
	float cw;
	float ch;
	float f4c;
	float f50;
	float f54;
} D3C_52_D3_INIT_CONFIG;
/* SIZE 0x58 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
extern D3C_52_D3_INIT_CONFIG d3_InitConfig;
extern char g_1042fc4;
extern char g_1042fc5;
extern unsigned char g_1043277;
extern int g_1042ef8;
extern int g_1042c3c;
extern char* d3_ModelListTail;
extern char d3_ModelListEndSentinel[];
extern int g_1052ba0;
extern int g_1042324;
extern char d3_AnimListEndSentinel[];
extern char d3_Universes[64][992];

void d3_SetZEnableMode(char on);
void d3_SetViewport(float, float, float, float, float, float, float, int, int);
#endif

/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary, then
 * dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi and edi it
 * sees used. Asm because the original likely used an inline asm copy macro, and no MSVC 6 memcpy
 * spelling emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x0043bc20 */
/* ADDRESS: GOLDDE 0x0043bc20 */
/* ADDRESS: GOLDTL 0x00439020 */
/* ADDRESS: GOLDDETL 0x00432100 */
char d3_Init(D3C_52_D3_INIT_CONFIG* cfg, int window, int instance)
{
#ifdef REBREW_GOLD
	unsigned char* p;
	int row;
	int i;
	int pass;
	unsigned char a;
	unsigned char b;
	unsigned char t;

	d3_EditorModeEnabled = d3_HardwareAvailable = 0;
	{
		int len;

		len = 0x60;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) &d3_InitConfig;
			const char* copy_src_ = (const char*) (cfg);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, offset d3_InitConfig    ; edi = destination
			mov esi, cfg               ; esi = source
			mov ebx, len         ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
	}
	if (d3_InitConfig.x + d3_InitConfig.cw > d3_InitConfig.w) {
		d3_InitConfig.x = d3_InitConfig.w - d3_InitConfig.cw;
	}
	if (d3_InitConfig.y + d3_InitConfig.ch > d3_InitConfig.h) {
		d3_InitConfig.y = d3_InitConfig.h - d3_InitConfig.ch;
	}
	if ((d3_InitConfig.mode == 0 || d3_InitConfig.mode == 2 || d3_InitConfig.mode == 4) && d3_InitConfig.useD3D != 0) {
		d3_InitConfig.useD3D = 0;
	}
	if (d3_InitConfig.mode != 0) {
		if (!dd_SelectDirectDrawDriver(d3_InitConfig.mode, d3_InitConfig.driver, window, instance)) {
			return 0;
		}
		if (!(!d3_InitConfig.useD3D)) {
			d3_HardwareAvailable = d3d_SelectRenderDevice(d3_InitConfig.driver, (HWND) window, instance);
		}
		else {
			d3_HardwareAvailable = 0;
		}
	}
	if (!dd_InitDisplayMode(
			d3_InitConfig.w,
			d3_InitConfig.h,
			d3_InitConfig.driver,
			d3_InitConfig.mode,
			window,
			instance,
			d3_InitConfig.b14
		)) {
		return 0;
	}
	for (p = (unsigned char*) ((char*) d3_ClipVertices + 0x4c); (int) p < ((int) &d3_ClipVertices + 0x284c);
		 p += 0x50) {
		*p &= 0x7f;
	}
	d3_DefaultEffectMaterial = 6;
	*(char*) ((char*) &d3_DefaultEffectMaterial + 0x4) = 0;
	*(char*) ((char*) &d3_DefaultEffectMaterial + 0x5) = 0;
	dd_SetSoftwareClipRect(
		(int) d3_InitConfig.cw,
		(int) d3_InitConfig.ch,
		(int) (d3_InitConfig.cw + d3_InitConfig.x - 1.0f),
		(int) (d3_InitConfig.ch + d3_InitConfig.y - 1.0f)
	);
	*(void**) d3_SoftwareRasterizers = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x4) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0xc) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x8) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x10) = (void*) d2_NoOp;
	*(void**) ((char*) d3_SoftwareRasterizers + 0x14) = (void*) d2_NoOp;
	d3_PolyList1 = m_alloc(d3_InitConfig.polyCount * 8, "d3:PolyList1");
	d3_PolyList2 = m_alloc(d3_InitConfig.polyCount * 8, "d3:PolyList2");
	*(void**) &g_fc2dc8 = d3_PolyList1;
	g_fc2dcc = 0;
	*(unsigned char*) ((char*) d3_SceneRootSentinel + 0x213) |= 8;
	*(unsigned char*) ((char*) &d3_SceneObjectHeadSentinel + 0x213) |= 8;
	d3_InitSceneObject((char*) &d3_SceneObjectHeadSentinel);
	d3_InitSceneObject((char*) d3_SceneRootSentinel);
	*(int*) ((char*) &d3_SceneObjectHeadSentinel + 0x1f0) = (int) d3_SceneRootSentinel;
	*(int*) ((char*) d3_SceneRootSentinel + 0x1f4) = ((int) &d3_SceneObjectHeadSentinel);
	*(int*) &d3_ActiveCamera = 0;
	*(int*) &d3_ModelListHead = (int) d3_ModelListSentinel;
	*(int*) ((char*) d3_ModelListSentinel + 0x1fc) = 0;
	*(int*) (d3_ModelListTailSentinel + 0x200) = 0;
	*(int*) ((char*) d3_ModelListSentinel + 0x200) = (int) d3_ModelListTailSentinel;
	*(int*) ((char*) d3_AnimListSentinel + 0x160) = 0;
	*(int*) ((int) &d3_AnimListTailSentinel + 0x164) = 0;
	*(int*) &d3_AnimListHead = (int) d3_AnimListSentinel;
	*(int*) &d3_AnimListTail = ((int) d3_AnimListTailSentinel);
	d3_ObjectBasePathDir = 0;
	d3_InitSineTable(0x200, 1);
	d3_CurrentTick = 0;
	d3_InitConfig.f20 = 0;
	d3_InitTextures(d3_InitConfig.texA, 0, d3_InitConfig.texB, 0x40);
	if (d3_HardwareAvailable) {
		d3_HardwareAvailable =
			d3d_CreateRenderDevice(8, d3_InitConfig.f2c, dd_RedBits + dd_GreenBits + dd_BlueBits, d3_InitConfig.f28);
		if (d3_HardwareAvailable) {
			d3d_ApplyRenderOptions((D3D_RENDER_OPTIONS*) d3_DefaultRenderStateFlags);
			d3_SetZEnable(1);
			d3_SceneBackgroundColor = 0;
			d3_TextureMipSkip = d3_InitConfig.b3c;
		}
	}
	d3_InitFloorTileRenderer(0x400, 0x40 >> d3_InitConfig.tileShift, d3_InitConfig.b38, d3_InitConfig.b30);
	d3_InitShadowSystem(d3_InitConfig.shadowBpp, 0x80, 0x40, 0x20, 0, 0x40, 0x20);
	InitColorTable();
	GOLD_SHADOW_OBJECT = d3_SpawnObject(4, "shadow_fake");
	*(int*) (GOLD_SHADOW_OBJECT + 0x214) = 3;
	*(unsigned char*) (GOLD_SHADOW_OBJECT + 0x211) |= 0x20;
	d3_AddObjectDrawData((void*) GOLD_SHADOW_OBJECT);
	*(unsigned char*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1ec) + 0x96c) = 1;
	*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) = *(char**) (GOLD_SHADOW_OBJECT + 0x1ec) + 0xf4;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0x10) = 0;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 8) = (d3s_ShadowCellCount >> 4) * 25;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0xc) = *(int*) &d3s_ShadowCellCount * 2;
	d3_AllocObjectGeometry(*(char**) (GOLD_SHADOW_OBJECT + 0x1cc));
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 8) = 0;
	*(int*) (*(char**) (GOLD_SHADOW_OBJECT + 0x1cc) + 0xc) = 0;
	d3_SetHardwareRendering(*(int*) &d3_HardwareAvailable & 0xff);
	d3_Initialized = 1;
	d3_SetViewport(
		d3_InitConfig.x,
		d3_InitConfig.y,
		d3_InitConfig.cw,
		d3_InitConfig.ch,
		d3_InitConfig.f54,
		d3_InitConfig.f58,
		d3_InitConfig.f5c,
		d3_InitConfig.w,
		d3_InitConfig.h
	);
	d3_CurrentContextIndex = 0;
	d3_ViewportHalfFovX = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	d3_ViewportHalfFovY = atan2(d3_ViewportHalfHeight, d3_ProjectionScaleY);
	{
		int len;

		len = 0xf800;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) d3_Universes;
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, offset d3_Universes    ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
#endif
	}
	for (row = 0; row < 0x100; row++) {
		for (i = 0; i < 0x100; i++) {
			d3_FloorNoise[row][i] = (rand() << 8) / 0x7fff;
		}
	}
	for (pass = 15; pass != 0; pass--) {
		for (row = 0; row < 0x100; row++) {
			for (i = 0; i < 0x100; i++) {
				a = (rand() << 8) / 0x7fff;
				b = (rand() << 8) / 0x7fff;
				t = d3_FloorNoise[a][b];
				d3_FloorNoise[a][b] = d3_FloorNoise[row][i];
				d3_FloorNoise[row][i] = t;
			}
		}
	}
	d3_ResetRenderGeometryScratch();
	return 1;
#else
	unsigned int n;

	d3_EditorModeEnabled = 0;
	{
		int len;

		len = 0x58;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (&d3_InitConfig);
			const char* copy_src_ = (const char*) (cfg);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, offset d3_InitConfig ; edi = destination
			mov esi, cfg                  ; esi = source
			mov ebx, len                  ; ebx = byte count
			lea ecx, [edi+edi*2]          ; ecx = 3 * destination
			and ecx, 3                    ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                  ; bytes left after the head
			jle short L1                  ; too short for the aligned path: do it all bytewise
			rep movsb                     ; copy one byte at a time
			mov ecx, ebx                  ; ecx = bytes after the head
			and ebx, 3                    ; ebx = tail bytes
			shr ecx, 2                    ; ecx = whole dwords
			rep movsd                     ; copy four bytes at a time
		L1:
			add ecx, ebx                  ; ecx = remaining bytes
			rep movsb                     ; copy one byte at a time
		}
#endif
	}
	if (d3_InitConfig.x + d3_InitConfig.cw > d3_InitConfig.w) {
		d3_InitConfig.x = d3_InitConfig.w - d3_InitConfig.cw;
	}
	if (d3_InitConfig.y + d3_InitConfig.ch > d3_InitConfig.h) {
		d3_InitConfig.y = d3_InitConfig.h - d3_InitConfig.ch;
	}
	g_1042fc4 = 0;
	g_1042fc5 = 0;
	d3_RenderedFaceCount = 0;
	d3_DefaultEffectMaterial = 6;
	d3_SceneObjectTailSentinelFlags |= 2;
	g_1043277 |= 2;
	d3_InitSceneObject((&d3_SceneObjectHeadSentinel));
	d3_InitSceneObject(d3_SceneRootSentinel);
	n = d3d_CapsMaxActiveLights;
	d3_ObjectListHead = d3_SceneRootSentinel;
	d3_SceneRootSentinelTail = (&d3_SceneObjectHeadSentinel);
	d3_ActiveCamera = 0;
	d3_ModelListHead = d3_ModelListSentinel;
	g_1042ef8 = 0;
	g_1042c3c = 0;
	d3_ModelListTail = d3_ModelListEndSentinel;
	g_1052ba0 = 0;
	g_1042324 = 0;
	d3_AnimListHead = d3_AnimListSentinel;
	d3_AnimListTail = d3_AnimListEndSentinel;
	d3_ObjectBasePathDir = 0;
	if (n > 8) {
		n = 8;
	}
	d3_InitLightBuffers(0x200, n);
	d3_CurrentTick = 0;
	d3_InitTextures(d3_InitConfig.a18, d3_InitConfig.a1c);
	d3_ResetRenderStates((unsigned char*) d3_DefaultRenderStateFlags);
	d3_SetZEnableMode(1);
	d3_FogColor = 0;
	d3_TextureMipSkip = d3_InitConfig.b34;
	d3_SetFloorRenderFlags(d3_InitConfig.b30, d3_InitConfig.b28);
	d3_SelectShadowTextureFormat(d3_InitConfig.bpp, 0x80, 0x100, 0x20, 0, 1, 0x20);
	InitColorTable();
	d3_Initialized = 1;
	d3_SetViewport(
		d3_InitConfig.x,
		d3_InitConfig.y,
		d3_InitConfig.cw,
		d3_InitConfig.ch,
		d3_InitConfig.f4c,
		d3_InitConfig.f50,
		d3_InitConfig.f54,
		d3_InitConfig.w,
		d3_InitConfig.h
	);
	d3_CurrentContextIndex = 0;
	d3_ViewportHalfFovX = atan2(d3_ViewportHalfWidth, d3_ProjectionDist);
	d3_ViewportHalfFovY = atan2(d3_ViewportHalfHeight, d3_ProjectionScaleY);
	{
		int len;

		len = 0xf700;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (&d3_Universes);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, offset d3_Universes ; edi = destination
			mov ebx, len                 ; ebx = byte count
			xor eax, eax                 ; fill value 0
			lea ecx, [edi+edi*2]         ; ecx = 3 * destination
			and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                 ; bytes left after the head
			jle short L2                 ; too short for the aligned path: do it all bytewise
			rep stosb                    ; fill one byte at a time
			mov ecx, ebx                 ; ecx = bytes after the head
			and ebx, 3                   ; ebx = tail bytes
			shr ecx, 2                   ; ecx = whole dwords
			rep stosd                    ; fill four bytes at a time
		L2:
			add ecx, ebx                 ; ecx = remaining bytes
			rep stosb                    ; fill one byte at a time
		}
#endif
	}
	d3_InitRenderVertexBuffer();
	return 1;
#endif
}

/* --- d3_ResetScene.c --- */
/* SIZE 0x3dc */

typedef void (*D3_NODE_CLEANUP_FN)(char* node);

extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern char* d3_MegaCamera;

void d3_SelectSceneContext(int a, int b);
#ifdef REBREW_GOLD
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj);
#else
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj);
#endif
#ifdef REBREW_GOLD
void d3_ReleaseRenderDeviceContext(D3_FLOOR_GOLD* a);
#else
void d3_ReleaseRenderDeviceContext(D3_FLOOR_TL* a);
#endif
/* forward decl removed: d3_FreeSkyDome from d3_object.h */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004392c0 */
void d3_ResetScene(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 64; i++) {
		if (i != saved && d3_SceneContextSlots[i].used != 0) {
			d3_SelectSceneContext(i, 1);
			while (d3_ObjectListHead != d3_SceneRootSentinel) {
				d3_DisposeObject((void*) d3_ObjectListHead);
			}
			d3_MegaCamera = 0;
			while (d3_SceneRenderListHead != d3_SceneRenderListTailSentinel) {
				d3_FreeMeshObject(d3_SceneRenderListHead);
			}
			if (d3_CurrentFloor != 0) {
				d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
				d3_CurrentFloor = 0;
			}
			if (d3_ActiveSky != 0) {
				d3_FreeSkyDome((char*) d3_ActiveSky);
				d3_ActiveSky = 0;
			}
			if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
				m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
				*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
			}
		}
	}
	if (saved != d3_CurrentContextIndex) {
		d3_SelectSceneContext(saved, 1);
	}
	while (d3_ObjectListHead != d3_SceneRootSentinel) {
		d3_DisposeObject((void*) d3_ObjectListHead);
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
		*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
	}
	d3_ReleaseRenderVertexBuffer();
	d3_InitRenderVertexBuffer();
	while (d3_ModelListHead != d3_ModelListSentinel) {
		(*(D3_NODE_CLEANUP_FN*) (d3_ModelListHead + 0x1ec))(d3_ModelListHead);
	}
	while (d3_AnimListHead != d3_AnimListSentinel) {
		d3_ReleaseAnim(d3_AnimListHead, 1);
	}
	d3_ShutdownTextures();
}
#endif

/* --- d3_Shutdown.c --- */
void d3_ShutdownShadowSystem(void);
extern char d3_GoldInitialized;
extern char d3_HardwareAvailable;
extern unsigned int g_633dc4;
extern void* g_633448;
extern int g_633444;
extern char g_fd7c20;
extern char g_fe7420;
extern char* d3_ObjectListHead;
extern char g_fc2700;
extern char* g_fb98f4;
extern char g_fb9280[];
extern int g_6338c4;
extern char* g_633738;
extern int d3_ActiveScene;
extern char* g_fc2ffc;
extern char g_fc4a40;
extern char* g_fc26e0;
extern char g_fe7440;
extern char g_fb9900[];
extern int g_fb9904;
extern void* g_fb9908;
extern void* g_fe75c0;
extern void* g_fba940;
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void d3_SelectSceneContext(int, int);
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj);
void d3_FreeMeshObject(char*);
void d3_DestroyFloor(char*);
void d3_FreeSkyDome(char*);
void d3_DestroyAllEffects(void);
void d3_DestroySkySystem(void);
void d3_ShutdownFloorTiles(void);
void d3_ResetGeometryScratchState(void);
void d3d_ReleaseRenderDevice(void);
void dd_ReleaseDisplayResources(void);

/* ADDRESS: GOLD 0x0043c240 */
/* ADDRESS: GOLDDE 0x0043c240 */
void d3_Shutdown(void)
{
	int saved;
	int i;
	char* context;
	char* temp;

	if (d3_GoldInitialized == 0) {
		return;
	}
	d3_GoldInitialized = 0;
	saved = g_633444;
	(*(int**) ((char*) g_633448 + 0x1ec))[0x3f] = (g_633dc4 >> 4) * 25;
	(*(int**) ((char*) g_633448 + 0x1ec))[0x40] = g_633dc4 * 2;
	d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) g_633448);
	g_633448 = 0;
	i = 0;
	context = &g_fd7c20;
	do {
		if (i != saved && *(int*) context != 0) {
			d3_SelectSceneContext(i, 1);
			while ((temp = d3_ObjectListHead) != &g_fc2700) {
				d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) temp);
			}
			g_6338c4 = 0;
			while ((temp = g_fb98f4) != g_fb9280) {
				d3_FreeMeshObject(temp);
			}
			temp = g_633738;
			if (temp != 0) {
				d3_DestroyFloor(temp);
				g_633738 = 0;
			}
			temp = (char*) d3_ActiveSky;
			if (temp != 0) {
				d3_FreeSkyDome(temp);
				d3_ActiveSky = 0;
			}
			temp = *(char**) (d3_ActiveScene + 0x3c8);
			if (temp != 0) {
				m_FreeTracked(temp);
				*(char**) (d3_ActiveScene + 0x3c8) = 0;
			}
		}
		context += 0x3e0;
		i++;
	} while ((int) context < (int) &g_fe7420);
	if (saved != g_633444) {
		d3_SelectSceneContext(saved, 1);
	}
	while ((temp = d3_ObjectListHead) != &g_fc2700) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) temp);
	}
	temp = g_633738;
	if (temp != 0) {
		d3_DestroyFloor(temp);
		g_633738 = 0;
	}
	temp = (char*) d3_ActiveSky;
	if (temp != 0) {
		d3_FreeSkyDome(temp);
		d3_ActiveSky = 0;
	}
	d3_DestroyAllEffects();
	temp = *(char**) (d3_ActiveScene + 0x3c8);
	if (temp != 0) {
		m_FreeTracked(temp);
		*(char**) (d3_ActiveScene + 0x3c8) = 0;
	}
	while ((temp = g_fc2ffc) != &g_fc4a40) {
		(*(void (**)(char*))(temp + 0x1e8))(temp);
	}
	while ((temp = g_fc26e0) != &g_fe7440) {
		d3_ReleaseAnim(temp, 1);
	}
	if (*(int*) g_fb9900 != 0 && (temp = (char*) g_fb9908) != 0) {
		m_FreeTracked(temp);
		g_fb9908 = 0;
		*(int*) g_fb9900 = 0;
		g_fb9904 = 0;
	}
	m_FreeTracked(g_fc2de0);
	g_fc2de0 = 0;
	m_FreeTracked(g_fe75c0);
	g_fe75c0 = 0;
	d3_DestroySkySystem();
	d3_ShutdownShadowSystem();
	d3_ShutdownFloorTiles();
	d3_ReleaseAllRenderTextures();
	d3_ResetGeometryScratchState();
	g_fba940 = 0;
	if (d3_HardwareAvailable != 0) {
		d3d_ReleaseRenderDevice();
	}
	dd_ReleaseDisplayResources();
}
#else
typedef struct {
	int used;
	char pad4[0x3d8];
} Slot_439490;
/* SIZE 0x3dc */

typedef void (*node_fn_439490)(char* node);

extern char d3_Initialized;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern char* d3_MegaCamera;
extern void* d3_RenderNodePool;

void d3_SelectSceneContext(int a, int b);
#ifdef REBREW_GOLD
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj);
#else
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj);
#endif
void d3_FreeMeshObject(char* p);
#ifdef REBREW_GOLD
void d3_ReleaseRenderDeviceContext(D3_FLOOR_GOLD* a);
#else
void d3_ReleaseRenderDeviceContext(D3_FLOOR_TL* a);
#endif
/* forward decl removed: d3_FreeSkyDome from d3_object.h */
void m_FreeTracked(void* p);
void d3_ReleaseRenderVertexBuffer(void);
#include "Develop/Units/d3/d3_animation.h"
/* forward decl removed: m_pool_free_all from m_alloc.h */
void d3_DestroySkySystem(void);
void d3_ShutdownNoop(void);
void d3_ReleaseAllRenderTextures(void);
void d3_ResetLightBuffers(void);
void d3_ShutdownFinalNoop(void);

/* ADDRESS: GOLDTL 0x00439490 */
/* ADDRESS: GOLDDETL 0x004323a0 */
void d3_Shutdown(void)
{
	int saved;
	int i;

	if (d3_Initialized == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	d3_Initialized = 0;
	for (i = 0; i < 64; i++) {
		if (i != saved && ((Slot_439490*) d3_SceneContextSlots)[i].used != 0) {
			d3_SelectSceneContext(i, 1);
			while (d3_ObjectListHead != d3_SceneRootSentinel) {
				d3_DisposeObject((void*) d3_ObjectListHead);
			}
			d3_MegaCamera = 0;
			while (d3_SceneRenderListHead != d3_SceneRenderListTailSentinel) {
				d3_FreeMeshObject(d3_SceneRenderListHead);
			}
			if (d3_CurrentFloor != 0) {
				d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
				d3_CurrentFloor = 0;
			}
			if (d3_ActiveSky != 0) {
				d3_FreeSkyDome((char*) d3_ActiveSky);
				d3_ActiveSky = 0;
			}
			if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
				m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
				*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
			}
		}
	}
	if (saved != d3_CurrentContextIndex) {
		d3_SelectSceneContext(saved, 1);
	}
	while (d3_ObjectListHead != d3_SceneRootSentinel) {
		d3_DisposeObject((void*) d3_ObjectListHead);
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseRenderDeviceContext((void*) d3_CurrentFloor);
		d3_CurrentFloor = 0;
	}
	if (d3_ActiveSky != 0) {
		d3_FreeSkyDome((char*) d3_ActiveSky);
		d3_ActiveSky = 0;
	}
	d3_ReleaseRenderVertexBuffer();
	if (*(void**) (((char*) d3_ActiveScene) + 0x3c8) != 0) {
		m_FreeTracked(*(void**) (((char*) d3_ActiveScene) + 0x3c8));
		*(void**) (((char*) d3_ActiveScene) + 0x3c8) = 0;
	}
	while (d3_ModelListHead != d3_ModelListSentinel) {
		(*(node_fn_439490*) (d3_ModelListHead + 0x1ec))(d3_ModelListHead);
	}
	while (d3_AnimListHead != d3_AnimListSentinel) {
		d3_ReleaseAnim(d3_AnimListHead, 1);
	}
	m_pool_free_all((void*) &d3_RenderNodePool);
	d3_DestroySkySystem();
	d3s_ReleaseCache();
	d3_ShutdownNoop();
	d3_ReleaseAllRenderTextures();
	d3_ResetLightBuffers();
	d3_ObjectBasePathDir = 0;
	d3_ShutdownFinalNoop();
}
#endif

/* --- d3_ConfigureSceneRenderQuality.c --- */
#if !defined(REBREW_GOLD)
/* SIZE 0x3dc */
typedef struct Player {
	int active;
	char rest[0x3d8];
} Player;

extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];

void d3_SelectSceneContext(int, int);

/* ADDRESS: GOLDDETL 0x004325a0 */
void d3_ConfigureSceneRenderQuality(
	unsigned char floor_mipmapping,
	int unused,
	unsigned char texture_mip_skip,
	unsigned int requested_shadow_texture_size,
	SCENE_PROGRESS progress
)
{
	int previous_context;
	unsigned int context_index;
	unsigned int max_shadow_texture_size;

	previous_context = d3_CurrentContextIndex;
	d3_ResetSceneAuxSlots();
	for (context_index = 0; context_index < 64; context_index++) {
		if (context_index != (unsigned int) previous_context &&
			((Player*) d3_SceneContextSlots)[context_index].active != 0) {
			d3_SelectSceneContext(context_index, 1);
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(previous_context, 1);
	max_shadow_texture_size = d3_ShadowMaxTextureSize;
	d3_ReleaseAllShadowTextures();
	d3_RenderQualityFlags.shadows = requested_shadow_texture_size > 0;
	d3_ShadowTextureSize = max_shadow_texture_size < requested_shadow_texture_size ? max_shadow_texture_size
																				   : requested_shadow_texture_size;
	d3_AllocShadowTextures();
	d3_SetFloorMipmapping(floor_mipmapping);
	if (d3_TextureMipSkip != texture_mip_skip) {
		d3_TextureMipSkip = texture_mip_skip;
		d3_ReloadAllTextures(progress);
	}
}
#endif

/* --- d3_SetTextureQuality.c --- */
#if defined(REBREW_GOLD)
/* Inferred name; sets floor texture options, shadows and texture detail. */
/* ADDRESS: GOLD 0x0043c4e0 */
/* ADDRESS: GOLDDE 0x0043c4e0 */
void d3_SetTextureQuality(
	int floorMode,
	unsigned int resolution,
	unsigned char detail,
	unsigned char shadows,
	SCENE_PROGRESS progress
)
{
	if (d3d_AppliedOptions.shadows != shadows || d3_TextureMipSkip != detail) {
		d3d_AppliedOptions.shadows = shadows;
		d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	}
	d3_SetFloorTextureMode(floorMode);
	d3_SetFloorTextureResolution(resolution & 255);
	if (d3_TextureMipSkip != detail) {
		d3_ResetFloorTileCache();
		d3_TextureMipSkip = detail;
		d3_ReloadAllTextures(1, progress);
	}
}
#endif

/* --- d3_SpawnObject.c --- */
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"

/* forward decls removed: m_alloc from m_alloc.h, strncpy from string.h */

/* ADDRESS: GOLD 0x0043c570 */
/* ADDRESS: GOLDDE 0x0043c570 */
char* d3_SpawnObject(int kind, char* name)
{
	char* o;

	o = m_alloc(0x228, "d3:SpawnObject");
	if (kind >= 5) {
		((D3_OBJECT_VIEW_GOLD*) o)->f_1e8.p = m_alloc(0x1ac, "d3:SpawnObject(lightinfo)");
	}
	d3_InitSceneObject(o);
	if (kind >= 5) {
		switch (name[0]) {
		case 'p':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 7;
			break;
		case 'r':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 6;
			break;
		case 's':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 8;
			break;
		default:
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 5;
			break;
		}
		if (d3_EditorModeEnabled != 0 && ((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 == 6) {
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 5;
		}
	}
	else {
		((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = kind;
	}
	switch (((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32) {
	case 6:
		*(int*) (((D3_OBJECT_VIEW_GOLD*) o)->f_1e8.p + 0x194) = 0;
		break;
	case 8:
		o[0x211] |= 4;
		break;
	}
	((D3_OBJECT_VIEW_GOLD*) o)->f_21c = ((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32;
	strncpy(o, name, 0x40);
	*(int*) (o + 0x208) = (int) d3_ActiveScene;
	return o;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"

/* forward decls removed: m_alloc from m_alloc.h, strncpy from string.h */

/* ADDRESS: GOLDTL 0x00439750 */
/* ADDRESS: GOLDDETL 0x00432660 */
char* d3_SpawnObject(int kind, char* name)
{
	char* o;

	o = m_alloc(0x228, "d3:SpawnObject");
	if (kind >= 5) {
		((D3_OBJECT_VIEW_TL*) o)->f_1e8.p = m_alloc(0x1ac, "d3:SpawnObject(lightinfo)");
		*(float*) (((D3_OBJECT_VIEW_TL*) o)->f_1e8.p + 0x1a0) = 1.0f;
	}
	d3_InitSceneObject(o);
	if (kind >= 5) {
		switch (name[0]) {
		case 'p':
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 7;
			break;
		case 'r':
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 6;
			break;
		case 's':
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 8;
			break;
		default:
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 5;
			break;
		}
		if (d3_EditorModeEnabled != 0 && ((D3_OBJECT_VIEW_TL*) o)->flags2.s32 == 6) {
			((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = 5;
		}
	}
	else {
		((D3_OBJECT_VIEW_TL*) o)->flags2.s32 = kind;
	}
	switch (((D3_OBJECT_VIEW_TL*) o)->flags2.s32) {
	case 6:
		*(int*) (((D3_OBJECT_VIEW_TL*) o)->f_1e8.p + 0x194) = 0;
		break;
	case 8:
		o[0x215] |= 1;
		break;
	}
	((D3_OBJECT_VIEW_TL*) o)->art = ((D3_OBJECT_VIEW_TL*) o)->flags2.s32;
	strncpy(o, name, 0x40);
	((D3_OBJECT_VIEW_TL*) o)->f_20c.s32 = d3_ActiveScene;
	return o;
}
#endif

/* --- d3_CleanupObjectResources.c --- */
extern int d3_SceneResourceCount;
extern void* d3_SceneResourceTable;
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char g_fb9900[];
char d3_FreeObjectLightNodes(char*, int);
/* forward decl removed: d3_VisitSceneObjects defined above */
char d3_ClearMatchingAuxSlot(char* this, int id);

/* ADDRESS: GOLD 0x0043c670 */
/* ADDRESS: GOLDDE 0x0043c670 */
void d3_CleanupObjectResources(D3_OBJECT_VIEW_GOLD* o)
{
	char* scene;

	if (o == 0) {
		return;
	}
	scene = o->f_208;
	if (*(char**) g_fb9900 == ((char*) o)) {
		if (d3_SceneResourceTable != 0) {
			m_FreeTracked(d3_SceneResourceTable);
			d3_SceneResourceTable = 0;
		}
		*(char**) g_fb9900 = 0;
		d3_SceneResourceCount = 0;
	}
	if (o->f_218.s32 == 1 && o->f_21c != 1) {
		o->f_218.s32 = o->f_21c;
	}
	if (o->f_1ec.p != 0 && *(int*) (o->f_1ec.p + 0x968) != 0) {
		if (*(void**) (o->f_1ec.p + 0x960) != 0) {
			m_FreeTracked(*(void**) (o->f_1ec.p + 0x960));
			*(void**) (o->f_1ec.p + 0x960) = 0;
		}
		if (*(void**) (o->f_1ec.p + 0x964) != 0) {
			m_FreeTracked(*(void**) (o->f_1ec.p + 0x964));
			*(void**) (o->f_1ec.p + 0x964) = 0;
		}
	}
	if (o->f_218.s32 == 6 || (o->f_218.s32 == 5 && o->f_0 == 'r')) {
		d3_FreeObjectLightNodes((char*) o, 0);
	}
	d3_VisitSceneObjects(scene, 0, 7, (char (*)(char*, void*)) d3_FreeObjectLightNodes, o);
	if (o->f_218.s32 == 8) {
		d3_VisitSceneObjects(scene, 0, 0x40, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, o);
	}
	if ((o->f_211.c & 4) != 0) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) o);
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) o);
}
#else
#include "Develop/Units/d3/d3_object.h"

/* forward decl removed: d3_VisitSceneObjects defined above */
char d3_ClearMatchingAuxSlot(char* this, int id);

/* ADDRESS: GOLDDETL 0x00432770 */
void d3_CleanupObjectResources(D3_OBJECT_VIEW_TL* o)
{
	int h;

	if (o == 0) {
		return;
	}
	h = o->f_20c.s32;
	if (o->flags2.s32 == 1 && o->art != d3_OBJECT_HIDDEN) {
		o->flags2.s32 = o->art;
	}
	if (o->flags2.s32 == 8) {
		d3_VisitSceneObjects((char*) h, 0, 0x40, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, (char*) o);
	}
	if ((o->zusatz_flag.c & 1) != 0) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (o));
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) (o));
}

#endif

/* --- d3_DisposeObject.c --- */

typedef void (*dispose_fn_4398d0)(char* obj);

extern int d3_SceneResourceCount;
extern void* d3_SceneResourceTable;
extern char d3_Universes[64][992];
extern char g_fb9900[];

void d3_SelectSceneContext(int a, int b);
void d3_FreeObjectAnimation(char* obj);
char d3_ClearMatchingAuxSlot(char* this, int id);
#if !defined(REBREW_GOLD)
/* forward decl removed: d3_VisitSceneObjects defined above */
#endif

void d3snd_StopSourceVoiceSafe(int a);

#if defined(REBREW_GOLD)
char d3_FreeObjectLightNodes(char* obj, int id);
/* forward decl removed: d3_VisitSceneObjects defined above */

/* ADDRESS: GOLD 0x0043c7a0 */
/* ADDRESS: GOLDDE 0x0043c7a0 */
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj)
{
	char* u;
	char* p;
	char* next;
	int state;
	int saved;
	int idx;
	char msg[0x400];

	if (obj == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	u = obj->f_208;
	idx = -1;
	if (*(char**) &d3_ActiveScene != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - (char*) d3_Universes) / 0x3e0;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char*) obj) + 0x1ec))((char*) obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->f_218.s32 == 1 && obj->f_21c != 1) {
		obj->f_218.s32 = obj->f_21c;
	}
	if (*(char**) g_fb9900 == ((char*) obj)) {
		p = *(char**) &d3_SceneResourceTable;
		if (p != 0) {
			m_FreeTracked(p);
			d3_SceneResourceTable = 0;
		}
		*(void**) g_fb9900 = 0;
		*(void**) &d3_SceneResourceCount = 0;
	}
	for (p = *(char**) (u + 0xa4); p != (char*) d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e0) == ((char*) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0 != 0) {
		d3_FreeObjectAnimation((char*) obj);
	}
	if (obj->f_210.u8 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->f_1ec.p != 0 && *(int*) (obj->f_1ec.p + 0x968) != 0) {
		if (*(void**) (obj->f_1ec.p + 0x960) != 0) {
			m_FreeTracked(*(void**) (obj->f_1ec.p + 0x960));
			*(void**) (obj->f_1ec.p + 0x960) = 0;
		}
		if (*(void**) (obj->f_1ec.p + 0x964) != 0) {
			m_FreeTracked(*(void**) (obj->f_1ec.p + 0x964));
			*(void**) (obj->f_1ec.p + 0x964) = 0;
		}
	}
	state = obj->f_218.s32;
	if (state == 6 || (state == 5 && obj->f_0 == 'r')) {
		d3_FreeObjectLightNodes((char*) obj, 0);
	}
	d3_VisitSceneObjects(u, 0, 0x87, (char (*)(char*, void*)) d3_FreeObjectLightNodes, obj);
	if (obj->f_218.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, obj);
	}
	if (obj->f_211.u8 & 4) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) obj);
	}
	if (obj->f_1e8.vp != 0) {
		m_FreeTracked(obj->f_1e8.vp);
		obj->f_1e8.vp = 0;
	}
	if (obj->f_1fc.p != 0) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) obj->f_1fc.p);
	}
	if (obj->f_1f0.p != 0 && !(*(unsigned char*) (obj->f_1f0.p + 0x210) & 1)) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) obj->f_1f0.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_20c);
	d3_CleanupObjectDrawData((D3_OBJECT*) obj);
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#else
/* Disposes a scene object and its children, switching to its universe first. */
/* ADDRESS: GOLDTL 0x004398d0 */
/* ADDRESS: GOLDDETL 0x004327e0 */
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj)
{
	char* u;
	char* p;
	char* next;
	int saved;
	int idx;
	char msg[0x400];

	if (obj == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	u = obj->f_20c.p;
	idx = -1;
	if (((char*) d3_ActiveScene) != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - (char*) d3_Universes) / 0x3dc;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char*) obj) + 0x1ec))((char*) obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->flags2.s32 == 1 && obj->art != d3_OBJECT_HIDDEN) {
		obj->flags2.s32 = obj->art;
	}
	for (p = *(char**) (u + 0xa4); p != d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == ((char*) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0.s32 != 0) {
		d3_FreeObjectAnimation((char*) obj);
	}
	if (obj->flags0.u8 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->flags2.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, (char*) obj);
	}
	if (obj->zusatz_flag.u8 & 1) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (obj));
	}
	if (obj->f_1e8.vp != 0) {
		m_FreeTracked(obj->f_1e8.vp);
		obj->f_1e8.vp = 0;
	}
	if (obj->kinder.p != 0) {
		d3_DisposeObject((D3_OBJECT_VIEW_TL*) obj->kinder.p);
	}
	if (obj->naechstes.p != 0 && !(*(unsigned char*) (obj->naechstes.p + 0x214) & 1)) {
		d3_DisposeObject((D3_OBJECT_VIEW_TL*) obj->naechstes.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_210.s32);
	d3_CleanupObjectDrawData((D3_OBJECT*) (obj));
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#endif

/* --- d3_RegisterSceneObject.c --- */

/* forward decl removed: d3_SetObjectRotation defined below */

/* Offsets of the list links, the flags and the scene of an object. */
#ifdef REBREW_GOLD
#undef OBJECT_NEXT
#define OBJECT_NEXT 0x1f0
#define OBJECT_PREVIOUS 0x1f4
#define OBJECT_SCENE 0x208
#undef OBJECT_LIST_FLAGS
#define OBJECT_LIST_FLAGS 0x210
#else
#undef OBJECT_NEXT
#define OBJECT_NEXT 0x1f4
#define OBJECT_PREVIOUS 0x1f8
#define OBJECT_SCENE 0x20c
#undef OBJECT_LIST_FLAGS
#define OBJECT_LIST_FLAGS 0x214
#endif

/* ADDRESS: GOLD 0x0043ca20 */
/* ADDRESS: GOLDDETL 0x004329b0 */
/* ADDRESS: GOLDDE 0x0043ca20 */
void d3_RegisterSceneObject(char* object)
{
	if (*(int*) (object + 0x218) == 3 && d3_ActiveCamera == 0) {
		d3_SetActiveCamera(object);
		d3_SetObjectRotation(object, (int*) (object + 0x84));
	}
	if (*(int*) (object + 0x218) != 0) {
		*(char**) (object + OBJECT_PREVIOUS) = d3_SceneRootSentinelTail;
		*(char**) (object + OBJECT_NEXT) = d3_SceneRootSentinel;
		*(char**) (d3_SceneRootSentinelTail + OBJECT_NEXT) = object;
		d3_SceneRootSentinelTail = object;
		object[OBJECT_LIST_FLAGS] |= 3;
	}
	*(int*) (object + OBJECT_SCENE) = d3_ActiveScene;
}

/* --- d3_object.c --- */

extern char d3_ClipVertices[];

typedef struct D3_RELEASE_COL {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} D3_RELEASE_COL;

typedef struct D3_RELEASE_SLOT {
	char* name;
	int rest[30];
} D3_RELEASE_SLOT;

typedef void (*D3_MODEL_RELEASE_FN)(char*);

/* forward decl removed: d3_ChangeObjectTransparency defined below */
void d3_ReleaseObjectResources(char*);

/* Offsets in the drawing data of an object part and in its mesh. */
#ifdef REBREW_GOLD
#define PART_MESH 0x10
#define PART_TEXTURES 0x14
#define PART_MATERIAL 0x18
#define PART_ANIMS 0x84
#define PART_ALPHA 0x190
#define MESH_TEXTURE_COUNT 0x1e0
#define MESH_RELEASE 0x1e8
#else
#define PART_MESH 0x318
#define PART_TEXTURES 0x31c
#define PART_MATERIAL 0x320
#define PART_ANIMS 0x390
#define PART_ALPHA 0x49c
#define MESH_TEXTURE_COUNT 0x1e4
#define MESH_RELEASE 0x1ec
#endif

#ifdef REBREW_GOLD
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj);
#else
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj);
#endif

/* Inferred name and placement; this removes a list node, not its hierarchy. */
/* ADDRESS: GOLDDETL 0x00432a40 */
/* ADDRESS: GOLDDE 0x0043cab0 */
void d3_RemoveObjectFromList(D3_OBJECT* object)
{
	switch (object->art) {
	case 3:
		if (d3_ActiveCamera == (char*) object) {
			d3_ActiveCamera = 0;
		}
	case 1:
	case 2:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
		object->naechstes->voriges = object->voriges;
		object->voriges->naechstes = object->naechstes;
		break;
	}
	object->flags0 &= ~2;
}

/* --- d3_AppendObjectSibling.c --- */
typedef struct D3C_61_D3_SCENE_NODE {
#if defined(REBREW_GOLD)
	char pad0[0x1f0];
#else
	char pad0[0x1f4];
#endif
	struct D3C_61_D3_SCENE_NODE* nextSibling;
	struct D3C_61_D3_SCENE_NODE* previousSibling;
	struct D3C_61_D3_SCENE_NODE* parent;
	struct D3C_61_D3_SCENE_NODE* firstChild;
	char pad204[0x10];
	unsigned char isRoot : 1;
} D3C_61_D3_SCENE_NODE;
/* SIZE 0x218 */

/* ADDRESS: GOLD 0x0043cb20 */
/* ADDRESS: GOLDTL 0x00439ba0 */
/* ADDRESS: GOLDDETL 0x00432ab0 */
/* ADDRESS: GOLDDE 0x0043cb20 */
void d3_AppendObjectSibling(D3C_61_D3_SCENE_NODE* a, D3C_61_D3_SCENE_NODE* b)
{
	D3C_61_D3_SCENE_NODE* p;

	b->isRoot = a->parent == 0;
	b->parent = a->parent;
	p = a;
	while (p->nextSibling != 0) {
		p = p->nextSibling;
	}
	p->nextSibling = b;
	b->previousSibling = p;
}

/* --- d3_AttachSceneNode.c --- */
typedef struct D3C_62_D3_SCENE_NODE {
#ifdef REBREW_GOLD
	char pad0[0x1f0];
#else
	char pad0[0x1f4];
#endif
	struct D3C_62_D3_SCENE_NODE* nextSibling;
	struct D3C_62_D3_SCENE_NODE* previousSibling;
	struct D3C_62_D3_SCENE_NODE* parent;
	struct D3C_62_D3_SCENE_NODE* firstChild;
	char pad204[0x10];
	unsigned char isRoot : 1;
} D3C_62_D3_SCENE_NODE;
/* SIZE 0x218 */

/* forward decl removed: d3_AppendObjectSibling and d3_RegisterSceneObject defined above */

/* ADDRESS: GOLDTL 0x00439c00 */
/* ADDRESS: GOLDDETL 0x00432b10 */
/* ADDRESS: GOLDDE 0x0043cb80 */
void d3_AttachSceneNode(D3C_62_D3_SCENE_NODE* a, D3C_62_D3_SCENE_NODE* b)
{
	b->isRoot = a == 0;
	if (a != 0) {
		if (a->firstChild != 0) {
			d3_AppendObjectSibling((D3C_61_D3_SCENE_NODE*) a->firstChild, (D3C_61_D3_SCENE_NODE*) b);
			b->parent = a;
			return;
		}
		a->firstChild = b;
		b->parent = a;
		return;
	}
	d3_RegisterSceneObject((char*) b);
}

/* --- d3_SetActiveCamera.c --- */

void d3_InvalidateSceneRenderCache(unsigned char);

/* ADDRESS: GOLDDETL 0x00432b70 */
/* ADDRESS: GOLDDE 0x0043cbe0 */
void d3_SetActiveCamera(char* camera)
{
	if (camera == d3_ActiveCamera) {
		return;
	}
	if (*(int*) (camera + 0x218) != 3) {
		return;
	}
	d3_ActiveCamera = camera;
	d3_InvalidateSceneRenderCache(0);
}

/* --- d3_AllocObjectGeometry.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043cc10 */
/* ADDRESS: GOLDDE 0x0043cc10 */
void d3_AllocObjectGeometry(char* p)
{
	int a;
	int n;

	if (*(int*) (p + 8) == 0) {
		return;
	}
	if (*(int*) (p + 0xc) == 0) {
		return;
	}
	a = *(int*) (p + 4);
	if (a != 0) {
		m_FreeTracked((void*) a);
		*(int*) (p + 4) = 0;
	}
	*(int*) (p + 4) = (int) m_alloc(*(int*) (p + 0xc) * 40, "d3:AllocObjectPolys");
	a = *(int*) p;
	if (a != 0) {
		m_FreeTracked((void*) a);
		*(int*) p = 0;
	}
	n = *(int*) (p + 8) + 8;
	*(int*) p = (int) m_alloc(n * 80, "d3:AllocObjectPoints");
}
#endif

typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V43a3f0;
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c);

/* ADDRESS: GOLD 0x0043cc90 */
/* ADDRESS: GOLDTL 0x00439c90 */
/* ADDRESS: GOLDDETL 0x00432ba0 */
/* ADDRESS: GOLDDE 0x0043cc90 */
void d3_ReleaseObjectResources(char* part)
{
	D3_RELEASE_COL color;
	D3_RELEASE_SLOT* anims;
	int i;

	if (*(unsigned char*) (part + PART_ALPHA) < 0xff || (part[PART_ALPHA + 2] & 1) != 0) {
		*(int*) &color = 0;
		color.c = 0;
		color.a = 0xff;
		d3_ChangeObjectTransparency(*(char**) (part + PART_MATERIAL), part, *(V43a3f0*) &color);
	}
#ifdef REBREW_GOLD
	if (*(int*) (part + 8) > 0 && *(void**) part != 0) {
		m_FreeTracked(*(void**) part);
		*(void**) part = 0;
		*(int*) (part + 8) = 0;
	}
	if (*(int*) (part + 0xc) > 0 && *(void**) (part + 4) != 0) {
		m_FreeTracked(*(void**) (part + 4));
		*(void**) (part + 4) = 0;
		*(int*) (part + 0xc) = 0;
	}
#else
	*(int*) (part + 0x310) = 0;
	*(int*) (part + 0x314) = 0;
#endif
	if (*(int**) (part + PART_TEXTURES) != 0) {
		if (*(char**) (part + PART_MESH) != 0) {
			for (i = 0; i < *(int*) (*(char**) (part + PART_MESH) + MESH_TEXTURE_COUNT); i++) {
				if ((*(int**) (part + PART_TEXTURES))[i] != 0) {
#ifdef REBREW_GOLD
					d3_ReleaseTexture((SCENE_RESOURCE*) (*(int**) (part + PART_TEXTURES))[i]);
#else
					d3_ReleaseTexture((*(int**) (part + PART_TEXTURES))[i]);
#endif
				}
			}
		}
		m_FreeTracked(*(int**) (part + PART_TEXTURES));
		*(int**) (part + PART_TEXTURES) = 0;
	}
	if (*(char**) (part + PART_MESH) != 0) {
		(*(D3_MODEL_RELEASE_FN*) (*(char**) (part + PART_MESH) + MESH_RELEASE))(*(char**) (part + PART_MESH));
		*(char**) (part + PART_MESH) = 0;
	}
	anims = (D3_RELEASE_SLOT*) (part + PART_ANIMS);
	for (i = 0; i < 3; i++) {
		if (anims[i].name != 0) {
			d3_ReleaseAnim(anims[i].name, 0);
			anims[i].name = 0;
		}
	}
}

/* Inferred name and placement; native draw-part providers remain separate. */
/* ADDRESS: GOLDDETL 0x00432c90 */
/* ADDRESS: GOLDDE 0x0043cd80 */
void d3_CleanupObjectDrawData(D3_OBJECT* object)
{
	int i;

	if (object->zeichendaten != 0) {
		for (i = 0; i < object->zeichendaten->teile_anzahl; i++) {
			d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[i]);
		}
		d3_ReleaseObjectResources((char*) &object->zeichendaten->teile[3]);
		object->zeichendaten->teile_anzahl = 0;
		m_FreeTracked(object->zeichendaten);
		object->zeichendaten = 0;
	}
	object->kontext = 0;
}

/* Inferred auxiliary cleanup; per-record providers retain their native identities. */
#ifdef REBREW_GOLD
/* forward decl removed: d3_ReleaseMeshSlotTextures defined above */
#endif

/* --- d3_ResetMorphExt.c --- */
typedef struct D3_MORPH_SLOT_STATE {
	int f0;
	int f4;
	char pad8[0x5c];
	int f64;
	int f68;
	int f6c;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	char pad71[0xb];
} D3_MORPH_SLOT_STATE;
/* SIZE 0x7c */

/* ADDRESS: GOLDTL 0x00439e10 */
/* ADDRESS: GOLDDETL 0x00432d20 */
void d3_ResetMorphExt(char* a, int v)
{
	int i;
	D3_MORPH_SLOT_STATE* e;

	*(int*) (a + 0x49c) = 0;
	a[0x49c] = 0xff;
	*(int*) (a + 0x324) = 0;
	*(int*) (a + 0x310) = 0;
	*(int*) (a + 0x314) = 0;
	*(int*) (a + 0x318) = 0;
	*(int*) (a + 0x320) = v;
	e = (D3_MORPH_SLOT_STATE*) (a + 0x32c);
	for (i = 3; i != 0; i--) {
		e->b1 = 0;
		e->f64 = 0;
		e->f0 = 0;
		e->f4 = 0;
		((int*) e)[-1] = 0;
		e->f68 = 0;
		e++;
	}
}

/* --- d3_ResetObjectAnimationContext.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043ce10 */
/* ADDRESS: GOLDDE 0x0043ce10 */
void d3_ResetObjectAnimationContext(unsigned char* a, int b)
{
	unsigned char* p;
	int i;

	*(int*) (a + 0x190) = 0;
	a[0x190] = 0xff;
	*(int*) (a + 0) = 0;
	*(int*) (a + 8) = 0;
	*(int*) (a + 4) = 0;
	*(int*) (a + 0xc) = 0;
	*(int*) (a + 0x10) = 0;
	*(int*) (a + 0x18) = b;
	p = a + 0x20;
	for (i = 3; i != 0; i--) {
		p[0x70] &= 0xfd;
		*(int*) (p + 0x64) = 0;
		*(int*) (p + 0) = 0;
		*(int*) (p + 4) = 0;
		*(int*) (p - 4) = 0;
		*(int*) (p + 0x68) = 0;
		p += 0x7c;
	}
}
#endif

/* --- d3_InitSceneObject.c --- */
typedef struct {
	int v[6];
} D3_OBJ_MORPH_SLOT;
/* SIZE 0x18 */

typedef struct {
	float f;
	int n;
	char pad08[0x38 - 0x8];
} D3_ANIM_LEVEL_DESC;
/* SIZE 0x38 */

typedef struct {
	char pad000[0x30];
	D3_ANIM_LEVEL_DESC lvl[7];
} D3_OBJ_ANIM_BANK;
/* SIZE 0x1b8 */

typedef struct {
	char pad000[0x9c];
	D3_OBJ_MORPH_SLOT rec[10];
} D3_OBJ_INIT_VIEW;
/* SIZE 0x18c */

/* forward decl removed: d3_SetObjectEulerRotation defined above */

/* ADDRESS: GOLDTL 0x00439e70 */
/* ADDRESS: GOLDDETL 0x00432d80 */
/* ADDRESS: GOLD 0x0043ce60 */
/* ADDRESS: GOLDDE 0x0043ce60 */
void d3_InitSceneObject(char* o)
{
	int i;
	unsigned int j;
#ifdef REBREW_GOLD
	unsigned char b0, b1, b2, b3;
#endif
#ifdef REBREW_GOLD
	char* anim;
#endif

	for (i = 0; i < 10; i++) {
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[0] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[1] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[2] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[3] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[4] = 0;
		((D3_OBJ_INIT_VIEW*) o)->rec[i].v[5] = 0;
	}
#ifdef REBREW_GOLD
	b1 = (o[0x211] & 0xa2) | 2;
	b0 = o[0x210] & 0x18;
	b2 = o[0x212] & 0xc1;
	b3 = o[0x213] & 0xcf;
	o[0x211] = b1;
	anim = *(char**) (o + 0x1e8);
	*(int*) (o + 0x214) = 0;
	*(int*) (o + 0x1f4) = 0;
	*(int*) (o + 0x1f0) = 0;
	*(int*) (o + 0x1fc) = 0;
	*(int*) (o + 0x1f8) = 0;
	*(int*) (o + 0x20c) = 0;
	o[0x212] = b2;
	o[0x210] = b0 | 0x65;
	o[0x213] = b3;
#else
	*(int*) (o + 0x1f8) = 0;
	*(int*) (o + 0x1f4) = 0;
	*(int*) (o + 0x200) = 0;
	*(int*) (o + 0x1fc) = 0;
	*(int*) (o + 0x210) = 0;
	o[0x215] &= 0x78;
	o[0x216] &= 0xf0;
	o[0x214] = (o[0x214] & 8) | 0x95;
	o[0x217] &= 0xf3;
#endif
	*(int*) (o + 0x218) = 1;
	((D3_OBJECT*) o)->scene_kind = 0;
	((D3_OBJECT*) o)->pick_mask = 0;
	*(int*) (o + 0x40) = 0;
	*(int*) (o + 0x1d0) = 0;
	*(int*) (o + 0x1d4) = 0;
	*(int*) (o + 0x44) = 0;
#ifdef REBREW_GOLD
	if (anim != 0) {
		*(int*) (anim + 0x198) = 0;
		*(int*) (*(char**) (o + 0x1e8) + 0x1a0) = 15;
		*(float*) (*(char**) (o + 0x1e8) + 0x19c) = 0.3f;
#else
	if (*(char**) (o + 0x1e8) != 0) {
		*(int*) (*(char**) (o + 0x1e8) + 0x19c) = 15;
		*(float*) (*(char**) (o + 0x1e8) + 0x198) = 0.3f;
#endif
		*(int*) (*(char**) (o + 0x1e8) + 0x1a4) = 0;
#ifdef REBREW_GOLD
		for (j = 0; j < 0x188; j += 0x38) {
			((D3_ANIM_LEVEL_DESC*) (j + *(unsigned int*) (o + 0x1e8) + 0x30))->n = 15;
			((D3_ANIM_LEVEL_DESC*) (j + *(unsigned int*) (o + 0x1e8) + 0x30))->f = 0.3f;
		}
#else
		for (j = 0; j < 7; j++) {
			(*(D3_OBJ_ANIM_BANK**) (o + 0x1e8))->lvl[j].n = 15;
			(*(D3_OBJ_ANIM_BANK**) (o + 0x1e8))->lvl[j].f = 0.3f;
		}
#endif
	}
	*(int*) (o + 0x6c) = 0;
	*(int*) (o + 0x70) = 0;
	*(int*) (o + 0x74) = 0;
	*(int*) (o + 0x78) = 0;
	*(int*) (o + 0x7c) = 0;
	*(int*) (o + 0x80) = 0;
	d3_SetObjectEulerRotation((int) o, 0, 0, 0);
	d3_SetNodePositionXYZ((int) o, 0, 0, 0);
}

/* --- d3_AddObjectDrawData.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/m_alloc/m_alloc.h"
void d3_ResetObjectAnimationContext(unsigned char*, int);

/* ADDRESS: GOLD 0x0043cfb0 */
/* ADDRESS: GOLDDE 0x0043cfb0 */
void d3_AddObjectDrawData(D3_OBJECT_VIEW_GOLD* o)
{
	int i;

	if (o->f_1ec.p == 0) {
		o->f_1ec.p = m_alloc(0x970, "d3:AddObjectDrawData");
		for (i = 0; i <= 3; ++i) {
			d3_ResetObjectAnimationContext((unsigned char*) (o->f_1ec.p + i * 0x198 + 0xf4), (int) o);
		}
		for (i = 0; i < 4; ++i) {
			*(int*) (o->f_1ec.p + i * 0x80 + 0x76c) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x770) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x774) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x758) = 0;
			*(int*) (o->f_1ec.p + i * 0x80 + 0x754) = 0;
		}
		*(unsigned char*) (o->f_1ec.p + 0x96c) = 0;
		*o->f_1ec.ip = 0;
		*(int*) (o->f_1ec.p + 0x960) = 0;
		*(int*) (o->f_1ec.p + 0x964) = 0;
		*(int*) (o->f_1ec.p + 0x968) = 0;
		*(int*) (o->f_1ec.p + 0x954) = 0;
		*(float*) (o->f_1ec.p + 0x958) = 1.0f;
		*(int*) (o->f_1ec.p + 0x95c) = 0;
		*(int*) (o->f_1ec.p + 0xb0) = -1;
		*(unsigned char*) (o->f_1ec.p + 0x96d) |= 0x40;
	}
}
#else
#include "Develop/Units/d3/d3_object.h"

/* forward decl removed: m_alloc from m_alloc.h */

/* ADDRESS: GOLDDETL 0x00432eb0 */
void d3_AddObjectDrawData(D3_OBJECT_VIEW_TL* o)
{
	int i;

	if (o->zeichendaten.p == 0) {
		o->zeichendaten.p = m_alloc(0x1640, "d3:AddObjectDrawData");
		for (i = 0; i <= 3; i++) {
			d3_ResetMorphExt(o->zeichendaten.p + i * 0x4a4 + 0xf4, (int) (char*) o);
		}
		for (i = 0; i < 4; i++) {
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a0) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a4) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x13a8) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x138c) = 0;
			*(int*) (o->zeichendaten.p + i * 0x9c + 0x1384) = 0;
		}
		*(unsigned char*) (o->zeichendaten.p + 0x163c) = 0;
		*o->zeichendaten.ip = 0;
		*(int*) (o->zeichendaten.p + 0x15f4) = 0;
		*(float*) (o->zeichendaten.p + 0x15f8) = 1.0f;
		*(int*) (o->zeichendaten.p + 0xb0) = -1;
		*(unsigned char*) (o->zeichendaten.p + 0x163d) |= 0x40;
	}
}

#endif

/* ADDRESS: GOLDDETL 0x00432fb0 */
/* ADDRESS: GOLDDE 0x0043d0e0 */
void d3_UnlinkObject(D3_OBJECT* object)
{
	if (object->naechstes != 0) {
		object->naechstes->voriges = object->voriges;
		if (object->voriges != 0) {
			object->voriges->naechstes = object->naechstes;
		}
		else if (object->eltern->kinder == object) {
			object->eltern->kinder = object->naechstes;
		}
	}
	else {
		if (object->voriges != 0) {
			object->voriges->naechstes = 0;
		}
		else if (object->eltern->kinder == object) {
			object->eltern->kinder = 0;
		}
	}
	object->eltern = 0;
	object->voriges = 0;
	object->naechstes = 0;
	object->flags0 &= ~2;
}

/* --- d3_CloneObject.c --- */

typedef struct V8 {
	float v[8];
} V8;

typedef struct V6 {
	float v[6];
} V6;

typedef struct Obj {
	char name[0x4c];
	V8 a;
	V6 b;
	V6 c;
	char body[0xf0];
	char pad18c[0x1cc - 0x18c];
	int f1cc;
	int f1d0;
	char pad1d4[0x1e8 - 0x1d4];
	char* light;
	char* ext;
#ifdef REBREW_GOLD
	char pad1f0[0x210 - 0x1f0];
	unsigned char flags[0x18];
#else
	char pad1f0[0x214 - 0x1f0];
	unsigned char flags[0x14];
#endif
} Obj;
/* SIZE 0x228 */

/* forward decl removed: m_alloc from m_alloc.h */
/* forward decls removed: d3_InitSceneObject and d3_AddObjectDrawData defined above */
/* forward decl removed: d3_SetNodePosition defined above */
/* forward decl removed: d3_SetObjectRotation defined below */

#ifdef REBREW_GOLD
#define CLONE_EXT_A 0x954
#define CLONE_EXT_B 0x958
#define CLONE_EXT_PARTS 0x96c
#define CLONE_EXT_MODEL 0x104
#define CLONE_FLAG1_MASK 0x9f
#else
#define CLONE_EXT_A 0x15f4
#define CLONE_EXT_B 0x15f8
#define CLONE_EXT_PARTS 0x163c
#define CLONE_EXT_MODEL 0x40c
#define CLONE_FLAG1_MASK 0xef
#endif
/* forward decl removed: d3_AttachCachedModelParts defined above */

/* ADDRESS: GOLD 0x0043d180 */
/* ADDRESS: GOLDTL 0x0043a140 */
/* ADDRESS: GOLDDETL 0x00433050 */
/* ADDRESS: GOLDDE 0x0043d180 */
Obj* d3_CloneObject(Obj* src)
{
	Obj* o = 0;
	Obj* r;
	unsigned char* p;

	r = 0;
	if (src) {
		o = m_alloc(0x228, "d3:CloneObject");
		if (*(int*) ((char*) src + 0x218) >= 5) {
			o->light = m_alloc(0x1ac, "d3:CloneObject(lightinfo)");
		}
		d3_InitSceneObject((char*) o);
		strcpy(o->name, src->name);
		strcat(o->name, "_");
		o->a.v[0] = src->a.v[0];
		o->a.v[1] = src->a.v[1];
		o->a.v[2] = src->a.v[2];
		o->a.v[3] = src->a.v[3];
		o->a.v[4] = src->a.v[4];
		o->a.v[5] = src->a.v[5];
		o->a.v[6] = src->a.v[6];
		o->a.v[7] = src->a.v[7];
		o->c.v[0] = src->c.v[0];
		o->c.v[1] = src->c.v[1];
		o->c.v[2] = src->c.v[2];
		o->c.v[3] = src->c.v[3];
		o->c.v[4] = src->c.v[4];
		o->c.v[5] = src->c.v[5];
		o->b.v[0] = src->b.v[0];
		o->b.v[1] = src->b.v[1];
		o->b.v[2] = src->b.v[2];
		o->b.v[3] = src->b.v[3];
		o->b.v[4] = src->b.v[4];
		o->b.v[5] = src->b.v[5];
		o->f1d0 = 0;
		o->f1cc = 0;
		if (src->light) {
			char* d;
			char* s;
			int n;

			n = 0x188;
			s = src->light;
			d = o->light;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (d);
				const char* copy_src_ = (const char*) (s);
				int copy_len_ = (int) (n);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		}
		{
			char* d;
			char* s;
			int n;

			n = 0xf0;
			s = src->body;
			d = o->body;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (d);
				const char* copy_src_ = (const char*) (s);
				int copy_len_ = (int) (n);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		}
		{
			unsigned char* d;
			unsigned char* s;
			int n;

			n = sizeof(o->flags);
			s = src->flags;
			d = p = o->flags;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (d);
				const char* copy_src_ = (const char*) (s);
				int copy_len_ = (int) (n);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		__asm {
			mov edi, d           ; edi = destination
			mov esi, s           ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
#endif
		}
		if (src->ext) {
			d3_AddObjectDrawData((void*) o);
			*(int*) (o->ext + CLONE_EXT_A) = *(int*) (src->ext + CLONE_EXT_A);
			*(int*) (o->ext + CLONE_EXT_B) = *(int*) (src->ext + CLONE_EXT_B);
			if (*(unsigned char*) (src->ext + CLONE_EXT_PARTS) > 0) {
				d3_AttachCachedModelParts((char*) o, 0, (char*) *(int*) (src->ext + CLONE_EXT_MODEL));
			}
		}
		{
			unsigned char a;
			unsigned char b;

			a = p[0];
			b = o->flags[1];
			o->flags[1] = b & CLONE_FLAG1_MASK;
			p[0] = (a & 0xfc) | 4;
		}
		d3_SetNodePosition((char*) o, (int*) &o->a);
		d3_SetObjectRotation((char*) o, (int*) &o->c);
		r = o;
	}
	return r;
}

/* --- d3_ChangeObjectTransparency.c --- */
/* V43a3f0 defined above */

typedef struct Tex Tex;
void* d3_DetachAndReleaseTexture(Tex* t, char all);
int d3_CloneTextureIfOpaque(int h, V43a3f0 c, int flag);

/* forward decl removed: m_alloc from m_alloc.h */
void m_FreeTracked(void*);
void d3_ApplyMaterialVertexColors();
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d430 */
/* ADDRESS: GOLDDE 0x0043d430 */
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c)
{
	int* tbl;
	int n;
	int i;
	int j;
	int tex;

	if (a == 0 || b == 0) {
		return;
	}
	if (*(int*) (*(char**) (b + 0x10) + 0x1e0) < 0) {
		return;
	}
	if (c.r >= 0xff && !c.f0) {
		tbl = (int*) m_alloc(*(int*) (*(char**) (b + 0x10) + 0x1e0) * 8, "!d3:ChangeObjectTransparency()");
		a[0x211] &= 0x7f;
		*(int*) (b + 0x190) = 0;
		((V43a3f0*) (b + 0x190))->r = 0xff;
		((V43a3f0*) (b + 0x190))->f0 = 0;
		n = 0;
		for (i = 0; i < *(int*) (b + 0xc); i++) {
			tex = *(int*) (*(char**) (b + 4) + i * 0x28 + 0x14);
			if (tex != 0) {
				for (j = 0; j < n; j++) {
					if (tbl[j * 2] == tex) {
						break;
					}
				}
				if (j == n) {
					tbl[j * 2] = tex;
					tbl[j * 2 + 1] = (int) d3_DetachAndReleaseTexture((Tex*) tex, 1);
					n++;
				}
				*(int*) (*(char**) (b + 4) + i * 0x28 + 0x14) = tbl[j * 2 + 1];
			}
		}
		m_FreeTracked(tbl);
		d3_ApplyMaterialVertexColors(a, b, 0, c);
		return;
	}
	if (((V43a3f0*) (b + 0x190))->r == 0xff && !((V43a3f0*) (b + 0x190))->f0) {
		a[0x211] |= 0x80;
		tbl = (int*) m_alloc(*(int*) (*(char**) (b + 0x10) + 0x1e0) << 3, "!d3:ChangeObjectTransparency()");
		n = 0;
		for (i = 0; i < *(int*) (b + 0xc); i++) {
			tex = *(int*) (*(char**) (b + 4) + i * 0x28 + 0x14);
			if (tex != 0) {
				for (j = 0; j < n; j++) {
					if (tbl[j * 2] == tex) {
						break;
					}
				}
				if (j == n) {
					tbl[j * 2] = tex;
					tbl[j * 2 + 1] = d3_CloneTextureIfOpaque(tex, c, 1);
					n++;
				}
				*(int*) (*(char**) (b + 4) + i * 0x28 + 0x14) = tbl[j * 2 + 1];
			}
		}
		m_FreeTracked(tbl);
	}
	*(V43a3f0*) (b + 0x190) = c;
	d3_ApplyMaterialVertexColors(a, b, 1, c);
}
#else
/* ADDRESS: GOLDTL 0x0043a3f0 */
/* ADDRESS: GOLDDETL 0x00433300 */
void d3_ChangeObjectTransparency(char* a, char* b, V43a3f0 c)
{
	int i;
	int x;
	V43a3f0* v;
	int* h;

	if (a == 0 || b == 0 || *(int*) (*(char**) (b + 0x318) + 0x1e4) < 0) {
		return;
	}
	v = (V43a3f0*) (b + 0x49c);
	if (c.r >= 0xff && !c.f0) {
		a[0x215] &= ~0x20;
		*(int*) v = 0;
		v->f0 = 0;
		v->r = 0xff;
		for (i = 0; i < *(int*) (*(char**) (b + 0x318) + 0x1e4); i++) {
			h = *(int**) (b + 0x31c);
			x = (int) d3_DetachAndReleaseTexture((Tex*) h[i], 1);
			(*(int**) (b + 0x31c))[*(int*) (*(char**) (b + 0x318) + 0x1e4) + i] = x;
			(*(int**) (b + 0x31c))[i] = x;
		}
		return;
	}
	if (v->r == 0xff && !v->f0) {
		a[0x215] |= 0x20;
		for (i = 0; i < *(int*) (*(char**) (b + 0x318) + 0x1e4); i++) {
			x = d3_CloneTextureIfOpaque((*(int**) (b + 0x31c))[i], c, 1);
			(*(int**) (b + 0x31c))[*(int*) (*(char**) (b + 0x318) + 0x1e4) + i] = x;
			(*(int**) (b + 0x31c))[i] = x;
		}
	}
	*v = c;
}
#endif

/* --- d3_SetObjectColorCallback.c --- */
/* forward decl removed: d3_ChangeObjectTransparency defined above */

#if defined(REBREW_GOLD)
#define D3_COLOR_OBJ_COUNT_OFF 0x96c
#define D3_COLOR_OBJ_STRIDE 0x198
#else
#define D3_COLOR_OBJ_COUNT_OFF 0x163c
#define D3_COLOR_OBJ_STRIDE 0x4a4
#endif

/* ADDRESS: GOLDTL 0x0043a540 */
/* ADDRESS: GOLDDETL 0x00433450 */
/* ADDRESS: GOLDDE 0x0043d630 */
char d3_SetObjectColorCallback(char* a, int* v)
{
	unsigned int i;

	if (*(char**) (a + 0x1ec) != 0) {
		for (i = 0; i < *(unsigned char*) (*(char**) (a + 0x1ec) + D3_COLOR_OBJ_COUNT_OFF); i++) {
			d3_ChangeObjectTransparency(a, *(char**) (a + 0x1ec) + i * D3_COLOR_OBJ_STRIDE + 0xf4, *(V43a3f0*) v);
		}
	}
	return 1;
}

/* --- d3_VisitObjectAttachments.c --- */
extern int d3_ActiveScene;

#if defined(REBREW_GOLD)
/* forward decl removed: d3_VisitSceneObjects defined above */
#else
/* forward decl removed: d3_VisitSceneObjects defined above */
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d690 */
/* ADDRESS: GOLDDE 0x0043d690 */
void d3_VisitObjectAttachments(int objectHandle, int callbackContext)
{
	if (objectHandle != 0) {
		d3_VisitSceneObjects(
			(char*) d3_ActiveScene,
			(char*) objectHandle,
			0x240,
			(char (*)(char*, void*)) d3_SetObjectColorCallback,
			(void*) callbackContext
		);
	}
}
#else
/* ADDRESS: GOLDTL 0x0043a5a0 */
/* ADDRESS: GOLDDETL 0x004334b0 */
void d3_VisitObjectAttachments(int objectHandle, int callbackContext)
{
	if (objectHandle == 0) {
		return;
	}
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		(char*) objectHandle,
		0x240,
		(char (*)(char*, void*)) d3_SetObjectColorCallback,
		(void*) callbackContext
	);
}
#endif

/* --- d3_AccumulateObjectBounds.c --- */
typedef float* (*D3_ACCUM_BOUNDS_FN)(char*, char*, char*);

/* forward decl removed: d3_UpdateObjectCameraTransform defined above */

char d3_AccumulateObjectBounds(char* o, float* bb)
{
	float* p;
	float* row;
	int j;
	int k;

	if (*(char**) (o + 0x1cc) != 0 && *(char**) (o + 0x1ec) != 0) {
		if ((o[0x216] & 0x20) == 0) {
			d3_UpdateObjectCameraTransform(o, d3_ActiveCamera, 0);
		}
		p = (*(D3_ACCUM_BOUNDS_FN*) (*(char**) (*(char**) (o + 0x1cc) + 0x318) +
									 0x1f0))(o, *(char**) (o + 0x1cc), *(char**) (o + 0x1ec) + 8);
		for (j = 0; j < 8; j++) {
			row = p + j * 20;
			for (k = 0; k < 3; k++) {
				bb[k] = (double) bb[k] < row[k] ? bb[k] : row[k];
				bb[k + 4] = (double) bb[k + 4] > row[k] ? bb[k + 4] : row[k];
			}
		}
	}
	return 1;
}

/* --- d3_ComputeSceneBoundingBox.c --- */

/* forward decl removed: d3_VisitSceneObjects defined above */

void d3_ComputeSceneBoundingBox(float* mn, float* mx)
{
	float bb[8];

	bb[0] = 1.0e10f;
	bb[1] = 1.0e10f;
	bb[2] = 1.0e10f;
	bb[4] = -1.0e10f;
	bb[5] = -1.0e10f;
	bb[6] = -1.0e10f;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x40, (char (*)(char*, void*)) d3_AccumulateObjectBounds, bb);
	mn[0] = bb[0];
	mn[1] = bb[1];
	mn[2] = bb[2];
	mx[0] = bb[4];
	mx[1] = bb[5];
	mx[2] = bb[6];
}

/* --- d3_StartChildAnimByName.c --- */

extern char str_empty[];

typedef struct D3_ANIM_LIST_ENTRY {
	char name[0x58];
} D3_ANIM_LIST_ENTRY;

typedef struct D3_ANIM_LIST {
	char pad0[0x74];
#if defined(REBREW_GOLD)
	D3_ANIM_LIST_ENTRY items[4];
	char pad1d4[0x208 - 0x1d4];
#else
	D3_ANIM_LIST_ENTRY items[6];
	char pad284[0x2a0 - 0x284];
#endif
	unsigned char count;
} D3_ANIM_LIST;

typedef struct D3_ANIM_OV {
	char pad0[0xb4];
	char name[0x40];
#if defined(REBREW_GOLD)
	char padf4[0x104 - 0xf4];
#else
	char padf4[0x40c - 0xf4];
#endif
	D3_ANIM_LIST* list;
} D3_ANIM_OV;

typedef struct D3_ANIM_OBJ {
	char pad0[0x1ec];
	D3_ANIM_OV* ov;
#if defined(REBREW_GOLD)
	char pad1f0[0x1f8 - 0x1f0];
#else
	char pad1f0[0x1fc - 0x1f0];
#endif
	struct D3_ANIM_OBJ* parent;
} D3_ANIM_OBJ;

/* forward decl removed: d3_UpdateObjectAnimPose defined above */

/* ADDRESS: GOLD 0x0043d6c0 */
/* ADDRESS: GOLDTL 0x0043a720 */
/* ADDRESS: GOLDDETL 0x004334e0 */
/* ADDRESS: GOLDDE 0x0043d6c0 */
char d3_AttachChildToParentPoint(D3_ANIM_OBJ* o, char* name)
{
	D3_ANIM_OBJ* p;
	D3_ANIM_LIST* l;
	int i;

	if (o != 0 && name != 0 && o->parent != 0 && o->ov != 0) {
		o->ov->name[0] = str_empty[0];
		p = o->parent;
		if (p->ov != 0) {
			l = p->ov->list;
			if (l != 0) {
				for (i = 0; i < l->count; i++) {
					if (strcmp(l->items[i].name, name) == 0) {
						break;
					}
				}
				if (i < l->count) {
					strcpy(o->ov->name, name);
					d3_BindAnimTrackNodes((char*) p);
					d3_UpdateObjectAnimPose((int) p);
					return 1;
				}
			}
		}
	}
	return 0;
}

/* --- d3_UpdateObjectLodMesh.c --- */
#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0043d7c0 */
void d3_UpdateObjectLodMesh(void* obj)
{
	void* r;
	char buf1[0x40];
	typedef int (*method_t)(void*, void*, void*);

	r = (void*) d3_SelectObjectLod((D3_OBJECT_VIEW_GOLD*) obj);
	if (r != 0) {
		if ((int) r != *(int*) ((char*) obj + 0x1cc)) {
			*(int*) ((char*) obj + 0x1cc) = (int) r;
		}
		d3_BuildViewMatrix(
			(char*) obj,
			(*(unsigned char*) ((char*) obj + 0x210) & 0x80) ? 0 : (int) d3_ActiveCamera,
			0,
			(float*) buf1
		);
		((method_t) (*(void**) (((D3_DRAW_PART_GOLD*) r)->f_10 + 0x1f0)))(obj, r, buf1);
		*(unsigned char*) ((char*) obj + 0x210) |= 4;
	}
}
#endif

/* --- d3_UpdateAllObjectLods.c --- */
#if defined(REBREW_GOLD)
/* d3_UpdateAllObjectLods: d3_TraverseSceneObjects(*0x5fb5b0, 0, 0x40, 0x43d7c0). */

/* ADDRESS: GOLDDE 0x0043d840 */
void d3_UpdateAllObjectLods(void)
{
	d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x40, (void (*)(char*)) d3_UpdateObjectLodMesh);
}
#endif

/* --- d3_GetObjectBoundingSphere.c --- */
/* The squared distance goes through dx/dy/dz statements; written as one */
/* expression c2 orders the CSE'd differences y before x. */

typedef struct D3_SPHERE_VEC4 {
	float x;
	float y;
	float z;
	float w;
} D3_SPHERE_VEC4;
/* SIZE 0x10 */

typedef struct D3_BOUNDING_CORNER {
	float x;
	float y;
	float z;
	char padc[0x50 - 0xc];
} D3_BOUNDING_CORNER;

typedef struct D3_BOUNDING_OBJ D3_BOUNDING_OBJ;

typedef struct D3_BOUNDING_API {
#if defined(REBREW_GOLD)
	char pad0[0x1f4];
#else
	char pad0[0x1f0];
#endif
	D3_BOUNDING_CORNER* (*query)(D3_BOUNDING_OBJ* o, void* ctx, char* data);
} D3_BOUNDING_API;

typedef struct D3_BOUNDING_CTX {
#if defined(REBREW_GOLD)
	char pad0[0x10];
#else
	char pad0[0x318];
#endif
	D3_BOUNDING_API* api;
} D3_BOUNDING_CTX;

struct D3_BOUNDING_OBJ {
	char pad0[0x4c];
	int x4c;
	char pad50[0x68 - 0x50];
	float radius;
	char pad6c[0x1cc - 0x6c];
	D3_BOUNDING_CTX* ctx;
	char pad1d0[0x1ec - 0x1d0];
	char* ov;
	char pad1f0[0x218 - 0x1f0];
	int x218;
};

#if defined(REBREW_GOLD)
void d3_TransformPointToRef(D3_BOUNDING_OBJ* o, int arg, int* p, D3_SPHERE_VEC4* out);
#else
void d3_TransformPointToRef(D3_BOUNDING_OBJ* o, char* arg, int* p, D3_SPHERE_VEC4* out);
#endif
/* forward decl removed: d3_UpdateObjectCameraTransform defined above */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d860 */
/* ADDRESS: GOLDDE 0x0043d860 */
char d3_GetObjectBoundingSphere(D3_BOUNDING_OBJ* o, int arg, D3_SPHERE_VEC4* out, float* radius)
{
	D3_BOUNDING_CTX* ctx;
	D3_BOUNDING_CORNER* b;
	D3_BOUNDING_CORNER* q;
	D3_SPHERE_VEC4 c;
	float r;
	float d;
	float* pz;
	float dx;
	float dy;
	float dz;
	char ok;
	int i;

	ok = 0;
	if (o != 0 && (out != 0 || radius != 0)) {
		if (o->x218 == 0) {
			d3_TransformPointToRef(o, arg, &o->x4c, &c);
			r = o->radius;
			goto done;
		}
		ctx = o->ctx;
		if (ctx != 0 && ctx->api != 0) {
			d3_UpdateObjectCameraTransform((char*) o, (char*) arg, 0);
			b = ctx->api->query(o, ctx, o->ov + 0x48);
			if (b != 0) {
				c.x = b->x;
				c.y = b->y;
				pz = &b->z;
				c.z = *pz;
				for (q = b + 1, i = 7; i != 0; i--, q++) {
					c.x += q->x;
					c.y += q->y;
					c.z += q->z;
				}
				c.x = c.x * 0.125f;
				c.y = c.y * 0.125f;
				c.z = c.z * 0.125f;
				r = 0.0f;
				for (i = 8; i != 0; i--, pz += 20) {
					dx = c.x - pz[-2];
					dy = c.y - pz[-1];
					dz = c.z - pz[0];
					d = dx * dx + dy * dy + dz * dz;
					if (!(r > d)) {
						r = d;
					}
				}
				r = sqrt(r);
			done:
				ok = 1;
				if (radius != 0) {
					*radius = r;
				}
				if (out != 0) {
					out->x = c.x;
					out->y = c.y;
					out->z = c.z;
				}
			}
		}
	}
	return ok;
}
#else
/* ADDRESS: GOLDTL 0x0043a820 */
/* ADDRESS: GOLDDETL 0x004335e0 */
char d3_GetObjectBoundingSphere(D3_BOUNDING_OBJ* o, char* arg, D3_SPHERE_VEC4* out, float* radius)
{
	D3_BOUNDING_CTX* ctx;
	D3_BOUNDING_CORNER* b;
	D3_BOUNDING_CORNER* q;
	D3_SPHERE_VEC4 c;
	float r;
	float d;
	float* pz;
	float dx;
	float dy;
	float dz;
	char ok;
	int i;

	ok = 0;
	if (o != 0 && (out != 0 || radius != 0)) {
		if (o->x218 == 0) {
			d3_TransformPointToRef(o, arg, &o->x4c, &c);
			r = o->radius;
			goto done;
		}
		ctx = o->ctx;
		if (ctx != 0 && ctx->api != 0) {
			d3_UpdateObjectCameraTransform((char*) o, (char*) arg, 0);
			b = ctx->api->query(o, ctx, o->ov + 0x48);
			if (b != 0) {
				c.x = b->x;
				c.y = b->y;
				pz = &b->z;
				c.z = *pz;
				for (q = b + 1, i = 7; i != 0; i--, q++) {
					c.x += q->x;
					c.y += q->y;
					c.z += q->z;
				}
				c.x = c.x * 0.125f;
				c.y = c.y * 0.125f;
				c.z = c.z * 0.125f;
				r = 0.0f;
				for (i = 8; i != 0; i--, pz += 20) {
					dx = c.x - pz[-2];
					dy = c.y - pz[-1];
					dz = c.z - pz[0];
					d = dx * dx + dy * dy + dz * dz;
					if (!(r > d)) {
						r = d;
					}
				}
				r = sqrt(r);
			done:
				ok = 1;
				if (radius != 0) {
					*radius = r;
				}
				if (out != 0) {
					out->x = c.x;
					out->y = c.y;
					out->z = c.z;
				}
			}
		}
	}
	return ok;
}
#endif

/* --- d3_FreeObjectInflatedBanks.c --- */
#if defined(REBREW_GOLD)
char d3_FreeObjectLightNodes(char*, int);

/* Inferred: release the four inflated geometry banks. */
/* ADDRESS: GOLD 0x0043da00 */
/* ADDRESS: GOLDDE 0x0043da00 */
void d3_FreeObjectInflatedBanks(char* object)
{
	int i;
	char* bank;
	unsigned char changed;
	V43a3f0 transparency;
	if (object == 0 || ((D3_OBJECT*) object)->zeichendaten == 0) {
		return;
	}
	changed = 0;
	for (i = 0; i <= 3; i++) {
		bank = (char*) ((D3_OBJECT*) object)->zeichendaten + i * 0x198;
		if (*(int*) (bank + 0xfc) > 0) {
			changed = 1;
			if (*(unsigned char*) (bank + 0x284) < 255 || (bank[0x286] & 1)) {
				memset(&transparency, 0, sizeof(transparency));
				transparency.f0 = 0;
				transparency.r = 255;
				d3_ChangeObjectTransparency(object, bank + 0xf4, transparency);
			}
			(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0x100)) = 0;
			(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xfc)) = 0;
			if (*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf4)) {
				m_FreeTracked(*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf4));
				(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf4)) = 0;
			}
			if (*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf8)) {
				m_FreeTracked(*(void**) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf8));
				(*(int*) (i * 0x198 + (unsigned int) ((D3_OBJECT*) object)->zeichendaten + 0xf8)) = 0;
			}
		}
	}
	((D3_OBJECT*) object)->kontext = 0;
	if (changed) {
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x86, (char (*)(char*, void*)) d3_FreeObjectLightNodes, object);
	}
}
#endif

/* --- d3_DeinitUniverse.c --- */

int sprintf(char*, const char*, ...);
#ifdef REBREW_GOLD
void d3_ReleaseFloorGeometryBuffers(char* p);
/* forward decl removed: d3_TraverseSceneObjects defined above */
void d3_FreeObjectInflatedBanks(char* object);
#else
void d3_UniverseCleanupNoop(int);
/* forward decl removed: d3_ReleaseTerrainSurfaces defined above */
#endif

/* ADDRESS: GOLDDETL 0x00433780 */
/* ADDRESS: GOLD 0x0043db30 */
/* ADDRESS: GOLDDE 0x0043db30 */
char d3_DeinitUniverse(int flags)
{
	char buf[0x100];

	sprintf(
		buf,
		"du %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_ReleaseFloorGeometryBuffers((char*) d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x1ff, (void*) d3_FreeObjectInflatedBanks);
	}
#else
	if (d3_CurrentFloor != 0) {
		if ((flags & 2) != 0) {
			d3_UniverseCleanupNoop((int) d3_CurrentFloor);
		}
		d3_ReleaseTerrainSurfaces((char*) d3_CurrentFloor);
	}
#endif
	d3_UniverseStateFlags = flags;
	return 1;
}

/* --- d3_InflateObject.c --- */
#if defined(REBREW_GOLD)
typedef struct {
	char prefix[0x40];
	unsigned int diffuse;
	unsigned int specular;
	char* point;
	unsigned char flags;
	unsigned char mode;
	char tail[2];
} INFLATED_VERTEX;

typedef struct {
	INFLATED_VERTEX* vertex[3];
	int unknown0c;
	char* source;
	char* material;
	int field18;
	int field1c;
	int field20;
	unsigned char field24;
	unsigned char field25;
	unsigned char flags;
	unsigned char field27;
} INFLATED_FACE;

typedef struct {
	INFLATED_VERTEX* vertices;
	INFLATED_FACE* faces;
	int vertex_count;
	int face_count;
	char* source;
	char** materials;
} INFLATED_BANK;

typedef union {
	unsigned int u32;
	struct {
		unsigned char b;
		unsigned char g;
		unsigned char r;
		unsigned char a;
	} bgra;
} COLOR32;

/* ADDRESS: GOLD 0x0043dbc0 */
/* ADDRESS: GOLDDE 0x0043dbc0 */
void d3_InflateObject(char* object)
{
	INFLATED_BANK* bank;
	INFLATED_FACE* face;
	char* source;
	SCENE_RESOURCE* material;
	int* mapping;
	int group;
	unsigned char fresh_faces;
	int count;
	int i;
	int j;
	int material_index;
	int next_material;
	COLOR32 color;
	int fill;
	int len;

	count = (object == 0 || *(void**) (object + 0x1ec) == 0);
	if (count) {
		return;
	}
	object[0x210] |= 4;
	d3_ClearAuxSlotState(object);
	for (group = 0; group <= 3; group++) {
		bank = (INFLATED_BANK*) (*(char**) (object + 0x1ec) + 0xf4 + group * 0x198);
		source = bank->source;
		if (source == 0) {
			continue;
		}
		fresh_faces = 0;
		if (bank->faces == 0 && 0 < (count = *(int*) (source + 0x4c))) {
			bank->face_count = count;
			bank->faces = m_alloc(count * 0x28, "d3:InflateObject(allpolys)");
			fresh_faces = 1;
		}
		if (bank->vertices == 0 && (count = *(int*) (source + 0x44)) > 0) {
			bank->vertex_count = count;
			bank->vertices = m_alloc((count + 8) * 0x50, "d3:InflateObject(allpoints)");
		}
		else if (!fresh_faces) {
			continue;
		}
		color.u32 = 0xffffffffU;
		if (*(int*) (source + 0x44) > 0) {
			for (i = 0; i < bank->vertex_count + 8; i++) {
				bank->vertices[i].point = *(char**) (source + 0x40) + i * 0x18;
				bank->vertices[i].diffuse = color.u32;
				bank->vertices[i].specular = color.u32;
			}
		}
		mapping = m_alloc(d3_TextureBankCount * 4, "d3:!InflateObject(mat)");
		fill = -1;
		len = d3_TextureBankCount * 4;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (mapping);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = (char) (fill);
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
        __asm {
            mov edi, mapping      ; edi = destination
            mov eax, fill         ; eax = fill value
            mov ebx, len          ; ebx = byte count
            mov ah, al            ; replicate the fill byte into ah
            shl eax, 0x10         ; move the two fill bytes to the high word
            mov ecx, eax          ; copy them
            shr ecx, 0x10         ; back down to the low word
            add eax, ecx          ; eax = fill byte in all four bytes
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short FillMapTail ; too short for the aligned path: do it all bytewise
            rep stosb             ; fill one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep stosd             ; fill four bytes at a time
        FillMapTail:
            add ecx, ebx          ; ecx = remaining bytes
            rep stosb             ; fill one byte at a time
        }
		/* clang-format on */
#endif
		next_material = 0;
		face = bank->faces;
		for (i = 0; i < bank->face_count; i++, face++) {
			face->field20 = 0;
			face->flags &= 0xfe;
			face->field1c = 0;
			face->field18 = face->field1c;
			face->source = *(char**) (source + 0x48) + i * 0x38;
			for (j = 0; j < 3; j++) {
				face->vertex[j] = bank->vertices + *(int*) (face->source + 0x18 + j * 4);
				face->vertex[j]->flags |= 0x80;
			}
			face->field24 = 0;
			if (*(int*) (face->source + 0x24) >= 0) {
				material_index = mapping[*(int*) (face->source + 0x24)];
				if (material_index < 0) {
					material_index = (SCENE_RESOURCE*) bank->materials[next_material++] - d3_TextureBank;
					mapping[*(int*) (face->source + 0x24)] = material_index;
				}
				face->material = (char*) (d3_TextureBank + material_index);
				material = (SCENE_RESOURCE*) face->material;
				if (material->alpha < 0xff || (material->color_flags & 3)) {
					color.bgra.a = material->alpha;
					if (material->color_flags & 1) {
						color.bgra.b = material->alpha;
						color.bgra.g = material->alpha;
						color.bgra.r = material->alpha;
					}
					else {
						color.bgra.b = 0xff;
						color.bgra.g = 0xff;
						color.bgra.r = 0xff;
					}
					for (j = 0; j < 3; j++) {
						face->vertex[j]->diffuse = color.u32;
						face->vertex[j]->specular = color.u32;
					}
				}
				face->flags = (face->flags & 0xf7) | ((material->flags & 1) << 3);
				for (j = 0; j < 3; j++) {
					face->vertex[j]->mode = material->flags & 1;
				}
			}
			else {
				face->material = 0;
			}
		}
		m_FreeTracked(mapping);
	}
}
#endif

/* --- d3_InitUniverse.c --- */

extern int* d3_InteriorSupermap;

#ifdef REBREW_GOLD
void d3_InitFloorGeometryBuffers(D3_FLOOR_GOLD* floor);
/* forward decl removed: d3_TraverseSceneObjects defined above */
/* forward decl removed: d3_InflateObject defined above */
#else
void d3_RebuildFloorMeshes(char* floor);
void d3_UniverseFloorInitNoop(int floor);
#endif
void d3sm_Rebuild(int map, int floor);

/* ADDRESS: GOLD 0x0043deb0 */
/* ADDRESS: GOLDDETL 0x004337f0 */
/* ADDRESS: GOLDDE 0x0043deb0 */
char d3_InitUniverse(int flags)
{
	char buffer[0x100];

	sprintf(
		buffer,
		"iu %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_InitFloorGeometryBuffers((D3_FLOOR_GOLD*) d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x1ff, (void (*)(char*)) d3_InflateObject);
	}
#else
	if (d3_CurrentFloor != 0) {
		d3_RebuildFloorMeshes((char*) d3_CurrentFloor);
		if ((flags & 2) != 0) {
			d3_UniverseFloorInitNoop((int) d3_CurrentFloor);
		}
	}
#endif
	d3_UniverseStateFlags = ~flags & 3;
	if (d3_UniverseStateFlags == 0 && d3_InteriorSupermap != 0 && d3_CurrentFloor == 0) {
		d3sm_Rebuild((int) d3_InteriorSupermap, 0);
	}
	return 1;
}

/* --- d3_RefreshObjectMesh.c --- */
#if defined(REBREW_GOLD)
int d3_LoadModel(char* a, char* b);
void d3_AttachCachedModelParts(char* o, int a, char* name);
/* ADDRESS: GOLD 0x0043df60 */
/* ADDRESS: GOLDDE 0x0043df60 */
char d3_RefreshObjectMesh(char* object, int* state)
{
	char acStack_100[256];
	char* suffix;
	int len;
	int index;

	if (*(int*) (object + 0x1ec) == 0) {
		return 1;
	}

	if (*(int*) (*(int*) (object + 0x1ec) + 0x104) == 0) {
		return 1;
	}

	if (((D3_OBJECT_VIEW_GOLD*) object)->scene_kind != state[1]) {
		return 1;
	}

	if (*(char*) ((char*) state + 0x10) != 0) {
		state[2] = state[2] + 1;
		return 1;
	}

	if (state[0] != 0) {
		index = state[3];
		state[3] = index + 1;
		((void (*)(int, int, int)) state[0])(0, index, state[2]);
	}

	strcpy(acStack_100, *(char**) (*(int*) (object + 0x1ec) + 0x104));

	len = (int) strlen(acStack_100);
	if (len > 2) {
		suffix = acStack_100 + len - 2;
		if (strcmp(suffix, "_0") == 0 || strcmp(suffix, "_1") == 0 || strcmpi(suffix, "_S") == 0) {
			*suffix = '\0';
		}
	}

	d3_CleanupObjectResources((D3_OBJECT_VIEW_GOLD*) object);

	if (d3_LoadModel(acStack_100, acStack_100) != 0) {
		d3_AttachCachedModelParts(object, 0, acStack_100);
	}

	d3_InvalidateSubTreeFlags((int) object, 1);

	return 1;
}
#endif

/* --- d3_ReloadObjectResourcesCallback.c --- */

/* forward decl removed: d3_CleanupObjectResources defined above */
int d3_LoadModel(char* a, char* b);
void d3_AttachCachedModelParts(char* o, int a, char* name);
/* forward decl removed: d3_InvalidateSubTreeFlags defined above */

/* ADDRESS: GOLDTL 0x0043aad0 */
/* ADDRESS: GOLDDETL 0x00433890 */
char d3_ReloadObjectResourcesCallback(char* o, SCENE_PROGRESS_CONTEXT* cb)
{
	char* ext;
	int len;
	int n;
	char buf[0x100];

	if (*(char**) (o + 0x1ec) == 0 || *(char**) (*(char**) (o + 0x1ec) + 0x40c) == 0 ||
		((D3_OBJECT*) o)->scene_kind != cb->id) {
		return 1;
	}
	if (cb->skip) {
		cb->total++;
		return 1;
	}
	if (cb->fn != 0) {
		n = cb->count;
		cb->count = n + 1;
		cb->fn(0, n, cb->total);
	}
	strcpy(buf, *(char**) (*(char**) (o + 0x1ec) + 0x40c));
	len = strlen(buf);
	if (len > 2) {
		ext = buf + len - 2;
		if (!strcmp(ext, "_0") || !strcmp(ext, "_1") || strcmpi(ext, "_S") == 0) {
			*ext = 0;
		}
	}
	d3_CleanupObjectResources((void*) o);
	if (d3_LoadModel(buf, buf)) {
		d3_AttachCachedModelParts(o, 0, buf);
	}
	d3_InvalidateSubTreeFlags((int) o, 1);
	return 1;
}

/* --- d3_ReloadSceneResources.c --- */

#ifdef REBREW_GOLD
char d3_RefreshObjectMesh(char* object, int* state);
#define RELOAD_OBJECT ((void*) d3_RefreshObjectMesh)
#else
#define RELOAD_OBJECT d3_ReloadObjectResourcesCallback
#endif

/* forward decl removed: d3_VisitSceneObjects defined above */

/* ADDRESS: GOLD 0x0043e090 */
/* ADDRESS: GOLDDE 0x0043e090 */
/* ADDRESS: GOLDDETL 0x004339c0 */
void d3_ReloadSceneResources(int mask, int b, SCENE_PROGRESS a)
{
	SCENE_PROGRESS_CONTEXT s;

	s.skip = 1;
	s.count = 0;
	s.total = 0;
	s.fn = a;
	s.id = b;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, mask, (char (*)(char*, void*)) RELOAD_OBJECT, &s);
	s.skip = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, mask, (char (*)(char*, void*)) RELOAD_OBJECT, &s);
#ifdef REBREW_GOLD
	d3_ReloadAllTextures(0, a);
#else
	d3_ReloadAllTextures(a);
#endif
	UpdateSceneLighting(1);
}

/* --- d3_ToggleObjectHighlightCallback.c --- */

/* forward decl removed: d3_InvalidateSubTreeFlags defined above */
#ifdef REBREW_GOLD
char d3_FreeObjectLightNodes(char* object, int flags);
#endif

/* ADDRESS: GOLD 0x0043e110 */
/* ADDRESS: GOLDTL 0x0043ac80 */
/* ADDRESS: GOLDDETL 0x00433a40 */
/* ADDRESS: GOLDDE 0x0043e110 */
char d3_ToggleObjectHighlightCallback(char* object, char on)
{
	if (on) {
		if (*(int*) (object + 0x218) == 5 && *object == 'r') {
			*(int*) (object + 0x218) = 6;
			*(int*) (object + 0x40) = gm_GameTicks;
			d3_InvalidateSubTreeFlags((int) object, 0);
			return 1;
		}
	}
	else if (*(int*) (object + 0x218) == 6) {
		*(int*) (object + 0x218) = 5;
#ifdef REBREW_GOLD
		d3_FreeObjectLightNodes(object, 0);
#endif
		d3_InvalidateSubTreeFlags((int) object, 0);
	}
	return 1;
}

/* --- d3_SetHighlightMode.c --- */

#if !defined(REBREW_GOLD)
/* forward decl removed: d3_VisitSceneObjects defined above */
#endif

/* ADDRESS: GOLD 0x0043e180 */
/* ADDRESS: GOLDTL 0x0043ace0 */
/* ADDRESS: GOLDDETL 0x00433aa0 */
/* ADDRESS: GOLDDE 0x0043e180 */
void d3_SetHighlightMode(unsigned char a)
{
	d3_VisitSceneObjects(
		(char*) d3_ActiveScene,
		0,
		6,
		(char (*)(char*, void*)) d3_ToggleObjectHighlightCallback,
		(void*) (unsigned int) a
	);
	UpdateSceneLighting(1);
}

/* --- d3_ResetSceneState.c --- */
#if defined(REBREW_GOLD)
typedef struct ResetState {
	unsigned char padding[0xfc];
	unsigned int field_fc;
	unsigned int field_100;
} ResetState;

typedef struct ResetOwner {
	unsigned char padding[0x1ec];
	ResetState* state;
} ResetOwner;

extern void* g_633448;
extern unsigned char g_633b14;
extern unsigned int g_fb925c;
extern unsigned int g_fb9220;

/* ADDRESS: GOLD 0x0043e1b0 */
/* ADDRESS: GOLDDE 0x0043e1b0 */
void d3_ResetSceneState(char increment)
{
	if (increment != 0) {
		++d3_CurrentTick;
	}
	g_633b14 = 0;
	((ResetOwner*) g_633448)->state->field_100 = 0;
	((ResetOwner*) g_633448)->state->field_fc = 0;
	g_fb925c = 0;
	g_fb9220 = 0;
}
#endif

/* --- d3_IncrementScenePass.c --- */

/* ADDRESS: GOLDTL 0x0043ad10 */
/* ADDRESS: GOLDDETL 0x00433ad0 */
void d3_IncrementScenePass(char a)
{
	if (a) {
		++d3_CurrentTick;
	}
}

/* --- d3_RenderScene.c --- */
extern void* d3_RenderNodePool;

float d3_CalcFloorFogDistance();
void d3_SetFogRange(float, float);

typedef void (*MaterialStateFn)(unsigned char, unsigned char, int, unsigned char, unsigned char);
typedef void (*BeginPassFn)(unsigned char, int, char);
extern int d3_FogColor;
extern int d3_CurrentSceneStat, d3_CurrentSceneAuxStat;
#if defined(REBREW_GOLD)

/* forward decl removed: d3_ClearViewport defined above */
void d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
typedef struct FLOOR FLOOR;
void d3_RenderFloor(FLOOR* floor, unsigned char animate);
void d3_CollectFlaggedObjects(void);
/* forward decl removed: d3_VisitSceneObjects defined above */
char d3_RenderSceneObject(char*, void*);
char d3_RenderMirroredObject(char*, void*);
void d3_UpdateAndRenderEffect(char*);
void d3_UpdateAndRenderSky(void*);
void d3_UpdateSceneOverlayObjects(void);
void d3_FlushRenderQueues(void);

extern unsigned char g_633450, g_6334a2;
extern char d3_FogEnabled, d3_FloorFogClampEnabled;
extern char d3_Initialized;
extern unsigned char g_fb9928;
extern char* d3_SceneRenderListHead;
extern int d3_ActiveScene;
extern void *g_633448, *g_63344c;
extern int d3_ViewportRect[4];
extern char d3_SceneRenderListTailSentinel[], g_fb9900[];
extern unsigned int g_6334a0;
extern int g_633b08, d3_FrameUpdatedObjectCount, g_633498, g_633494;
extern char g_fb9900[];
extern int g_fb9904;
extern void* g_fb9908;
extern float g_fc5338, d3_FrameMinDepth, d3_SceneFogEnd, d3_SceneFogStart;
extern int d3_LastRenderedFaceCount, g_633488, d3_LastFrameFaceCount, d3_LastFrameVertexCount, g_633478,
	d3_LastFramePolyCount, d3_LastFrameTextureBytes;
extern int g_fc2dcc, g_fe75b0, g_fc7b60, g_fc2dc4, d3_TextureSwitchCount, d3_FrameTextureBytes;
/* ADDRESS: GOLD 0x0043e200 */
/* ADDRESS: GOLDDE 0x0043e200 */
void d3_RenderScene(unsigned int pass, int overlay)
{
	char* p;
	char* next;
	char* object;
	unsigned char hardware;
	float distance;
	float density;
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!d3_Initialized || d3_SceneRenderLock || !d3_ActiveCamera) {
		return;
	}
	hardware = g_633450;
	d3_SceneRenderLock = 1;
	if (hardware) {
		((void (*)(void*)) d3_ClearViewport)(d3_ViewportRect);
	}
	else {
		d3_ClearSoftwareViewport(d3_ViewportRect, (g_6334a0 >> 16) & 0xff, (g_6334a0 >> 8) & 0xff, g_6334a0 & 0xff);
	}
	object = g_633448;
	g_633b08 = 0;
	d3_FrameUpdatedObjectCount = 0;
	g_fc5338 = 0.0f;
	d3_FrameMinDepth = 10000000000.0f;
	*(int*) (*(char**) (object + 0x1ec) + 0x100) = 0;
	object = g_633448;
	*(int*) (*(char**) (object + 0x1ec) + 0xfc) = 0;
	if ((void*) d3_CurrentFloor) {
		if (d3_FogEnabled && d3_FloorFogClampEnabled) {
			object = d3_ActiveCamera;
			distance = d3_CalcFloorFogDistance((void*) d3_CurrentFloor, object + 0x4c, object + 0x18c);
			if (distance < d3_SceneFogEnd) {
				density = (1.0f - (d3_SceneFogEnd - distance) / d3_SceneFogEnd) * d3_SceneFogStart;
				d3_SetFogRange(density, distance);
			}
			else {
				d3_SetFogRange(d3_SceneFogStart, d3_SceneFogEnd);
			}
		}
		d3_RenderFloor((FLOOR*) d3_CurrentFloor, overlay);
	}
	g_63344c = 0;
	d3_CollectFlaggedObjects();
	g_633498 = 0;
	g_633494 = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, pass, d3_RenderSceneObject, 0);
	object = g_633448;
	if (*(int*) (*(char**) (object + 0x1ec) + 0x100) > 0 && d3d_AppliedOptions.shadows) {
		d3_RenderSceneObject(object, 0);
	}
	p = d3_SceneRenderListHead;
	if (p != d3_SceneRenderListTailSentinel) {
		do {
			next = *(char**) (p + 0x314);
			d3_UpdateAndRenderEffect(p);
			p = next;
		} while (next != d3_SceneRenderListTailSentinel);
	}
	if (d3_ActiveSky) {
		d3_UpdateAndRenderSky((void*) d3_ActiveSky);
	}
	if ((unsigned char) overlay) {
		d3_UpdateSceneOverlayObjects();
	}
	if (d3d_AppliedOptions.mirrors == 1 && g_63344c && g_fb9904 && g_fb9908 && (g_fb9928 & 1)) {
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, pass, d3_RenderMirroredObject, g_fb9900);
	}
	if (d3_FrameMinDepth == 10000000000.0f) {
		d3_FrameMinDepth = 0.0f;
	}
	d3_LastRenderedFaceCount = g_fc2dcc;
	g_633488 = g_fe75b0;
	d3_LastFrameFaceCount = g_fc7b60;
	d3_LastFrameVertexCount = g_fc2dc4;
	object = *(char**) ((char*) g_633448 + 0x1cc);
	g_633478 = *(int*) (object + 0xc);
	d3_FlushRenderQueues();
	d3_LastFrameTextureBytes = d3_FrameTextureBytes;
	d3_LastFramePolyCount = d3_TextureSwitchCount;
	--d3_SceneRenderLock;
}
#else
int m_pool_clear();
void d3_EndScenePass(void);
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
);
unsigned char d3_RenderRootSceneObjects(int scene_object);
void d3_RenderWaterFloorCells(char* floor, char update_animated_materials);
typedef struct Terrain Terrain;
void d3_RenderFloorTerrain(Terrain* terrain);
int d3_UpdateFloorVisibility();
void d3_BeginScenePass(unsigned char fog, int color, char light);
void d3_CollectSceneRenderLists(int ctx, unsigned char mask);
void d3_UpdateSceneLightFlickers(void);
void d3_SelectActiveObjectLights(float a, float b, char* c, void* d, void* e);
int d3_RenderPlanarReflections();
int d3_RenderSceneList();
int d3_BuildSceneShadows();
int d3_RenderShadowPatches();
int d3_UpdateAndRenderSky();

typedef struct D3_SCENE_DEVICE D3_SCENE_DEVICE;
typedef struct D3_SCENE_DEVICE_VTBL {
	char pad0[0x90];
	int(__stdcall* Clear)(D3_SCENE_DEVICE* self, int count, void* rects, int flags, int color, float z, int stencil);
	int(__stdcall* SetTransform)(D3_SCENE_DEVICE* self, int state, void* m);
	char pad98[0xc8 - 0x98];
	int(__stdcall* SetRenderState)(D3_SCENE_DEVICE* self, int state, int value);
	char padcc[0xf4 - 0xcc];
	int(__stdcall* SetTexture)(D3_SCENE_DEVICE* self, int stage, int tex);
} D3_SCENE_DEVICE_VTBL;
struct D3_SCENE_DEVICE {
	D3_SCENE_DEVICE_VTBL* vtbl;
};

typedef struct D3_SCENE_MESH D3_SCENE_MESH;
typedef struct D3_SCENE_MESH_VTBL {
	void* QueryInterface;
	void* AddRef;
	void* Release;
	int(__stdcall* DrawSubset)(D3_SCENE_MESH* self, int i);
} D3_SCENE_MESH_VTBL;
struct D3_SCENE_MESH {
	D3_SCENE_MESH_VTBL* vtbl;
};

extern void* d3_Direct3DDevice8;
extern char d3_Initialized, d3_FogEnabled, d3_FloorFogClampEnabled;
extern float d3_SceneFogEnd, d3_SceneFogStart, d3_FrameMinDepth;
extern int d3_ActiveSky, d3_FrameUpdatedObjectCount, d3_RenderedFaceCount, d3_FrameFaceCount, d3_FrameVertexCount,
	d3_AuxiliaryFrameStat;
extern void* d3_AlphaRenderListHead;
extern char* d3_VisibleObjectListHead;
extern unsigned char d3_CullDisabled;
#define DEV_43ad20 ((D3_SCENE_DEVICE*) d3_Direct3DDevice8)

extern int d3_ViewportRect[4];
extern float d3_FrameMaxDepth, d3_FogStart, d3_FogEnd;
extern float d3_ReflectionMatrix[16], d3_ReflectionNormalMatrix[16];
extern int d3_RenderedRootObjectCount, d3_LastRenderedVertexCount, d3_RenderedVertexCount;
extern int d3_LastRenderedFaceCount, d3_LastSceneStat, d3_LastFrameFaceCount, d3_LastSceneAuxStat;
extern void* d3_PlanarReflectionTarget;
extern int d3_LastFramePolyCount;
/* ADDRESS: GOLDTL 0x0043ad20 */
/* ADDRESS: GOLDDETL 0x00433ae0 */
void d3_RenderScene(unsigned int pass, int update_animated_materials)
{
	int node;
	int cull_mode;
	int* outer;
	int* drawNode;
	float fogDistance;

	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (d3_Initialized && !d3_SceneRenderLock && *(int*) &d3_ActiveCamera) {
		cull_mode = 3;
		d3_SceneRenderLock = 1;
		DEV_43ad20->vtbl->Clear(DEV_43ad20, 1, d3_ViewportRect, 3, d3_FogColor, 1.0f, 0);
		d3_FrameMaxDepth = 0.0f;
		d3_FrameMinDepth = 10000000000.0f;
		if (*(int*) &d3_CurrentFloor) {
			d3_UpdateFloorVisibility(*(int*) &d3_CurrentFloor);
		}
		*(int*) &d3_PlanarReflectionTarget = 0;
		d3_CollectSceneRenderLists(*(int*) &d3_ActiveCamera, d3_RenderQualityFlags.shadows != 0);
		if ((char) update_animated_materials) {
			d3_UpdateSceneLightFlickers();
		}
		if (d3_RenderQualityFlags.shadows) {
			d3_BuildSceneShadows();
		}
		if (*(int*) &d3_CurrentFloor) {
			if (d3_FogEnabled && d3_FloorFogClampEnabled) {
				fogDistance = d3_CalcFloorFogDistance(
					*(int*) &d3_CurrentFloor,
					*(int*) &d3_ActiveCamera + 0x4c,
					*(int*) &d3_ActiveCamera + 0x18c
				);
				if (fogDistance < d3_SceneFogEnd) {
					d3_SetFogRange(
						(1.0f - (d3_SceneFogEnd - fogDistance) / d3_SceneFogEnd) * d3_SceneFogStart,
						fogDistance
					);
				}
				else {
					d3_SetFogRange(d3_SceneFogStart, d3_SceneFogEnd);
				}
			}
			DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x24, *(int*) &d3_FogStart);
			DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x25, *(int*) &d3_FogEnd);
		}
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x8b, -1);
		((BeginPassFn) d3_BeginScenePass)(d3_FogEnabled, d3_FogColor, 1);
		if (d3_ActiveSky) {
			d3_UpdateAndRenderSky(d3_ActiveSky);
		}
		if (*(int*) &d3_CurrentFloor) {
			d3_RenderFloorTerrain((Terrain*) *(int*) &d3_CurrentFloor);
		}
		*(int*) &d3_RenderedRootObjectCount = 0;
		d3_FrameUpdatedObjectCount = 0;
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x89, 1);
		node = (int) d3_VisibleObjectListHead;
		while (node) {
			((unsigned char (*)(int, int)) d3_RenderRootSceneObjects)(node, 0);
			node = *(int*) (node + 0x1f0);
		}
		if (*(int*) &d3_PlanarReflectionTarget) {
			d3_RenderPlanarReflections(*(int*) &d3_PlanarReflectionTarget);
		}
		for (outer = d3_AlphaRenderListHead; outer; outer = (int*) outer[10]) {
			DEV_43ad20->vtbl->SetTransform(DEV_43ad20, 0x100, (void*) outer[1]);
			if ((outer[6] & 0x80000000) != 0) {
				d3_SelectActiveObjectLights(
					*(float*) &outer[4],
					*(float*) &outer[5],
					(char*) (*(int*) (*outer + 0x1cc) + 0x280),
					(void*) d3_ReflectionMatrix,
					(void*) d3_ReflectionNormalMatrix
				);
			}
			else {
				d3_SelectActiveObjectLights(
					*(float*) &outer[4],
					*(float*) &outer[5],
					(char*) (*(int*) (*outer + 0x1cc) + 0x280),
					0,
					0
				);
			}
			drawNode = outer;
			do {
				node = drawNode[3];
				DEV_43ad20->vtbl->SetTexture(DEV_43ad20, 0, *(int*) (node + 0x50));
				((MaterialStateFn) d3_SetRenderMaterialState)(
					((unsigned char*) drawNode)[0x1c],
					((*(unsigned char*) (node + 0x54) & 1) << 1) | (((unsigned char*) drawNode)[0x1e] & 1),
					drawNode[8],
					(((unsigned char*) drawNode)[0x1e] >> 1) & 1,
					(*(unsigned char*) (node + 0x54) >> 3) & 1
				);
				if (!(*(unsigned char*) (node + 0x54) & 8) &&
					((unsigned int) drawNode[6] >> 0x1b & 1) != (unsigned int) (cull_mode == 2)) {
					cull_mode = (~drawNode[6] & 0x8000000U | 0x10000000) >> 0x1b;
					DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x16, cull_mode);
				}
				((D3_SCENE_MESH*) drawNode[2])->vtbl->DrawSubset((D3_SCENE_MESH*) drawNode[2], drawNode[6] & 0x7ffffff);
				drawNode = (int*) drawNode[9];
			} while (drawNode);
		}
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x16, (d3_CullDisabled == 0) * 2 + 1);
		DEV_43ad20->vtbl->SetRenderState(DEV_43ad20, 0x89, 0);
		if (d3_RenderQualityFlags.shadows) {
			d3_RenderShadowPatches(*(int*) &d3_ActiveCamera);
		}
		if (*(int*) &d3_CurrentFloor) {
			d3_RenderWaterFloorCells((char*) *(int*) &d3_CurrentFloor, update_animated_materials);
		}
		m_pool_clear((int) &d3_RenderNodePool);
		d3_AlphaRenderListHead = 0;
		d3_RenderSceneList();
		d3_EndScenePass();
		if (d3_FrameMinDepth == 1.0e10f) {
			d3_FrameMinDepth = 0.0f;
		}

		d3_LastRenderedFaceCount = d3_RenderedFaceCount;
		d3_LastRenderedVertexCount = d3_RenderedVertexCount;
		d3_LastFrameFaceCount = d3_FrameFaceCount;
		d3_LastFramePolyCount = d3_FrameVertexCount;
		d3_LastSceneStat = d3_CurrentSceneStat;
		d3_AuxiliaryFrameStat = 0;
		d3_LastSceneAuxStat = d3_CurrentSceneAuxStat;
		d3_SceneRenderLock--;
	}
}
#endif

/* --- d3_UpdateScene.c --- */
extern char d3_Universes[64][992];
extern unsigned int d3_SceneFrameRate;
extern unsigned int d3_SceneShortFrameRate;
extern unsigned int d3_SceneFrameCount;
extern unsigned int d3_SceneLastFrameTick;
extern unsigned int d3_SceneLastShortTick;
extern unsigned int d3_SceneShortFrameCount;
extern char d3_AnimListSentinel[];
#if defined(REBREW_GOLD)
#define SCENE_CONTEXT_START ((int) d3_Universes + 0x80)
#define SCENE_CONTEXT_END ((int) &d3_Universes + 0xf880)
#define SCENE_NODE_NEXT 0x1f0
#define d3_IncrementScenePass d3_ResetSceneState
#define SCENE_CONTEXT_SIZE 0x3e0
char d3_UpdateSceneObjectAnimCallback(char* object, void* ctx);
#elif defined(REBREW_GOLDDETL)
#define SCENE_CONTEXT_END ((int) d3_AnimListSentinel)
#define SCENE_CONTEXT_START ((int) d3_Universes + 0x80)
#define SCENE_NODE_NEXT 0x1f4
#define SCENE_CONTEXT_SIZE 0x3dc
#else
#define SCENE_CONTEXT_END ((int) d3_AnimListSentinel)
#define SCENE_CONTEXT_START ((int) d3_Universes + 0x80)
#define SCENE_NODE_NEXT 0x1f4
#define SCENE_CONTEXT_SIZE 0x3dc
#endif

extern int d3_ActiveScene;
extern volatile int gm_GameTicks;
extern int d3_CurrentContextIndex;
extern char* d3_ActiveCamera;

/* forward decl removed: d3_VisitSceneObjects defined above */
/* forward decl removed: d3_IncrementScenePass defined above */

typedef struct {
	char* node;
	char pad[SCENE_CONTEXT_SIZE - 4];
} D3_SCENE_CTX_ENTRY;

/* Flushes cached timing and walks the scene tree, then refreshes both
 * frame-rate counters. Re-entrant calls return before the mode hook. */
/* ADDRESS: GOLD 0x0043e4d0 */
/* ADDRESS: GOLDTL 0x0043b170 */
/* ADDRESS: GOLDDETL 0x00433f30 */
/* ADDRESS: GOLDDE 0x0043e4d0 */
void d3_UpdateScene(unsigned int flags, char force, unsigned int mode, char deep)
{
	if (d3_SceneRenderLock < 0) {
		d3_SceneRenderLock = 0;
	}
	if (!d3_Initialized || d3_SceneRenderLock != 0 || !d3_ActiveCamera) {
		return;
	}
	d3_SceneRenderLock = 1;
	if (force) {
		unsigned int now;
		unsigned int elapsed;
		unsigned int frames;
		unsigned int elapsed2;
		unsigned int frames2;
		unsigned int fl;
		int i;
		D3_SCENE_CTX_ENTRY* entry;
		char* node;

		now = gm_GameTicks;
		d3_UpdateTextureScrollOffsets(now);
		fl = flags | 0x181;
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, fl, d3_UpdateSceneObjectAnimCallback, (void*) now);
		if (deep) {
			i = 0;
			entry = (D3_SCENE_CTX_ENTRY*) SCENE_CONTEXT_START;
			do {
				if (i != d3_CurrentContextIndex) {
					node = entry->node;
					if (node != 0 && node != d3_SceneRootSentinel) {
						do {
							d3_VisitSceneObjects(
								(char*) d3_ActiveScene,
								node,
								fl,
								d3_UpdateSceneObjectAnimCallback,
								(void*) (now | 0x80000000)
							);
							node = *(char**) (node + SCENE_NODE_NEXT);
						} while (node != d3_SceneRootSentinel);
					}
				}
				i++;
				entry++;
			} while ((int) entry < (int) SCENE_CONTEXT_END);
		}
		frames = ++d3_SceneFrameCount;
		elapsed = now - d3_SceneLastFrameTick;
		node = (char*) tb_TimerDelay;
		if (elapsed > 60 && elapsed > 0) { /* NOLINT(misc-redundant-expression) */
			d3_SceneFrameCount = 0;
			d3_SceneLastFrameTick = now;
			d3_SceneFrameRate = frames * 1000 / (elapsed * (unsigned int) node);
		}
		frames2 = ++d3_SceneShortFrameCount;
		elapsed2 = now - d3_SceneLastShortTick;
		if (elapsed2 > 10 && elapsed2 > 0) { /* NOLINT(misc-redundant-expression) */
			d3_SceneShortFrameCount = 0;
			d3_SceneLastShortTick = now;
			d3_SceneShortFrameRate = frames2 * 1000 / (elapsed2 * (unsigned int) node);
		}
	}
	d3_IncrementScenePass(mode);
	d3_SceneRenderLock--;
}

/* --- d3_RenderFrame.c --- */

/* forward decl removed: d3_RenderScene defined above */
/* forward decl removed: d3_UpdateScene defined above */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043e680 */
/* ADDRESS: GOLDDE 0x0043e680 */
void d3_RenderFrame(int pass, int overlay, int mode)
{
	d3_RenderScene((unsigned int) pass, overlay);
	d3_UpdateScene((unsigned int) pass, overlay, mode, 1);
}
#else
/* ADDRESS: GOLDTL 0x0043b320 */
/* ADDRESS: GOLDDETL 0x004340e0 */
void d3_RenderFrame(void* renderPass, void* overlay, int mode)
{
	d3_RenderScene((unsigned int) renderPass, (int) overlay);
	d3_RenderedFaceCount = 0;
	d3_FrameFaceCount = 0;
	d3_FrameVertexCount = 0;
	d3_RenderedVertexCount = 0;
	d3_UpdateScene((unsigned int) renderPass, (int) overlay, mode, 1);
}
#endif

/* --- d3_ResetDeviceObjects.c --- */
#if !defined(REBREW_GOLD)
typedef struct IRes IRes;
/* SIZE 0xc */
typedef struct {
	void* slots[2];
	unsigned long(__stdcall* Release)(IRes*);
} IResVtbl;
/* SIZE 0x4 */
struct IRes {
	IResVtbl* v;
};

extern unsigned long d3_LastReleaseRefCount;

void d3_ReleaseSkyDomeBuffers(int a);
void d3_SelectSceneContext(int a, int b);
/* forward decl removed: d3_RebuildFloorMeshes defined above */
void d3_CreateSkyDomeBuffers(int a);

/* ADDRESS: GOLDTL 0x0043b360 */
/* ADDRESS: GOLDDETL 0x00434120 */
char d3_ResetDeviceObjects(void)
{
	char* o;
	int saved;
	int i;
	char r;

	r = 0;
	d3_ReleaseVertexBufferPtr();
	for (o = d3_ModelListHead; o != d3_ModelListSentinel; o = *(char**) (o + 0x1f8)) {
		if (((D3_MESH*) o)->blendedMesh != 0) {
			d3_LastReleaseRefCount =
				((IRes*) ((D3_MESH*) o)->blendedMesh)->v->Release((IRes*) ((D3_MESH*) o)->blendedMesh);
			((D3_MESH*) o)->blendedMesh = 0;
		}
	}
	if (d3_CurrentFloor != 0) {
		d3_ReleaseTerrainSurfaces((char*) d3_CurrentFloor);
	}
	if (d3_ActiveSky != 0) {
		d3_ReleaseSkyDomeBuffers(d3_ActiveSky);
	}
	d3_ResetSceneAuxSlots();
	saved = d3_CurrentContextIndex;
	for (i = 0; i < 0x40; i++) {
		if (i != saved) {
			d3_SelectSceneContext(i, 1);
			if (d3_CurrentFloor != 0) {
				d3_ReleaseTerrainSurfaces((char*) d3_CurrentFloor);
			}
			if (d3_ActiveSky != 0) {
				d3_ReleaseSkyDomeBuffers(d3_ActiveSky);
			}
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(saved, 1);
	d3_ReleaseAllShadowTextures();
	d3_InvalidateDeviceResources();
	d3_ResetGraphicsDevice();
	if (d3_TestCooperativeLevel() == 0) {
		d3_RestoreDeviceResources();
		d3_ResetRenderStates(0);
		d3_AllocRenderVertexBuffer();
		if (d3_CurrentFloor != 0) {
			d3_RebuildFloorMeshes((char*) d3_CurrentFloor);
		}
		if (d3_ActiveSky != 0) {
			d3_CreateSkyDomeBuffers((int) d3_ActiveSky);
		}
		d3_AllocShadowTextures();
		for (i = 0; i < 0x40; i++) {
			if (i != saved) {
				d3_SelectSceneContext(i, 1);
				if (d3_CurrentFloor != 0) {
					d3_RebuildFloorMeshes((char*) d3_CurrentFloor);
					UpdateSceneLighting(1);
				}
				if (d3_ActiveSky != 0) {
					d3_CreateSkyDomeBuffers(d3_ActiveSky);
				}
			}
		}
		d3_SelectSceneContext(saved, 1);
		UpdateSceneLighting(1);
		r = 1;
	}
	return r;
}
#endif

/* --- d3_event.c --- */

/* One slot of the event table of an object or a scene; a table has 7. SIZE 0x84 */
typedef struct Event {
	int id;
	char name[0x80];
} Event;

typedef int (*D3_EVENT_HANDLER_FN)(char*, int, char*);

int d3_GetEventNoneHandler(void);

/* ADDRESS: GOLD 0x005fb800 */
/* ADDRESS: GOLDTL 0x0067a470 */
/* ADDRESS: GOLDDETL 0x00625050 */
/* ADDRESS: GOLDDE 0x005fb800 */
SCENE_EVENT_ENTRY d3_SceneEvents[8] = {
	{"NONE", 0},
	{"TEST", 1},
	{"ZOOM_IN_OBJECT", 2},
	{"ZOOM_OUT_OBJECT", 3},
	{"TEST", 1},
	{"SCENE_ENTER", 4},
	{"SCENE_EXIT", 5},
	{"SCENE_SUPERVISOR", 6},
};

/* ADDRESS: GOLD 0x005fb920 */
/* ADDRESS: GOLDTL 0x0067a590 */
/* ADDRESS: GOLDDETL 0x00625170 */
/* ADDRESS: GOLDDE 0x005fb920 */
int d3e_EventHandlerResolver = (int) d3_GetEventNoneHandler;

void vfs_WriteInt(int, int);
void vfs_WriteCString(int, char*);
#ifdef REBREW_GOLD
int vfs_ReadDword(void* stream, void* dst);
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
/* forward decl removed: vfs_ReadCString from vfs.h */

/* LINK folds this with the other functions that only return 1, except in GOLDTL. */
#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0043b4e0 */
int d3_HandleEventNone(void)
{
	return 1;
}
#else
int d3_HandleEventNone(void);
#endif

/* ADDRESS: GOLD 0x0043e6b0 */
/* ADDRESS: GOLDTL 0x0043b4f0 */
/* ADDRESS: GOLDDETL 0x004342a0 */
/* ADDRESS: GOLDDE 0x0043e6b0 */
int d3_GetEventNoneHandler(void)
{
	return (int) d3_HandleEventNone;
}

/* ADDRESS: GOLD 0x0043e6c0 */
/* ADDRESS: GOLDTL 0x0043b500 */
/* ADDRESS: GOLDDETL 0x004342b0 */
/* ADDRESS: GOLDDE 0x0043e6c0 */
int d3_FindSceneEventId(const char* name)
{
	unsigned int i;

	for (i = 0; i < 8; i++) {
		if (strcmpi(name, d3_SceneEvents[i].name) == 0) {
			return d3_SceneEvents[i].value;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0043e710 */
/* ADDRESS: GOLDTL 0x0043b550 */
/* ADDRESS: GOLDDETL 0x00434300 */
/* ADDRESS: GOLDDE 0x0043e710 */
char* d3_FindEventName(int eventId)
{
	int i;
	unsigned off;

	i = 0;
	for (off = 0; off < 0x120; off += 0x24, i++) {
		if (eventId == *(int*) ((char*) d3_SceneEvents + 0x20 + off)) {
			return (char*) d3_SceneEvents + i * 0x24;
		}
	}
	return "NONE";
}

/* ADDRESS: GOLD 0x0043e740 */
/* ADDRESS: GOLDTL 0x0043b580 */
/* ADDRESS: GOLDDETL 0x00434330 */
/* ADDRESS: GOLDDE 0x0043e740 */
char d3_SetObjectEvent(char* o, int idx, int id, char* name)
{
	Event* e;
	int i;

	if (o == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(Event**) (o + 0x1d4) == 0) {
				*(Event**) (o + 0x1d4) = m_alloc(0x39c, "d3e:RegisterEvent(eventtable)");
			}
			(*(Event**) (o + 0x1d4))[idx].name[0x7f] = 0;
			strncpy((*(Event**) (o + 0x1d4))[idx].name, name, 0x7f);
			(*(Event**) (o + 0x1d4))[idx].id = id;
			return 1;
		}
		if (*(Event**) (o + 0x1d4) != 0) {
			e = &(*(Event**) (o + 0x1d4))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(Event**) (o + 0x1d4))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_FreeTracked(*(Event**) (o + 0x1d4));
					*(Event**) (o + 0x1d4) = 0;
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x0043e820 */
/* ADDRESS: GOLDTL 0x0043b660 */
/* ADDRESS: GOLDDETL 0x00434410 */
/* ADDRESS: GOLDDE 0x0043e820 */
char d3e_RegisterSceneEvent(char* scene, int idx, int id, char* name)
{
	Event* e;
	int i;

	if (scene == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(Event**) (scene + 0x3c8) == 0) {
				*(Event**) (scene + 0x3c8) = m_alloc(0x39c, "d3e:RegisterSceneEvent(eventtable)");
			}
			(*(Event**) (scene + 0x3c8))[idx].name[0x7f] = 0;
			strncpy((*(Event**) (scene + 0x3c8))[idx].name, name, 0x7f);
			(*(Event**) (scene + 0x3c8))[idx].id = id;
			return 1;
		}
		if (*(Event**) (scene + 0x3c8) != 0) {
			e = &(*(Event**) (scene + 0x3c8))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(Event**) (scene + 0x3c8))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_FreeTracked(*(Event**) (scene + 0x3c8));
					*(Event**) (scene + 0x3c8) = 0;
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004344f0 */
/* ADDRESS: GOLDDE 0x0043e900 */
void d3_WriteEventTable(int w, Event* ev)
{
	int n;
	int i;

	if (ev != 0) {
		n = 0;
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				n++;
			}
		}
		vfs_WriteInt(w, n);
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				vfs_WriteCString(w, d3_FindEventName(i));
				vfs_WriteCString(w, ev[i].name);
			}
		}
	}
	else {
		vfs_WriteInt(w, 0);
	}
}

/* ADDRESS: GOLD 0x0043e970 */
/* ADDRESS: GOLDTL 0x0043b7b0 */
/* ADDRESS: GOLDDETL 0x00434560 */
/* ADDRESS: GOLDDE 0x0043e970 */
void d3_ReadObjectEvents(void* r, char* o)
{
	int n;
	char val[0x100];
	char name[0x100];
	int i;
	int id;

#ifdef REBREW_GOLD
	vfs_ReadDword(r, &n);
#else
	vfs_ReadDwordTL(r, &n);
#endif
	for (i = 0; i < n; i++) {
		vfs_ReadCString(r, name);
		id = d3_FindSceneEventId(name);
		vfs_ReadCString(r, val);
		if (o != 0) {
			d3_SetObjectEvent(o, id, (*(D3_EVENT_HANDLER_FN*) &d3e_EventHandlerResolver)(o, id, val), val);
		}
	}
}

/* ADDRESS: GOLD 0x0043ea10 */
/* ADDRESS: GOLDTL 0x0043b850 */
/* ADDRESS: GOLDDETL 0x00434600 */
/* ADDRESS: GOLDDE 0x0043ea10 */
void d3e_ReadSceneEvents(void* r)
{
	int n;
	char val[0x100];
	char name[0x100];
	int i;
	int id;

#ifdef REBREW_GOLD
	vfs_ReadDword(r, &n);
#else
	vfs_ReadDwordTL(r, &n);
#endif
	for (i = 0; i < n; i++) {
		vfs_ReadCString(r, name);
		id = d3_FindSceneEventId(name);
		vfs_ReadCString(r, val);
		d3e_RegisterSceneEvent(
			((char*) d3_ActiveScene),
			id,
			(*(D3_EVENT_HANDLER_FN*) &d3e_EventHandlerResolver)(((char*) d3_ActiveScene), id, val),
			val
		);
	}
}

/* --- d3_floor.c --- */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d3_ReloadFloorTextureSlots d3_ReloadFloorTextureSlots_in_header
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/client_lighting.h"

#ifdef __clang__
__inline static void _mm_empty(void){__asm emms}
#else
#include <mmintrin.h>
#endif
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/Units/d3/client_scene_loader.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command_status_queue.h"
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_gold_cache_views.h"
#endif

#if !defined(REBREW_GOLDDETL)
#include "Develop/Units/d3/d3_floor_chunk_gold.h"
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_texture_formats.h"
#endif

#if defined(REBREW_GOLD)
#include "Develop/Units/vfs/vfs.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_floor_cell.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_texture_tl.h"
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d3_ReloadFloorTextureSlots
#endif

#if defined(REBREW_GOLD)
/* Source pixels of eight textures in three sizes. */
#define FLOOR_TEXTURES(floor) ((void*(*) [8])(floor)->pad_30)
#endif

#if !defined(REBREW_GOLD)
#define WATER_DEVICE ((WATER_DEVICE_VIEW*) d3_Direct3DDevice8)
#endif

#if defined(REBREW_GOLD)
/* Sets up a water face over the grid corners a, b and c. */
#define WATER_FACE(face, xa, ya, xb, yb, xc, yc, coords)                                                               \
	(face)->material = regions[index];                                                                                 \
	(face)->texture = 0;                                                                                               \
	(face)->v_scroll = 0.0f;                                                                                           \
	(face)->u_scroll = 0.0f;                                                                                           \
	(face)->flags = 0;                                                                                                 \
	(face)->f18 = 16.0f;                                                                                               \
	(face)->vertices[0] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xa, ya, (face)->material);             \
	(face)->vertices[1] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xb, yb, (face)->material);             \
	(face)->vertices[2] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xc, yc, (face)->material);             \
	(face)->uv = (coords)
#endif
#define HEAD(floor) ((D3_FLOOR_HEAD*) (floor))

#if defined(REBREW_GOLD)
/* Height bounds inside a tile record. Native 441553/44161c: Gold tiles have 0x64 bytes, T&L tiles 0x1f4. */
#define TILE_BOUNDS_AT 0x13c
#define TILE_SIZE 0x64
#endif

#if !defined(REBREW_GOLD)
/* Height bounds inside a tile record. Native 441553/44161c: Gold tiles have 0x64 bytes, T&L tiles 0x1f4. */
#define TILE_BOUNDS_AT 0x28c
#define TILE_SIZE 0x1f4
#endif
#define BOUNDS(floor) ((D3_TILE_BOUNDS(*)[8])((char*) (floor) + TILE_BOUNDS_AT))

#if !defined(REBREW_GOLD)
#define NO_SCORE 0x40000000
/* Index of the grid point at row r and column c of cell x, y. */
#define POINT(r, c) ((y * floor->floorCellSpan + (r)) * floor->heightGridSide + x * floor->floorCellSpan + (c))
/* A texture coordinate moved by up to jitter in both directions. */
#define JITTERED(point, jitter) ((point) * floor->textureStep + (jitter) * (rand() * 3.051851e-5f) * 2 - (jitter))
/* Sets the texture coordinates of a grid point. Points on the edge of the cell keep their place. */
#define SET_TEXTURE_COORDS(r, c, on_u_edge, on_v_edge)                                                                 \
	u = (on_u_edge) ? 0 : floor->textureJitter;                                                                        \
	v = (on_v_edge) ? 0 : floor->textureJitter;                                                                        \
	floor->textureCoords[POINT(r, c)].u = JITTERED(x * floor->floorCellSpan + (c), u);                                 \
	floor->textureCoords[POINT(r, c)].v = JITTERED(y * floor->floorCellSpan + (r), v)
#define SET_TEXTURE_COORDS2(r, c, on_u_edge, on_v_edge)                                                                \
	u_jitter = (on_u_edge) ? 0 : floor->textureJitter;                                                                 \
	v_jitter = (on_v_edge) ? 0 : floor->textureJitter;                                                                 \
	floor->textureCoords[POINT(r, c)].u = JITTERED(x * floor->floorCellSpan + (c), u_jitter);                          \
	floor->textureCoords[POINT(r, c)].v = JITTERED(y * floor->floorCellSpan + (r), v_jitter)
#endif

#if defined(REBREW_GOLD)
#define D3_FLOOR_LIGHT_FLAG_OFFSET 0x211
#define D3_FLOOR_LIGHT_FLAG_MASK 0x10
#endif

#if !defined(REBREW_GOLD)
#define D3_FLOOR_LIGHT_FLAG_OFFSET 0x215
#define D3_FLOOR_LIGHT_FLAG_MASK 4
#endif

#if defined(REBREW_GOLD)
#define D3_FLOOR_LIGHT_SCALE g_633740
#endif

#if defined(REBREW_GOLDDETL)
#define D3_FLOOR_LIGHT_SCALE g_661628
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define D3_FLOOR_LIGHT_SCALE g_6b8308
#endif

#if defined(REBREW_GOLD)
/* the floor's x, z and y axes from +0xa0, four floats each */
#define FLOOR_AXES(floor) ((float (*)[4]) & (floor)->horizontalCellSize)
#endif

#if !defined(REBREW_GOLD)
/* Project one corner of the cell box. */
#define PROJECT_CORNER(out, xs, ys)                                                                                    \
	q.x = d3_FloorCellAxisXX * (xs);                                                                                   \
	q.x += d3_FloorCellOriginX;                                                                                        \
	q.y = d3_FloorCellAxisXY * (xs);                                                                                   \
	q.y += d3_FloorCellOriginY;                                                                                        \
	q.z = d3_FloorCellAxisXZ * (xs);                                                                                   \
	q.z += d3_FloorCellOriginZ;                                                                                        \
	t.x = d3_FloorCellAxisYX * (ys) + q.x;                                                                             \
	t.y = d3_FloorCellAxisYY * (ys) + q.y;                                                                             \
	t.z = d3_FloorCellAxisYZ * (ys) + q.z;                                                                             \
	(out)[0] = d3_FloorCellAxisZ[0] * z + t.x;                                                                         \
	(out)[1] = d3_FloorCellAxisZ[1] * z + t.y;                                                                         \
	(out)[2] = d3_FloorCellAxisZ[2] * z + t.z
#endif

#if defined(REBREW_GOLD)
#define d3_FindTextureVariant(index, frame) ((int) d3_FindTextureVariant((index), (char) (frame)))
#define FLOOR_TEXTURE_FRAME_COUNT 0x70
#define FLOOR_TEXTURE_FRAME_RATE 0x72
#define FLOOR_TEXTURE_RECORD_SIZE 0x80
#define FLOOR_TEXTURE_INDEX(exp) ((exp) >> 7)
#define FLOOR_FRAME_COUNT(texture) (*(unsigned char*) ((texture) + FLOOR_TEXTURE_FRAME_COUNT))
#define FLOOR_RATE_FLAGS(texture) (*(unsigned char*) ((texture) + FLOOR_TEXTURE_FRAME_RATE))
#endif

#if !defined(REBREW_GOLD)
#define FLOOR_FRAME_COUNT(texture) (((D3_TEXTURE_TL*) (texture))->animation_frame_count)
#define FLOOR_RATE_FLAGS(texture) (((D3_TEXTURE_TL*) (texture))->animation_rate_flags)
#define FLOOR_TEXTURE_RECORD_SIZE ((int) sizeof(D3_TEXTURE_TL))
#define FLOOR_TEXTURE_INDEX(exp) ((exp) / FLOOR_TEXTURE_RECORD_SIZE)
#endif
#define FLOOR_ANIMATION_RATE_MASK 0xf

#if defined(REBREW_GOLD)
#define VEC_SCALE(out, scale, v)                                                                                       \
	(out)[0] = (scale) * (v)[0];                                                                                       \
	(out)[1] = (scale) * (v)[1];                                                                                       \
	(out)[2] = (scale) * (v)[2]
#define VEC_ADD(out, a, b)                                                                                             \
	{                                                                                                                  \
		float* out_ = (out);                                                                                           \
		const float* a_ = (a);                                                                                         \
		const float* b_ = (b);                                                                                         \
                                                                                                                       \
		out_[0] = a_[0] + b_[0];                                                                                       \
		out_[1] = a_[1] + b_[1];                                                                                       \
		out_[2] = a_[2] + b_[2];                                                                                       \
	}
#define VEC_MADD(out, scale, v, base)                                                                                  \
	(out)[0] = (scale) * (v)[0] + (base)[0];                                                                           \
	(out)[1] = (scale) * (v)[1] + (base)[1];                                                                           \
	(out)[2] = (scale) * (v)[2] + (base)[2]
/* A vector in the camera's view space. */
#define TO_VIEW(out, x, y, z)                                                                                          \
	(out)[0] = (x) * *(float*) (d3_ActiveCamera + 0x18c) + (y) * *(float*) (d3_ActiveCamera + 0x19c) +                 \
			   (z) * *(float*) (d3_ActiveCamera + 0x1ac);                                                              \
	(out)[1] = (x) * *(float*) (d3_ActiveCamera + 0x190) + (y) * *(float*) (d3_ActiveCamera + 0x1a0) +                 \
			   (z) * *(float*) (d3_ActiveCamera + 0x1b0);                                                              \
	(out)[2] = (x) * *(float*) (d3_ActiveCamera + 0x194) + (y) * *(float*) (d3_ActiveCamera + 0x1a4) +                 \
			   (z) * *(float*) (d3_ActiveCamera + 0x1b4)
/* Turns a vector into the camera's view space. */
#define ROTATE(out, v, m)                                                                                              \
	(out)[0] = (v)[0] * (m)[0] + (v)[1] * (m)[4] + (v)[2] * (m)[8];                                                    \
	(out)[1] = (v)[0] * (m)[1] + (v)[1] * (m)[5] + (v)[2] * (m)[9];                                                    \
	(out)[2] = (v)[0] * (m)[2] + (v)[1] * (m)[6] + (v)[2] * (m)[10]
#endif

#if !defined(REBREW_GOLD)
#define FLOOR_CELL_AXIS_Z_X_VA ((int) d3_FloorCellAxisZ)
#define SCENE_LIGHTING_Y_VA ((int) &d3_SceneLightingVec + 0x4)
#define SCENE_AMBIENT_BLUE_VA ((int) &d3_SceneAmbientColor + 0x8)
#define WATER_COLOR_CHANNEL_MAX_VA ((int) &flt_255_0)
#define UNIT_AXIS_X_VA ((int) d3_UnitAxisVectors)
#define UNIT_AXIS_Y_VA ((int) d3_UnitAxisVectors + 0x4)
#define UNIT_AXIS_Z_VA ((int) d3_UnitAxisVectors + 0x8)
#define SCENE_AMBIENT_RED_VA ((int) &d3_SceneAmbientColor)
#define SCENE_AMBIENT_GREEN_VA ((int) &d3_SceneAmbientColor + 0x4)
#define DIRECT3D_DEVICE_VA ((int) &d3_Direct3DDevice8)
#define SCENE_LIGHTING_X_VA ((int) &d3_SceneLightingVec)
#define SCENE_LIGHTING_Z_VA ((int) &d3_SceneLightingVec + 0x8)
#define FLOOR_CELL_AXIS_Z_Y_VA ((int) d3_FloorCellAxisZ + 0x4)
#define FLOOR_CELL_AXIS_Z_Z_VA ((int) d3_FloorCellAxisZ + 0x8)
#define FRAME_VERTEX_COUNT_VA ((int) &d3_FrameVertexCount)
#define RENDERED_FACE_COUNT_VA ((int) &d3_RenderedFaceCount)
#define FRAME_FACE_COUNT_VA ((int) &d3_FrameFaceCount)
#define RENDERED_VERTEX_COUNT_VA ((int) &d3_RenderedVertexCount)
#define WATER_WAVE(k) ((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][k]
#endif
#define I32(p) (*(int*) (p))
#define U32(p) (*(unsigned int*) (p))
#define F32(p) (*(float*) (p))

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define CLAMP(interpolated_height) MIN(255.0f, MAX(interpolated_height, 0.0f))
#endif

#if defined(REBREW_GOLD)
/* Weights of the four source rows for one pixel. */
/* SIZE 0x04 */
typedef struct {
	unsigned char row[4];
} FLOOR_WEIGHTS;

typedef void (*BLIT_FN)(short*, int*, int**, unsigned int);

typedef struct D3_FLOOR_CACHE_SLOT {
	char* record;
	char pad4[0x3c];
	char flag;
} D3_FLOOR_CACHE_SLOT;

/* A fourth element pads each point to 16 bytes. */
typedef struct D3_ATLAS_POINT {
	float x;
	float y;
	float z;
	float w;
} D3_ATLAS_POINT;

typedef struct ColorKey {
	unsigned char c[4];
} ColorKey;

#endif

#if !defined(REBREW_GOLD)
typedef struct IUnk IUnk;

/* SIZE 0xc */
typedef struct IUnkVtbl {
	long(__stdcall* QueryInterface)(IUnk*, void*, void**);
	unsigned long(__stdcall* AddRef)(IUnk*);
	unsigned long(__stdcall* Release)(IUnk*);
} IUnkVtbl;

/* SIZE 0x4 */
struct IUnk {
	IUnkVtbl* v;
};

/* SIZE 0x34 */
typedef struct Sub {
	int head[4];
	IUnk* a;
	IUnk* b;
	int rest[7];
} Sub;

/* SIZE 0x1f4 */
typedef struct Cell {
	Sub sub[8];
	IUnk* main;
	char pad[0x14];
	char on;
	char pad2[0x3b];
} Cell;

#endif

#if !defined(REBREW_GOLDDETL)
/* SIZE 0x1 */
typedef struct State {
	unsigned char lo : 2;
	unsigned char st : 3;
	unsigned char hi : 3;
} State;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	int (*f0)(void);
	int (*f1)(void);
	int(__stdcall* release)(void*);
} D3_RENDER_CTX_VTBL;

typedef struct D3_WATER_RANGE_RECORD {
	int mappedRangeBase;
	int rangeId;
	int rangeStart;
	int rangeEnd;
	unsigned char rangeTag;
	char pad11[3];
} D3_WATER_RANGE_RECORD;

#endif
typedef union WATER_TEXTURE_STYLE {
	unsigned int value;
	unsigned char alpha;
} WATER_TEXTURE_STYLE;

#if !defined(REBREW_GOLD)
/* The fields of a texture this function reads. */
typedef struct WATER_TEXTURE {
	char pad00[0x58];
	unsigned int style;
} WATER_TEXTURE;

typedef struct WATER_DEVICE_VIEW WATER_DEVICE_VIEW;

typedef struct WATER_DEVICE_VTABLE {
	void* methods00[24];
	long(__stdcall* CreateIndexBuffer)(WATER_DEVICE_VIEW*, unsigned int, unsigned long, int, int, D3_INDEX_BUFFER**);
} WATER_DEVICE_VTABLE;

struct WATER_DEVICE_VIEW {
	WATER_DEVICE_VTABLE* vtbl;
};

#endif
/* The start of the floor record, the same in Gold and T&L. */
typedef struct {
	int size; /* 0x00: squares per side */
	int span; /* 0x04: squares per side of a tile */
	unsigned char pad08[4];
	int mask;                 /* 0x0c: size - 1 */
	unsigned char* heights;   /* 0x10 */
	unsigned char* textures;  /* 0x14 */
	unsigned char* water;     /* 0x18: water heights, or 0 */
	void* light;              /* 0x1c */
	void* offsets;            /* 0x20 */
	unsigned char* divide[3]; /* 0x24: one map per detail level */
} D3_FLOOR_HEAD;

typedef struct {
	unsigned char lowest;
	unsigned char highest;
	unsigned char pad02;
	unsigned char previous_step; /* name from the Gold chunk, role in T&L unconfirmed */
	unsigned char rest[TILE_SIZE - 4];
} D3_TILE_BOUNDS;

typedef struct LightIter {
	char* obj;
	char* item;
} LightIter;

typedef struct Scene {
	int width;
	int pad4;
	char pad8[0x14];
	unsigned char* data;
#if defined(REBREW_GOLD)
	char pad20[0x80]; /* Gold native 441757 reads the scale at +0xa0. */
#else
	char pad20[0x40];
#endif
	float f60;
} Scene;

#if defined(REBREW_GOLD)
/* The handler stores the first light it finds. */
typedef struct {
	D3_FLOOR_GOLD* floor;
	char* light;
} D3C_87_LIGHT_SEARCH;

#endif

#if !defined(REBREW_GOLD)
/* Vertex of the floor meshes. */
typedef struct {
	float x, y, z;
	unsigned int color;
	D3_TEXTURE_COORD texture;
} FLOOR_VERTEX;

/* The entries of the ID3DXMesh table that give access to the vertices. */
typedef struct {
	void* methods00[14];
	int(__stdcall* LockVertexBuffer)(D3_X_MESH*, unsigned int, FLOOR_VERTEX**); /* 0x38 */
	int(__stdcall* UnlockVertexBuffer)(D3_X_MESH*);                             /* 0x3c */
} FLOOR_MESH_VTABLE;

/* The handler stores the first light it finds. */
typedef struct {
	D3_FLOOR_TL* floor;
	char* light;
} D3C_87_LIGHT_SEARCH;

typedef struct {
	unsigned int n;
	int x4;
	char p8[0x14];
	void* light;
	void* uvs;
	void* div0;
	void* div1;
	void* div2;
	char p30[0x70];
	char cells[8][8][0x1f4];
	char p7da0[0x294];
	unsigned char x8034;
	char p8035;
	unsigned char x8036;
	unsigned char x8037;
} Grid;

typedef struct {
	unsigned char level;
	unsigned char pad1;
	unsigned char pad2;
	unsigned char pad3;
} D3_FLOOR_TINT;

/* Camera/projection matrix builder: combines a translation step with the
   basis rows from the constant block at 0x1042180 and stores the four
   resulting columns at 0x6b8080. */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} PROJECTED_VECTOR;

#endif

#if defined(REBREW_GOLD)
typedef struct FLOOR {
	unsigned int side;
	unsigned int span;
	unsigned int mask;
	int f0c;
	unsigned char* heights;
	unsigned char* textures;
	void* water_heights;
	unsigned char* lights;
	void* light_offsets;
	unsigned char* subdivision[3];
	char pad30[0x60];
	float position[4];
	float axis_x[4];
	float axis_y[4];
	float axis_z[4];
	float light[4];
	D3_FLOOR_CHUNK chunks[8][8];
	char* water_regions;
	char pad19e4[0x288];
	unsigned char water_texture_slot;
	unsigned char water_region_count;
	char pad1c6e[2];
	unsigned char geometry_changed : 1;
	unsigned char unlit : 1;
	unsigned char render_flags : 6;
} FLOOR;

#endif

#if !defined(REBREW_GOLD)
typedef struct IDev IDev;

/* SIZE 0x158 */
typedef struct IDevVtbl {
	void* s0[11];
	long(__stdcall* Lock)(IDev*, int, int, void**, int);
	long(__stdcall* Unlock)(IDev*);
	void* s1[37];
	long(__stdcall* SetRenderState)(IDev*, int, int);
	void* s2[10];
	long(__stdcall* SetTexture)(IDev*, int, int);
	void* s3[9];
	long(__stdcall* DrawIndexedPrimitive)(IDev*, int, int, int, int, int);
	void* s4[4];
	long(__stdcall* SetVertexShader)(IDev*, int);
	void* s5[6];
	long(__stdcall* SetStreamSource)(IDev*, int, void*, int);
	void* s6[1];
	long(__stdcall* SetIndices)(IDev*, void*, int);
} IDevVtbl;

struct IDev {
	IDevVtbl* v;
};

/* SIZE 0x1f4 */
typedef struct Cell_d3_RenderWaterFloorCells {
	char pad[0x1ee];
	char water_surface_enabled;
	char pad2[5];
} Cell_d3_RenderWaterFloorCells;

typedef int(__stdcall* D3_MESH_QUERY_FN)(void*);

typedef struct Device Device;

typedef struct Mesh Mesh;

typedef struct Texture {
	char pad[0x50];
	int handle;
} Texture;

typedef struct Camera {
	char pad0[0x4c];
	float pos[3];
	char pad1[0x134];
	float matrix[16];
} Camera;

typedef struct DeviceVtbl {
	void* pad0[0x94 / 4];
	long(__stdcall* SetTransform)(Device*, int, float*);
	void* pad1[(0xc8 - 0x98) / 4];
	long(__stdcall* SetRenderState)(Device*, int, int);
	void* pad2[(0xf4 - 0xcc) / 4];
	long(__stdcall* SetTexture)(Device*, int, int);
} DeviceVtbl;

struct Device {
	DeviceVtbl* v;
};

typedef struct D3C_87_MeshVtbl {
	void* pad[3];
	void(__stdcall* draw)(Mesh*, int);
} D3C_87_MeshVtbl;

struct Mesh {
	D3C_87_MeshVtbl* v;
};

typedef struct Occupancy {
	Mesh* a;
	Mesh* b;
	int state;
	char pad0[8];
	unsigned flag;
	char pad1[0x1c];
} Occupancy;

typedef struct Cell_d3_RenderFloorTerrain {
	char pad0[0x14];
	Occupancy occ[8];
	char pad1[0x3a];
	unsigned char on;
	char pad2[5];
} Cell_d3_RenderFloorTerrain;

typedef struct Terrain {
	char pad0[0x30];
	Texture* textures[8];
	float pos[3];
	char pad1[0x44];
	Cell_d3_RenderFloorTerrain cells[8][8];
} Terrain;

typedef struct D3_PICK_VIEWPORT {
	unsigned long x;
	unsigned long y;
	unsigned long width;
	unsigned long height;
	float min_z;
	float max_z;
} D3_PICK_VIEWPORT;

typedef struct D3_FLOOR_PICK_CELL {
	char pad[0x1ee];
	unsigned char active;
	char pad2[5];
} D3_FLOOR_PICK_CELL;

#endif
/* SIZE 0x14 */
typedef struct D3_WATER_TYPE_RUN {
	int a;
	int y;
	int first_x;
	int last_x;
	unsigned char water_type;
} D3_WATER_TYPE_RUN;

#if !defined(REBREW_GOLD)
typedef struct Nibbles {
	unsigned char lo : 4;
	unsigned char hi : 4;
} Nibbles;

#endif

#if defined(REBREW_GOLD)
extern unsigned int d3_FloorBlueTable[256];
extern unsigned int d3_FloorGreenTable[256];
extern unsigned int d3_FloorRedTable[256];
extern int d3_FloorTexelBytes;
extern int d3_FloorSourcePitch;
extern int d3_FloorOutputPitch;
extern int d3_FloorWeightPitch;
/* MMX floor-row blitter. Asm because MSVC 6 emits no MMX instructions from C
 * and the body uses ebp as a pointer (docs/handwritten-asm.md). */
extern unsigned int g_fbb870;
extern unsigned char d3_FloorBlendWeights16[1024];
extern unsigned char d3_FloorBlendWeights32[4096];
extern unsigned char d3_FloorBlendWeights64[16384];
extern unsigned char g_631220;
extern unsigned char dd_CpuHasMmx;
extern void d3_BlitWeightedFloorRows16NoMMX(
	char* output,
	unsigned char* weights,
	unsigned char** sources,
	unsigned int size
);
extern unsigned char d3_FloorTextureMipLevel;
extern unsigned char d3_FloorTileShift;
extern char d3_Universes[64][992];
extern unsigned char g_63373c;
char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
);
void* d3_AcquireFloorTextureCacheSlot(void);
int* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	ColorKey colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
);
extern unsigned char g_633750;
extern unsigned char g_633751;
extern unsigned char d3_FloorRenderModeFlags;
extern void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
#endif
extern unsigned long d3_LastReleaseRefCount;

#if !defined(REBREW_GOLD)
/* forward decl removed: D3DXCreateMeshFVF defined above */
#endif
char* d3_FindTextureByName(const char* name);

#if !defined(REBREW_GOLD)
int d3_LoadOrReuseTexture(char* name, unsigned int style, unsigned int flags, unsigned int control);
void d3_LoadTextureSurface(void* obj);
#endif
void d3_AddRefTexture(void* tex, char all);

#if defined(REBREW_GOLD)
extern void* d3_Direct3DDevice8;
#endif
/* forward decl removed: d3_RebuildFloorMeshes defined above */

#if defined(REBREW_GOLD)
extern float g_633740;
#endif

#if defined(REBREW_GOLDDETL)
extern float g_661628;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern float g_6b8308;
#endif
void d3_TransformPoint(char* object, float* in, float* out);
extern float d3_UnitAxisVectors[3];

#if defined(REBREW_GOLD)
void d3_TransformDirection(char* node, float* input, float* output);
/* forward decl removed: d3_VisitSceneObjects defined above */
/* Gold 44217a..4421a0 uses the resolver's result as a pathname pointer. */
char* d3_ResolveTexturePath(char* name);
#endif
extern char str_empty[];

#if defined(REBREW_GOLD)
char* vfs_BuildDirPath(void* directory, void* root, char* path);
extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern volatile float g_fc294c;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fc2dc4;
extern int g_fc7b60;
extern int g_fe75b0;
extern int g_fe73f8;
#endif
extern VECTOR3 d3_SceneLightingVec;

#if !defined(REBREW_GOLD)
void d3_TransformDirection(char* node, float* in, float* out);
/* forward decl removed: d3_VisitSceneObjects defined above */
void vfs_BuildDirPath(int, int, char*);
/* forward decl removed: vfs_ReadBmpInfo from vfs.h */
/* forward decl removed: vfs_LoadBmpBuffer from vfs.h */
void d3_InitFloorGrid(Grid*);
/* SIZE 0x4 */
int d3_ResolveTexturePath(char* name);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int d3_LoadFloorTexture(D3_FLOOR_TL*, char* name, int slot);
#endif

#if !defined(REBREW_GOLD)
int d3_FindTextureVariant(int, int);
#endif

#if defined(REBREW_GOLD)
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY);
unsigned char d3_TestBoxAgainstFrustum(float* box, float* pmin, float* pmax);
extern unsigned char g_633450;
void d3_UpdateAnimatedFloorMaterials(unsigned int animation_time, unsigned int material_count, char* material);
char* d3_EnsureTextureSurface(char* texture);
void* d3_LockSurface(void* surface, unsigned int flags);
/* forward decl removed: d3_BuildTextureMipMaps defined above */
void d3_PrepareFloorWaterBatch(D3_FLOOR_GOLD* floor, D3_FLOOR_CHUNK* chunk);
#endif

#if !defined(REBREW_GOLD)
float* __stdcall D3DXMatrixTranslation(float*, float, float, float);
/* forward decl removed: D3DXMatrixMultiply from d3d */
unsigned char d3_TestBoxAgainstFrustum(float* box, float* pmin, float* pmax);
#endif
/* forward decl removed: _ftol */

#if !defined(REBREW_GOLD)
extern float d3_ProjectionMatrix[16];
float* __stdcall D3DXVec3Project(float*, float*, D3_PICK_VIEWPORT*, float*, float*, float*);
#endif
extern float d3_FrustumCornerRays[];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char d3_SelectFloorChunkLod(char* floor, char* cell, int unused, int n);
#endif

#if defined(REBREW_GOLD)
void d3_UpdateFloorLighting(D3_FLOOR_GOLD* self);
#endif

#if !defined(REBREW_GOLD)
int d3_ReloadFloorTextureSlot(char* floor, int name, int idx);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* forward decl removed: d3_ReloadFloorTextureSlots defined above */
#endif
unsigned char d3_GetFloorHeight(
	int* floor,
	float* worldPos,
	unsigned char coarse,
	unsigned int* gridX,
	unsigned int* gridZ,
	float* heightOut
);

#if !defined(REBREW_GOLD)
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot);
#endif

#if defined(REBREW_GOLD)
unsigned char d3_FloorNoise[256][256];
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005fb970 */
/* ADDRESS: GOLDDE 0x005fb970 */
void* d3_BlitWeightedFloorRowsProc = (void*) d3_BlitWeightedFloorRows16NoMMX;
const char d3_FloorMipmapPrefixes[3][11] = {"", "_high_1", "_high_2"};
D3_FLOOR_BOX_VERTEX d3_FloorBoxVertices[8] = {0};
#endif

#if !defined(REBREW_GOLD)
/* Eight projected corners, 0x50 bytes each, 0x6b8080..0x6b8300. */
float d3_FloorCellProjectedCorners[8][20] = {0};
#endif
int d3_CurrentFloor = 0;

#if defined(REBREW_GOLD)
unsigned char g_63373c = 0;
unsigned char d3_FloorRenderModeFlags = 0;
float g_633740 = 0;
unsigned int d3_FloorCacheCapacity = 0;
int d3_FloorTileTexResolution = 0;
int d3_FloorCacheSlots = 0;
unsigned char d3_FloorTileShift = 0;
unsigned char d3_FloorTextureMipLevel = 0;
#endif

#if !defined(REBREW_GOLD)
unsigned char d3_FloorMipmapEnabled = 0;
#endif

#if defined(REBREW_GOLDDETL)
float g_661628 = 0;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
float g_6b8308 = 0;
#endif

#if defined(REBREW_GOLD)
unsigned int d3_FloorBlueTable[256];
unsigned int d3_FloorGreenTable[256];
unsigned int d3_FloorRedTable[256];
float d3_FloorLight[4];
unsigned int g_fbb870;
int d3_FloorOutputPitch;
float d3_FloorHighlight[4];
/* Texture coordinates of the two triangles of a water tile. */
D3_FLOOR_FACE_UV d3_FloorWaterLowerUv;
D3_FLOOR_FACE_UV d3_FloorWaterUpperUv;
float d3_FloorAxisY[4];
unsigned char d3_FloorBlendWeights16[1024];
float d3_FloorAxisZ[4];
int d3_FloorSourcePitch;
float d3_FloorAmbient[4];
float d3_FloorOrigin[4];
unsigned char d3_FloorBlendWeights32[4096];
unsigned char d3_FloorBlendWeights64[16384];
int d3_FloorTexelBytes;
float d3_FloorAxisX[4];
D3_FLOOR_FACE_UV d3_FloorTileUvs[64][4];
int d3_FloorWeightPitch;
#endif

#if !defined(REBREW_GOLD)
float d3_FloorCellAxisYX;
float d3_FloorCellAxisYY;
float d3_FloorCellAxisYZ;
float d3_FloorCellAxisZ[3];
float d3_FloorCellOriginX;
float d3_FloorCellOriginY;
float d3_FloorCellOriginZ;
float d3_FloorCellAxisXX;
float d3_FloorCellAxisXY;
float d3_FloorCellAxisXZ;
#endif

#if defined(REBREW_GOLD)
/* Writes a size by size tile of 16 bit pixels; equal source rows are copied without weights.
 * Advances the four source rows. */
/* ADDRESS: GOLD 0x0043eab0 */
/* ADDRESS: GOLDDE 0x0043eab0 */
void d3_BlitWeightedFloorRows16NoMMX(char* output, unsigned char* weights, unsigned char** sources, unsigned int size)
{
	unsigned char* a;
	unsigned char* b;
	unsigned char* c;
	unsigned char* d;
	unsigned char* w;
	unsigned short* out;
	FLOOR_WEIGHTS weight;
	unsigned int x;
	unsigned int y;
	int red;
	int green;
	int blue;

	if (sources[0] == sources[1] && sources[1] == sources[2] && sources[2] == sources[3]) {
		for (y = 0; y < size; y++) {
			a = sources[0];
			out = (unsigned short*) output;
			for (x = 0; x < size; x++) {
				*out++ = (unsigned short) d3_FloorRedTable[a[2]] + (unsigned short) d3_FloorGreenTable[a[1]] +
						 (unsigned short) d3_FloorBlueTable[a[0]];
				a += d3_FloorTexelBytes;
			}
			output += d3_FloorOutputPitch;
			sources[0] += d3_FloorSourcePitch;
		}
		return;
	}
	for (y = 0; y < size; y++) {
		out = (unsigned short*) output;
		w = weights;
		a = sources[0];
		b = sources[1];
		c = sources[2];
		d = sources[3];
		for (x = 0; x < size; x++) {
			weight = *(FLOOR_WEIGHTS*) w;
			w += d3_FloorTexelBytes;
			red = a[2] * weight.row[0] + b[2] * weight.row[1] + c[2] * weight.row[2] + d[2] * weight.row[3];
			green = a[1] * weight.row[0] + b[1] * weight.row[1] + c[1] * weight.row[2] + d[1] * weight.row[3];
			blue = a[0] * weight.row[0] + b[0] * weight.row[1] + c[0] * weight.row[2] + d[0] * weight.row[3];
			*out++ = (unsigned short) d3_FloorRedTable[(unsigned char) (red >> 8)] +
					 (unsigned short) d3_FloorGreenTable[(unsigned char) (green >> 8)] +
					 (unsigned short) d3_FloorBlueTable[(unsigned char) (blue >> 8)];
			a += d3_FloorTexelBytes;
			b += d3_FloorTexelBytes;
			c += d3_FloorTexelBytes;
			d += d3_FloorTexelBytes;
		}
		output += d3_FloorOutputPitch;
		weights += d3_FloorWeightPitch;
		sources[0] += d3_FloorSourcePitch;
		sources[1] += d3_FloorSourcePitch;
		sources[2] += d3_FloorSourcePitch;
		sources[3] += d3_FloorSourcePitch;
	}
}

/* ADDRESS: GOLD 0x0043ed70 */
/* ADDRESS: GOLDDE 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
#ifdef NOASM
	unsigned int columns, row, offset, pixel, red, green, blue, result;
	unsigned int pa, pb, pc, pd, w0, w1, w2, w3;
	unsigned char *source, *w, *a, *b, *c, *d;
	unsigned short* out;
	if (sources[0] == sources[1] && sources[2] == sources[0] && sources[3] == sources[0]) {
		source = sources[0];
		do {
			a = source;
			out = (unsigned short*) output;
			columns = g_fbb870;
			do {
				blue = *(unsigned int*) a;
				blue &= 255;
				result = ((unsigned int*) d3_FloorBlueTable)[blue];
				pixel = *(unsigned int*) a;
				pixel >>= 8;
				green = pixel;
				green &= 255;
				result += ((unsigned int*) d3_FloorGreenTable)[green];
				pixel >>= 8;
				a += d3_FloorTexelBytes;
				result += ((unsigned int*) d3_FloorRedTable)[pixel];
				*out++ = (unsigned short) result;
			} while (--columns);
			source += d3_FloorSourcePitch;
			output += d3_FloorOutputPitch;
		} while (--rows);
		return;
	}
	row = 0;
	do {
		offset = row;
		w = weights;
		out = (unsigned short*) output;
		columns = g_fbb870;
		do {
			a = sources[0] + offset;
			b = sources[1] + offset;
			w2 = w[2];
			w1 = w[1];
			w0 = w[0];
			d = sources[3] + offset;
			pa = *(unsigned int*) a;
			c = sources[2] + offset;
			pb = *(unsigned int*) b;
			w3 = w[3];
			pc = *(unsigned int*) c;
			pd = *(unsigned int*) d;
			offset += d3_FloorTexelBytes;
			w += d3_FloorTexelBytes;
			blue = (pa & 255) * w0;
			blue += (pb & 255) * w1;
			blue += (pc & 255) * w2;
			blue += (pd & 255) * w3;
			blue >>= 8;
			green = ((pa >> 8) & 255) * w0;
			green += ((pb >> 8) & 255) * w1;
			green += ((pc >> 8) & 255) * w2;
			green += ((pd >> 8) & 255) * w3;
			green >>= 8;
			red = ((int) pa >> 16) * w0;
			red += ((int) pb >> 16) * w1;
			red += ((int) pc >> 16) * w2;
			red += ((int) pd >> 16) * w3;
			red >>= 8;
			result = ((unsigned int*) d3_FloorBlueTable)[blue];
			result += ((unsigned int*) d3_FloorGreenTable)[green];
			result += ((unsigned int*) d3_FloorRedTable)[red];
			*out++ = (unsigned short) result;
		} while (--columns);
		weights += d3_FloorWeightPitch;
		row += d3_FloorSourcePitch;
		output += d3_FloorOutputPitch;
	} while (--rows);
#else
	/* Inputs: the four arguments. Clobbers eax, ebx, ecx, edx, esi, edi and
	 * mm0 to mm7; saves ebp, which holds the weight pointer. */
	__asm {
		mov eax, output
		mov edx, weights
		mov ebx, sources
		mov ecx, rows
		push ebp
		push esi
		push edi
		mov edi, eax         ; edi = output row
		mov ebp, edx         ; ebp = corner weights
		mov esi, ebx         ; esi = four source pointers
		mov edx, [esi]
		cmp [esi+4], edx
		jne Blend
		cmp [esi+8], edx
		jne Blend
		cmp [esi+12], edx
		jne Blend
		mov esi, edx         ; one source: copy without weights
		mov edx, ecx         ; edx = rows left
		xor ebx, ebx
	CopyRow:
		push edi
		push esi
		mov ebp, dword ptr g_fbb870 ; ebp = columns left
		align 16
	CopyPixel:
		mov eax, [esi]
		mov ebx, eax
		and ebx, 0ffh        ; blue
		mov ecx, d3_FloorBlueTable[ebx*4]
		shr eax, 8
		mov ebx, eax
		and ebx, 0ffh        ; green
		add ecx, d3_FloorGreenTable[ebx*4]
		shr eax, 8           ; red
		add esi, d3_FloorTexelBytes
		add ecx, d3_FloorRedTable[eax*4]
		mov [edi], cx
		add edi, 2
		dec ebp
		jnz CopyPixel
		pop esi
		add esi, d3_FloorSourcePitch
		pop edi
		add edi, d3_FloorOutputPitch
		dec edx
		jnz CopyRow
		pop edi
		pop esi
		pop ebp
		jmp Done
	Blend:
		xor edx, edx         ; edx = offset into every source
		pcmpeqb mm7, mm7
		psrlw mm7, 8         ; mm7 = 00ff in each word
	BlendRow:
		push ecx
		push edi
		push edx
		push ebp
		mov ecx, dword ptr g_fbb870 ; ecx = columns left
		align 16
	BlendPixel:
		mov eax, [esi]
		movd mm0, [eax+edx]
		mov eax, [esi+4]
		movd mm1, [eax+edx]
		mov eax, [esi+8]
		movd mm2, [eax+edx]
		mov eax, [esi+12]
		movd mm3, [eax+edx]
		punpcklwd mm0, mm1
		punpcklwd mm2, mm3
		movq mm1, mm0
		movq mm3, mm2
		punpckldq mm0, mm2   ; mm0 = blue and green of the four texels
		punpckhdq mm1, mm3   ; mm1 = red of the four texels
		movq mm2, mm0
		pand mm2, mm7        ; mm2 = blue
		psrlw mm0, 8         ; mm0 = green
		punpcklbw mm6, [ebp]
		add edx, d3_FloorTexelBytes
		add ebp, d3_FloorTexelBytes
		psrlw mm6, 8         ; mm6 = four weights
		pmaddwd mm2, mm6
		movq mm3, mm2
		psrlq mm2, 32
		paddd mm3, mm2
		psrld mm3, 8
		movd ebx, mm3
		mov eax, d3_FloorBlueTable[ebx*4]
		pmaddwd mm0, mm6
		movq mm4, mm0
		psrlq mm0, 32
		paddd mm4, mm0
		psrld mm4, 8
		movd ebx, mm4
		add eax, d3_FloorGreenTable[ebx*4]
		pmaddwd mm1, mm6
		movq mm5, mm1
		psrlq mm1, 32
		paddd mm5, mm1
		psrld mm5, 8
		movd ebx, mm5
		add eax, d3_FloorRedTable[ebx*4]
		mov [edi], ax
		add edi, 2
		dec ecx
		jnz BlendPixel
		pop ebp
		add ebp, d3_FloorWeightPitch
		pop edx
		add edx, d3_FloorSourcePitch
		pop edi
		add edi, d3_FloorOutputPitch
		pop ecx
		dec ecx
		jnz BlendRow
		pop edi
		pop esi
		pop ebp
	Done:
	}
#endif
}

/* ADDRESS: GOLD 0x0043eef0 */
/* ADDRESS: GOLDDE 0x0043eef0 */
void d3_BlitFloorTileCells(char* buffer, char* desc)
{
	int* corners[4];
	int* src;
	unsigned int y, x, ratio, s;
	int* lut;
	unsigned int off;
	unsigned char* m;
	corners[0] = (int*) d3_FloorBlendWeights16;
	corners[1] = (int*) d3_FloorBlendWeights32;
	corners[2] = (int*) d3_FloorBlendWeights64;
	ratio = *(unsigned int*) (desc + 12) / *(unsigned int*) (desc + 16);
	g_fbb870 = ratio;
	/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
	if (ratio >= 16 && ratio > 64) {
		s = 64;
	}
	else if (ratio < 16) {
		s = 16;
	}
	else {
		s = ratio;
	}
	src = corners[s >> 5];
	lut = (int*) (*(char**) desc + (2 - (s >> 5)) * 32);
	off = *(unsigned int*) (desc + 16) * s * 4 / *(unsigned int*) (desc + 12);
	y = 0;
	(*(unsigned int*) &d3_FloorTexelBytes) = off;
	(*(unsigned int*) &d3_FloorWeightPitch) = off * s;
	(*(unsigned int*) &d3_FloorSourcePitch) = off << 6;
	(*(unsigned int*) &d3_FloorOutputPitch) = *(unsigned int*) (desc + 12) * 2;
	for (; y < *(unsigned int*) (desc + 16); y++) {
		m = (unsigned char*) desc + 21 + y * 5;
		for (x = 0; x < *(unsigned int*) (desc + 16); x++) {
			off = (((((*(int*) (desc + 8) + y) * s) & 63) << 6) + (((*(int*) (desc + 4) + x) * s) & 63)) << 2;
			corners[0] = (int*) (lut[m[x - 1]] + off);
			corners[1] = (int*) (lut[m[x]] + off);
			corners[2] = (int*) (lut[m[x + 4]] + off);
			corners[3] = (int*) (lut[m[x + 5]] + off);
			off = g_fbb870;
			(*(BLIT_FN*) &d3_BlitWeightedFloorRowsProc)(
				(short*) buffer + (*(unsigned int*) (desc + 12) * y + x) * off,
				src,
				corners,
				off
			);
		}
	}
	if (g_631220) {
		_mm_empty();
	}
}

/* Inferred from the four fixed-point floor blend channels. */
/* ADDRESS: GOLD 0x0043f080 */
/* ADDRESS: GOLDDE 0x0043f080 */
void d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size)
{
	int step;
	unsigned int row;
	unsigned int column;
	int value[4];
	int delta[4];

	step = (int) (256 / size);
	for (row = 0; row < size; row++) {
		value[3] = 0;
		value[2] = (row * step) << 8;
		value[1] = 0;
		value[0] = 65535 - value[2];
		delta[1] = (value[0] >> 8) * step;
		delta[0] = -delta[1];
		delta[3] = (value[2] >> 8) * step;
		delta[2] = -delta[3];
		for (column = 0; column < size; column++) {
			output[(row * size + column) * 4 + 0] = (value[0] >> 8);
			output[(row * size + column) * 4 + 1] = (value[1] >> 8);
			output[(row * size + column) * 4 + 2] = (value[2] >> 8);
			output[(row * size + column) * 4 + 3] = (value[3] >> 8);
			value[0] += delta[0];
			value[1] += delta[1];
			value[2] += delta[2];
			value[3] += delta[3];
		}
	}
}

/* Inferred from the floor-cache allocation and weight-table setup. */
/* ADDRESS: GOLD 0x0043f180 */
/* ADDRESS: GOLDDE 0x0043f180 */
void d3_InitFloorTileCache(unsigned int count)
{
	unsigned int i;
	unsigned char flag;

	GOLD_FLOOR_CACHE_CAPACITY = count;
	GOLD_FLOOR_CACHE_SLOTS = m_alloc(count * sizeof(FLOOR_TILE_SLOT), "d3_fl:TextureCache");
	for (i = 0; i < GOLD_FLOOR_CACHE_CAPACITY; i++) {
		GOLD_FLOOR_CACHE_SLOTS[i].texture = 0;
		GOLD_FLOOR_CACHE_SLOTS[i].f40 = 0;
		GOLD_FLOOR_CACHE_SLOTS[i].last_used_tick = 0;
		GOLD_FLOOR_CACHE_SLOTS[i].extent = 0;
		{
			char* dst = GOLD_FLOOR_CACHE_SLOTS[i].patches;
			int n = sizeof(GOLD_FLOOR_CACHE_SLOTS[i].patches);
#ifdef NOASM
			{
				char* fill_dst_ = dst;
				int fill_len_ = n;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset spelling emits this
			 * sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, dst         ; edi = destination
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
#endif
		}
	}
	d3_BuildFloorBlendWeights(d3_FloorBlendWeights64, 64);
	d3_BuildFloorBlendWeights(d3_FloorBlendWeights32, 32);
	d3_BuildFloorBlendWeights(d3_FloorBlendWeights16, 16);
	flag = dd_CpuHasMmx;
	d3_BlitWeightedFloorRowsProc = (void*) d3_BlitWeightedFloorRows16;
	if (flag == 0) {
		d3_BlitWeightedFloorRowsProc = (void*) d3_BlitWeightedFloorRows16NoMMX;
	}
}

/* ADDRESS: GOLD 0x0043f270 */
/* ADDRESS: GOLDDE 0x0043f270 */
void d3_ShutdownFloorTileCache(void)
{
	unsigned int slot_index;
	unsigned int count;
	D3_FLOOR_CACHE_SLOT* table;
	char* record;

	count = GOLD_FLOOR_CACHE_CAPACITY;
	table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
	slot_index = 0;
	if (slot_index < count) {
		do {
			record = table[slot_index].record;
			if (record != 0) {
				if (record[0] == 0x2a) {
					while (*(int*) (record + 0x40) > 0) {
						d3_ReleaseTexture((SCENE_RESOURCE*) record);
						table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
						record = table[slot_index].record;
					}
				}
				table[slot_index].record = 0;
				table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
				table[slot_index].flag = 0;
				table = *(D3_FLOOR_CACHE_SLOT**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
			}
			slot_index++;
			count = GOLD_FLOOR_CACHE_CAPACITY;
		} while (slot_index < count);
	}
	GOLD_FLOOR_CACHE_CAPACITY = 0;
	m_FreeTracked(table);
	*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS = 0;
	*(int*) &d3_BlitWeightedFloorRowsProc = ((int) d3_BlitWeightedFloorRows16NoMMX);
}

/* Rotate a point of the tile plane; its height stays. */
__inline static D3_ATLAS_POINT d3_RotateAtlasPoint(float* m, D3_ATLAS_POINT* p)
{
	D3_ATLAS_POINT out;

	out.x = m[0] * p->x + m[4] * p->y + m[8] * p->z;
	out.y = m[1] * p->x + m[5] * p->y + m[9] * p->z;
	out.z = p->z;
	return out;
}

/* Fill the texture coordinates of 64 tile variants with four triangles each: variant 0 covers
 * the tile up to the inset, the others shift, scale and rotate every triangle at random. */
/* ADDRESS: GOLD 0x0043f300 */
/* ADDRESS: GOLDDE 0x0043f300 */
void d3_BuildFloorTileAtlasCoordinates(float* output)
{
	D3_ATLAS_POINT rotated;
	D3_ATLAS_POINT right, corner, bottom;
	D3_ATLAS_POINT unit_right, unit_corner, unit_bottom;
	D3_ATLAS_POINT angles;
	float matrix[16];
	float x, y, scale, inset, turn;
	int record;
	D3_FLOOR_FACE_UV* tile;
	D3_FLOOR_FACE_UV* face;

	inset = 1.0f / (float) *(unsigned int*) &d3_FloorTileTexResolution;
	right.x = 1.0f - inset - inset;
	right.y = 0.0f;
	right.z = 0.0f;
	bottom.x = 0.0f;
	bottom.y = 1.0f - inset - inset;
	bottom.z = 0.0f;
	corner.x = right.x + bottom.x;
	corner.y = right.y + bottom.y;
	corner.z = right.z + bottom.z;

	tile = (D3_FLOOR_FACE_UV*) output;
	face = tile + 0;
	face->u1 = inset;
	face->v1 = inset;
	face->u0 = bottom.x + inset;
	face->v0 = bottom.y + inset;
	face->u2 = right.x + inset;
	face->v2 = right.y + inset;
	face = tile + 1;
	face->u0 = right.x + inset;
	face->v0 = right.y + inset;
	face->u1 = corner.x + inset;
	face->v1 = corner.y + inset;
	face->u2 = bottom.x + inset;
	face->v2 = bottom.y + inset;
	face = tile + 2;
	face->u0 = inset;
	face->v0 = inset;
	face->u1 = corner.x + inset;
	face->v1 = corner.y + inset;
	face->u2 = bottom.x + inset;
	face->v2 = bottom.y + inset;
	face = tile + 3;
	face->u0 = inset;
	face->v0 = inset;
	face->u1 = right.x + inset;
	face->v1 = right.y + inset;
	face->u2 = corner.x + inset;
	face->v2 = corner.y + inset;

	unit_right.x = 1.0f;
	unit_right.y = 0.0f;
	unit_right.z = 0.0f;
	unit_corner.x = 1.0f;
	unit_corner.y = 1.0f;
	unit_corner.z = 0.0f;
	unit_bottom.x = 0.0f;
	unit_bottom.y = 1.0f;
	unit_bottom.z = 0.0f;
	for (record = 0; record < 63; record++) {
		tile = ((D3_FLOOR_FACE_UV(*)[4]) output)[record + 1];

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 0;
		face->u1 = x;
		face->v1 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u0 = rotated.x * scale + x;
		face->v0 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 1;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u0 = rotated.x * scale + x;
		face->v0 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 2;
		face->u0 = x;
		face->v0 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_bottom);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;

		x = (float) rand() / RAND_MAX;
		y = (float) rand() / RAND_MAX;
		scale = (float) rand() / RAND_MAX / 3.0f + 0.9f;
		turn = (float) rand() * d3_TwoPi / RAND_MAX;
		angles.z = turn;
		angles.x = 0.0f;
		angles.y = 0.0f;
		d3_BuildEulerRotationMatrix(&angles.x, matrix);
		face = tile + 3;
		face->u0 = x;
		face->v0 = y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_right);
		face->u1 = rotated.x * scale + x;
		face->v1 = rotated.y * scale + y;
		rotated = d3_RotateAtlasPoint(matrix, &unit_corner);
		face->u2 = rotated.x * scale + x;
		face->v2 = rotated.y * scale + y;
	}
}

/* ADDRESS: GOLD 0x0043f8a0 */
/* ADDRESS: GOLDDE 0x0043f8a0 */
void d3_SetFloorTextureResolution(unsigned int n)
{
	unsigned int v, shift;
	unsigned char level;
	if (n > 256 || n < 4) {
		return;
	}
	v = n > 64 ? 64 : n;
	shift = 0;
	while (!(v & 1)) {
		v >>= 1;
		++shift;
	}
	d3_FloorTextureMipLevel = 2;
	*(unsigned int*) &d3_FloorTileTexResolution = 1 << shift;
	d3_FloorTileShift = 6 - shift;
	level = (n >> 7);
	if (level <= 2) {
		d3_FloorTextureMipLevel = level;
	}
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
	d3_ResetFloorTileCache();
}

/* ADDRESS: GOLD 0x0043f910 */
/* ADDRESS: GOLDDE 0x0043f910 */
void d3_RefreshFloorTexturesIfPresent(int a)
{
	if (a) {
		d3_ReloadFloorTextureMipmaps((char*) (unsigned int) a);
	}
}

/* ADDRESS: GOLD 0x0043f930 */
/* ADDRESS: GOLDDE 0x0043f930 */
void d3_SetFloorTextureMode(unsigned char c)
{
	int p;
	int s;

	if (c == g_63373c) {
		return;
	}
	d3_ResetFloorTileCache();
	p = d3_CurrentFloor;
	g_63373c = c;
	if (p != 0) {
		d3_RefreshFloorTexturesIfPresent(p);
	}
	for (s = ((int) d3_Universes + 0xac); s < ((int) &d3_Universes + 0xf8ac); s += 0x3e0) {
		p = *(int*) s;
		if (p != 0 && p != d3_CurrentFloor) {
			d3_RefreshFloorTexturesIfPresent(p);
		}
	}
}

/* ADDRESS: GOLD 0x0043f990 */
/* ADDRESS: GOLDDE 0x0043f990 */
void d3_ResetFloorTileCache(void)
{
	unsigned int slot_index;
	unsigned int offset;
	char* resource;
	char* base;
	char* fillDst;
	int fillCount;

	for (slot_index = 0; slot_index < GOLD_FLOOR_CACHE_CAPACITY; slot_index++) {
		offset = slot_index * 0x44;
		base = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
		resource = *(char**) (base + offset);
		if (resource != 0) {
			if (*resource == '*') {
				while (*(int*) (resource + 0x40) > 0) {
					d3_ReleaseTexture((SCENE_RESOURCE*) resource);
					base = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
					resource = *(char**) (base + offset);
				}
			}
			*(int*) (base + offset) = 0;
			base = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
		}
		*(base + offset + 0x40) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 4) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 8) = 0;
		*(int*) (*(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 0xc) = 0;
		fillCount = 0x19;
		fillDst = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS + offset + 0x24;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fillDst);
			int fill_len_ = (int) (fillCount);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, fillDst        ; edi = destination
			mov ebx, fillCount      ; ebx = byte count
			xor eax, eax            ; fill value 0
			lea ecx, [edi+edi*2]    ; ecx = 3 * destination
			and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx            ; bytes left after the head
			jle short ClearFillTail ; too short for the aligned path: do it all bytewise
			rep stosb               ; fill one byte at a time
			mov ecx, ebx            ; ecx = bytes after the head
			and ebx, 3              ; ebx = tail bytes
			shr ecx, 2              ; ecx = whole dwords
			rep stosd               ; fill four bytes at a time
		ClearFillTail:
			add ecx, ebx            ; ecx = remaining bytes
			rep stosb               ; fill one byte at a time
		}
#endif
	}
	if ((void*) d3_CurrentFloor != 0) {
		d3_InvalidateFloorChunks((void*) d3_CurrentFloor);
	}
	for (offset = 0; offset < 0xf800; offset += 0x3e0) {
		resource = *(char**) (((int) d3_Universes + 0xac) + offset);
		if (resource != 0 && resource != (char*) d3_CurrentFloor) {
			d3_InvalidateFloorChunks(resource);
		}
	}
}

/* ADDRESS: GOLD 0x0043faa0 */
/* ADDRESS: GOLDDE 0x0043faa0 */
void* d3_AcquireFloorTextureCacheSlot(void)
{
	char* slot;
	char* oldest;
	unsigned int count;
	unsigned int now;
	unsigned int stamp;
	unsigned int slot_index;

	slot = *(char**) GOLD_FLOOR_CACHE_SLOTS_ADDRESS;
	count = GOLD_FLOOR_CACHE_CAPACITY;
	now = *(unsigned int*) GOLD_D3_TICK_ADDRESS;
	oldest = 0;
	stamp = now;
	for (slot_index = 0; slot_index < count; slot_index++, slot += 0x44) {
		if (*(char**) slot == 0) {
			*(unsigned int*) (slot + 4) = now;
			return slot;
		}
		if (*(unsigned int*) (slot + 4) < stamp) {
			stamp = *(unsigned int*) (slot + 4);
			oldest = slot;
		}
	}
	if (oldest) {
		char* resource;
		resource = *(char**) oldest;
		*(unsigned int*) (oldest + 4) = now;
		if (resource) {
			*(int*) (resource + 0x58) = 0;
		}
	}
	return oldest;
}

/* Inferred from wrapped patch hashing and the 68-byte cache-entry scan. */
/* ADDRESS: GOLD 0x0043fb00 */
/* ADDRESS: GOLDDE 0x0043fb00 */
char* d3_FindFloorTileCacheEntry(
	unsigned char* grid,
	unsigned int dimension,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	unsigned int* checksum
)
{
	unsigned char patch[25];
	unsigned int patchSize;
	unsigned char* patchPtr;
	unsigned int row, column, mask, side, key, slot_index;
	FLOOR_TILE_SLOT* slot;
	mask = dimension - 1;
	side = extent + 1;
	patchSize = 25;
	patchPtr = patch;
	{
		char* dst;
		dst = (char*) ((void*) patchPtr);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) dst;
			int fill_len_ = (int) patchSize;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		__asm {
			mov edi, dst         ; edi = destination
			mov ebx, patchSize   ; ebx = byte count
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
#endif
	}
	for (row = 0; row < side; ++row) {
		for (column = 0; column < side; ++column) {
			patch[row * 5 + column] = grid[((y + row) & mask) * dimension + ((x + column) & mask)];
		}
	}
	key = vfs_CalcCrc32(patch, 25) + *(unsigned int*) &d3_CurrentContextIndex;
	if (checksum) {
		*checksum = key;
	}
	slot = GOLD_FLOOR_CACHE_SLOTS;
	for (slot_index = 0; slot_index < GOLD_FLOOR_CACHE_CAPACITY; ++slot_index, ++slot) {
		if (slot->texture != 0 && slot->extent == extent && slot->checksum == key) {
			GOLD_FLOOR_CACHE_SLOTS[slot_index].last_used_tick = *(unsigned int*) GOLD_D3_TICK_ADDRESS;
			return (char*) &GOLD_FLOOR_CACHE_SLOTS[slot_index];
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0043fc10 */
/* ADDRESS: GOLDDE 0x0043fc10 */
int d3_AcquireFloorTileTexture(
	unsigned char* grid,
	unsigned int dim,
	unsigned int x,
	unsigned int y,
	unsigned int extent,
	int arg6
)
{
	unsigned int checksum;
	char* p;
	int* slot;

	p = d3_FindFloorTileCacheEntry(grid, dim, x, y, extent, &checksum);
	if (p != 0) {
		return *(int*) p;
	}
	slot = (int*) d3_AcquireFloorTextureCacheSlot();
	if (slot != 0) {
		char names[5][7] = {"*", "*fltx1", "*fltx2", "*", "*fltx4"};
		unsigned int j;
		unsigned int i;
		unsigned int mask;
		unsigned int size;
		unsigned int lim;
		char* s;
		char* d;
		char c;
		ColorKey key;

		slot[2] = extent;
		mask = dim - 1;
		for (j = 0; j <= extent; j++) {
			for (i = 0; i <= extent; i++) {
				((unsigned char (*)[5])(slot + 9))[j][i] = grid[((x + i) & mask) + ((j + y) & mask) * dim];
			}
		}
		slot[3] = checksum;
		slot[8] = extent;
		slot[5] = x;
		slot[6] = y;
		slot[4] = arg6;
		if (slot[0] == 0) {
			size = (0x40 >> g_633750) * extent;
			lim = ((unsigned int) d3_FloorTileTexResolution) << g_633751;
			if (size >= lim) {
				size = lim;
			}
			slot[7] = size;
			*(int*) &key = 0;
			key.c[0] = 0xff;
			slot[0] = (int) d3_CreateHardwareTexture(names[extent], size, key, 0, 0, (*(char*) &g_63373c));
			((int*) slot[0])[0x16] = 0;
		}
		else {
			s = names[extent];
			d = (char*) slot[0];
			do {
				c = *s++;
				*d++ = c;
			} while (c != 0);
		}
		((int**) slot[0])[0x13] = slot;
		*(char*) (slot + 0x10) = 0;
		return slot[0];
	}
	return 0;
}

/* ADDRESS: GOLD 0x0043fe00 */
/* ADDRESS: GOLDDE 0x0043fe00 */
void d3_InitFloorTileRenderer(int count, unsigned int resolution, unsigned char mode, unsigned char option)
{
	dd_BuildPixelChannelTables(
		d3d_UsedTexFormat.alpha_format.red_mask,
		d3d_UsedTexFormat.alpha_format.green_mask,
		d3d_UsedTexFormat.alpha_format.blue_mask,
		((unsigned int*) &d3_FloorBlueTable)
	);
	d3_InitFloorTileCache(count);
	d3_SetFloorTextureResolution(resolution);
	g_63373c = mode;
	d3_FloorRenderModeFlags = option;
	d3_FloorWaterLowerUv.u0 = 0.0f;
	d3_FloorWaterLowerUv.v0 = 0.0f;
	d3_FloorWaterLowerUv.u1 = 1.0f;
	d3_FloorWaterLowerUv.v1 = 1.0f;
	d3_FloorWaterLowerUv.u2 = 0.0f;
	d3_FloorWaterLowerUv.v2 = 1.0f;
	d3_FloorWaterUpperUv.u0 = 0.0f;
	d3_FloorWaterUpperUv.v0 = 0.0f;
	d3_FloorWaterUpperUv.u1 = 1.0f;
	d3_FloorWaterUpperUv.v1 = 0.0f;
	d3_FloorWaterUpperUv.u2 = 1.0f;
	d3_FloorWaterUpperUv.v2 = 1.0f;
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
}

/* ADDRESS: GOLDDE 0x0043fed0 */
void d3_ShutdownFloorTiles(void)
{
	d3_ShutdownFloorTileCache();
	d3_FloorTileTexResolution = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x004346a0 */
void d3_ReleaseTerrainSurfaces(char* o)
{
	Cell(*cells)[8];
	int a;
	int b;
	int c;

	cells = (Cell(*)[8])(o + 0xa4);
	for (a = 0; a < 8; a++) {
		for (b = 0; b < 8; b++) {
			if (cells[a][b].on != 0 && cells[a][b].main != 0) {
				d3_LastReleaseRefCount = cells[a][b].main->v->Release(cells[a][b].main);
				cells[a][b].main = 0;
			}
			for (c = 0; c < 8; c++) {
				if (cells[a][b].sub[c].a != 0) {
					d3_LastReleaseRefCount = cells[a][b].sub[c].a->v->Release(cells[a][b].sub[c].a);
					cells[a][b].sub[c].a = 0;
				}
				if (cells[a][b].sub[c].b != 0) {
					d3_LastReleaseRefCount = cells[a][b].sub[c].b->v->Release(cells[a][b].sub[c].b);
					cells[a][b].sub[c].b = 0;
				}
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x0043b990 */
/* ADDRESS: GOLDDETL 0x00434740 */
void d3_RebuildFloorMeshes(char* terrainObject)
{
	char* rec;
	char* start;
	char* q;
	char* srf2;
	void* buf;
	int i;
	int j;
	int k;
	int n;
	int m;

	start = terrainObject + 0x244;
	i = 8;
	do {
		rec = start;
		j = 8;
		do {
			if (*(unsigned char*) (rec + 0x18) != 0 && *(int*) rec == 0) {
				(*(void(__stdcall**)(void*, int, int, int, int, void*))(*(char**) d3_Direct3DDevice8 + 0x5c))(
					d3_Direct3DDevice8,
					*(int*) (rec + 8) * 6 * 4,
					0x208,
					0x142,
					0,
					rec
				);
			}
			q = rec - 0x190;
			k = 8;
			do {
				n = *(int*) q;
				if (n != 0) {
					d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) n + 8))(n);
					*(int*) q = 0;
				}
				n = *(int*) (q + 0x18);
				if ((unsigned int) n > 0) {
					m = *(int*) (q + 0xc);
					if ((unsigned int) m > 0) {
						D3DXCreateMeshFVF(n, m, 0x6c0, 0x142, d3_Direct3DDevice8, (D3_MESH_INTERFACE**) q);

						(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) q + 0x40))(*(void**) q, 0, &buf);
						{
							int copy_count;
							void* copy_src;

							copy_count = *(int*) (q + 0x18) * 6;
							copy_src = *(void**) (q - 8);
#ifdef NOASM
							{
								char* copy_dst_ = (char*) (buf);
								const char* copy_src_ = (const char*) (copy_src);
								int copy_len_ = (int) (copy_count);

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
							 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx,
							 * esi and edi; the compiler saves the ebx, esi and edi it sees used.
							 * Asm because the original likely used an inline asm copy macro, and no
							 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
							__asm {
								mov edi, buf            ; edi = destination
								mov esi, copy_src       ; esi = source
								mov ebx, copy_count     ; ebx = byte count
								lea ecx, [edi+edi*2]    ; ecx = 3 * destination
								and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx            ; bytes left after the head
								jle short L_copy_0x18_6 ; too short for the aligned path: do it all bytewise
								rep movsb               ; copy one byte at a time
								mov ecx, ebx            ; ecx = bytes after the head
								and ebx, 3              ; ebx = tail bytes
								shr ecx, 2              ; ecx = whole dwords
								rep movsd               ; copy four bytes at a time
							L_copy_0x18_6:
								add ecx, ebx            ; ecx = remaining bytes
								rep movsb               ; copy one byte at a time
							}
#endif
						}
						(*(void(__stdcall**)(void*))(*(int*) *(int*) q + 0x44))(*(void**) q);
					}
				}
				srf2 = q + 4;
				if (*(int*) srf2 != 0) {
					d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) *(int*) srf2 + 8))(*(int*) srf2);
					*(int*) srf2 = 0;
				}
				n = *(int*) (q + 0x1c);
				if ((unsigned int) n > 0) {
					m = *(int*) (q + 0x10);
					if ((unsigned int) m > 0) {
						D3DXCreateMeshFVF(n, m, 0x6c0, 0x142, d3_Direct3DDevice8, (D3_MESH_INTERFACE**) srf2);

						(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) srf2 + 0x40))(
							*(void**) srf2,
							0,
							&buf
						);
						{
							int copy_count;
							void* copy_src;

							copy_count = *(int*) (q + 0x1c) * 6;
							copy_src = *(void**) (q - 4);
#ifdef NOASM
							{
								char* copy_dst_ = (char*) (buf);
								const char* copy_src_ = (const char*) (copy_src);
								int copy_len_ = (int) (copy_count);

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte
							 * destination boundary, then dwords, then the tail. Clobbers ebx, ecx,
							 * esi and edi; the compiler saves the ebx, esi and edi it sees used.
							 * Asm because the original likely used an inline asm copy macro, and no
							 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
							__asm {
								mov edi, buf            ; edi = destination
								mov esi, copy_src       ; esi = source
								mov ebx, copy_count     ; ebx = byte count
								lea ecx, [edi+edi*2]    ; ecx = 3 * destination
								and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx            ; bytes left after the head
								jle short L_copy_0x1c_6 ; too short for the aligned path: do it all bytewise
								rep movsb               ; copy one byte at a time
								mov ecx, ebx            ; ecx = bytes after the head
								and ebx, 3              ; ebx = tail bytes
								shr ecx, 2              ; ecx = whole dwords
								rep movsd               ; copy four bytes at a time
							L_copy_0x1c_6:
								add ecx, ebx            ; ecx = remaining bytes
								rep movsb               ; copy one byte at a time
							}
#endif
						}
						(*(void(__stdcall**)(void*))(*(int*) *(int*) srf2 + 0x44))(*(void**) srf2);
						if (*(int*) (q - 0x14) != 0) {
							void* buf2;

							(*(void(__stdcall**)(void*, int, void**))(*(int*) *(int*) srf2 + 0x58))(
								*(void**) srf2,
								0x2000,
								&buf2
							);
							{
								int copy_count;
								void* copy_src;

								copy_count = *(int*) (q + 0x1c) * 4;
								copy_src = *(void**) (q - 0x14);
#ifdef NOASM
								{
									char* copy_dst_ = (char*) (buf2);
									const char* copy_src_ = (const char*) (copy_src);
									int copy_len_ = (int) (copy_count);

									while (copy_len_-- > 0) {
										*copy_dst_++ = *copy_src_++;
									}
								}
#else
								/* Block copy: copies ebx bytes from esi to edi, bytewise up to a
								 * 4-byte destination boundary, then dwords, then the tail. Clobbers
								 * ebx, ecx, esi and edi; the compiler saves the ebx, esi and edi it
								 * sees used. Asm because the original likely used an inline asm
								 * copy macro, and no MSVC 6 memcpy spelling emits this sequence
								 * (docs/handwritten-asm.md). */
								__asm {
									mov edi, buf2           ; edi = destination
									mov esi, copy_src       ; esi = source
									mov ebx, copy_count     ; ebx = byte count
									lea ecx, [edi+edi*2]    ; ecx = 3 * destination
									and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
									sub ebx, ecx            ; bytes left after the head
									jle short L_copy_0x1c_4 ; too short for the aligned path: do it all bytewise
									rep movsb               ; copy one byte at a time
									mov ecx, ebx            ; ecx = bytes after the head
									and ebx, 3              ; ebx = tail bytes
									shr ecx, 2              ; ecx = whole dwords
									rep movsd               ; copy four bytes at a time
								L_copy_0x1c_4:
									add ecx, ebx            ; ecx = remaining bytes
									rep movsb               ; copy one byte at a time
								}
#endif
							}
							(*(void(__stdcall**)(void*))(*(int*) *(int*) srf2 + 0x5c))(*(void**) srf2);
						}
					}
				}
				q += 0x34;
			} while (--k);
			rec += 0x1f4;
		} while (--j);
		start = rec;
	} while (--i);
	d3_UpdateFloorLighting(terrainObject);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_ReloadFloorTextures(int floor)
{
	if (floor == 0) {
		return;
	}
	d3_ReloadFloorTextureSlots((D3_FLOOR_TL*) floor);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043bbf0 */
/* ADDRESS: GOLDDETL 0x00434980 */
void d3_SetFloorMipmapping(unsigned char v)
{
	d3_FloorMipmapEnabled = v;
}

/* ADDRESS: GOLDTL 0x0043bc00 */
/* ADDRESS: GOLDDETL 0x00434990 */
void d3_SetFloorRenderFlags(char a, char b)
{
	*(char*) &d3_FloorMipmapEnabled = a;
	*(char*) ((int) &d3_FloorMipmapEnabled + 1) = b;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0043bc20 */
void d3_ShutdownNoop(void)
{
}

#endif

#if defined(REBREW_GOLD)
/* The b + (a + s) grouping keeps s on the FPU stack across both compares. */
/* ADDRESS: GOLD 0x0043fee0 */
/* ADDRESS: GOLDDE 0x0043fee0 */
char d3_SelectFloorChunkLod(char* a, char* b, int unused, int n)
{
	float t;
	float s;
	char r;
	char prev;

	if (((State*) &((D3_FLOOR_GOLD*) a)->renderFlags)->st != 0) {
		return ((State*) &((D3_FLOOR_GOLD*) a)->renderFlags)->st;
	}
	if (*(int*) (a + 0x24) == 0) {
		return 0;
	}
	t = *(float*) (b + 0x4c) / *(float*) (a + 0xa0);
	s = (40.0f - n) * 0.4f;
	if (t > *(float*) (b + 0x48) + (((D3_FLOOR_GOLD*) a)->coarseLodDistance + s)) {
		r = 4;
	}
	else if (t > *(float*) (b + 0x48) + (((D3_FLOOR_GOLD*) a)->mediumLodDistance + s)) {
		r = 2;
	}
	else {
		r = 1;
	}
	prev = ((D3_FLOOR_CHUNK_GOLD*) b)->previousLodStep;
	if (prev != 0 && prev != -1 && r != prev) {
		((D3_FLOOR_CHUNK_GOLD*) b)->pendingLodStep = r;
		if (++((D3_FLOOR_CHUNK_GOLD*) b)->lodChangeFrames <= 8) {
			return prev;
		}
	}
	((D3_FLOOR_CHUNK_GOLD*) b)->lodChangeFrames = 0;
	return r;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0043bc30 */
char d3_SelectFloorChunkLod(char* floor, char* cell, int unused, int n)
{
	float t;
	float s;
	char r;
	char prev;

	if (((State*) &((D3_FLOOR_TL*) floor)->renderFlags)->st != 0) {
		return ((State*) &((D3_FLOOR_TL*) floor)->renderFlags)->st;
	}
	if (*(int*) (floor + 0x24) == 0) {
		return 0;
	}
	t = *(float*) (cell + 0x1dc) / ((D3_FLOOR_TL*) floor)->cellXAxisX.f32;
	s = (40.0f - n) * 0.4f;
	if (t > ((D3_FLOOR_TL*) floor)->coarseLodDistance + *(float*) (cell + 0x1d8) + s) {
		r = 4;
	}
	else if (t > ((D3_FLOOR_TL*) floor)->mediumLodDistance + *(float*) (cell + 0x1d8) + s) {
		r = 2;
	}
	else {
		r = 1;
	}
	prev = cell[0x1ef];
	if (prev != 0 && prev != -1 && r != prev) {
		cell[0x1f0] = r;
		if (++*(int*) (cell + 0x1e8) <= 8) {
			return prev;
		}
	}
	*(int*) (cell + 0x1e8) = 0;
	return r;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043ff90 */
/* ADDRESS: GOLDDE 0x0043ff90 */
void d3_DestroyFloor(char* scene)
{
	D3_FLOOR_GOLD* floor;
	D3_FLOOR_CHUNK* chunk;
	int i;
	int j;

	floor = (D3_FLOOR_GOLD*) scene;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 3; j++) {
			if (FLOOR_TEXTURES(floor)[j][i] != 0) {
				m_FreeTracked(FLOOR_TEXTURES(floor)[j][i]);
				FLOOR_TEXTURES(floor)[j][i] = 0;
			}
		}
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			chunk = &floor->chunks[i][j];
			m_FreeTracked(chunk->vertices);
			chunk->vertices = 0;
			m_FreeTracked(chunk->faces);
			chunk->faces = 0;
			m_FreeTracked(chunk->splits);
			chunk->splits = 0;
			m_FreeTracked(chunk->uvs);
			chunk->uvs = 0;
			if (chunk->has_water) {
				m_FreeTracked(chunk->water_rows);
				chunk->water_rows = 0;
				m_FreeTracked(chunk->water_vertices);
				chunk->water_vertices = 0;
				m_FreeTracked(chunk->water_faces);
				chunk->water_faces = 0;
			}
		}
	}
	if (floor->heightMap.up != 0) {
		m_FreeTracked(floor->heightMap.up);
		floor->heightMap.up = 0;
	}
	if (floor->textureMap != 0) {
		m_FreeTracked(floor->textureMap);
		floor->textureMap = 0;
	}
	if (floor->waterHeightMap.vp != 0) {
		m_FreeTracked(floor->waterHeightMap.vp);
		floor->waterHeightMap.vp = 0;
	}
	if (floor->lightMask.vp != 0) {
		m_FreeTracked(floor->lightMask.vp);
		floor->lightMask.vp = 0;
	}
	if (floor->lightOffsets.vp != 0) {
		m_FreeTracked(floor->lightOffsets.vp);
		floor->lightOffsets.vp = 0;
	}
	if (floor->waterRegions.vp != 0) {
		for (i = 0; i < floor->waterRegionCount; i++) {
			d3_ReleaseTexture((SCENE_RESOURCE*) ((D3_FLOOR_MATERIAL*) floor->waterRegions.vp)[i].base_texture);
		}
		m_FreeTracked(floor->waterRegions.vp);
		floor->waterRegions.vp = 0;
	}
	for (i = 0; i < 3; i++) {
		if (((void**) &floor->fullResolutionSubdivision)[i] != 0) {
			m_FreeTracked(((void**) &floor->fullResolutionSubdivision)[i]);
			((void**) &floor->fullResolutionSubdivision)[i] = 0;
		}
	}
	d3_ResetFloorTileCache();
	m_FreeTracked(floor);
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
/* ADDRESS: GOLDTL 0x0043bcf0 */
/* ADDRESS: GOLDDETL 0x004349b0 */
void d3_ReleaseRenderDeviceContext(D3_FLOOR_TL* a)
{
	char* e;
	char* q;
	char* s;
	int* p;
	int i;
	int j;
	int k;

	for (i = 0; i < 8; i++) {
		if (*(int*) (((int) a) + 0x30 + i * 4) != 0) {
			d3_ReleaseTexture(*(int*) (((int) a) + 0x30 + i * 4));
		}
	}
	q = (char*) a + 0x258;
	for (i = 0; i < 8; i++) {
		e = q;
		for (j = 0; j < 8; j++) {
			if (e[4] != 0) {
				m_FreeTracked((void*) *(int*) e);
				*(int*) e = 0;
				m_FreeTracked((void*) *(int*) (e - 4));
				*(int*) (e - 4) = 0;
				p = (int*) *(int*) (e - 0x18);
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (e - 0x18) = 0;
				}
				p = (int*) *(int*) (e - 0x14);
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (e - 0x14) = 0;
				}
			}
			s = e - 0x1a0;
			for (k = 0; k < 8; k++) {
				p = (int*) *(int*) (s - 4);
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) (s - 4) = 0;
				}
				p = (int*) *(int*) s;
				if (p != 0) {
					d3_LastReleaseRefCount = ((D3_RENDER_CTX_VTBL*) *p)->release(p);
					*(int*) s = 0;
				}
				if (*(int*) (s - 0x14) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x14));
					*(int*) (s - 0x14) = 0;
				}
				if (*(int*) (s - 0x10) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x10));
					*(int*) (s - 0x10) = 0;
				}
				if (*(int*) (s - 0xc) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0xc));
					*(int*) (s - 0xc) = 0;
				}
				if (*(int*) (s - 8) != 0) {
					m_FreeTracked((void*) *(int*) (s - 8));
					*(int*) (s - 8) = 0;
				}
				if (*(int*) (s - 0x18) != 0) {
					m_FreeTracked((void*) *(int*) (s - 0x18));
					*(int*) (s - 0x18) = 0;
				}
				s += 0x34;
			}
			e += 0x1f4;
		}
		q = e;
	}
	if (a->heightMap.s32 != 0) {
		m_FreeTracked((void*) a->heightMap.s32);
		a->heightMap.s32 = 0;
	}
	if (a->textureMap.s32 != 0) {
		m_FreeTracked((void*) a->textureMap.s32);
		a->textureMap.s32 = 0;
	}
	if (a->waterHeightMap.s32 != 0) {
		m_FreeTracked((void*) a->waterHeightMap.s32);
		a->waterHeightMap.s32 = 0;
	}
	if (a->lightMask != 0) {
		m_FreeTracked((void*) a->lightMask);
		a->lightMask = 0;
	}
	if (a->textureCoords != 0) {
		m_FreeTracked(a->textureCoords);
		a->textureCoords = 0;
	}
	if (a->waterRegions != 0) {
		for (i = 0; i < a->waterRegionCount; i++) {
			d3_ReleaseTexture(*(int*) (a->waterRegions + i * 0x158));
		}
		m_FreeTracked((void*) a->waterRegions);
		a->waterRegions = 0;
	}
	for (i = 0; i < 3; i++) {
		if (*(int*) (((int) a) + 0x24 + i * 4) != 0) {
			m_FreeTracked((void*) *(int*) (((int) a) + 0x24 + i * 4));
			*(int*) (((int) a) + 0x24 + i * 4) = 0;
		}
	}
	m_FreeTracked((void*) a);
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00440140 */
/* ADDRESS: GOLDDE 0x00440140 */
void d3_InvalidateFloorChunks(char* obj)
{
	int row;
	int col;
	char* cursor;

	((D3_FLOOR_GOLD*) obj)->renderFlags.c = ((D3_FLOOR_GOLD*) obj)->renderFlags.c | 1;
	cursor = obj + 0x13f;
	for (row = 8; row != 0; row--) {
		for (col = 8; col != 0; col--) {
			*cursor = 0xff;
			cursor += 0x64;
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0043bf20 */
/* ADDRESS: GOLDDETL 0x00434be0 */
void d3_InvalidateFloorChunks(char* floor)
{
	int i;
	int j;
	char* p;

	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
	p = floor + 0x28f;
	for (j = 0; j < 8; j++) {
		for (i = 0; i < 8; i++) {
			*p = 0xff;
			p += 0x1f4;
		}
	}
}

#endif
/* Native expects valid coordinates and distinct low-byte region values. */
/* ADDRESS: GOLDDETL 0x00434c20 */
/* ADDRESS: GOLDDE 0x00440170 */
void d3_FillWaterRegion(
	unsigned char* regionen,
	int breite,
	int x,
	int y,
	unsigned char alte_region,
	unsigned char neue_region
)
{
	regionen[y * breite + x] = neue_region;
	if (x + 1 < breite && regionen[y * breite + x + 1] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x + 1, y, alte_region, neue_region);
	}
	if (x - 1 >= 0 && regionen[y * breite + x - 1] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x - 1, y, alte_region, neue_region);
	}
	if (y + 1 < breite && regionen[(y + 1) * breite + x] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x, y + 1, alte_region, neue_region);
	}
	if (y - 1 >= 0 && regionen[(y - 1) * breite + x] == alte_region) {
		d3_FillWaterRegion(regionen, breite, x, y - 1, alte_region, neue_region);
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00440280 */
/* ADDRESS: GOLDDE 0x00440280 */
int d3_FindMappedVertex(char* p, int position, int kind, unsigned char value)
{
	int result;
	int* entry;
	result = 0;
	if (p && (entry = *(int**) (p + 0x34)) != 0) {
		for (; entry[1] >= 0; entry += 5) {
			if (kind == entry[1] && position >= entry[2] && position <= entry[3]) {
				if (*(unsigned char*) (entry + 4) == 255) {
					*(unsigned char*) (entry + 4) = value;
				}
				result = (entry[0] - entry[2] + position) * 0x50 + *(int*) (p + 0x1c);
				break;
			}
		}
	}
	return result;
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x14 */
/* ADDRESS: GOLDTL 0x0043c070 */
/* ADDRESS: GOLDDETL 0x00434d30 */
int d3_MapWaterRangeIndex(char* floor_cell, int x, int id, unsigned char tag)
{
	D3_WATER_RANGE_RECORD* range;
	int range_id;
	int mapped_vertex_index;

	mapped_vertex_index = -1;
	if (floor_cell != 0) {
		range = *(D3_WATER_RANGE_RECORD**) (floor_cell + 0x1b8);
		if (range != 0) {
			range_id = range->rangeId;
			while (range_id >= 0) {
				if (id == range_id && x >= range->rangeStart && x <= range->rangeEnd) {
					if (range->rangeTag == 0xff) {
						range->rangeTag = tag;
					}
					mapped_vertex_index = range->mappedRangeBase - range->rangeStart + x;
					break;
				}
				range_id = range[1].rangeId;
				range++;
			}
		}
	}
	return mapped_vertex_index;
}

#endif
static char str_d3_fl_Water_strips[] = "d3_fl:Water(strips)";

static char str_d3fl_TileRegions[] = "d3fl:TileRegions";

/* ADDRESS: GOLDTL 0x0043c0d0 */
/* ADDRESS: GOLDDETL 0x00434d90 */
/* ADDRESS: GOLD 0x004402f0 */
/* ADDRESS: GOLDDE 0x004402f0 */
void d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1)
{
	float schritt;
	float wert;
	int i;

	schritt = (float) (c1 - c0) / (x1 - x0);
	wert = c0;
	for (i = x0; i <= x1; i++) {
		buf[i] = (wert + 0.5f);
		wert += schritt;
	}
}

#if defined(REBREW_GOLD)
__inline static void copy0(void* dst, void* src, int count);
__inline static void fill_bytes(void* dst, int value, int count);
__inline static void fill0(void* dst, int count);

#pragma optimize("y", off)
#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
/* Attested name; Gold's tiles own raw geometry rather than TL's COM buffers. */
/* ADDRESS: GOLD 0x00440360 */
/* ADDRESS: GOLDDE 0x00440360 */
void PrepareFloorWater(D3_FLOOR_GOLD* floor)
{
	char name[64];
	char text[256];
	D3_FLOOR_MATERIAL* materials;
	D3_FLOOR_CHUNK* chunk;
	D3_FLOOR_WATER_ROW* strip;
	D3_FLOOR_VERTEX* vertices;
	D3_FLOOR_FACE* face;
	SCENE_RESOURCE* texture;
	WATER_TEXTURE_STYLE style;
	unsigned char* water_mask;
	unsigned char* regions;
	unsigned char found;
	unsigned char open;
	unsigned char inside;
	unsigned char value;
	unsigned char start_value;
	unsigned char end_value;
	int old_count;
	int first;
	int row;
	int col;
	int x;
	int y;
	int i;
	int index;
	int start;
	int cell_col;
	int cell_row;
	unsigned char corners;
	int last_x;
	int last_y;
	int vertex_count;
	int face_count;
	int size;
	int offset;

	old_count = floor->waterRegionCount;
	floor->waterRegionCount = 0;
	if (floor->waterTextureSlot.u8 == 0xff) {
		for (i = 0; i < 8; i++) {
			strcpy(name, floor->textureNames + i * 0x40);
			strupr(name);
			if (strstr(name, "WASSER")) {
				floor->waterTextureSlot.u8 = i;
				break;
			}
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			floor->chunks[y][x].has_water = 0;
		}
	}
	if (floor->waterTextureSlot.u8 < 0xff) {
		found = 0;
		water_mask = m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(water_mask)");
		for (y = 0; y < floor->heightGridSide.s32 - 4; y++) {
			for (x = 0; x < floor->heightGridSide.s32 - 4; x++) {
				index = y * floor->heightGridSide.u32 + x;
				if (floor->textureMap[index] == floor->waterTextureSlot.u8) {
					found = 1;
					cell_row = y / floor->floorCellSpan.s32;
					cell_col = x / floor->floorCellSpan.s32;
					floor->chunks[cell_row][cell_col].has_water = 1;
					if (y % floor->floorCellSpan.s32 == 0 && y > 0) {
						floor->chunks[cell_row - 1][cell_col].has_water = 1;
					}
					if (x % floor->floorCellSpan.s32 == 0 && x > 0) {
						floor->chunks[cell_row][cell_col - 1].has_water = 1;
					}
					if (x % floor->floorCellSpan.s32 == 0 && x > 0 && y % floor->floorCellSpan.s32 == 0 && y > 0) {
						floor->chunks[cell_row - 1][cell_col - 1].has_water = 1;
					}
					water_mask[index] = 0xff;
					water_mask[((x - 1) & floor->gridWrapMask) + y * floor->heightGridSide.u32] = 0xff;
					water_mask[((x + 1) & floor->gridWrapMask) + y * floor->heightGridSide.u32] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x - 1) & floor->gridWrapMask)] = 0xff;
					(water_mask + ((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32)[x] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x + 1) & floor->gridWrapMask)] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x - 1) & floor->gridWrapMask)] = 0xff;
					(water_mask + ((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32)[x] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x + 1) & floor->gridWrapMask)] = 0xff;
				}
			}
		}
		if (found) {
			if (floor->waterHeightMap.up) {
				for (index = 0; index < floor->heightGridSide.s32 * floor->heightGridSide.s32; index++) {
					floor->waterHeightMap.up[index] &= water_mask[index];
					if (water_mask[index] == 0xff && floor->waterHeightMap.up[index] == 0) {
						floor->waterHeightMap.up[index] = 0xff;
					}
				}
			}
			else {
				floor->waterHeightMap.vp =
					m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
				copy0(floor->waterHeightMap.vp, water_mask, floor->heightGridSide.s32 * floor->heightGridSide.s32);
			}
			for (row = 0; row < floor->heightGridSide.s32; row++) {
				open = 0;
				for (col = 0; col < floor->heightGridSide.s32; col++) {
					index = row * floor->heightGridSide.u32 + col;
					if (floor->waterHeightMap.up[index] == 0xff && !open) {
						open = 1;
						start = col;
						if (col > 0 && floor->waterHeightMap.up[index - 1] > 0) {
							start_value = MAX(1, floor->waterHeightMap.up[index - 1]);
						}
						else {
							start_value = MAX(1, floor->heightMap.up[index] - 2);
						}
					}
					else if (floor->waterHeightMap.up[index] != 0xff && open) {
						open = 0;
						if (floor->waterHeightMap.up[index] > 0) {
							end_value = MAX(1, floor->waterHeightMap.up[index]);
						}
						else {
							end_value = MAX(1, floor->heightMap.up[index - 1] - 2);
						}
						d3_InterpolateByteSpan(
							floor->waterHeightMap.up + row * floor->heightGridSide.u32,
							start,
							col - 1,
							start_value,
							end_value
						);
					}
				}
				if (open) {
					end_value = MAX(1, floor->heightMap.up[(row + 1) * floor->heightGridSide.u32 - 1] - 2);
					d3_InterpolateByteSpan(
						floor->waterHeightMap.up + row * floor->heightGridSide.u32,
						start,
						floor->heightGridSide.u32 - 1,
						start_value,
						end_value
					);
				}
			}
			for (row = 0; row < floor->heightGridSide.s32; row++) {
				for (col = 0; col < floor->heightGridSide.s32; col++) {
					corners = floor->textureMap[row * floor->heightGridSide.u32 + col] == floor->waterTextureSlot.u8;
					corners = (corners << 1) |
							  (floor->textureMap[((row + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 + col] ==
							   floor->waterTextureSlot.u8);
					corners = (corners << 1) |
							  (floor->textureMap[row * floor->heightGridSide.u32 + ((col + 1) & floor->gridWrapMask)] ==
							   floor->waterTextureSlot.u8);
					corners = (corners << 1) | (floor->textureMap
													[((row + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
													 ((col + 1) & floor->gridWrapMask)] == floor->waterTextureSlot.u8);
					switch (corners) {
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						floor->fullResolutionSubdivision.up[row * floor->heightGridSide.u32 + col] &= 0x7f;
						break;
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						floor->fullResolutionSubdivision.up[row * floor->heightGridSide.u32 + col] |= 0x80;
						break;
					}
				}
			}
			regions = m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(CalcRegions)");
			fill_bytes(regions, 0xff, floor->heightGridSide.s32 * floor->heightGridSide.s32);
			for (y = 0; y < floor->heightGridSide.s32 - 1; y++) {
				for (x = 0; x < floor->heightGridSide.s32 - 1; x++) {
					if (regions[y * floor->heightGridSide.u32 + x] == 0xff &&
						floor->waterHeightMap.up[y * floor->heightGridSide.u32 + x] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide.u32 + x] > 0 &&
						floor->waterHeightMap.up[y * floor->heightGridSide.u32 + x + 1] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide.u32 + x + 1] > 0) {
						regions[y * floor->heightGridSide.u32 + x] = 0xfe;
					}
				}
			}
			for (y = 0; y < floor->heightGridSide.s32 - 1; y++) {
				for (col = 0; col < floor->heightGridSide.s32 - 1; col++) {
					if (regions[y * floor->heightGridSide.u32 + col] == 0xfe) {
						d3_FillWaterRegion(regions, floor->heightGridSide.s32, col, y, 0xfe, floor->waterRegionCount++);
					}
				}
			}
			if (floor->waterRegionCount != old_count) {
				materials = m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(Regions)");
				if (old_count > floor->waterRegionCount) {
					copy0(materials, floor->waterRegions.vp, floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL));
				}
				else {
					first = 0;
					if (old_count > 0) {
						copy0(materials, floor->waterRegions.vp, old_count * sizeof(D3_FLOOR_MATERIAL));
						first = old_count;
					}
					texture = (SCENE_RESOURCE*) d3_FindTextureByName("EF_WASS_06A_2T_W_AN0");
					if (!texture) {
						style.value = 0;
						style.alpha = 0xac;
						texture = d3_LoadOrReuseTexture("EF_WASS_06A_2T_W_AN0", style.value, 0, 0);
						if (texture) {
							d3_LoadTextureSurface(texture, 0);
						}
					}
					for (row = first; row < floor->waterRegionCount; row++) {
						materials[row].active_texture = (int) texture;
						materials[row].base_texture = (char*) texture;
						if (texture) {
							*(int*) &materials[row].brightness_base = *(int*) &texture->alpha;
							if (first < floor->waterRegionCount - 1) {
								d3_AddRefTexture(texture, 1);
							}
						}
						else {
							*(int*) &materials[row].brightness_base = 0;
						}
						materials[row].brightness_scale = 63.0f;
						materials[row].wave_phase_rate[0] = 0.023f;
						materials[row].wave_phase_rate[1] = 0.02f;
						materials[row].wave_phase_rate[2] = 0.027f;
						materials[row].wave_phase_rate[3] = 0.03f;
						materials[row].wave_amplitude[0] = 1.0f;
						materials[row].wave_amplitude[1] = 1.0f;
						materials[row].wave_amplitude[2] = 1.0f;
						materials[row].wave_amplitude[3] = 31.0f;
						materials[row].u_scroll_rate = 0.0f;
						materials[row].v_scroll_rate = 0.0f;
						materials[row].last_update_time = gm_GameTicks;
						materials[row].v_scroll = 0.0f;
						materials[row].u_scroll = 0.0f;
						materials[row].wave_phase[0] = 0.0f;
						materials[row].wave_phase[1] = 0.0f;
						materials[row].wave_phase[2] = 0.0f;
						materials[row].wave_phase[3] = 0.0f;
					}
				}
				if (floor->waterRegions.vp) {
					m_FreeTracked(floor->waterRegions.vp);
					floor->waterRegions.vp = 0;
				}
				floor->waterRegions.vp = materials;
			}
			for (row = 0; row < 8; row++) {
				for (col = 0; col < 8; col++) {
					if (floor->chunks[row][col].has_water) {
						chunk = &floor->chunks[row][col];
						if (!chunk->water_rows) {
							chunk->water_rows = m_alloc(
								floor->floorCellSpan.s32 * floor->floorCellSpan.s32 / 2 * sizeof(D3_FLOOR_WATER_ROW),
								str_d3_fl_Water_strips
							);
						}
						strip = chunk->water_rows;
						vertex_count = 0;
						face_count = 0;
						last_y = row == 7 ? floor->heightGridSide.u32 - 4 : (row + 1) * floor->floorCellSpan.u32;
						for (y = row * floor->floorCellSpan.u32; y <= last_y; y++) {
							inside = 0;
							last_x = col == 7 ? floor->heightGridSide.u32 - 4 : (col + 1) * floor->floorCellSpan.u32;
							for (x = col * floor->floorCellSpan.u32; x <= last_x; x++) {
								index =
									(y & floor->gridWrapMask) * floor->heightGridSide.u32 + (x & floor->gridWrapMask);
								if (!inside) {
									if (floor->waterHeightMap.up[index] > 0 &&
										((y < (row + 1) * floor->floorCellSpan.s32 &&
										  x < (col + 1) * floor->floorCellSpan.s32 && regions[index] < 0xff) ||
										 (y > row * floor->floorCellSpan.s32 &&
										  regions[index - floor->heightGridSide.u32] < 0xff) ||
										 (x > col * floor->floorCellSpan.s32 && regions[index - 1] < 0xff))) {
										inside = 1;
										strip->row = y;
										strip->first = x;
										strip->f00 = vertex_count;
										strip->material = 0xff;
									}
								}
								else if (floor->waterHeightMap.up[index] == 0) {
									inside = 0;
									strip->last = x - 1;
									if (strip->first < strip->last) {
										vertex_count += strip->last - strip->first + 1;
										strip++;
									}
								}
								if (y < (row + 1) * floor->floorCellSpan.s32 &&
									x < (col + 1) * floor->floorCellSpan.s32 && regions[index] < 0xff) {
									face_count += 2;
								}
							}
							if (inside) {
								strip->last = (col + 1) * floor->floorCellSpan.u32;
								if (strip->first < strip->last) {
									vertex_count += strip->last - strip->first + 1;
									strip++;
								}
							}
						}
						strip->row = -1;
						if (chunk->water_vertices && chunk->water_vertex_count != vertex_count) {
							m_FreeTracked(chunk->water_vertices);
							chunk->water_vertices = 0;
						}
						chunk->water_vertex_count = vertex_count;
						if (!chunk->water_vertices) {
							chunk->water_vertices =
								m_alloc(vertex_count * sizeof(D3_FLOOR_VERTEX), "d3_fl:Water(points)");
						}
						else {
							fill0(chunk->water_vertices, vertex_count * sizeof(D3_FLOOR_VERTEX));
						}
						vertices = chunk->water_vertices;
						for (i = 0; i < chunk->water_vertex_count; i++) {
							vertices[i].f48 = 0;
							vertices[i].flags = 0;
							vertices[i].diffuse.color = vertices[i].specular = 0x7fffffff;
						}
						if (chunk->water_faces && chunk->water_face_count != face_count) {
							m_FreeTracked(chunk->water_faces);
							chunk->water_faces = 0;
						}
						chunk->water_face_count = face_count;
						if (!chunk->water_faces) {
							chunk->water_faces = m_alloc(face_count * sizeof(D3_FLOOR_FACE), "d3_fl:Water(polys)");
						}
						else {
							fill0(chunk->water_faces, face_count * sizeof(D3_FLOOR_FACE));
						}
						face = chunk->water_faces;
						for (y = row * floor->floorCellSpan.u32; y < (row + 1) * floor->floorCellSpan.s32; y++) {
							for (x = col * floor->floorCellSpan.u32; x < (col + 1) * floor->floorCellSpan.s32; x++) {
								index =
									(y & floor->gridWrapMask) * floor->heightGridSide.u32 + (x & floor->gridWrapMask);
								if (regions[index] < 0xff) {
									WATER_FACE(face, x, y, x + 1, y + 1, x, y + 1, &d3_FloorWaterLowerUv);
									face++;
									WATER_FACE(face, x, y, x + 1, y, x + 1, y + 1, &d3_FloorWaterUpperUv);
									face++;
								}
							}
						}
						size = floor->floorCellSpan.s32 * floor->floorCellSpan.s32 / 2;
						strip = chunk->water_rows;
						i = 0;
						while (strip->row != -1) {
							if (strip->material == 0xff) {
								sprintf(
									text,
									"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
									strip->row,
									strip->first,
									strip->last,
									strip->f00,
									floor->heightGridSide.s32
								);
								memmove(strip, strip + 1, (size - (i + 1)) * sizeof(D3_FLOOR_WATER_ROW));
								size--;
							}
							else {
								strip++;
								i++;
							}
						}
					}
				}
			}
			m_FreeTracked(regions);
		}
		else {
			floor->waterTextureSlot.u8 = 0xff;
		}
		m_FreeTracked(water_mask);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			if (!floor->chunks[row][col].has_water) {
				if (floor->chunks[row][col].water_rows) {
					m_FreeTracked(floor->chunks[row][col].water_rows);
					floor->chunks[row][col].water_rows = 0;
				}
				if (floor->chunks[row][col].water_vertices) {
					m_FreeTracked(floor->chunks[row][col].water_vertices);
					floor->chunks[row][col].water_vertices = 0;
				}
				if (floor->chunks[row][col].water_faces) {
					m_FreeTracked(floor->chunks[row][col].water_faces);
					floor->chunks[row][col].water_faces = 0;
				}
			}
		}
	}
	if (floor->waterTextureSlot.u8 == 0xff) {
		if (floor->waterRegions.vp) {
			for (i = 0; i < floor->waterRegionCount; i++) {
				d3_ReleaseTexture((SCENE_RESOURCE*) ((D3_FLOOR_MATERIAL*) floor->waterRegions.vp)[i].base_texture);
			}
			m_FreeTracked(floor->waterRegions.vp);
			floor->waterRegions.vp = 0;
		}
		floor->waterRegionCount = 0;
		if (floor->waterHeightMap.vp) {
			m_FreeTracked(floor->waterHeightMap.vp);
			floor->waterHeightMap.vp = 0;
		}
	}
	floor->renderFlags.u8 |= 1;
}
#undef MAX
#pragma optimize("", on)

#endif

/* ADDRESS: GOLD 0x00441270 */
/* ADDRESS: GOLDTL 0x0043c140 */
/* ADDRESS: GOLDDETL 0x00434e00 */
/* ADDRESS: GOLDDE 0x00441270 */
char d3_IsFloorBlockUniform(int* img, int x, int y, int n)
{
	unsigned char c = 0xff;
	int i;
	int j;
	int off;

	for (j = y; j <= y + n; j++) {
		for (i = x; i <= x + n; i++) {
			off = (img[3] & j) * img[0] + (img[3] & i);
			if (c == 0xff) {
				c = ((unsigned char*) img[5])[off];
			}
			else if (c != ((unsigned char*) img[5])[off]) {
				return 0;
			}
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_MarkFloorUniformBlocks(int* floor)
{
	unsigned char div[3];
	int k;
	int d;
	int m;
	int i;
	int j;

	div[0] = 1;
	div[1] = 2;
	div[2] = 4;
	for (k = 0; k < 3; k++) {
		d = div[k];
		m = floor[0] / d;
		for (j = 0; j < m; j++) {
			for (i = 0; i < m; i++) {
				if (d3_IsFloorBlockUniform(floor, i * d, j * d, d)) {
					((unsigned char*) floor[9 + k])[j * m + i] |= 0x40;
				}
				else {
					((unsigned char*) floor[9 + k])[j * m + i] &= 0xbf;
				}
			}
		}
	}
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
}

#endif
/* ADDRESS: GOLDTL 0x0043c2c0 */
/* ADDRESS: GOLDDETL 0x00434e90 */
/* ADDRESS: GOLD 0x00441300 */
/* ADDRESS: GOLDDE 0x00441300 */
void d3_BuildFloorGeometry(int* floor)
{
	unsigned char steps[3];
	int mask, size;
	int x, y, i;
	int k; /* detail level, then row of a tile */
	int tile_x, tile_y;
	unsigned char lowest, highest;

	steps[0] = 1;
	steps[1] = 2;
	steps[2] = 4;
	mask = HEAD(floor)->mask;
	size = HEAD(floor)->size;
	for (y = 0; y < size; y++) {
		for (x = 0; x < size; x++) {
			int next_row = ((y + 1) & mask) * size;

			HEAD(floor)->divide[0][y * size + x] =
				((abs(HEAD(floor)->heights[y * size + x] - HEAD(floor)->heights[next_row + ((x + 1) & mask)]) <=
				  abs(HEAD(floor)->heights[y * size + ((x + 1) & mask)] - HEAD(floor)->heights[next_row + x])) *
					 2 |
				 d3_IsFloorBlockUniform(floor, x, y, 1)) *
				0x40;
		}
	}
	for (k = 1; k < 3; k++) {
		int step = steps[k];

		size = HEAD(floor)->size / step;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				HEAD(floor)->divide[k][y * size + x] =
					((abs(HEAD(floor)->heights[(HEAD(floor)->size * y + x) * step] -
						  HEAD(floor)
							  ->heights[((y * step + step) & mask) * HEAD(floor)->size + ((x * step + step) & mask)]) <=
					  abs(HEAD(floor)->heights[HEAD(floor)->size * step * y + ((x * step + step) & mask)] -
						  HEAD(floor)->heights[((y * step + step) & mask) * HEAD(floor)->size + x * step])) *
						 2 |
					 d3_IsFloorBlockUniform(floor, x * step, y * step, step)) *
					0x40;
			}
		}
	}
	PrepareFloorWater((void*) floor);
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			highest = 0;
			tile_x = x * HEAD(floor)->span;
			lowest = 0xff;
			tile_y = y * HEAD(floor)->span;
			for (k = 0; k <= HEAD(floor)->span; k++) {
				for (i = 0; i <= HEAD(floor)->span; i++) {
					int at = ((tile_x + i) & mask) + ((tile_y + k) & mask) * HEAD(floor)->size;

					highest = max(highest, HEAD(floor)->heights[at]);
					lowest = min(lowest, HEAD(floor)->heights[at]);
					if (HEAD(floor)->water) {
						int water_at = ((tile_x + i) & mask) + ((tile_y + k) & mask) * HEAD(floor)->size;

						if (HEAD(floor)->water[water_at] > 0) {
							highest = max(highest, HEAD(floor)->water[water_at]);
							lowest = min(lowest, HEAD(floor)->water[water_at]);
						}
					}
				}
			}
			BOUNDS(floor)[y][x].highest = highest;
			BOUNDS(floor)[y][x].lowest = lowest;
			BOUNDS(floor)[y][x].previous_step = 0xff;
		}
	}
#if !defined(REBREW_GOLD)
	((D3_FLOOR_TL*) floor)->textureJitter = 0.05f;
	((D3_FLOOR_TL*) floor)->textureStep = 0.25f;
	d3_BuildTerrainTileMeshes((D3_FLOOR_TL*) floor);
	d3_RebuildFloorMeshes((char*) floor);
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
#else
	/* Native 44163e..441648 returns after marking the Gold floor dirty. */
	((D3_FLOOR_GOLD*) floor)->renderFlags.u8 |= 1;
#endif
}

/* Copies size bytes from src to dst. */
__inline static void copy0(void* dst, void* src, int count)
{
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (src);
		int copy_len_ = (int) (count);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: bytewise up to a 4-byte destination boundary, then dwords,
	 * then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves those it
	 * sees used. Asm because the original likely used an inline asm copy macro,
	 * and no MSVC 6 memcpy spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, count       ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
#endif
}

/* Sets size bytes at dst to value. */
__inline static void fill_bytes(void* dst, int value, int count)
{
	int fill;

	fill = value;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = (char) fill;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov eax, fill        ; eax = fill value
		mov ebx, count       ; ebx = byte count
		mov ah, al           ; replicate the fill byte into ah
		shl eax, 0x10        ; move the two fill bytes to the high word
		mov ecx, eax         ; copy them
		shr ecx, 0x10        ; back down to the low word
		add eax, ecx         ; eax = fill byte in all four bytes
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L3         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L3:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

#if !defined(REBREW_GOLD)
/* Sets size bytes at dst to 0. */
__inline static void fill0_d3_BuildTerrainTileMeshes(void* dst, int count)
{
	int n;

	n = count;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

#pragma optimize("y", off)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
/* Builds the vertex and index lists of each texture for the 8 by 8 cells. A square with one texture goes to the
 * unique list of that texture, a square with several to the blend list of each. The texture set that draws the fewest
 * blended squares twice is searched first. */
/* ADDRESS: GOLDTL 0x0043c640 */
/* ADDRESS: GOLDDETL 0x00435210 */
void d3_BuildTerrainTileMeshes(D3_FLOOR_TL* floor)
{
	unsigned char* squares;
	unsigned char* overdraw;
	unsigned char* best_overdraw;
	int* vertex_map;
	D3_FLOOR_MESH* mesh;
	int* attributes;
	int x, y, i, texture;
	int mask, best_mask, best_score, score, bits;
	int unique_squares, blend_squares;
	int top_left, top_right, bottom_left, bottom_right;
	float u, v, u_jitter, v_jitter;

	for (y = 0; y < floor->heightGridSide - 1; y++) {
		for (x = 0; x < floor->heightGridSide - 1; x++) {
			if (floor->textureMap.up[y * floor->heightGridSide + x] !=
				floor->textureMap.up[(y + 1) * floor->heightGridSide + x + 1]) {
				floor->subdivision[y * floor->heightGridSide + x] |= 0x80;
			}
			else if (
				floor->textureMap.up[y * floor->heightGridSide + x + 1] !=
				floor->textureMap.up[(y + 1) * floor->heightGridSide + x]
			) {
				floor->subdivision[y * floor->heightGridSide + x] &= 0x7f;
			}
		}
	}
	squares = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:MaterialSubMap");
	overdraw = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:OverDrawSubMap");
	best_overdraw = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:BestOverDrawSubMap");
	vertex_map = m_alloc((floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int), "d3fl:VertexSubMap");
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			best_mask = -1;
			best_score = NO_SCORE;
			for (mask = 1; mask < 0x100 && best_score > 0; mask++) {
				int row, col;

				for (bits = mask, i = 0; bits > 0; bits >>= 1, i++) {
					if ((bits & 1) == 1 && floor->textureHandles[i] == 0) {
						break;
					}
				}
				if (bits == 0) {
					fill0_d3_BuildTerrainTileMeshes(overdraw, floor->floorCellSpan * floor->floorCellSpan);
					for (row = y * floor->floorCellSpan;
						 row < MIN(floor->heightGridSide - 1, (y + 1) * floor->floorCellSpan);
						 row++) {
						for (col = x * floor->floorCellSpan;
							 col < MIN(floor->heightGridSide - 1, (x + 1) * floor->floorCellSpan);
							 col++) {
							for (bits = mask, i = 0; i < 8; bits >>= 1, i++) {
								if ((floor->textureMap.up[row * floor->heightGridSide + col] == i ||
									 floor->textureMap.up[row * floor->heightGridSide + col + 1] == i ||
									 floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == i ||
									 floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == i) &&
									!(floor->textureMap.up[row * floor->heightGridSide + col] == i &&
									  floor->textureMap.up[row * floor->heightGridSide + col + 1] == i &&
									  floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == i &&
									  floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == i)) {
									overdraw
										[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
										 x * floor->floorCellSpan] |= 0x10;
									if ((bits & 1) == 1) {
										overdraw
											[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
											 x * floor->floorCellSpan]++;
									}
								}
							}
						}
					}
					score = 0;
					for (row = 0; row < floor->floorCellSpan && score < NO_SCORE; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if ((overdraw[row * floor->floorCellSpan + col] & 0x10) == 0x10) {
								if ((overdraw[row * floor->floorCellSpan + col] & 0xf) == 0) {
									score = NO_SCORE;
									break;
								}
								score += (overdraw[row * floor->floorCellSpan + col] & 0xf) - 1;
							}
						}
					}
					if (score < best_score) {
						best_score = score;
						best_mask = mask;
						copy0(best_overdraw, overdraw, floor->floorCellSpan * floor->floorCellSpan);
					}
				}
			}
			for (i = 0; i < 8; i++) {
				floor->cells[y][x].meshes[i].state = 2;
			}
			if (best_score < NO_SCORE) {
				for (bits = best_mask, i = 0; bits > 0; bits >>= 1, i++) {
					floor->cells[y][x].meshes[i].state = (bits & 1) == 1 ? 1 : 2;
				}
			}
			for (texture = 0; texture < 8; texture++) {
				int row, col;

				mesh = &floor->cells[y][x].meshes[texture];
				blend_squares = 0;
				unique_squares = 0;
				mesh->blendVertexCount = 0;
				mesh->uniqueVertexCount = 0;
				mesh->blendFaceCount = 0;
				mesh->uniqueFaceCount = 0;
				if (mesh->uniqueVertices != 0) {
					m_FreeTracked(mesh->uniqueVertices);
					mesh->uniqueVertices = 0;
				}
				if (mesh->blendVertices != 0) {
					m_FreeTracked(mesh->blendVertices);
					mesh->blendVertices = 0;
				}
				if (mesh->blendVertices != 0) {
					m_FreeTracked(mesh->blendVertices);
					mesh->blendVertices = 0;
				}
				if (mesh->uniqueIndices != 0) {
					m_FreeTracked(mesh->uniqueIndices);
					mesh->uniqueIndices = 0;
				}
				if (mesh->blendIndices != 0) {
					m_FreeTracked(mesh->blendIndices);
					mesh->blendIndices = 0;
				}
				if (mesh->blendAttributes != 0) {
					m_FreeTracked(mesh->blendAttributes);
					mesh->blendAttributes = 0;
				}
				fill0_d3_BuildTerrainTileMeshes(squares, floor->floorCellSpan * floor->floorCellSpan);
				for (row = y * floor->floorCellSpan;
					 row < MIN(floor->heightGridSide - 1, (y + 1) * floor->floorCellSpan);
					 row++) {
					for (col = x * floor->floorCellSpan;
						 col < MIN(floor->heightGridSide - 1, (x + 1) * floor->floorCellSpan);
						 col++) {
						if (floor->textureMap.up[row * floor->heightGridSide + col] == texture &&
							floor->textureMap.up[row * floor->heightGridSide + col + 1] == texture &&
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == texture &&
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == texture) {
							squares
								[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
								 x * floor->floorCellSpan] = 1;
							unique_squares++;
						}
						else if (
							floor->textureMap.up[row * floor->heightGridSide + col] == texture ||
							floor->textureMap.up[row * floor->heightGridSide + col + 1] == texture ||
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == texture ||
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == texture
						) {
							squares
								[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
								 x * floor->floorCellSpan] = 2;
							blend_squares++;
						}
					}
				}
				if (unique_squares > 0) {
					int vertices, count, rows, cols;
					unsigned short* indices;

					vertices = unique_squares * 4;
					fill_bytes(vertex_map, -1, (floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int));
					for (row = 0; row < floor->floorCellSpan; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if (squares[row * floor->floorCellSpan + col] == 1) {
								if (col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[row * floor->floorCellSpan + col + 1] == 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 1) {
									vertices -= 3;
								}
								else if (
									col < floor->floorCellSpan - 1 && squares[row * floor->floorCellSpan + col + 1] == 1
								) { /* native keeps both branches; NOLINT(bugprone-branch-clone) */
									vertices -= 2;
								}
								else if (
									row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 1
								) {
									vertices -= 2;
								}
								else if (
									col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col + 1] == 1
								) {
									vertices -= 1;
								}
							}
						}
					}
					mesh->uniqueVertexCount = vertices;
					mesh->uniqueVertices = m_alloc(vertices * sizeof(int), "d3fl:UniqueVertexIndices");
					mesh->uniqueFaceCount = unique_squares * 2;
					mesh->uniqueIndices =
						m_alloc(mesh->uniqueFaceCount * 3 * sizeof(unsigned short), "d3fl:UniqueIndices");
					indices = mesh->uniqueIndices;
					if (x == 7) {
						cols = floor->floorCellSpan - 4;
					}
					else {
						cols = floor->floorCellSpan;
					}
					if (y == 7) {
						rows = floor->floorCellSpan - 4;
					}
					else {
						rows = floor->floorCellSpan;
					}
					count = 0;
					mesh->uniqueFaceCount = 0;
					for (row = 0; row < rows; row++) {
						for (col = 0; col < cols; col++) {
							if (squares[row * floor->floorCellSpan + col] == 1) {
								top_left = row * (floor->floorCellSpan + 1) + col;
								top_right = row * (floor->floorCellSpan + 1) + col + 1;
								bottom_left = (row + 1) * (floor->floorCellSpan + 1) + col;
								bottom_right = (row + 1) * (floor->floorCellSpan + 1) + col + 1;

								if (vertex_map[top_left] == -1) {
									mesh->uniqueVertices[count] = POINT(row, col) + 0xff000000;
									vertex_map[top_left] = count;
									count++;
									SET_TEXTURE_COORDS(row, col, col == 0, row == 0);
								}
								if (vertex_map[top_right] == -1) {
									mesh->uniqueVertices[count] = POINT(row, col + 1) + 0xff000000;
									vertex_map[top_right] = count;
									count++;
									SET_TEXTURE_COORDS(row, col + 1, col == floor->floorCellSpan - 1, row == 0);
								}
								if (vertex_map[bottom_left] == -1) {
									mesh->uniqueVertices[count] = POINT(row + 1, col) + 0xff000000;
									vertex_map[bottom_left] = count;
									count++;
									SET_TEXTURE_COORDS(row + 1, col, col == 0, row == floor->floorCellSpan - 1);
								}
								if (vertex_map[bottom_right] == -1) {
									mesh->uniqueVertices[count] = POINT(row + 1, col + 1) + 0xff000000;
									vertex_map[bottom_right] = count;
									count++;
									SET_TEXTURE_COORDS(
										row + 1,
										col + 1,
										col == floor->floorCellSpan - 1,
										row == floor->floorCellSpan - 1
									);
								}
								if (floor->subdivision[POINT(row, col)] & 0x80) {
									indices[0] = vertex_map[top_left];
									indices[1] = vertex_map[top_right];
									indices[2] = vertex_map[bottom_left];
									indices[3] = vertex_map[bottom_left];
									indices[4] = vertex_map[top_right];
									indices[5] = vertex_map[bottom_right];
									indices += 6;
								}
								else {
									indices[0] = vertex_map[bottom_left];
									indices[1] = vertex_map[top_left];
									indices[2] = vertex_map[bottom_right];
									indices[3] = vertex_map[bottom_right];
									indices[4] = vertex_map[top_left];
									indices[5] = vertex_map[top_right];
									indices += 6;
								}
								mesh->uniqueFaceCount += 2;
							}
						}
					}
					mesh->uniqueVertexCount = count;
				}
				if (blend_squares > 0) {
					int vertices, count, rows, cols;
					unsigned short* indices;

					vertices = blend_squares * 4;
					mesh->blended = 0;
					fill_bytes(vertex_map, -1, (floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int));
					for (row = 0; row < floor->floorCellSpan; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if (squares[row * floor->floorCellSpan + col] == 2) {
								if (col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[row * floor->floorCellSpan + col + 1] == 2 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 2) {
									vertices -= 3;
								}
								else if (
									col < floor->floorCellSpan - 1 && squares[row * floor->floorCellSpan + col + 1] == 2
								) { /* native keeps both branches; NOLINT(bugprone-branch-clone) */
									vertices -= 2;
								}
								else if (
									row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 2
								) {
									vertices -= 2;
								}
								else if (
									col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col + 1] == 2
								) {
									vertices -= 1;
								}
							}
						}
					}
					mesh->blendVertexCount = vertices;
					mesh->blendVertices = m_alloc(vertices * sizeof(int), "d3fl:BlendVertexIndices");
					mesh->blendFaceCount = blend_squares * 2;
					mesh->blendIndices =
						m_alloc(mesh->blendFaceCount * 3 * sizeof(unsigned short), "d3fl:BlendIndices");
					indices = mesh->blendIndices;
					mesh->blendAttributes = m_alloc(mesh->blendFaceCount * sizeof(int), "d3fl:BlendAttributes");
					attributes = mesh->blendAttributes;
					cols = x == 7 ? floor->floorCellSpan - 4 : floor->floorCellSpan;
					rows = y == 7 ? floor->floorCellSpan - 4 : floor->floorCellSpan;
					count = 0;
					mesh->blendFaceCount = 0;
					for (row = 0; row < rows; row++) {
						for (col = 0; col < cols; col++) {
							if (squares[row * floor->floorCellSpan + col] == 2) {
								top_left = row * (floor->floorCellSpan + 1) + col;
								top_right = row * (floor->floorCellSpan + 1) + col + 1;
								bottom_left = (row + 1) * (floor->floorCellSpan + 1) + col;
								bottom_right = (row + 1) * (floor->floorCellSpan + 1) + col + 1;

								if (vertex_map[top_left] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row, col)] == texture ? 0xff000000 : 0) +
										POINT(row, col);
									vertex_map[top_left] = count;
									count++;
									SET_TEXTURE_COORDS2(row, col, col == 0, row == 0);
								}
								if (vertex_map[top_right] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row, col + 1)] == texture ? 0xff000000 : 0) +
										POINT(row, col + 1);
									vertex_map[top_right] = count;
									count++;
									SET_TEXTURE_COORDS2(row, col + 1, col == floor->floorCellSpan - 1, row == 0);
								}
								if (vertex_map[bottom_left] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row + 1, col)] == texture ? 0xff000000 : 0) +
										POINT(row + 1, col);
									vertex_map[bottom_left] = count;
									count++;
									SET_TEXTURE_COORDS2(row + 1, col, col == 0, row == floor->floorCellSpan - 1);
								}
								if (vertex_map[bottom_right] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row + 1, col + 1)] == texture ? 0xff000000 : 0) +
										POINT(row + 1, col + 1);
									vertex_map[bottom_right] = count;
									count++;
									SET_TEXTURE_COORDS2(
										row + 1,
										col + 1,
										col == floor->floorCellSpan - 1,
										row == floor->floorCellSpan - 1
									);
								}
								if (mesh->state == 1 && (best_overdraw[row * floor->floorCellSpan + col] & 0xf) > 1) {
									best_overdraw[row * floor->floorCellSpan + col]--;
									attributes[1] = attributes[0] = 1;
									mesh->blended = 1;
								}
								attributes += 2;
								if (floor->subdivision[POINT(row, col)] & 0x80) {
									indices[0] = vertex_map[top_left];
									indices[1] = vertex_map[top_right];
									indices[2] = vertex_map[bottom_left];
									indices[3] = vertex_map[bottom_left];
									indices[4] = vertex_map[top_right];
									indices[5] = vertex_map[bottom_right];
									indices += 6;
								}
								else {
									indices[0] = vertex_map[bottom_left];
									indices[1] = vertex_map[top_left];
									indices[2] = vertex_map[bottom_right];
									indices[3] = vertex_map[bottom_right];
									indices[4] = vertex_map[top_left];
									indices[5] = vertex_map[top_right];
									indices += 6;
								}
								mesh->blendFaceCount += 2;
							}
						}
					}
					if (mesh->blended == 0) {
						m_FreeTracked(mesh->blendAttributes);
						mesh->blendAttributes = 0;
					}
					mesh->blendVertexCount = count;
				}
			}
		}
	}
	m_FreeTracked(vertex_map);
	m_FreeTracked(overdraw);
	m_FreeTracked(best_overdraw);
	m_FreeTracked(squares);
}
#undef MIN
#pragma optimize("", on)

#endif
/* Sets size bytes at dst to 0. */
__inline static void fill0(void* dst, int count)
{
	void* d;
	int n;

	n = count;
	d = dst;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	__asm {
		mov edi, d         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
#endif
}

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define d3_Direct3DDevice8 (*(int*) &d3_Direct3DDevice8)
/* ADDRESS: GOLDTL 0x0043db70 */
/* ADDRESS: GOLDDETL 0x00436740 */
void PrepareFloorWater(D3_FLOOR_TL* floor)
{
	char name[64];
	char text[256];
	unsigned char used[256];
	D3_FLOOR_MATERIAL* materials;
	D3_FLOOR_CELL* cell;
	D3_FLOOR_WATER_ROW* strip;
	WATER_DRAW_RECORD* records;
	WATER_TEXTURE* texture;
	WATER_TEXTURE_STYLE style;
	unsigned char* water_mask;
	unsigned char* regions;
	unsigned char found;
	unsigned char open;
	unsigned char inside;
	unsigned char value;
	unsigned char start_value;
	unsigned char end_value;
	int old_count;
	int first;
	int row;
	int col;
	int x;
	int y;
	int i;
	int pos;
	int index;
	int start;
	int cell_col;
	int cell_row;
	unsigned char corners;
	int last_x;
	int last_y;
	int vertex_count;
	int face_count;
	int size;
	int draw_count;
	int region;
	unsigned int tag;
	int index_count;
	int first_index;
	int minimum;
	int maximum;
	int a;
	int b;
	int c;

	old_count = floor->waterRegionCount;
	floor->waterRegionCount = 0;
	if (floor->waterTextureSlot == 0xff) {
		for (i = 0; i < 8; i++) {
			strcpy(name, floor->textureNames + i * 0x40);
			strupr(name);
			if (strstr(name, "WASSER")) {
				floor->waterTextureSlot = i;
				break;
			}
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			floor->cells[y][x].waterCellEnabled = 0;
		}
	}
	if (floor->waterTextureSlot < 0xff) {
		found = 0;
		water_mask = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(water_mask)");
		for (y = 0; y < floor->heightGridSide - 4; y++) {
			for (x = 0; x < floor->heightGridSide - 4; x++) {
				pos = y * floor->heightGridSide + x;
				if (floor->textureMap.up[pos] == floor->waterTextureSlot) {
					found = 1;
					i = y / floor->floorCellSpan;
					cell_col = x / floor->floorCellSpan;
					cell = &floor->cells[i][cell_col];
					cell->waterCellEnabled = 1;
					if (y % floor->floorCellSpan == 0 && y > 0) {
						floor->cells[i - 1][cell_col].waterCellEnabled = 1;
					}
					if (x % floor->floorCellSpan == 0 && x > 0) {
						floor->cells[i][cell_col - 1].waterCellEnabled = 1;
					}
					if (x % floor->floorCellSpan == 0 && x > 0 && y % floor->floorCellSpan == 0 && y > 0) {
						floor->cells[i - 1][cell_col - 1].waterCellEnabled = 1;
					}
					water_mask[pos] = 0xff;
					index = y * floor->heightGridSide + ((x - 1) & floor->gridWrapMask);
					water_mask[index] = 0xff;
					water_mask[((x + 1) & floor->gridWrapMask) + y * floor->heightGridSide] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide + ((x - 1) & floor->gridWrapMask)] =
							0xff;
					(water_mask + ((y - 1) & floor->gridWrapMask) * floor->heightGridSide)[x] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide + ((x + 1) & floor->gridWrapMask)] =
							0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide + ((x - 1) & floor->gridWrapMask)] =
							0xff;
					(water_mask + ((y + 1) & floor->gridWrapMask) * floor->heightGridSide)[x] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide + ((x + 1) & floor->gridWrapMask)] =
							0xff;
				}
			}
		}
		if (found) {
			if (floor->waterHeightMap.up) {
				for (index = 0; index < floor->heightGridSide * floor->heightGridSide; index++) {
					floor->waterHeightMap.up[index] &= water_mask[index];
					if (water_mask[index] == 0xff && floor->waterHeightMap.up[index] == 0) {
						floor->waterHeightMap.up[index] = 0xff;
					}
				}
			}
			else {
				floor->waterHeightMap.vp =
					m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(height)");
				copy0(floor->waterHeightMap.vp, water_mask, floor->heightGridSide * floor->heightGridSide);
			}
			for (row = 0; row < floor->heightGridSide; row++) {
				open = 0;
				for (col = 0; col < floor->heightGridSide; col++) {
					index = row * floor->heightGridSide + col;
					if (floor->waterHeightMap.up[index] == 0xff && !open) {
						open = 1;
						start = col;
						if (col > 0 && floor->waterHeightMap.up[index - 1] > 0) {
							start_value = MAX(1, floor->waterHeightMap.up[index - 1]);
						}
						else {
							start_value = MAX(1, floor->heightMap.up[index] - 2);
						}
					}
					else if (floor->waterHeightMap.up[index] != 0xff && open) {
						open = 0;
						if (floor->waterHeightMap.up[index] > 0) {
							end_value = MAX(1, floor->waterHeightMap.up[index]);
						}
						else {
							end_value = MAX(1, floor->heightMap.up[index - 1] - 2);
						}
						d3_InterpolateByteSpan(
							floor->waterHeightMap.up + row * floor->heightGridSide,
							start,
							col - 1,
							start_value,
							end_value
						);
					}
				}
				if (open) {
					end_value = MAX(1, floor->heightMap.up[(row + 1) * floor->heightGridSide - 1] - 2);
					d3_InterpolateByteSpan(
						floor->waterHeightMap.up + row * floor->heightGridSide,
						start,
						floor->heightGridSide - 1,
						start_value,
						end_value
					);
				}
			}
			for (row = 0; row < floor->heightGridSide; row++) {
				for (col = 0; col < floor->heightGridSide; col++) {
					corners = floor->textureMap.up[row * floor->heightGridSide + col] == floor->waterTextureSlot;
					corners = (corners << 1) |
							  (floor->textureMap.up[((row + 1) & floor->gridWrapMask) * floor->heightGridSide + col] ==
							   floor->waterTextureSlot);
					corners = (corners << 1) |
							  (floor->textureMap.up[row * floor->heightGridSide + ((col + 1) & floor->gridWrapMask)] ==
							   floor->waterTextureSlot);
					corners = (corners << 1) | (floor->textureMap
													.up[((row + 1) & floor->gridWrapMask) * floor->heightGridSide +
														((col + 1) & floor->gridWrapMask)] == floor->waterTextureSlot);
					switch (corners) {
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						floor->subdivision[row * floor->heightGridSide + col] &= 0x7f;
						break;
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						floor->subdivision[row * floor->heightGridSide + col] |= 0x80;
						break;
					}
				}
			}
			regions = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(CalcRegions)");
			fill_bytes(regions, 0xff, floor->heightGridSide * floor->heightGridSide);
			for (y = 0; y < floor->heightGridSide - 1; y++) {
				for (x = 0; x < floor->heightGridSide - 1; x++) {
					if (regions[y * floor->heightGridSide + x] == 0xff &&
						floor->waterHeightMap.up[y * floor->heightGridSide + x] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide + x] > 0 &&
						floor->waterHeightMap.up[y * floor->heightGridSide + x + 1] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide + x + 1] > 0) {
						pos = y * floor->heightGridSide + x;
						regions[pos] = 0xfe;
					}
				}
			}
			for (y = 0; y < floor->heightGridSide - 1; y++) {
				for (x = 0; x < floor->heightGridSide - 1; x++) {
					if (regions[y * floor->heightGridSide + x] == 0xfe) {
						d3_FillWaterRegion(regions, floor->heightGridSide, x, y, 0xfe, floor->waterRegionCount++);
					}
				}
			}
			if (floor->waterRegionCount != old_count) {
				materials = m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(Regions)");
				if (old_count > floor->waterRegionCount) {
					copy0(materials, (void*) floor->waterRegions, floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL));
				}
				else {
					first = 0;
					if (old_count > 0) {
						copy0(materials, (void*) floor->waterRegions, old_count * sizeof(D3_FLOOR_MATERIAL));
						first = old_count;
					}
					texture = (WATER_TEXTURE*) d3_FindTextureByName("EF_WASS_06A_2T_W_AN0");
					if (!texture) {
						style.value = 0;
						style.alpha = 0xac;
						texture = (WATER_TEXTURE*) d3_LoadOrReuseTexture("EF_WASS_06A_2T_W_AN0", style.value, 0, 0);
						if (texture) {
							d3_LoadTextureSurface(texture);
						}
					}
					for (row = first; row < floor->waterRegionCount; row++) {
						materials[row].active_texture = (int) texture;
						materials[row].base_texture = (char*) texture;
						if (texture) {
							*(int*) &materials[row].brightness_base = *(int*) &texture->style;
							if (first < floor->waterRegionCount - 1) {
								d3_AddRefTexture(texture, 1);
							}
						}
						else {
							*(int*) &materials[row].brightness_base = 0;
						}
						materials[row].brightness_scale = 63.0f;
						materials[row].wave_phase_rate[0] = 0.023f;
						materials[row].wave_phase_rate[1] = 0.02f;
						materials[row].wave_phase_rate[2] = 0.027f;
						materials[row].wave_phase_rate[3] = 0.03f;
						materials[row].wave_amplitude[0] = 1.0f;
						materials[row].wave_amplitude[1] = 1.0f;
						materials[row].wave_amplitude[2] = 1.0f;
						materials[row].wave_amplitude[3] = 31.0f;
						materials[row].u_scroll_rate = 0.0f;
						materials[row].v_scroll_rate = 0.0f;
						materials[row].last_update_time = gm_GameTicks;
						materials[row].v_scroll = 0.0f;
						materials[row].u_scroll = 0.0f;
						materials[row].wave_phase[0] = 0.0f;
						materials[row].wave_phase[1] = 0.0f;
						materials[row].wave_phase[2] = 0.0f;
						materials[row].wave_phase[3] = 0.0f;
					}
				}
				if (floor->waterRegions) {
					m_FreeTracked((void*) floor->waterRegions);
					floor->waterRegions = 0;
				}
				floor->waterRegions = (int) materials;
			}
			for (row = 0; row < 8; row++) {
				for (col = 0; col < 8; col++) {
					if (floor->cells[row][col].waterCellEnabled) {
						unsigned short* indices;

						cell = &floor->cells[row][col];
						if (!cell->waterSpanMap) {
							cell->waterSpanMap = m_alloc(
								floor->floorCellSpan * floor->floorCellSpan / 2 * sizeof(D3_FLOOR_WATER_ROW),
								str_d3_fl_Water_strips
							);
						}
						strip = cell->waterSpanMap;
						vertex_count = 0;
						face_count = 0;
						last_y = row == 7 ? floor->heightGridSide - 4 : (row + 1) * floor->floorCellSpan;
						for (y = row * floor->floorCellSpan; y <= last_y; y++) {
							inside = 0;
							last_x = col == 7 ? floor->heightGridSide - 4 : (col + 1) * floor->floorCellSpan;
							for (x = col * floor->floorCellSpan; x <= last_x; x++) {
								index = (y & floor->gridWrapMask) * floor->heightGridSide + (x & floor->gridWrapMask);
								if (!inside) {
									if (floor->waterHeightMap.up[index] > 0 &&
										((y < (row + 1) * floor->floorCellSpan &&
										  x < (col + 1) * floor->floorCellSpan && regions[index] < 0xff) ||
										 (y > row * floor->floorCellSpan &&
										  regions[index - floor->heightGridSide] < 0xff) ||
										 (x > col * floor->floorCellSpan && regions[index - 1] < 0xff))) {
										inside = 1;
										strip->row = y;
										strip->first = x;
										strip->f00 = vertex_count;
										strip->material = 0xff;
									}
								}
								else if (floor->waterHeightMap.up[index] == 0) {
									inside = 0;
									strip->last = x - 1;
									if (strip->first < strip->last) {
										vertex_count += strip->last - strip->first + 1;
										strip++;
									}
								}
								if (y < (row + 1) * floor->floorCellSpan && x < (col + 1) * floor->floorCellSpan &&
									regions[index] < 0xff) {
									face_count += 2;
								}
							}
							if (inside) {
								strip->last = (col + 1) * floor->floorCellSpan;
								if (strip->first < strip->last) {
									vertex_count += strip->last - strip->first + 1;
									strip++;
								}
							}
						}
						strip->row = -1;
						if (cell->vertexBuffer && cell->waterVertexCount != vertex_count) {
							d3_LastReleaseRefCount = cell->vertexBuffer->vtbl->Release(cell->vertexBuffer);
							cell->vertexBuffer = 0;
						}
						cell->waterVertexCount = vertex_count;
						if (cell->indexBuffer && cell->waterFaceCount != face_count) {
							d3_LastReleaseRefCount = cell->indexBuffer->vtbl->Release(cell->indexBuffer);
							cell->indexBuffer = 0;
						}
						cell->waterFaceCount = face_count;
						if (!cell->indexBuffer) {
							WATER_DEVICE->vtbl->CreateIndexBuffer(
								WATER_DEVICE,
								face_count * 3 * sizeof(short),
								8,
								0x65,
								1,
								&cell->indexBuffer
							);
						}
						fill0(used, sizeof(used));
						draw_count = 0;
						for (y = row * floor->floorCellSpan; y < (row + 1) * floor->floorCellSpan; y++) {
							for (x = col * floor->floorCellSpan; x < (col + 1) * floor->floorCellSpan; x++) {
								index = (y & floor->gridWrapMask) * floor->heightGridSide + (x & floor->gridWrapMask);
								tag = regions[index];
								if (!used[tag]) {
									used[tag] = 1;
									if (tag < 0xff) {
										draw_count++;
									}
								}
							}
						}
						if (cell->waterDrawRecords && cell->waterDrawRecordCount != draw_count) {
							m_FreeTracked(cell->waterDrawRecords);
							cell->waterDrawRecords = 0;
						}
						cell->waterDrawRecordCount = draw_count;
						if (!cell->waterDrawRecords) {
							cell->waterDrawRecords =
								m_alloc(draw_count * sizeof(WATER_DRAW_RECORD), str_d3fl_TileRegions);
						}
						index_count = 0;
						cell->indexBuffer->vtbl->Lock(cell->indexBuffer, 0, 0, &indices, 0);
						i = 0;
						for (region = 0; region < 0xff; region++) {
							if (used[region]) {
								first_index = index_count;
								minimum = 0x40000000;
								maximum = 0;
								for (y = row * floor->floorCellSpan; y < (row + 1) * floor->floorCellSpan; y++) {
									for (x = col * floor->floorCellSpan; x < (col + 1) * floor->floorCellSpan; x++) {
										index = (y & floor->gridWrapMask) * floor->heightGridSide +
												(x & floor->gridWrapMask);
										if (regions[index] == region) {
											a = d3_MapWaterRangeIndex((char*) cell, x, y, regions[index]);
											b = d3_MapWaterRangeIndex((char*) cell, x + 1, y + 1, regions[index]);
											c = d3_MapWaterRangeIndex((char*) cell, x, y + 1, regions[index]);
											minimum = MIN(a, MIN(b, MIN(c, minimum)));
											maximum = MAX(a, MAX(b, MAX(c, maximum)));
											indices[0] = a;
											indices[1] = b;
											indices[2] = c;
											a = d3_MapWaterRangeIndex((char*) cell, x, y, regions[index]);
											b = d3_MapWaterRangeIndex((char*) cell, x + 1, y, regions[index]);
											c = d3_MapWaterRangeIndex((char*) cell, x + 1, y + 1, regions[index]);
											minimum = MIN(a, MIN(b, MIN(c, minimum)));
											maximum = MAX(a, MAX(b, MAX(c, maximum)));
											indices[3] = a;
											indices[4] = b;
											indices[5] = c;
											indices += 6;
											index_count += 6;
										}
									}
								}
								cell->waterDrawRecords[i].first_index = first_index;
								cell->waterDrawRecords[i].face_count = (index_count - first_index) / 3;
								cell->waterDrawRecords[i].first_vertex = minimum;
								cell->waterDrawRecords[i].vertex_count = maximum - minimum + 1;
								cell->waterDrawRecords[i].material = (D3_FLOOR_MATERIAL*) floor->waterRegions + region;
								i++;
							}
						}
						cell->indexBuffer->vtbl->Unlock(cell->indexBuffer);
						size = floor->floorCellSpan * floor->floorCellSpan / 2;
						strip = cell->waterSpanMap;
						i = 0;
						while (strip->row != -1) {
							if (strip->material == 0xff) {
								sprintf(
									text,
									"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
									strip->row,
									strip->first,
									strip->last,
									strip->f00,
									floor->heightGridSide
								);
								memmove(strip, strip + 1, (size - (i + 1)) * sizeof(D3_FLOOR_WATER_ROW));
								size--;
							}
							else {
								strip++;
								i++;
							}
						}
					}
				}
			}
			m_FreeTracked(regions);
		}
		else {
			floor->waterTextureSlot = 0xff;
		}
		m_FreeTracked(water_mask);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			cell = &floor->cells[row][col];
			if (!cell->waterCellEnabled) {
				if (cell->waterSpanMap) {
					m_FreeTracked(cell->waterSpanMap);
					cell->waterSpanMap = 0;
				}
				if (cell->waterDrawRecords) {
					m_FreeTracked(cell->waterDrawRecords);
					cell->waterDrawRecords = 0;
				}
				if (cell->indexBuffer) {
					d3_LastReleaseRefCount = cell->indexBuffer->vtbl->Release(cell->indexBuffer);
					cell->indexBuffer = 0;
				}
				if (cell->vertexBuffer) {
					d3_LastReleaseRefCount = cell->vertexBuffer->vtbl->Release(cell->vertexBuffer);
					cell->vertexBuffer = 0;
				}
			}
		}
	}
	if (floor->waterTextureSlot == 0xff) {
		if (floor->waterRegions) {
			for (i = 0; i < floor->waterRegionCount; i++) {
				d3_ReleaseTexture((int) ((D3_FLOOR_MATERIAL*) floor->waterRegions)[i].base_texture);
			}
			m_FreeTracked((void*) floor->waterRegions);
			floor->waterRegions = 0;
		}
		floor->waterRegionCount = 0;
		if (floor->waterHeightMap.vp) {
			m_FreeTracked(floor->waterHeightMap.vp);
			floor->waterHeightMap.vp = 0;
		}
	}
	floor->renderFlags |= 1;
}
#undef d3_Direct3DDevice8
#undef MIN
#undef MAX
#pragma optimize("", on)

#endif
/* ADDRESS: GOLDTL 0x0043ed30 */
/* ADDRESS: GOLDDETL 0x00437900 */
/* ADDRESS: GOLD 0x00441660 */
/* ADDRESS: GOLDDE 0x00441660 */
char d3_CollectFloorLightCallback(char* node, LightIter* it)
{
	float pt[4];
	float val;
	float light_radius;
	float t;
	float scale;
	int centerX;
	int centerY;
	int r;
	int r2;
	int w;
	int offset;
	int y1;
	int x0;
	int x1;
	int x;
	int y;
	Scene* sc;

	if (*(int*) (node + 0x218) == 7) {
		/* Gold native 441676 tests byte +0x211, bit 0x10. */
		if ((*(unsigned char*) (node + D3_FLOOR_LIGHT_FLAG_OFFSET) & D3_FLOOR_LIGHT_FLAG_MASK) != 0 && it->item == 0) {
			it->item = node;
		}
		return 1;
	}
	if (!(*(float*) (node + 0x94) > 0.0)) {
		return 1;
	}
	if (!(*(float*) (node + 0x90) > 0.0)) {
		return 1;
	}
	sc = (Scene*) it->obj;
	light_radius = *(float*) (node + 0x90);
	d3_TransformPoint(node, (float*) (node + 0x4c), pt);
	if (!(unsigned char)
			d3_GetFloorHeight(&sc->width, pt, 0, (unsigned int*) &centerX, (unsigned int*) &centerY, &val)) {
		return 1;
	}
	t = light_radius * light_radius - (pt[1] - val) * (pt[1] - val);
	if (!(t > 0.0)) {
		return 1;
	}
	scale = sqrt(t) / (D3_FLOOR_LIGHT_SCALE + sc->f60);
	w = sc->width;
	offset = w * centerY + centerX;
	if (scale > 1.0) {
		r = scale;
		r2 = (scale * scale + 0.5f);
		y1 = (w - 1 < centerY + r) ? w - 1 : centerY + r;
		y = (centerY - r < 0) ? 0 : centerY - r;
		if (y <= y1) {
			do {
				x1 = (sc->width - 1 < centerX + r) ? sc->width - 1 : centerX + r;
				x0 = (centerX - r < 0) ? 0 : centerX - r;
				for (x = x0; x <= x1; x++) {
					if ((x - centerX) * (x - centerX) + (y - centerY) * (y - centerY) < r2) {
						sc->data[y * sc->width + x] |= 0x80;
					}
				}
				y++;
			} while (y <= y1);
			return 1;
		}
	}
	else {
		sc->data[offset] |= 0x80;
	}
	return 1;
}

/* Sets size bytes at dst to 0. */
__inline static void fill0_d3_UpdateFloorLighting(void* dst, int count)
{
#ifdef NOASM
	{
		char* fill_dst_ = dst;
		int fill_len_ = count;

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: bytewise up to a 4-byte boundary, then dwords, then the tail.
	 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
	 * used. Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov ebx, count       ; ebx = byte count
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
#endif
}

/* Stores a float as an integer, rounded by the current FPU mode (to nearest). The same three instructions as
 * d3_FloatToInt, with the arguments in the other order: native takes the address of the result before it computes a
 * value that needs a call. Clobbers edx. */
__inline static void round_to_int(float value, int* out)
{
#ifdef NOASM
	double base = floor(value);
	double fraction = value - base;

	*out = (int) base;
	if (fraction > 0.5 || (fraction == 0.5 && (*out & 1))) {
		++*out;
	}
#else
	__asm {
		fld value               ; st0 = value
		mov edx, out            ; edx = destination
		fistp dword ptr [edx]   ; store rounded, pop
	}
#endif
}

#if defined(REBREW_GOLD)

/* Rebuilds the light mask from the slopes of the height map, then the triangle direction of every cell at three
 * levels of detail. */
/* ADDRESS: GOLD 0x00441860 */
/* ADDRESS: GOLDDE 0x00441860 */
void d3_UpdateFloorLighting(D3_FLOOR_GOLD* self)
{
	D3C_87_LIGHT_SEARCH search;
	/* The rounded light value, later the level of detail. Inferred: native keeps both in one stack slot. */
	unsigned int value;
	/* Side of the height grid, then of each level. Inferred: native keeps both in one stack slot. */
	int size;

	if ((self->renderFlags.c & 2) != 0 || self->lightMask.vp == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) self);
	size = self->heightGridSide.s32;
	fill0_d3_UpdateFloorLighting(self->lightMask.vp, size * size);
	search.floor = self;
	search.light = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, &search);
	if (search.light != 0) {
		unsigned char *heights, *mask;
		float normal[4];
		float direction[4];
		float strength, slope_x_scale, slope_y_scale, up, dx, dy, scale, dot;
		int x, y, wrap;

		strength = *(float*) (search.light + 0x94) * 0.5f;
		self->lightRed = *(float*) (search.light + 0x5c) * 0.003921569f;
		self->lightGreen = *(float*) (search.light + 0x60) * 0.003921569f;
		self->lightBlue = *(float*) (search.light + 0x64) * 0.003921569f;
		d3_TransformDirection(search.light, d3_UnitAxisVectors, direction);
		wrap = size - 1;
		heights = self->heightMap.up;
		slope_x_scale = self->negativeCellStep;
		slope_x_scale *= self->heightUnitScale.f32;
		slope_x_scale += slope_x_scale;
		mask = self->lightMask.up;
		up = self->negativeCellStep;
		up *= self->horizontalCellSize.f32;
		up *= -4.0f;
		slope_y_scale = self->heightUnitScale.f32;
		slope_y_scale *= self->horizontalCellSize.f32;
		slope_y_scale += slope_y_scale;
		for (y = 0; y < size; y++) {
			for (x = 0; x < size; x++) {
				dx = (heights[y * size + ((x + 1) & wrap)] - heights[y * size + ((x - 1) & wrap)]) * slope_x_scale;
				dy = (heights[((y + 1) & wrap) * size + x] - heights[((y - 1) & wrap) * size + x]) * slope_y_scale;
				scale = 1.0f / (float) sqrt(dx * dx + dy * dy + up * up);
				normal[0] = dx * scale;
				normal[1] = up * scale;
				normal[2] = dy * scale;
				dot = direction[0] * normal[0] + direction[1] * normal[1] + direction[2] * normal[2];
				if (dot < 0.0f) {
					round_to_int(strength * d3_FloorLightFalloffTable[(int) (dot * -1023.0)], (int*) &value);
					mask[y * size + x] |= value > 0x7f ? 0x7f : value;
				}
			}
		}
	}
	else {
		self->lightRed = 255.0f;
		self->lightGreen = 255.0f;
		self->lightBlue = 255.0f;
	}
	{
		int steps[3];
		int x, y, step;
		unsigned char *output, *cell;

		value = 0;
		steps[0] = 1;
		steps[1] = 2;
		steps[2] = 4;
		for (; value < 3; value++) {
			step = steps[value];
			size = self->heightGridSide.s32 / step;
			output = ((unsigned char**) &self->fullResolutionSubdivision)[value];
			for (y = 0; y < size - 1; y++) {
				for (x = 0, cell = output + y * size; x < size - 1; x++, cell++) {
					int corner = (self->heightGridSide.s32 * y + x) * step;
					unsigned char c0 = self->lightMask.up[corner] >> 7;
					unsigned char c1 = self->lightMask.up[corner + step] >> 7;
					unsigned char c2 = self->lightMask.up[corner + self->heightGridSide.s32 * step] >> 7;
					unsigned char c3 = self->lightMask.up[corner + (self->heightGridSide.s32 + 1) * step] >> 7;

					/* The diagonal cuts off a corner that differs from the other three. */
					/* NOLINTBEGIN(bugprone-branch-clone): native keeps these branches apart. */
					if ((!c0 && c1 && c2 && c3) || (c0 && !c1 && !c2 && !c3)) {
						*cell |= 0x80;
					}
					else if ((c0 && !c1 && c2 && c3) || (!c0 && c1 && !c2 && !c3)) {
						*cell &= 0x7f;
					}
					else if ((c0 && c1 && !c2 && c3) || (!c0 && !c1 && c2 && !c3)) {
						*cell &= 0x7f;
					}
					else if ((c0 && c1 && c2 && !c3) || (!c0 && !c1 && !c2 && c3)) {
						*cell |= 0x80;
					}
					else if (c0 && !c1 && !c2 && c3) {
						*cell &= 0x7f;
					}
					else if (!c0 && c1 && c2 && !c3) {
						*cell |= 0x80;
					}
					/* NOLINTEND(bugprone-branch-clone) */
				}
			}
		}
	}
}

/* ADDRESS: GOLD 0x00441c50 */
/* ADDRESS: GOLDDE 0x00441c50 */
void d3_InitFloorChunkGeometry(D3_FLOOR_CHUNK_GOLD* chunk, unsigned int width, unsigned char lod)
{
	unsigned int side, count, byte_offset;
	char* point;
	char* polygon;
	int point_default;

	point_default = 0xffffff;
	side = width >> lod;
	count = (unsigned int) chunk->pointBuffer;
	chunk->currentLodStep = 255;
	chunk->lodChangeFrames = 0;
	chunk->pendingLodStep = 0;
	chunk->f_20 = 0;
	chunk->f_10 = 0;
	if (count != 0) {
		goto L_47;
	}
	count = side + 2;
	count = count * count;
	count = count * 5;
	count = count << 4;
	chunk->pointBuffer = m_alloc(count, "d3_fl:TilePoints");
L_47:
	if (chunk->polygonBuffer != 0) {
		goto L_69;
	}
	count = side + 1;
	count = count * count;
	count = count * 5;
	count = count << 4;
	chunk->polygonBuffer = m_alloc(count, "d3_fl:TilePolys");
L_69:
	if (chunk->splitUpdateBuffer != 0) {
		goto L_86;
	}
	count = side * 3 + 6;
	count = count << 4;
	chunk->splitUpdateBuffer = m_alloc(count, "d3_fl:TileSplitUpdate");
L_86:
	if (chunk->bpBuffer != 0) {
		goto L_b7;
	}
	chunk->f_44 = side * 8 + 16;
	count = side + 1;
	count = count * count;
	count = count * 2;
	count = chunk->f_44 + count;
	count = count * 3;
	count = count << 3;
	chunk->bpBuffer = m_alloc(count, "d3_fl:TileBPBuffer");
L_b7:
	if (chunk->f_34 != 0) {
		goto L_cb;
	}
	chunk->f_60 = 0;
	chunk->f_1c = 0;
	chunk->f_2c = 0;
	chunk->f_24 = 0;
	chunk->f_14 = 0;
L_cb:
	count = (side + 2) * (side + 2);
	if (count <= 0) {
		goto L_100;
	}
	byte_offset = 0;
	while (1) {
		point = chunk->pointBuffer;
		byte_offset = byte_offset + 0x50;
		count = count - 1;
		*(int*) (byte_offset + point - 8) = 0;
		point = chunk->pointBuffer;
		*(char*) (byte_offset + point - 4) = 0;
		point = chunk->pointBuffer;
		*(int*) (byte_offset + point - 0xc) = point_default;
		point = chunk->pointBuffer;
		*(int*) (byte_offset + point - 0x10) = point_default;
		if (count != 0) {
			goto L_dd;
		}
		break;
	L_dd:;
	}
L_100:
	count = (side + 1) * (side + 1);
	count = count + count;
	if (count == 0) {
		goto L_156;
	}
	byte_offset = 0;
	while (1) {
		polygon = chunk->polygonBuffer;
		*(float*) (polygon + byte_offset + 0x18) = 16.0f;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset + 0x20) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset + 0x1c) = 0;
		polygon = chunk->polygonBuffer;
		*(char*) (polygon + byte_offset + 0x24) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (byte_offset + polygon) = 0;
		polygon = chunk->polygonBuffer;
		byte_offset += 0x28;
		count--;
		*(int*) (polygon + byte_offset - 0x24) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x20) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x18) = 0;
		polygon = chunk->polygonBuffer;
		*(int*) (polygon + byte_offset - 0x14) = 0;
		if (count != 0) {
			goto L_111;
		}
		break;
	L_111:;
	}
L_156:;
}

/* Inferred: release masks and the raw geometry owned by the 64 Gold chunks. */
/* ADDRESS: GOLD 0x00441db0 */
/* ADDRESS: GOLDDE 0x00441db0 */
void d3_ReleaseFloorGeometryBuffers(char* floor)
{
	char* chunk;
	void** mip;
	int i, j;
	if (*(void**) (floor + 0x1c) != 0) {
		m_FreeTracked(*(void**) (floor + 0x1c));
		*(void**) (floor + 0x1c) = 0;
	}
	mip = (void**) (floor + 0x24);
	for (i = 0; i < 3; ++i, ++mip) {
		if (*mip != 0) {
			m_FreeTracked(*mip);
			*mip = 0;
		}
	}
	chunk = floor + 0x13e;
	for (i = 0; i < 8; ++i) {
		for (j = 0; j < 8; ++j, chunk += 0x64) {
			chunk[1] = 0;
			chunk[0] = 0;
			*(int*) (chunk - 0x3e) = 0;
			*(int*) (chunk - 0x4e) = 0;
			if (*(void**) (chunk - 0x46) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x46));
				*(void**) (chunk - 0x46) = 0;
			}
			if (*(void**) (chunk - 0x36) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x36));
				*(void**) (chunk - 0x36) = 0;
			}
			if (*(void**) (chunk - 0x2e) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x2e));
				*(void**) (chunk - 0x2e) = 0;
			}
			if (*(void**) (chunk - 0x22) != 0) {
				m_FreeTracked(*(void**) (chunk - 0x22));
				*(void**) (chunk - 0x22) = 0;
			}
			if (chunk[2] != 0) {
				m_FreeTracked(*(void**) (chunk - 0x2a));
				*(void**) (chunk - 0x2a) = 0;
				m_FreeTracked(*(void**) (chunk - 0x42));
				*(void**) (chunk - 0x42) = 0;
				m_FreeTracked(*(void**) (chunk - 0x32));
				*(void**) (chunk - 0x32) = 0;
			}
		}
	}
}

/* Inferred: lazily allocate Gold's masks and initialize all 64 floor chunks. */
/* ADDRESS: GOLD 0x00441ea0 */
/* ADDRESS: GOLDDE 0x00441ea0 */
void d3_InitFloorGeometryBuffers(D3_FLOOR_GOLD* floor)
{
	int i, j, side;
	D3_FLOOR_CHUNK_GOLD* chunk;
	void** mip;
	if (floor->lightMask.vp == 0) {
		side = floor->heightGridSide.s32;
		floor->lightMask.vp = m_alloc((unsigned int) side * side + 1, "d3fl:Inflate(f->light)");
	}
	i = 0;
	mip = (void**) (((char*) floor) + 0x24);
	for (; i < 3; ++i, ++mip) {
		if (*mip == 0) {
			side = floor->heightGridSide.s32 >> i;
			*mip = m_alloc((unsigned int) side * side + 1, "d3fl:Inflate(f->divide)");
		}
	}
	chunk = (D3_FLOOR_CHUNK_GOLD*) (((char*) floor) + 0xe0);
	for (i = 0; i < 8; ++i) {
		for (j = 0; j < 8; ++j) {
			d3_InitFloorChunkGeometry(&chunk[i * 8 + j], floor->floorCellSpan.u32, (floor->chunkRenderModeFlags & 15));
		}
	}
	d3_BuildFloorGeometry((int*) floor);
	floor->renderFlags.c |= 1;
}

/* Inferred: allocate Gold's initial floor masks and clear/init its raw chunks. */
/* ADDRESS: GOLD 0x00441f50 */
/* ADDRESS: GOLDDE 0x00441f50 */
void d3_InitializeFloorGrid(D3_FLOOR_GOLD* floor)
{
	unsigned int n;
	D3_FLOOR_CHUNK* chunk;
	int i;
	int j;

	floor->waterTextureSlot.c = 255;
	n = floor->heightGridSide.u32;
	floor->fullResolutionSubdivision.vp = m_alloc(n * n, "d3_fl:Divide0");
	n = floor->heightGridSide.u32;
	floor->halfResolutionSubdivision = m_alloc((n * n) >> 2, "d3_fl:Divide1");
	n = floor->heightGridSide.u32;
	floor->quarterResolutionSubdivision = m_alloc((n * n) >> 4, "d3_fl:Divide2");
	n = floor->heightGridSide.u32;
	floor->lightMask.vp = m_alloc(n * n, "d3_fl:Light");
	if (floor->lightOffsets.vp == 0) {
		n = floor->heightGridSide.u32;
		floor->lightOffsets.vp = m_alloc(n * n * 4, "d3_fl:LightOffset");
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			chunk = &floor->chunks[i][j];
			{
				char* dst;
				int count;

				count = sizeof(*chunk);
				dst = (char*) chunk;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) dst;
					int fill_len_ = (int) count;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero, bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi. Asm because the
				 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				__asm {
					mov edi, dst         ; edi = destination
					mov ebx, count       ; ebx = byte count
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
#endif
			}
			d3_InitFloorChunkGeometry(
				(D3_FLOOR_CHUNK_GOLD*) chunk,
				floor->floorCellSpan.u32,
				floor->chunkRenderModeFlags & 15
			);
		}
	}
	d3_BuildFloorGeometry((int*) floor);
	d3_UpdateFloorLighting(floor);
	floor->renderFlags.c |= 1;
}

/* Inferred: load base/_high_1/_high_2 source bitmaps for a Gold floor slot. */
/* ADDRESS: GOLD 0x00442080 */
/* ADDRESS: GOLDDE 0x00442080 */
int d3_LoadFloorTextureMipmaps(char* floor, char* name, int slot)
{
	char path[256];
	char *slot_name, *resolved;
	int idx;
	int i;
	if (slot < 0) {
		for (idx = 0; ((D3_FLOOR_GOLD*) floor)->textureNames[idx * 64] != 0; ++idx) {
		}
	}
	else {
		idx = slot;
	}
	if (idx >= 8) {
		return -1;
	}
	slot_name = ((D3_FLOOR_GOLD*) floor)->textureNames + idx * 64;
	strcpy(slot_name, "");
	for (i = 0; i < 3; ++i) {
		*(char**) (floor + 0x30 + idx * 4 + i * 32) = 0;
	}
	if (d3_ResolveTexturePath(name) != 0) {
		strncpy(slot_name, name, 64);
		for (i = 0; i < 3; ++i) {
			strcpy(path, name);
			strcat(path, (char*) (((int) d3_FloorMipmapPrefixes) + i * 11));
			resolved = d3_ResolveTexturePath(path);
			if (resolved != 0) {
				*(char**) (floor + 0x30 + idx * 4 + i * 32) = m_alloc(0x4000, "d3_fl:fltx_SourceData");
				vfs_LoadBmpBuffer(resolved, *(char**) (floor + 0x30 + idx * 4 + i * 32), 0, 0x11);
			}
			else {
				strcat(path, " not found (FloorTexture)!");
			}
		}
		return idx;
	}
	sprintf(path, "Floor-Texture \"%s\" not found!", name);
	return -1;
}

/* ADDRESS: GOLD 0x00442210 */
/* ADDRESS: GOLDDE 0x00442210 */
int d3_ReloadFloorTextureSlot(char* p, int a, int b)
{
	void** slot;
	int count, result;
	((D3_FLOOR_GOLD*) p)->textureNames[b * 64] = str_empty[0];
	slot = (void**) (p + 0x30 + b * 4);
	count = 3;
	do {
		if (*slot) {
			m_FreeTracked(*slot);
			*slot = 0;
		}
		slot += 8;
	} while (--count);
	result = d3_LoadFloorTextureMipmaps(p, (char*) a, b);
	if (result >= 0) {
		d3_ResetFloorTileCache();
		d3_InvalidateFloorChunks(p);
	}
	return result;
}

/* Inferred: reload existing Gold floor bitmap planes without allocating storage. */
/* ADDRESS: GOLD 0x00442280 */
/* ADDRESS: GOLDDE 0x00442280 */
void d3_ReloadFloorTextureMipmaps(char* floor)
{
	char path[256];
	char *resolved, *pixels;
	int slot, level;
	if (floor == 0) {
		return;
	}
	d3_InvalidateFloorChunks(floor);
	for (slot = 0; slot < 8; ++slot) {
		for (level = 0; level < 3; ++level) {
			strcpy(path, ((D3_FLOOR_GOLD*) floor)->textureNames + slot * 64);
			strcat(path, (char*) (((int) d3_FloorMipmapPrefixes) + level * 11));
			resolved = d3_ResolveTexturePath(path);
			if (resolved != 0) {
				pixels = *(char**) (floor + 0x30 + slot * 4 + level * 32);
				if (pixels != 0) {
					vfs_LoadBmpBuffer(resolved, pixels, 0, 0x11);
				}
			}
		}
	}
}

__inline static void CopyBytes(char* dst, char* src, int n)
{
#ifdef NOASM
	while (n-- > 0) {
		*dst++ = *src++;
	}
#else
	/* Block copy: copy n bytes from src to dst: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
	 * edi. Asm because the original likely used an inline asm copy macro, and
	 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
#endif
}

/* Inferred: construct a Gold floor patch from supplied maps or bitmap paths. */
/* ADDRESS: GOLD 0x00442390 */
/* ADDRESS: GOLDDE 0x00442390 */
int* d3_LoadFloorPatchFromSpec(D3_FLOOR_SPEC* floorSpec)
{
	int width;
	int height;
	int i;
	int value;
	int minValue;
	int maxValue;
	float size;
	D3_FLOOR_GOLD* floor;
	char (*textureNames)[64];
	char path[256];
	char msg[256];
	char prefix[256];

	floor = (D3_FLOOR_GOLD*) m_alloc(sizeof(D3_FLOOR_GOLD), "d3_fl:Floor");
	strcpy((char*) floor->pad_19e4, (char*) floorSpec->height_map_basename);
	strcpy(&floor->f_1a24, (char*) floorSpec->texture_map_basename);
	floor->chunkRenderModeFlags =
		(floor->chunkRenderModeFlags ^ d3_FloorRenderModeFlags) & 0xf ^ floor->chunkRenderModeFlags;

	if (floorSpec->height_map_data && floorSpec->grid_size > 0) {
		floor->heightGridSide.s32 = floorSpec->grid_size;
		floor->heightMap.up =
			(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Height");
		CopyBytes(
			(char*) floor->heightMap.up,
			(char*) floorSpec->height_map_data,
			floor->heightGridSide.s32 * floor->heightGridSide.s32
		);
	}
	else {
		vfs_BuildDirPath(((void*) d3_ObjectBasePathDir), vfs_RootDir, path);
		strcat(path, "boden/");
		i = 0;
		do {
			prefix[i] = path[i];
		} while (path[i++]);
		strcat(path, (char*) floorSpec->height_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			floor->heightGridSide.s32 = width;
			floor->heightMap.up = (unsigned char*) m_alloc(width * width, "d3_fl:Height");
			vfs_LoadBmpBuffer(path, (char*) floor->heightMap.up, 0, 5);
		}
		else {
			sprintf(msg, "Could not open HeightMap-File %s or HeightMap has wrong size!!!", path);
		}
	}
	*(int*) floor->pad_8 =
		(floor->heightGridSide.s32 * floor->heightGridSide.s32 - 1) | (floor->heightGridSide.s32 - 1);
	floor->gridWrapMask = floor->heightGridSide.s32 - 1;

	if (floorSpec->water_record_count.s32 > 0 && floorSpec->water_records) {
		if (floorSpec->water_height_map_data && floorSpec->grid_size > 0) {
			floor->waterHeightMap.up =
				(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
			CopyBytes(
				(char*) floor->waterHeightMap.up,
				(char*) floorSpec->water_height_map_data,
				floor->heightGridSide.s32 * floor->heightGridSide.s32
			);
		}
		else {
			i = 0;
			do {
				path[i] = prefix[i];
			} while (prefix[i++]);
			strcat(path, (char*) floorSpec->height_map_basename);
			strcat(path, "_w.bmp");
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == floor->heightGridSide.s32) {
				floor->waterHeightMap.up = (unsigned char*)
					m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
				vfs_LoadBmpBuffer(path, (char*) floor->waterHeightMap.up, 0, 5);
			}
			else {
				sprintf(msg, "Could not open WaterMap-File %s or WaterMap has wrong size!!!", path);
			}
		}
		floor->waterRegionCount = floorSpec->water_record_count.u8;
		floor->waterRegions.p =
			(char*) m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(regions)");
		CopyBytes(
			floor->waterRegions.p,
			(char*) floorSpec->water_records,
			floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL)
		);
	}

	if (floorSpec->texture_map_data && floorSpec->grid_size > 0) {
		floor->textureMap =
			(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Texture");
		CopyBytes(
			(char*) floor->textureMap,
			(char*) floorSpec->texture_map_data,
			floor->heightGridSide.s32 * floor->heightGridSide.s32
		);
	}
	else {
		i = 0;
		do {
			path[i] = prefix[i];
		} while (prefix[i++]);
		strcat(path, (char*) floorSpec->texture_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == floor->heightGridSide.s32) {
			floor->textureMap =
				(unsigned char*) m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Texture");
			vfs_LoadBmpBuffer(path, (char*) floor->textureMap, 0, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}

	if (floorSpec->light_offset_data && floorSpec->grid_size > 0) {
		floor->lightOffsets.vp =
			m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32 * 4, "d3_fl:LightOffset");
		CopyBytes(
			(char*) floor->lightOffsets.vp,
			(char*) floorSpec->light_offset_data,
			floor->heightGridSide.s32 * floor->heightGridSide.s32 * 4
		);
	}

	if (!floor->textureMap || !floor->heightMap.up) {
		d3_DestroyFloor((char*) floor);
		return 0;
	}

	floor->origin[0] = (float) -floor->heightGridSide.s32 * floorSpec->horizontal_cell_size * 0.5f;
	floor->origin[1] = floorSpec->height_unit_scale * -64.0f;
	floor->origin[2] = (float) floor->heightGridSide.s32 * floorSpec->horizontal_cell_size * 0.5f;
	size = floorSpec->horizontal_cell_size;
	FLOOR_AXES(floor)[0][0] = size;
	FLOOR_AXES(floor)[0][1] = 0.0f;
	FLOOR_AXES(floor)[0][2] = 0.0f;
	FLOOR_AXES(floor)[1][0] = 0.0f;
	FLOOR_AXES(floor)[1][1] = 0.0f;
	size = -floorSpec->horizontal_cell_size;
	FLOOR_AXES(floor)[1][2] = size;
	FLOOR_AXES(floor)[2][0] = 0.0f;
	size = floorSpec->height_unit_scale;
	FLOOR_AXES(floor)[2][1] = size;
	FLOOR_AXES(floor)[2][2] = 0.0f;
	floor->floorCellSpan.s32 = floor->heightGridSide.s32 / 8;
	floor->mediumLodDistance = 20.0f;
	floor->coarseLodDistance = 40.0f;
	floor->renderFlags.u8 &= 0xe1;

	/* eight texture names follow the spec record */
	textureNames = (char (*)[64])(floorSpec + 1);
	for (i = 0; i < 8; i++) {
		floor->textureNames[i * 64] = str_empty[0];
		if (textureNames[i] && *textureNames[i]) {
			d3_LoadFloorTextureMipmaps((char*) floor, textureNames[i], -1);
		}
	}

	/* the texture indices start at 0 */
	minValue = 255;
	maxValue = 0;
	for (i = 0; i < floor->heightGridSide.s32 * floor->heightGridSide.s32; i++) {
		value = floor->textureMap[i];
		maxValue = maxValue > value ? maxValue : value;
		minValue = minValue < value ? minValue : value;
	}
	for (i = 0; i < floor->heightGridSide.s32 * floor->heightGridSide.s32; i++) {
		floor->textureMap[i] -= minValue;
	}
	d3_InitializeFloorGrid(floor);
	return (int*) floor;
}

/* Inferred Gold layout: eight projected floor-chunk box corners. */
/* ADDRESS: GOLD 0x00442ac0 */
/* ADDRESS: GOLDDE 0x00442ac0 */
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY)
{
	int n;
	float fx0, fx1, fy0, fy1, z;
	float edge[4];
	float base[4];
	n = *(int*) (floor + 4);
	fx0 = (float) (n * gridX);
	fx1 = (float) ((gridX + 1) * n);
	fy0 = (float) (gridY * n);
	fy1 = (float) ((gridY + 1) * n);
	z = (float) *(unsigned char*) (chunk + 0x5c);
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[0].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[0].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[0].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[1].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[1].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[1].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[2].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[2].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[2].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[3].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[3].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[3].z = (d3_FloorAxisZ[2] * z) + base[2];
	z = (float) *(unsigned char*) (floor + 0x13d + (gridX + gridY * 8) * 100);
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[4].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[4].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[4].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy0) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy0) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy0) + edge[2];
	d3_FloorBoxVertices[5].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[5].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[5].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx1) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx1) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx1) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[6].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[6].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[6].z = (d3_FloorAxisZ[2] * z) + base[2];
	edge[0] = (d3_FloorAxisX[0] * fx0) + d3_FloorOrigin[0];
	edge[1] = (d3_FloorAxisX[1] * fx0) + d3_FloorOrigin[1];
	edge[2] = (d3_FloorAxisX[2] * fx0) + d3_FloorOrigin[2];
	base[0] = (d3_FloorAxisY[0] * fy1) + edge[0];
	base[1] = (d3_FloorAxisY[1] * fy1) + edge[1];
	base[2] = (d3_FloorAxisY[2] * fy1) + edge[2];
	d3_FloorBoxVertices[7].x = (d3_FloorAxisZ[0] * z) + base[0];
	d3_FloorBoxVertices[7].y = (d3_FloorAxisZ[1] * z) + base[1];
	d3_FloorBoxVertices[7].z = (d3_FloorAxisZ[2] * z) + base[2];
	return &d3_FloorBoxVertices[0].x;
}

#endif

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
/* Rebuilds the light mask from the slopes of the height map, then the positions, colours and texture coordinates of
 * all floor meshes. */
/* ADDRESS: GOLDTL 0x0043ef20 */
/* ADDRESS: GOLDDETL 0x00437af0 */
void d3_UpdateFloorLighting(char* floor_data)
{
	D3_FLOOR_TL* floor = (D3_FLOOR_TL*) floor_data;
	D3C_87_LIGHT_SEARCH search;
	int cell_y, cell_x, texture;
	int value;

	if ((floor->renderFlags & 2) || floor->lightMask == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) floor);
	{
		int size = floor->heightGridSide;

		fill0_d3_UpdateFloorLighting((void*) floor->lightMask, floor->heightGridSide * floor->heightGridSide);
		search.floor = floor;
		search.light = 0;
		d3_VisitSceneObjects(
			(char*) d3_ActiveScene,
			0,
			0xe,
			(char (*)(char*, void*)) d3_CollectFloorLightCallback,
			&search
		);
		if (search.light != 0) {
			unsigned char *heights, *mask;
			float normal[4];
			float direction[4];
			float strength, slope_x_scale, slope_y_scale, up, dx, dy, scale, dot;
			int x, y, wrap;

			strength = *(float*) (search.light + 0x94) * 0.5f;
			floor->lightRed = *(float*) (search.light + 0x5c) * 0.003921569f;
			floor->lightGreen = *(float*) (search.light + 0x60) * 0.003921569f;
			floor->lightBlue = *(float*) (search.light + 0x64) * 0.003921569f;
			d3_TransformDirection(search.light, d3_UnitAxisVectors, direction);
			wrap = size - 1;
			heights = floor->heightMap.up;
			slope_x_scale = floor->cellYAxisZ.f32 * floor->cellZAxisY.f32;
			slope_x_scale += slope_x_scale;
			mask = (unsigned char*) floor->lightMask;
			up = floor->cellYAxisZ.f32 * floor->cellXAxisX.f32 * -4.0f;
			slope_y_scale = floor->cellZAxisY.f32 * floor->cellXAxisX.f32 * 2.0f;
			for (y = 0; y < size; y++) {
				for (x = 0; x < size; x++) {
					dx = (heights[y * size + ((x + 1) & wrap)] - heights[y * size + ((x - 1) & wrap)]) * slope_x_scale;
					dy = (heights[((y + 1) & wrap) * size + x] - heights[((y - 1) & wrap) * size + x]) * slope_y_scale;
					scale = 1.0f / (float) sqrt(dx * dx + dy * dy + up * up);
					normal[0] = dx * scale;
					normal[1] = up * scale;
					normal[2] = dy * scale;
					dot = direction[0] * normal[0] + direction[1] * normal[1] + direction[2] * normal[2];
					if (dot < 0.0f) {
						round_to_int(strength * d3_FloorLightFalloffTable[(int) (dot * -1023.0)], &value);
						mask[y * size + x] |= (unsigned int) value > 0x7f ? 0x7f : value;
					}
				}
			}
		}
		else {
			floor->lightRed = 255.0f;
			floor->lightGreen = 255.0f;
			floor->lightBlue = 255.0f;
		}
	}
	for (cell_y = 0; cell_y < 8; cell_y++) {
		for (cell_x = 0; cell_x < 8; cell_x++) {
			for (texture = 0; texture < 8; texture++) {
				D3_FLOOR_MESH* mesh = &floor->cells[cell_y][cell_x].meshes[texture];
				FLOOR_VERTEX* vertex;
				unsigned int i, point;
				int red, green, blue;
				unsigned char light;
				float shade;

				if ((unsigned int) mesh->uniqueVertexCount > 0) {
					(*(FLOOR_MESH_VTABLE**) mesh->uniqueMesh)->LockVertexBuffer(mesh->uniqueMesh, 0x2000, &vertex);
					for (i = 0; i < (unsigned int) mesh->uniqueVertexCount; i++) {
						point = mesh->uniqueVertices[i] & 0xffffff;
						vertex->x = (point % (unsigned int) floor->heightGridSide) * floor->cellXAxisX.f32;
						vertex->y = floor->heightMap.up[point] * floor->cellZAxisY.f32;
						vertex->z = (point / (unsigned int) floor->heightGridSide) * floor->cellYAxisZ.f32;
						light = ((unsigned char*) floor->lightMask)[point];
						shade = (light & 0x7f) * 2.0f;
						if (light & 0x80) {
							round_to_int(
								d3_SceneLightingVec.x + (shade * floor->lightRed + d3_SceneAmbientColor.x),
								&red
							);
							if ((unsigned int) red > 0xff) {
								red = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.y + (shade * floor->lightGreen + d3_SceneAmbientColor.y),
								&green
							);
							if ((unsigned int) green > 0xff) {
								green = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.z + (shade * floor->lightBlue + d3_SceneAmbientColor.z),
								&blue
							);
							if ((unsigned int) blue > 0xff) {
								blue = 0xff;
							}
						}
						else {
							round_to_int(shade * floor->lightRed + d3_SceneAmbientColor.x, &red);
							red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
							round_to_int(shade * floor->lightGreen + d3_SceneAmbientColor.y, &green);
							green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
							round_to_int(shade * floor->lightBlue + d3_SceneAmbientColor.z, &blue);
							blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
						}
						vertex->color = (mesh->uniqueVertices[i] & 0xff000000) + (((red << 8) + green) << 8) + blue;
						vertex->texture.u = floor->textureCoords[point].u;
						vertex->texture.v = floor->textureCoords[point].v;
						vertex++;
					}
					(*(FLOOR_MESH_VTABLE**) mesh->uniqueMesh)->UnlockVertexBuffer(mesh->uniqueMesh);
				}
				if ((unsigned int) mesh->blendVertexCount > 0) {
					(*(FLOOR_MESH_VTABLE**) mesh->blendMesh)->LockVertexBuffer(mesh->blendMesh, 0x2000, &vertex);
					for (i = 0; i < (unsigned int) mesh->blendVertexCount; i++) {
						point = mesh->blendVertices[i] & 0xffffff;
						vertex->x = (point % (unsigned int) floor->heightGridSide) * floor->cellXAxisX.f32;
						vertex->y = floor->heightMap.up[point] * floor->cellZAxisY.f32;
						vertex->z = (point / (unsigned int) floor->heightGridSide) * floor->cellYAxisZ.f32;
						light = ((unsigned char*) floor->lightMask)[point];
						shade = (light & 0x7f) * 2.0f;
						if (light & 0x80) {
							round_to_int(
								d3_SceneLightingVec.x + (shade * floor->lightRed + d3_SceneAmbientColor.x),
								&red
							);
							if ((unsigned int) red > 0xff) {
								red = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.y + (shade * floor->lightGreen + d3_SceneAmbientColor.y),
								&green
							);
							if ((unsigned int) green > 0xff) {
								green = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.z + (shade * floor->lightBlue + d3_SceneAmbientColor.z),
								&blue
							);
							if ((unsigned int) blue > 0xff) {
								blue = 0xff;
							}
						}
						else {
							round_to_int(shade * floor->lightRed + d3_SceneAmbientColor.x, &red);
							red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
							round_to_int(shade * floor->lightGreen + d3_SceneAmbientColor.y, &green);
							green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
							round_to_int(shade * floor->lightBlue + d3_SceneAmbientColor.z, &blue);
							blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
						}
						vertex->color = (mesh->blendVertices[i] & 0xff000000) + (((red << 8) + green) << 8) + blue;
						vertex->texture.u = floor->textureCoords[point].u;
						vertex->texture.v = floor->textureCoords[point].v;
						vertex++;
					}
					(*(FLOOR_MESH_VTABLE**) mesh->blendMesh)->UnlockVertexBuffer(mesh->blendMesh);
				}
			}
		}
	}
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x0043f640 */
/* ADDRESS: GOLDDETL 0x00438210 */
void d3_InitializeGridCell(char* a)
{
	a[0x1ee] = 0xff;
	*(int*) (a + 0x1e8) = 0;
	a[0x1f0] = 0;
	*(int*) (a + 0x1d4) = 0;
	*(int*) (a + 0x1d0) = 0;
	if (*(int*) (a + 0x1b8) == 0) {
		a[0x1bc] = 0;
		*(int*) (a + 0x1b0) = 0;
		*(int*) (a + 0x1ac) = 0;
	}
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0043f690 */
void d3_UniverseCleanupNoop(int floor)
{
	(void) floor;
}

/* ADDRESS: GOLDTL 0x0043f6a0 */
void d3_UniverseFloorInitNoop(int floor)
{
	(void) floor;
}

#endif

#if !defined(REBREW_GOLD)
__inline static void fill0_d3_InitFloorGrid(char* dst, int size)
{
	char* d;
	int n;

	d = dst;
	n = size;
	/*
	 * TODO: replace this inline-asm fill with proper C once a spelling is
	 * found; no msvc6 C memset form emits the prelude
	 * (archived docs/codegen-walls.md section 6b).
	 */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, d           ; edi = destination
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
#endif
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0043f6b0 */
/* ADDRESS: GOLDDETL 0x00438260 */
void d3_InitFloorGrid(Grid* g)
{
	int i;
	int j;

	g->x8034 = 0xff;
	g->div0 = m_alloc(g->n * g->n, "d3_fl:Divide0");
	g->div1 = m_alloc(g->n * g->n >> 2, "d3_fl:Divide1");
	g->div2 = m_alloc(g->n * g->n >> 4, "d3_fl:Divide2");
	g->light = m_alloc(g->n * g->n, "d3_fl:Light");
	if (g->uvs == 0) {
		g->uvs = m_alloc(g->n * g->n * 8, "d3fl:TexUVs");
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			fill0_d3_InitFloorGrid(g->cells[i][j], 0x1f4);
			((void (*)(char*, int, unsigned char)) d3_InitializeGridCell)(g->cells[i][j], g->x4, g->x8037 & 0xf);
		}
	}
	d3_BuildFloorGeometry((int*) g);
	g->x8036 |= 1;
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x0043f7e0 */
/* ADDRESS: GOLDDETL 0x00438390 */
int d3_LoadFloorTexture(D3_FLOOR_TL* floorView, char* textureName, int textureSlot)
{
	D3_FLOOR_TINT tint;
	char lookupBuffer[0x100];
	char texturePath[0x100];

	if (textureSlot < 0) {
		for (textureSlot = 0; floorView->textureNames[textureSlot * 0x40] != 0; textureSlot++) {
		}
	}
	if (textureSlot < 8) {
		strcpy(floorView->textureNames + textureSlot * 0x40, "");
		if (floorView->textureHandles[textureSlot] != 0) {
			d3_ReleaseTexture(floorView->textureHandles[textureSlot]);
			floorView->textureHandles[textureSlot] = 0;
		}
		strcpy(texturePath, textureName);
		strcat(texturePath, "_high");
		if (d3_ResolveTexturePath(texturePath) != 0) {
			strncpy(floorView->textureNames + textureSlot * 0x40, textureName, 0x40);
			strcpy(lookupBuffer, textureName);
			strcat(lookupBuffer, "_high");
			if (d3_ResolveTexturePath(lookupBuffer) != 0) {
				*(int*) &tint = 0;
				tint.level = 0xff;
				floorView->textureHandles[textureSlot] =
					((int (*)(char*, D3_FLOOR_TINT, int, int)) d3_LoadOrReuseTexture)(lookupBuffer, tint, 0, 0);
				if (floorView->textureHandles[textureSlot] != 0) {
					d3_LoadTextureSurface((void*) floorView->textureHandles[textureSlot]);
					return textureSlot;
				}
			}
			else {
				strcat(lookupBuffer, " not found (FloorTexture)!");
			}
			return textureSlot;
		}
		sprintf(lookupBuffer, "Floor-Texture \"%s\" not found!", textureName);
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x00438540 */
int d3_ReloadFloorTextureSlot(char* floor, int name, int idx)
{
	int r;

	((D3_FLOOR_TL*) floor)->textureNames[idx * 64] = (*str_empty);
	r = d3_LoadFloorTexture((D3_FLOOR_TL*) floor, (char*) name, idx);
	if (r >= 0) {
		d3_InvalidateFloorChunks(floor);
	}
	return r;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0043f9d0 */
void d3_ReloadFloorTextureSlots(void* o_ptr)
{
	D3_FLOOR_TL* o;
	int i;

	o = (D3_FLOOR_TL*) o_ptr;
	if (o == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) o);
	for (i = 0; i < 8; i++) {
		d3_LoadFloorTexture(o, o->textureNames + i * 0x40, i);
	}
}

#endif

#if !defined(REBREW_GOLD)
/* Load one terrain patch: derive the two file names under boden/, read the
 * height and texture maps, clone or load the water maps and build the patch
 * object the renderer indexes. */
__inline static void copy_43fa10(void* dst, const void* src, int size)
{
	void* d;
	const void* s;
	int n;
	n = size;
	s = src;
	d = dst;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (d);
		const char* copy_src_ = (const char*) (s);
		int copy_len_ = (int) (n);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, d           ; edi = destination
		mov esi, s           ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L_copy     ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L_copy:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
#endif
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0043fa10 */
/* ADDRESS: GOLDDETL 0x00438580 */
int* d3_LoadFloorPatch(void* floorSpecArg)
{
	typedef struct {
		int x;
		int y;
	} FloorMask;
	char path[256];
	char prefix[256];
	char msg[256];
	int width;
	int height;
	int n;
	int i;
	int minv;
	int maxv;
	int value;
	int* floor_patch;
	char* raw;
	void* dst;
	char* name;
	char* slot;
	FloorMask* mask;

	floor_patch = (int*) m_alloc(0x8038, "d3_fl:Floor");
	raw = (char*) floor_patch;
	strcpy(raw + 0x7da4, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
	strcpy(raw + 0x7de4, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_basename);
	((struct {
		unsigned char lo : 4;
		unsigned char hi : 4;
	}*) (raw + 0x8037))
		->lo = (&d3_FloorMipmapEnabled)[1];
	if (((D3_FLOOR_SPEC*) floorSpecArg)->height_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
		n = ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size;
		*floor_patch = n;
		dst = m_alloc(n * n, "d3_fl:Height");
		floor_patch[4] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_data, *floor_patch * *floor_patch);
	}
	else {
		vfs_BuildDirPath((int) d3_ObjectBasePathDir, (int) vfs_RootDir, path);
		strcat(path, "boden/");
		{
			n = 0;
			do {
				prefix[n] = path[n];
			} while (path[n++]);
		}
		strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			*floor_patch = width;
			dst = m_alloc(width * width, "d3_fl:Height");
			floor_patch[4] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open HeightMap-File %s or HeightMap has wrong size!!!", path);
		}
	}
	mask = (FloorMask*) (raw + 8);
	mask->x = (*floor_patch * *floor_patch - 1) | (*floor_patch - 1);
	mask->y = mask[-1].x - 1;
	if (((D3_FLOOR_SPEC*) floorSpecArg)->water_record_count.s32 > 0 && ((D3_FLOOR_SPEC*) floorSpecArg)->water_records) {
		if (((D3_FLOOR_SPEC*) floorSpecArg)->water_height_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
			dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Water(height)");
			floor_patch[6] = (int) dst;
			copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->water_height_map_data, *floor_patch * *floor_patch);
		}
		else {
			{
				n = 0;
				do {
					path[n] = prefix[n];
				} while (prefix[n++]);
			}
			strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->height_map_basename);
			strcat(path, "_w.bmp");
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *floor_patch) {
				dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Water(height)");
				floor_patch[6] = (int) dst;
				vfs_LoadBmpBuffer(path, dst, 0, 5);
			}
			else {
				sprintf(msg, "Could not open WaterMap-File %s or WaterMap has wrong size!!!", path);
			}
		}
		*(unsigned char*) (raw + 0x8035) = ((D3_FLOOR_SPEC*) floorSpecArg)->water_record_count.u8;
		dst = m_alloc((unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158, (char*) "d3_fl:Water(regions)");
		floor_patch[0x1f68] = (int) dst;
		copy_43fa10(
			dst,
			((D3_FLOOR_SPEC*) floorSpecArg)->water_records,
			(unsigned int) *(unsigned char*) (raw + 0x8035) * 0x158
		);
	}
	if (((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_data && ((D3_FLOOR_SPEC*) floorSpecArg)->grid_size > 0) {
		dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Texture");
		floor_patch[5] = (int) dst;
		copy_43fa10(dst, ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_data, *floor_patch * *floor_patch);
	}
	else {
		{
			n = 0;
			do {
				path[n] = prefix[n];
			} while (prefix[n++]);
		}
		strcat(path, (char*) ((D3_FLOOR_SPEC*) floorSpecArg)->texture_map_basename);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *floor_patch) {
			dst = m_alloc(*floor_patch * *floor_patch, "d3_fl:Texture");
			floor_patch[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, "Could not open Texture-Information-File %s or Texture-Information has wrong size!!!", path);
		}
	}
	if (floor_patch[5] == 0 || floor_patch[4] == 0) {
		d3_ReleaseRenderDeviceContext((D3_FLOOR_TL*) floor_patch);
		return 0;
	}
	i = 0;
#define m ((float (*)[4])((float*) floor_patch + 0x14 + i))
	m[0][0] = (float) (-*floor_patch) * ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size * 0.5f;
	m[0][1] = ((D3_FLOOR_SPEC*) floorSpecArg)->height_unit_scale * -64.0f;
	m[0][2] = (float) *floor_patch * ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size * 0.5f;
	{
		float cell = ((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size;
		m[1][0] = cell;
	}
	m[1][1] = 0.0f;
	m[1][2] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = -((D3_FLOOR_SPEC*) floorSpecArg)->horizontal_cell_size;
	m[3][0] = 0.0f;
	{
		float scale = ((D3_FLOOR_SPEC*) floorSpecArg)->height_unit_scale;
		m[3][1] = scale;
	}
	m[3][2] = 0.0f;
#undef m
	floor_patch[i + 1] = floor_patch[i] / 8;
	*(float*) ((char*) (floor_patch + i) + 0x8024) = 20.0f;
	*(float*) ((char*) (floor_patch + i) + 0x8028) = 40.0f;
	((D3_FLOOR_TL*) (floor_patch + i))->renderFlags &= 0xe1;
	name = (char*) ((D3_FLOOR_SPEC*) floorSpecArg) + 0xa4;
	for (i = 0; i < 8; i++, name += 0x40) {
		slot = ((D3_FLOOR_TL*) raw)->textureNames + i * 0x40;
		*slot = str_empty[0];
		if (name && *name) {
			d3_LoadFloorTexture((D3_FLOOR_TL*) floor_patch, name, -1);
		}
	}
	minv = 0xff;
	maxv = 0;
	for (i = 0; i < *floor_patch * *floor_patch; i++) {
		value = ((unsigned char*) floor_patch[5])[i];
		if (maxv <= value) {
			maxv = value;
		}
		if (minv >= value) {
			minv = value;
		}
	}
	for (n = 0; n < *floor_patch * *floor_patch; n++) {
		((unsigned char*) n)[floor_patch[5]] = ((unsigned char*) n)[floor_patch[5]] - (char) minv;
	}
	d3_InitFloorGrid((Grid*) floor_patch);
	return floor_patch;
}
#pragma optimize("", on)

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x004400b0 */
int* d3_CreateFloor(
	int gridSize,
	char* primaryName,
	char* secondaryName,
	char** textureNames,
	float cellSize,
	float heightScale
)
{
	D3_FLOOR_TL* floor;
	char* p;
	int i;
	int n;
	int v;
	float originX;
	float originY;
	float originZ;
	float axisZ;

	floor = m_alloc(0x8038, "d3_fl:Floor");
	floor->heightGridSide = gridSize;
	*(int*) floor->pad_8 = (gridSize * gridSize - 1) | (gridSize - 1);
	floor->gridWrapMask = gridSize - 1;
	floor->heightMap.vp = m_alloc(gridSize * gridSize, "d3_fl:Height");
	n = floor->heightGridSide * floor->heightGridSide;
	v = 0x20;
	p = (char*) floor->heightMap.vp;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = (char) (v);
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	__asm {
		mov edi, p           ; edi = destination
		mov eax, v           ; eax = fill value
		mov ebx, n           ; ebx = byte count
		mov ah, al           ; replicate the fill byte into ah
		shl eax, 16
		mov ecx, eax         ; copy them
		shr ecx, 16
		add eax, ecx         ; eax = fill byte in all four bytes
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
#endif
	floor->textureMap.vp = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Texture");
	originX = (float) (-floor->heightGridSide) * cellSize * 0.5f;
	originY = heightScale * -64.0f;
	originZ = (float) floor->heightGridSide * cellSize * 0.5f;
	floor->floorOriginX.f32 = originX;
	floor->floorOriginY.f32 = originY;
	floor->floorOriginZ.f32 = originZ;
	axisZ = -cellSize;
	floor->cellXAxisX.f32 = cellSize;
	floor->cellXAxisY = 0;
	floor->cellXAxisZ = 0;
	floor->cellYAxisX = 0;
	floor->cellYAxisY = 0;
	floor->cellYAxisZ.f32 = axisZ;
	floor->cellZAxisX = 0;
	floor->cellZAxisY.f32 = heightScale;
	floor->cellZAxisZ = 0;
	floor->floorCellSpan = floor->heightGridSide / 8;
	floor->mediumLodDistance = 20.0f;
	floor->coarseLodDistance = 40.0f;
	floor->renderFlags &= 0xe1;
	for (i = 0; i < 8; i++) {
		floor->textureNames[i * 0x40] = str_empty[0];
		if (textureNames[i] != 0 && textureNames[i][0] != 0) {
			d3_LoadFloorTexture((D3_FLOOR_TL*) floor, textureNames[i], -1);
		}
	}
	strncpy(&floor->f_7da4, primaryName, 0x40);
	strncpy(&floor->f_7de4, secondaryName, 0x40);
	d3_InitFloorGrid((Grid*) floor);
	return (int*) floor;
}
#pragma optimize("", on)

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00440260 */
/* ADDRESS: GOLDDETL 0x00438c20 */
unsigned int d3_ProjectFloorCellBounds(D3_FLOOR_TL* floor, int cell, int gridX, int gridY)
{
	PROJECTED_VECTOR q;
	PROJECTED_VECTOR t;
	float x0;
	float x1;
	float y0;
	float y1;
	float z;

	x0 = (floor->floorCellSpan * gridX);
	x1 = ((gridX + 1) * floor->floorCellSpan);
	y0 = (floor->floorCellSpan * gridY);
	y1 = ((gridY + 1) * floor->floorCellSpan);
	z = *(unsigned char*) (cell + 0x1ec);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[0], x0, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[1], x1, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[2], x1, y1);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[3], x0, y1);
	z = *(unsigned char*) (((int) floor) + 0x28d + (gridX + gridY * 8) * 500);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[4], x0, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[5], x1, y0);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[6], x1, y1);
	PROJECT_CORNER(d3_FloorCellProjectedCorners[7], x0, y1);
	return (unsigned int) d3_FloorCellProjectedCorners;
}

#endif
/* ADDRESS: GOLD 0x00442ed0 */
/* ADDRESS: GOLDTL 0x00440670 */
/* ADDRESS: GOLDDETL 0x00439030 */
/* ADDRESS: GOLDDE 0x00442ed0 */
void d3_UpdateAnimatedFloorMaterials(unsigned int animation_time, unsigned int material_count, char* material)
{
	char* base_texture;
	float elapsed_ticks_float;
	float wave_sample[4];
	int elapsed_ticks;
	int wave_index;
	unsigned int remaining_materials;
	float wave_position;
	float* wave_output;
	if (material_count <= 0) {
		return;
	}
	remaining_materials = material_count;
	do {
		base_texture = ((D3_FLOOR_MATERIAL*) material)->base_texture;
		if (base_texture != 0) {
			if (FLOOR_FRAME_COUNT(base_texture) > 0 &&
				(FLOOR_RATE_FLAGS(base_texture) & FLOOR_ANIMATION_RATE_MASK) > 0) {
				((D3_FLOOR_MATERIAL*) material)->active_texture = d3_FindTextureVariant(
					FLOOR_TEXTURE_INDEX((int) (base_texture - ((char*) d3_TextureBank))),
					(animation_time /
					 d3_TextureFramePeriods[(FLOOR_RATE_FLAGS(base_texture) & FLOOR_ANIMATION_RATE_MASK) - 1]) %
						FLOOR_FRAME_COUNT(base_texture)
				);
			}
		}
		elapsed_ticks = animation_time - ((D3_FLOOR_MATERIAL*) material)->last_update_time;
		if (elapsed_ticks > 0) {
			elapsed_ticks_float = elapsed_ticks;
			((D3_FLOOR_MATERIAL*) material)->u_scroll = fmod(
				elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->u_scroll_rate +
					((D3_FLOOR_MATERIAL*) material)->u_scroll,
				1.0
			);
			((D3_FLOOR_MATERIAL*) material)->v_scroll = fmod(
				elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->v_scroll_rate +
					((D3_FLOOR_MATERIAL*) material)->v_scroll,
				1.0
			);
			for (wave_index = 0; wave_index < 4; wave_index++) {
				((D3_FLOOR_MATERIAL*) material)->wave_phase[wave_index] = fmod(
					elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->wave_phase_rate[wave_index] +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[wave_index],
					6.2831854820251465
				);
			}
			for (wave_index = 0; wave_index < 0x10; wave_index++) {
				wave_position = wave_index;
				wave_output = ((D3_FLOOR_MATERIAL*) material)->wave_output[(wave_index & 3) + (wave_index >> 2) * 4];
				wave_sample[0] = sin(
					(cos(2.7 * wave_position) * 6.2831854820251465 + ((D3_FLOOR_MATERIAL*) material)->wave_phase[0]) +
					wave_position
				);
				wave_sample[1] =
					cos((sin(3.1415927410125732 - 2.4 * wave_position) * 6.2831854820251465 +
						 ((D3_FLOOR_MATERIAL*) material)->wave_phase[1]) +
						wave_position);
				wave_sample[2] =
					sin(wave_position - cos(2.5 * wave_position) * 6.2831854820251465 +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[2] + 2.2);
				wave_sample[3] =
					cos(wave_position - sin(2.6 * wave_position + 3.1415927410125732) * 6.2831854820251465 +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[3] + 4.0);
				wave_output[0] = wave_sample[0] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[0];
				wave_output[1] = wave_sample[1] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[1];
				wave_output[2] = wave_sample[2] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[2];
				wave_output[3] = wave_sample[3] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[3];
			}
			((D3_FLOOR_MATERIAL*) material)->last_update_time = animation_time;
		}
		material += sizeof(D3_FLOOR_MATERIAL);
	} while (--remaining_materials);
}

#if defined(REBREW_GOLD)
#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
/* Inferred: transform, light and queue the Gold floor chunk's water mesh. */
/* ADDRESS: GOLD 0x004430c0 */
/* ADDRESS: GOLDDE 0x004430c0 */
void d3_PrepareFloorWaterBatch(D3_FLOOR_GOLD* floor, D3_FLOOR_CHUNK* chunk)
{
	float offset[4];
	float position[4];
	float scale;
	float brightness;
	float level;
	float intensity;
	float inverse;
	double fog;
	double along;
	int side;
	int mask;
	int count;
	int face_count;
	int row_cell;
	int cell;
	int row;
	int x;
	int y;
	int first;
	int i;
	int limit;
	int channel;
	unsigned char* heights;
	unsigned char* lights;
	unsigned char light;
	unsigned char alpha;
	char* texture;
	D3_FLOOR_WATER_ROW* water;
	D3_FLOOR_MATERIAL* material;
	D3_FLOOR_VERTEX* vertex;
	D3_FLOOR_FACE* face;
	D3_CLIP_PLANE_SET* clip_planes;

	if (floor == 0 || chunk == 0 || chunk->step == 0 || chunk->has_water == 0) {
		return;
	}
	offset[0] = d3_FloorAxisZ[0];
	offset[1] = d3_FloorAxisZ[1];
	offset[2] = d3_FloorAxisZ[2];
	d3_NormalizeVector(offset);
	side = floor->heightGridSide.s32;
	mask = floor->gridWrapMask;
	heights = floor->waterHeightMap.up;
	lights = floor->lightMask.up;
	count = chunk->water_vertex_count;
	face_count = chunk->water_face_count;
	vertex = chunk->water_vertices;
	brightness = 0.5f - (float) fabs(
							offset[0] * d3_UnitAxisVectors[0] + offset[1] * d3_UnitAxisVectors[1] +
							offset[2] * d3_UnitAxisVectors[2]
						);
	for (water = chunk->water_rows; water->row >= 0; water++) {
		y = water->row;
		row_cell = (y & mask) * side;
		along = y;
		position[0] = (float) (along * d3_FloorAxisY[0]) + d3_FloorOrigin[0];
		position[1] = (float) (along * d3_FloorAxisY[1]) + d3_FloorOrigin[1];
		position[2] = (float) (along * d3_FloorAxisY[2]) + d3_FloorOrigin[2];
		scale = (float) water->first;
		position[0] += scale * d3_FloorAxisX[0];
		position[1] += scale * d3_FloorAxisX[1];
		position[2] += scale * d3_FloorAxisX[2];
		material = (D3_FLOOR_MATERIAL*) floor->waterRegions.p + water->material;
		level = brightness * material->brightness_scale + material->brightness_base;
		row = y & 3;
		for (x = water->first; x <= water->last; x++, vertex++) {
			cell = (x & mask) + row_cell;
			scale = (float) heights[cell];
			offset[0] = scale * d3_FloorAxisZ[0];
			offset[1] = scale * d3_FloorAxisZ[1];
			offset[2] = scale * d3_FloorAxisZ[2];
			offset[0] = offset[0] + material->wave_output[row * 4 + (x & 3)][0];
			offset[1] = offset[1] + material->wave_output[row * 4 + (x & 3)][1];
			offset[2] = offset[2] + material->wave_output[row * 4 + (x & 3)][2];
			vertex->x = position[0] + offset[0];
			vertex->y = position[1] + offset[1];
			vertex->z = position[2] + offset[2];
			alpha = (unsigned char) MIN(255.0f, MAX(0.0f, level + material->wave_output[row * 4 + (x & 3)][3]));
			if (material->water_render_flags & 1) {
				vertex->diffuse.color = (alpha << 16) | (alpha << 8) | alpha;
			}
			else {
				light = lights[cell];
				intensity = (float) (unsigned char) (light & 0x7f) * 2.0f;
				if (light & 0x80) {
					LIGHT_CHANNEL(
						vertex->diffuse.c.red,
						intensity * d3_FloorLight[0] + d3_FloorHighlight[0] + d3_FloorAmbient[0]
					);
					LIGHT_CHANNEL(
						vertex->diffuse.c.green,
						intensity * d3_FloorLight[1] + d3_FloorHighlight[1] + d3_FloorAmbient[1]
					);
					LIGHT_CHANNEL(
						vertex->diffuse.c.blue,
						intensity * d3_FloorLight[2] + d3_FloorHighlight[2] + d3_FloorAmbient[2]
					);
				}
				else {
					LIGHT_CHANNEL(vertex->diffuse.c.red, intensity * d3_FloorLight[0] + d3_FloorAmbient[0]);
					LIGHT_CHANNEL(vertex->diffuse.c.green, intensity * d3_FloorLight[1] + d3_FloorAmbient[1]);
					LIGHT_CHANNEL(vertex->diffuse.c.blue, intensity * d3_FloorLight[2] + d3_FloorAmbient[2]);
				}
				vertex->diffuse.c.alpha = alpha;
				vertex->specular = vertex->diffuse.color;
			}
			position[0] = position[0] + d3_FloorAxisX[0];
			position[1] = position[1] + d3_FloorAxisX[1];
			position[2] = position[2] + d3_FloorAxisX[2];
		}
	}
	d3_ClassifyMeshClipFlags(
		chunk->clip_mask,
		(char*) chunk->water_vertices,
		count,
		(char*) chunk->water_faces,
		face_count
	);
	clip_planes = (D3_CLIP_PLANE_SET*) &d3_FrustumPlaneSets[chunk->clip_mask & 0x3f];
	if (d3_FogEnabled) {
		vertex = chunk->water_vertices;
		for (i = 0; i < count; i++, vertex++) {
			if (vertex->flags & 0x80) {
				inverse = 1.0f / vertex->z;
				vertex->screen_x = inverse * (vertex->x * d3_ProjectionDist) + d3_ViewportCenterX;
				vertex->screen_y = inverse * (vertex->y * d3_ProjectionScaleY) + d3_ViewportCenterY;
				vertex->inverse_z = inverse;
				fog = vertex->z;
				scale = vertex->y;
				intensity = vertex->x;
				g_fc294c = intensity * intensity + scale * scale + fog * fog;
				if (g_fc294c > d3_FogStartSquared) {
					fog = (sqrt(g_fc294c) - d3_FogStart) * d3_FogInvRange;
					if (255.0 < fog) {
						fog = 255.0;
					}
					fog = 255.0 - fog;
				}
				else {
					fog = 255.0;
				}
				vertex->fog = (unsigned char) fog;
			}
		}
	}
	else {
		vertex = chunk->water_vertices;
		for (i = 0; i < count; i++, vertex++) {
			if (vertex->flags & 0x80) {
				inverse = 1.0f / vertex->z;
				vertex->screen_x = inverse * (vertex->x * d3_ProjectionDist) + d3_ViewportCenterX;
				vertex->screen_y = inverse * (vertex->y * d3_ProjectionScaleY) + d3_ViewportCenterY;
				vertex->inverse_z = inverse;
			}
		}
	}
	g_fc7b60 += face_count;
	g_fc2dc4 += count;
	g_fe75b0 += count;
	limit = MIN(face_count, g_fe73f8 - g_fc2dcc);
	face = chunk->water_faces;
	for (i = 0; i < limit; i++, face++) {
		if (face->flags & 0x80) {
			material = (D3_FLOOR_MATERIAL*) floor->waterRegions.p + face->material;
			texture = (char*) material->active_texture;
			g_fc2dc8[1] = (int) face;
			if (texture != 0) {
				g_fc2dc8[0] = ((SCENE_RESOURCE*) texture - d3_TextureBank) + 1;
				*(unsigned int*) (texture + 0x54) = d3_CurrentTick;
			}
			else {
				g_fc2dc8[0] = 0;
			}
			face->texture = texture;
			face->clip_planes = clip_planes;
			face->u_scroll = material->u_scroll;
			face->v_scroll = material->v_scroll;
			g_fc2dc8 += 2;
			g_fc2dcc++;
		}
	}
}
#undef MIN
#undef MAX

/* ADDRESS: GOLD 0x004437f0 */
/* ADDRESS: GOLDDE 0x004437f0 */
unsigned char d3_UpdateFloorChunkLods(char* floor)
{
	char* cell;
	float* box;
	unsigned int y;
	unsigned int x;
	int count;
	unsigned char changed;
	float sum;
	float center[4];
	int k;
	int minLod;

	sum = 0.0f;
	count = 0;
	changed = 0;
	for (y = 0, cell = floor + 0x130; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			box = d3_BuildFloorChunkBounds(floor, cell - 0x50, x, y);
			cell[0x12] = d3_TestBoxAgainstFrustum(box, (float*) cell, (float*) (cell + 4));
			if (cell[0x12] & 0x40) {
				cell[0x0e] = 0;
			}
			else {
				*(float*) cell += 16.0f;
				cell[0x0e] = 1;
				*(float*) (cell + 4) += 16.0f;
				center[0] = box[0];
				center[1] = box[1];
				center[2] = box[2];
				for (k = 1; k < 8; k++) {
					center[0] += box[k * 20 + 0];
					center[1] += box[k * 20 + 1];
					center[2] += box[k * 20 + 2];
				}
				center[0] *= 0.125f;
				count++;
				center[1] *= 0.125f;
				center[2] *= 0.125f;
				*(float*) (cell - 0x50) = center[0];
				*(float*) (cell - 0x4c) = center[1];
				*(float*) (cell - 0x48) = center[2];
				*(float*) (cell - 4) =
					(float) sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				sum += *(float*) (cell - 4);
			}
			cell += 0x64;
		}
	}
	cell = floor + 0x13e;
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8;) {
			if ((unsigned char) cell[0] > 0) {
				cell[0] = ((unsigned char (*)(char*, char*, float, int))
							   d3_SelectFloorChunkLod)(floor, cell - 0x5e, sum, count);
				if ((unsigned char) cell[0] > 0) {
					if (x > 0) {
						if ((cell[0] == 4 && cell[-0x64] == 1) || (cell[0] == 1 && cell[-0x64] == 4)) {
							cell[0] = 2;
						}
					}
					if (y > 0) {
						if ((cell[0] == 4 && cell[-0x320] == 1) || (cell[0] == 1 && cell[-0x320] == 4)) {
							cell[0] = 2;
						}
					}
					minLod = 1 << (((D3_FLOOR_GOLD*) floor)->chunkRenderModeFlags & 0xf);
					if (minLod <= (unsigned char) cell[0]) {
						minLod = (unsigned char) cell[0];
					}
					cell[0] = (char) minLod;
				}
			}
			if (cell[0] != cell[1]) {
				changed = 1;
			}
			x++;
			cell += 0x64;
		}
	}
	return changed;
}

__inline static void copy0_d3_RenderFloor(void* dst, void* src, unsigned int len)
{
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (src);
		int copy_len_ = (int) (len);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, len         ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
#endif
}

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#undef MAX
#define MAX(a, b) ((a) < (b) ? (b) : (a))
/* ADDRESS: GOLD 0x004439e0 */
/* ADDRESS: GOLDDE 0x004439e0 */
void d3_RenderFloor(FLOOR* floor, unsigned char animate)
{
	unsigned int span;
	unsigned int side;
	unsigned int mask;
	unsigned char* heights;
	unsigned char* lights;
	unsigned char* textures;
	unsigned char changed;
	unsigned int row;
	unsigned int col;
	unsigned int step;
	unsigned int half;
	unsigned int variant;
	unsigned int nx;
	unsigned int ny;
	unsigned int x0;
	unsigned int y0;
	unsigned int x;
	unsigned int y;
	unsigned int i;
	unsigned int j;
	unsigned int cell;
	unsigned int row_cell;
	unsigned int count;
	unsigned int face_count;
	unsigned int edge1_cell;
	unsigned int edge2_cell;
	unsigned int edge3_cell;
	unsigned int edge4_cell;
	unsigned char light;
	unsigned char tile;
	unsigned char* subdivision;
	unsigned int offset;
	int channel;
	float intensity;
	float height;
	float scale;
	float edge_scale;
	float u;
	float v;
	float dx;
	float dy;
	float dz;
	float a[4];
	float b[4];
	float base[4];
	float position[4];
	float step_x[4];
	float step_y[4];
	double fog;
	double x_scale;
	char* texture;
	char* tile_cells;
	void* buffer;
	D3_FLOOR_CHUNK* chunk;
	D3_FLOOR_VERTEX* vertex;
	D3_FLOOR_VERTEX* upper;
	D3_FLOOR_VERTEX* lower;
	D3_FLOOR_FACE* face;
	D3_FLOOR_FACE* split_face;
	D3_FLOOR_FACE* new_face;
	D3_FLOOR_FACE_UV* uv;
	D3_FLOOR_SPLIT* split;
	D3_CLIP_PLANE_SET* clip_planes;

	if (g_633450 == 0 || d3_ActiveCamera == 0) {
		return;
	}
	span = floor->span;
	side = floor->side;
	lights = floor->lights;
	heights = floor->heights;
	textures = floor->textures;
	mask = floor->mask;
	if (floor->unlit) {
		d3_FloorAmbient[0] = 0.0f;
		d3_FloorAmbient[1] = 0.0f;
		d3_FloorAmbient[2] = 0.0f;
		d3_FloorHighlight[0] = 0.0f;
		d3_FloorHighlight[1] = 0.0f;
		d3_FloorHighlight[2] = 0.0f;
		d3_FloorLight[0] = 1.0f;
		d3_FloorLight[1] = 1.0f;
		d3_FloorLight[2] = 1.0f;
	}
	else {
		d3_FloorAmbient[0] = d3_SceneAmbientColor.x;
		d3_FloorAmbient[1] = d3_SceneAmbientColor.y;
		d3_FloorAmbient[2] = d3_SceneAmbientColor.z;
		d3_FloorHighlight[0] = d3_SceneLightingVec.x;
		d3_FloorHighlight[1] = d3_SceneLightingVec.y;
		d3_FloorHighlight[2] = d3_SceneLightingVec.z;
		d3_FloorLight[0] = floor->light[0];
		d3_FloorLight[1] = floor->light[1];
		d3_FloorLight[2] = floor->light[2];
	}
	dx = floor->position[0] - *(float*) (d3_ActiveCamera + 0x4c);
	dy = floor->position[1] - *(float*) (d3_ActiveCamera + 0x50);
	dz = floor->position[2] - *(float*) (d3_ActiveCamera + 0x54);
	TO_VIEW(d3_FloorOrigin, dx, dy, dz);
	ROTATE(d3_FloorAxisX, floor->axis_x, (float*) (d3_ActiveCamera + 0x18c));
	ROTATE(d3_FloorAxisY, floor->axis_y, (float*) (d3_ActiveCamera + 0x18c));
	ROTATE(d3_FloorAxisZ, floor->axis_z, (float*) (d3_ActiveCamera + 0x18c));
	if (floor->geometry_changed) {
		changed = d3_UpdateFloorChunkLods((char*) floor);
		for (row = 0; row < 8; row++) {
			y0 = row * span;
			for (col = 0; col < 8; col++) {
				chunk = &floor->chunks[row][col];
				x0 = col * span;
				step = chunk->step;
				if (step == 0) {
					chunk->face_count = 0;
					chunk->vertex_count = 0;
					continue;
				}
				half = step >> 1;
				/* Native multiplies [1] by a separate float copy; the spelling of that copy is inferred. */
				x_scale = x0;
				a[0] = x_scale * d3_FloorAxisX[0];
				a[1] = (float) x_scale * d3_FloorAxisX[1];
				a[2] = x_scale * d3_FloorAxisX[2];
				scale = (float) y0;
				VEC_SCALE(b, scale, d3_FloorAxisY);
				a[0] = a[0] + b[0];
				a[1] = a[1] + b[1];
				a[2] = a[2] + b[2];
				base[0] = d3_FloorOrigin[0] + a[0];
				base[1] = d3_FloorOrigin[1] + a[1];
				base[2] = d3_FloorOrigin[2] + a[2];
				count = span / step + 1;
				nx = col == 7 ? count - 4 / step : count;
				ny = row == 7 ? count - 4 / step : count;
				if (chunk->previous_step != chunk->step || changed) {
					chunk->vertex_count = ny * nx;
				}
				scale = (float) step;
				VEC_SCALE(step_x, scale, d3_FloorAxisX);
				VEC_SCALE(step_y, scale, d3_FloorAxisY);
				vertex = chunk->vertices;
				row_cell = (y0 * side + x0) & mask;
				for (y = 0; y < ny; y++) {
					{
						position[0] = base[0];
						position[1] = base[1];
						position[2] = base[2];
						cell = row_cell;
						for (x = 0; x < nx; x++) {
							{
								height = (float) heights[cell];
								VEC_SCALE(a, height, d3_FloorAxisZ);
								vertex->x = position[0] + a[0];
								vertex->y = position[1] + a[1];
								vertex->z = position[2] + a[2];
								LIGHT_VERTEX(vertex, lights[cell]);
								VEC_ADD(position, position, step_x);
								cell = (cell + step) & mask;
								vertex++;
							}
						}
						VEC_ADD(base, base, step_y);
						row_cell = (row_cell + step * side) & mask;
					}
				}
				if (step > 0 && changed) {
					chunk->face_count = 0;
					vertex = chunk->vertices;
					face = chunk->faces;
					cell = (y0 / step * floor->side / step + x0 / step) & floor->mask;
					subdivision = floor->subdivision[half];
					for (i = 0; i < ny - 1; i++) {
						for (j = 0; j < nx - 1; j++) {
							tile = subdivision[cell + j];
							if (tile & 0x40) {
								variant = d3_FloorNoise[(i + y0) & 0xff][(j + x0) & 0xff] & 0x3f;
							}
							else {
								variant = 0;
							}
							texture = (char*) d3_AcquireFloorTileTexture(
								textures,
								side,
								x0 + j * step,
								y0 + i * step,
								step,
								(int) ((char*) floor + 0x30)
							);
							upper = &vertex[i * nx + j];
							lower = &vertex[(i + 1) * nx + j];
							if (tile & 0x80) {
								face[0].diagonal = 0;
								face[0].texture = face[1].texture = texture;
								offset = variant * sizeof(d3_FloorTileUvs[0]);
								face[0].vertices[0] = lower;
								face[0].vertices[1] = upper;
								face[0].vertices[2] = upper + 1;
								face[1].vertices[0] = upper + 1;
								face[1].vertices[1] = lower + 1;
								face[1].vertices[2] = lower;
								face[0].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 0);
								face[1].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 24);
								face += 2;
								chunk->face_count += 2;
							}
							else {
								face[0].diagonal = 1;
								face[0].texture = face[1].texture = texture;
								offset = variant * sizeof(d3_FloorTileUvs[0]);
								face[0].vertices[0] = upper;
								face[0].vertices[1] = lower + 1;
								face[0].vertices[2] = lower;
								face[1].vertices[0] = upper;
								face[1].vertices[1] = upper + 1;
								face[1].vertices[2] = lower + 1;
								face[0].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 48);
								face[1].uv = (D3_FLOOR_FACE_UV*) ((char*) d3_FloorTileUvs + offset + 72);
								face += 2;
								chunk->face_count += 2;
							}
						}
						cell += floor->side / step;
					}
				}
			}
		}
		for (row = 0; row < 8; row++) {
			for (col = 0; col < 8; col++) {
				if (floor->chunks[row][col].step != 0 && changed) {
					step = floor->chunks[row][col].step;
					half = step >> 1;
					count = span / step + 1;
					nx = col == 7 ? count - 4 / step : count;
					ny = row == 7 ? count - 4 / step : count;
					x0 = col * span;
					y0 = row * span;
					floor->chunks[row][col].uv_count = 0;
					floor->chunks[row][col].split_count = 0;
					split = floor->chunks[row][col].splits;
					if (col < 7 && floor->chunks[row][col + 1].step > 0 && floor->chunks[row][col + 1].step < step) {
						VEC_SCALE(a, (float) (x0 + span), d3_FloorAxisX);
						VEC_ADD(a, a, d3_FloorOrigin);
						VEC_SCALE(b, (float) (y0 + half), d3_FloorAxisY);
						VEC_ADD(a, a, b);
						scale = (float) step;
						VEC_SCALE(step_y, scale, d3_FloorAxisY);
						edge1_cell = ((y0 + half) * side + x0 + span) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs;
						face = floor->chunks[row][col].faces + (nx - 2) * 2;
						for (i = 0; i < ny - 1; i++, face += (nx - 1) * 2) {
							if (face->vertices[0] != 0) {
								split_face = face + 1;
								height = (float) heights[edge1_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0 + span;
								split->y = y0 + half + i * step;
								LIGHT_VERTEX(vertex, lights[edge1_cell]);
								copy0_d3_RenderFloor(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
								if (face->diagonal) {
									u = (uv->u1 + uv->u2) * 0.5f;
									v = (uv->v1 + uv->v2) * 0.5f;
									uv->u2 = u;
									uv->v2 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[2] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								else {
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[0] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_y);
							edge1_cell += step * side;
						}
					}
					if (col > 0 && floor->chunks[row][col - 1].step > 0 && floor->chunks[row][col - 1].step < step) {
						/* As above, [1] uses its own float copy. */
						x_scale = x0;
						a[0] = x_scale * d3_FloorAxisX[0];
						a[1] = (float) x_scale * d3_FloorAxisX[1];
						a[2] = x_scale * d3_FloorAxisX[2];
						VEC_ADD(a, a, d3_FloorOrigin);
						VEC_SCALE(b, (float) (y0 + half), d3_FloorAxisY);
						VEC_ADD(a, a, b);
						scale = (float) step;
						VEC_SCALE(step_y, scale, d3_FloorAxisY);
						edge2_cell = ((y0 + half) * side + x0) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs + floor->chunks[row][col].uv_count;
						face = floor->chunks[row][col].faces;
						for (i = 0; i < ny - 1; i++, face += (nx - 1) * 2) {
							if (face->vertices[0] != 0) {
								split_face = face;
								height = (float) heights[edge2_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0;
								split->y = y0 + half + i * step;
								LIGHT_VERTEX(vertex, lights[edge2_cell]);
								*uv = *face->uv;
								if (face->diagonal) {
									u = (uv->u2 + uv->u0) * 0.5f;
									v = (uv->v2 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->vertices[0] = vertex;
									face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u2 = u;
									uv->v2 = v;
									new_face->vertices[2] = vertex;
								}
								else {
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->vertices[0] = vertex;
									face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_y);
							edge2_cell += step * side;
						}
					}
					if (row > 0 && floor->chunks[row - 1][col].step > 0 && floor->chunks[row - 1][col].step < step) {
						VEC_SCALE(a, (float) (x0 + (step >> 1)), d3_FloorAxisX);
						VEC_ADD(a, a, d3_FloorOrigin);
						scale = (float) y0;
						VEC_SCALE(b, scale, d3_FloorAxisY);
						VEC_ADD(a, a, b);
						edge_scale = (float) step;
						VEC_SCALE(step_x, edge_scale, d3_FloorAxisX);
						edge3_cell = (y0 * side + x0 + half) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs + floor->chunks[row][col].uv_count;
						face = floor->chunks[row][col].faces;
						for (i = 0; i < nx - 1; i++, face += 2) {
							if (face->vertices[0] != 0) {
								height = (float) heights[edge3_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0 + half + i * step;
								split->y = y0;
								LIGHT_VERTEX(vertex, lights[edge3_cell]);
								if (face->diagonal) {
									split_face = face + 1;
									copy0_d3_RenderFloor(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[0] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								else {
									split_face = face;
									copy0_d3_RenderFloor(uv, face->uv, sizeof(D3_FLOOR_FACE_UV));
									u = (uv->u1 + uv->u2) * 0.5f;
									v = (uv->v1 + uv->v2) * 0.5f;
									uv->u2 = u;
									uv->v2 = v;
									copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->uv = uv;
									face->vertices[2] = vertex;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_x);
							edge3_cell += step;
						}
					}
					if (row < 7 && floor->chunks[row + 1][col].step > 0 && floor->chunks[row + 1][col].step < step) {
						VEC_SCALE(a, (float) (x0 + (step >> 1)), d3_FloorAxisX);
						VEC_ADD(a, a, d3_FloorOrigin);
						VEC_SCALE(b, (float) (y0 + span), d3_FloorAxisY);
						VEC_ADD(a, a, b);
						edge_scale = (float) step;
						VEC_SCALE(step_x, edge_scale, d3_FloorAxisX);
						edge4_cell = ((y0 + span) * side + x0 + half) & mask;
						vertex = floor->chunks[row][col].vertices + floor->chunks[row][col].vertex_count;
						new_face = floor->chunks[row][col].faces + floor->chunks[row][col].face_count;
						uv = floor->chunks[row][col].uvs + floor->chunks[row][col].uv_count;
						face = floor->chunks[row][col].faces + (ny - 2) * (nx - 1) * 2;
						for (i = 0; i < nx - 1; i++, face += 2) {
							if (face->vertices[0] != 0) {
								height = (float) heights[edge4_cell];
								VEC_SCALE(b, height, d3_FloorAxisZ);
								vertex->x = b[0] + a[0];
								vertex->y = b[1] + a[1];
								vertex->z = b[2] + a[2];
								split->vertex = vertex;
								split->x = x0 + half + i * step;
								split->y = y0 + span;
								LIGHT_VERTEX(vertex, lights[edge4_cell]);
								split_face = face->diagonal ? face : face + 1;
								copy0_d3_RenderFloor(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
								u = (uv->u1 + uv->u2) * 0.5f;
								v = (uv->v1 + uv->v2) * 0.5f;
								uv->u2 = u;
								uv->v2 = v;
								copy0_d3_RenderFloor(new_face, split_face, sizeof(D3_FLOOR_FACE));
								split_face->vertices[2] = vertex;
								split_face->uv = uv;
								floor->chunks[row][col].uv_count++;
								uv++;
								copy0_d3_RenderFloor(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
								new_face->uv = uv;
								uv->u1 = u;
								uv->v1 = v;
								new_face->vertices[1] = vertex;
								new_face->f18 = 16.0f;
								floor->chunks[row][col].uv_count++;
								uv++;
								new_face++;
								floor->chunks[row][col].face_count++;
								vertex++;
								floor->chunks[row][col].vertex_count++;
								split++;
								floor->chunks[row][col].split_count++;
							}
							VEC_ADD(a, a, step_x);
							edge4_cell += step;
						}
					}
				}
				else if (floor->chunks[row][col].step > 0 && floor->chunks[row][col].split_count > 0 && !changed) {
					split = floor->chunks[row][col].splits;
					for (i = 0; i < floor->chunks[row][col].split_count; i++) {
						height = (float) heights[split->y * side + split->x];
						VEC_MADD(a, (float) split->x, d3_FloorAxisX, d3_FloorOrigin);
						VEC_MADD(b, (float) split->y, d3_FloorAxisY, a);
						split->vertex->x = height * d3_FloorAxisZ[0] + b[0];
						split->vertex->y = height * d3_FloorAxisZ[1] + b[1];
						split->vertex->z = height * d3_FloorAxisZ[2] + b[2];
						split++;
					}
				}
				floor->chunks[row][col].previous_step = floor->chunks[row][col].step;
			}
		}
		for (row = 0; row < 8; row++) {
			for (col = 0; col < 8; col++) {
				if (floor->chunks[row][col].step == 0) {
					continue;
				}
				count = floor->chunks[row][col].vertex_count;
				face_count = floor->chunks[row][col].face_count;
				d3_ClassifyMeshClipFlags(
					floor->chunks[row][col].clip_mask,
					(char*) floor->chunks[row][col].vertices,
					count,
					(char*) floor->chunks[row][col].faces,
					face_count
				);
				if (d3_FogEnabled) {
					vertex = floor->chunks[row][col].vertices;
					for (i = 0; i < count; i++, vertex++) {
						if (vertex->flags & 0x80) {
							height = 1.0f / vertex->z;
							vertex->screen_x = height * vertex->x * d3_ProjectionDist + d3_ViewportCenterX;
							u = height * vertex->y;
							u *= d3_ProjectionScaleY;
							u += d3_ViewportCenterY;
							vertex->screen_y = u;
							vertex->inverse_z = height;
							g_fc294c = vertex->x * vertex->x + vertex->y * vertex->y + vertex->z * vertex->z;
							if (g_fc294c > d3_FogStartSquared) {
								fog = (sqrt(g_fc294c) - d3_FogStart) * d3_FogInvRange;
								if (255.0 < fog) {
									fog = 255.0;
								}
								fog = 255.0 - fog;
							}
							else {
								fog = 255.0;
							}
							vertex->fog = (unsigned char) fog;
						}
					}
				}
				else {
					vertex = floor->chunks[row][col].vertices;
					for (i = 0; i < count; i++, vertex++) {
						if (vertex->flags & 0x80) {
							height = 1.0f / vertex->z;
							vertex->screen_x = height * vertex->x * d3_ProjectionDist + d3_ViewportCenterX;
							vertex->screen_y = height * vertex->y * d3_ProjectionScaleY + d3_ViewportCenterY;
							vertex->inverse_z = height;
						}
					}
				}
				face = floor->chunks[row][col].faces;
				for (i = 0; i < face_count; i++, face++) {
					if (face->flags & 0x80) {
						vertex = face->vertices[0];
						upper = face->vertices[1];
						lower = face->vertices[2];
						if ((vertex->flags | upper->flags | lower->flags) & 0x10) {
							face->flags |= 0x40;
						}
						else if (
							(vertex->screen_x - upper->screen_x) * (vertex->screen_y - lower->screen_y) <
							(vertex->screen_x - lower->screen_x) * (vertex->screen_y - upper->screen_y)
						) {
							face->flags &= 0x7f;
						}
						else {
							face->flags &= 0xbf;
						}
					}
				}
			}
		}
		floor->geometry_changed = 0;
	}
	if (animate) {
		d3_UpdateAnimatedFloorMaterials(
			(*(unsigned int*) &gm_GameTicks),
			floor->water_region_count,
			floor->water_regions
		);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			chunk = &floor->chunks[row][col];
			if (chunk->step == 0) {
				continue;
			}
			d3_FrameMinDepth = MIN(chunk->min_depth, d3_FrameMinDepth);
			d3_FrameMaxDepth = MAX(chunk->max_depth, d3_FrameMaxDepth);
			clip_planes = (D3_CLIP_PLANE_SET*) &d3_FrustumPlaneSets[chunk->clip_mask & 0x3f];
			face_count = chunk->face_count;
			count = chunk->vertex_count;
			g_fc7b60 += face_count;
			g_fc2dc4 += count;
			g_fe75b0 += count;
			count = g_fe73f8 - g_fc2dcc;
			if (face_count < count) {
				count = face_count;
			}
			face = chunk->faces;
			for (i = 0; i < count; i++, face++) {
				if (face->flags & 0x80) {
					texture = face->texture;
					if (texture != 0 && texture[0] == '*') {
						tile_cells = *(char**) (texture + 0x4c);
						if (tile_cells[0x40] == 0) {
							*(int*) (texture + 0x58) = 0;
							if (*(void**) (texture + 0x60) == 0) {
								d3_EnsureTextureSurface(texture);
							}
							buffer = d3_LockSurface(*(void**) (texture + 0x60), 0x20);
							if (buffer != 0) {
								d3_BlitFloorTileCells(buffer, tile_cells + 0x10);
								d3_UnlockSurface(*(void**) (texture + 0x60));
								if (g_63373c) {
									d3_BuildTextureMipMaps(*(void**) (texture + 0x60), 0);
								}
								tile_cells[0x40] = 1;
							}
						}
					}
					g_fc2dc8[1] = (int) face;
					if (texture != 0) {
						g_fc2dc8[0] = ((SCENE_RESOURCE*) texture - d3_TextureBank) + 1;
						*(unsigned int*) (texture + 0x54) = d3_CurrentTick;
					}
					else {
						g_fc2dc8[0] = 0;
					}
					face->clip_planes = clip_planes;
					g_fc2dc8 += 2;
					g_fc2dcc++;
				}
			}
			d3_PrepareFloorWaterBatch((D3_FLOOR_GOLD*) floor, chunk);
		}
	}
}
#undef MAX
#undef MIN

/* ADDRESS: GOLD 0x00446180 */
/* ADDRESS: GOLDDE 0x00446180 */
int d3_BuildFloorTileTextures(D3_FLOOR_GOLD* floor)
{
	int created;
	unsigned int size;
	unsigned int grid_side;
	unsigned char* texture_map;
	unsigned int row;
	unsigned int column;
	D3_FLOOR_CHUNK* chunk;
	unsigned int step;
	unsigned int nx;
	unsigned int ny;
	unsigned int x;
	unsigned int y;
	unsigned int base_x;
	unsigned int base_y;
	char* resource;
	char* description;
	void* buffer;

	created = 0;
	if (g_633450 == 0 || *(int*) &d3_ActiveCamera == 0) {
		return 0;
	}
	size = floor->floorCellSpan.u32;
	grid_side = floor->heightGridSide.u32;
	texture_map = floor->textureMap;
	d3_UpdateFloorChunkLods((char*) floor);
	for (row = 0; row < 8; row++) {
		for (column = 0; column < 8; column++) {
			base_x = column * size;
			base_y = row * size;
			chunk = &floor->chunks[row][column];
			if (chunk->step == 0) {
				if (floor->renderFlags.u8 & 0x1c) {
					step = (floor->renderFlags.u8 >> 2) & 7;
				}
				else {
					step = 1;
				}
			}
			else {
				step = chunk->step;
			}
			if (step != 0) {
				ny = size / step + 1;
				/* Assigning nx in both arms keeps column in esi. */
				nx = column == 7 ? ny - 4 / step : ny;
				if (row == 7) {
					ny -= 4 / step;
				}
				for (y = 0; y < ny - 1; y++) {
					for (x = 0; x < nx - 1; x++) {
						resource = (char*) d3_AcquireFloorTileTexture(
							texture_map,
							grid_side,
							base_x + x * step,
							base_y + y * step,
							step,
							(int) floor->pad_30
						);
						if (resource != 0 && *resource == 0x2a) {
							description = *(char**) (resource + 0x4c);
							if (description[0x40] == 0) {
								*(int*) (resource + 0x58) = 0;
								if (*(void**) (resource + 0x60) == 0) {
									d3_EnsureTextureSurface(resource);
								}
								buffer = d3_LockSurface(*(void**) (resource + 0x60), 0x20);
								if (buffer != 0) {
									d3_BlitFloorTileCells(buffer, description + 0x10);
									d3_UnlockSurface(*(void**) (resource + 0x60));
									if (g_63373c != 0) {
										d3_BuildTextureMipMaps(*(void**) (resource + 0x60), 0);
									}
									description[0x40] = 1;
									created++;
								}
							}
							if ((*(unsigned char*) (resource + 0x68) & 0x80) == 0) {
								d3_PrecacheTexture(*(void**) (resource + 0x64));
								*(unsigned char*) (resource + 0x68) |= 0x80;
							}
						}
					}
				}
			}
		}
	}
	return created;
}

#endif

#if !defined(REBREW_GOLD)
static const float flt_255_0 = 255.0f;

#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
/* ADDRESS: GOLDTL 0x00440870 */
/* ADDRESS: GOLDDETL 0x00439230 */
void d3_RenderFloorCellWater(char* floor, void* cellArg)
{
	D3_FLOOR_CELL* cell = (D3_FLOOR_CELL*) cellArg;
	char* o;
	char* water_spans;
	char* height_map;
	char* patch_record;
	char* material;
	char* texture_record;
	int* span_end_field;
	int* span_row_field;
	int draw_index;
	int span_column;
	int a;
	int row;
	int rowbase;
	int height_map_stride;
	int height_map_mask;
	int bd;
	int idx;
	unsigned char lighting_sample;
	int patch_row_index;
	int last_column;
	int red;
	int green;
	int blue;
	unsigned int col;
	float cell_normal[4];
	float vertex_position[4];
	float h2;
	float height_sample;
	float f;
	float d;
	float shade;

	if (floor == 0 || cell == 0 || cell->visible == 0 || cell->waterCellEnabled == 0 || cell->indexBuffer == 0 ||
		cell->vertexBuffer == 0) {
		return;
	}
	cell_normal[0] = d3_FloorCellAxisZ[0];
	cell_normal[1] = d3_FloorCellAxisZ[1];
	cell_normal[2] = d3_FloorCellAxisZ[2];
	d3_NormalizeVector(cell_normal);
	height_map_stride = *(int*) floor;
	height_map_mask = *(int*) (floor + 0xc);
	height_map = *(char**) (floor + 0x18);
	d = 0.5f - (float) fabs(
				   d3_UnitAxisVectors[2] * cell_normal[2] + d3_UnitAxisVectors[1] * cell_normal[1] +
				   d3_UnitAxisVectors[0] * cell_normal[0]
			   );
	((IDev*) cell->vertexBuffer)->v->Lock((IDev*) cell->vertexBuffer, 0, 0, (void**) &o, 0x2000);
	water_spans = (char*) cell->waterSpanMap;
	span_row_field = (int*) (water_spans + 4);
	if (*span_row_field >= 0) {
		span_end_field = (int*) (water_spans + 12);
		do {
			a = span_end_field[-2];
			row = *((unsigned char*) span_end_field + 4);
			vertex_position[0] = a * *(float*) (floor + 0x70);
			vertex_position[1] = a * *(float*) (floor + 0x74);
			vertex_position[2] = a * *(float*) (floor + 0x78);
			shade = (float) span_end_field[-1];
			vertex_position[0] = vertex_position[0] + shade * *(float*) (floor + 0x60);
			vertex_position[1] = vertex_position[1] + shade * *(float*) (floor + 0x64);
			vertex_position[2] = vertex_position[2] + shade * *(float*) (floor + 0x68);
			rowbase = (a & height_map_mask) * height_map_stride;
			patch_record = (char*) ((D3_FLOOR_TL*) floor)->waterRegions + row * sizeof(D3_FLOOR_MATERIAL);
			bd = ((D3_FLOOR_MATERIAL*) patch_record)->brightness_base;
			h2 = d * ((D3_FLOOR_MATERIAL*) patch_record)->brightness_scale + (float) bd;
			patch_row_index = a & 3;
			if ((((D3_FLOOR_MATERIAL*) patch_record)->water_render_flags & 1) != 0) {
				for (span_column = span_end_field[-1]; span_column <= *span_end_field; span_column++) {
					idx = (span_column & height_map_mask) + rowbase;
					height_sample = *((unsigned char*) height_map + idx);
					*(float*) o = vertex_position[0] + WATER_WAVE(0);
					*(float*) (o + 4) = height_sample * *(float*) (floor + 0x84) + WATER_WAVE(1) + vertex_position[1];
					*(float*) (o + 8) = vertex_position[2] + WATER_WAVE(2);
					col = (int) MIN(255.0f, MAX(0.0f, h2 + WATER_WAVE(3)));
					*(unsigned int*) (o + 0xc) = ((col | 0xffffff00) << 8 | (col & 0xff)) << 8 | (col & 0xff);
					*(float*) (o + 0x10) = (float) span_column + ((D3_FLOOR_MATERIAL*) patch_record)->u_scroll;
					*(float*) (o + 0x14) = (float) span_end_field[-2] + ((D3_FLOOR_MATERIAL*) patch_record)->v_scroll;
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			else {
				for (span_column = span_end_field[-1]; span_column <= *span_end_field; span_column++) {
					idx = (span_column & height_map_mask) + rowbase;
					height_sample = *((unsigned char*) height_map + idx);
					*(float*) o = vertex_position[0] + WATER_WAVE(0);
					*(float*) (o + 4) = height_sample * *(float*) (floor + 0x84) + WATER_WAVE(1) + vertex_position[1];
					*(float*) (o + 8) = vertex_position[2] + WATER_WAVE(2);
					col = (int) MIN(255.0f, MAX(0.0f, h2 + WATER_WAVE(3)));
					lighting_sample = *((unsigned char*) ((D3_FLOOR_TL*) floor)->lightMask + idx);
					shade = (float) (unsigned char) (lighting_sample & 0x7f) * 2.0f;
					if ((lighting_sample & 0x80) != 0) {
						d3_FloatToInt(
							&red,
							d3_SceneLightingVec.x + (shade * *(float*) (floor + 0x90) + d3_SceneAmbientColor.x)
						);
						if ((unsigned int) red > 0xff) {
							red = 0xff;
						}
						d3_FloatToInt(
							&green,
							d3_SceneLightingVec.y + (shade * *(float*) (floor + 0x94) + d3_SceneAmbientColor.y)
						);
						if ((unsigned int) green > 0xff) {
							green = 0xff;
						}
						d3_FloatToInt(
							&blue,
							d3_SceneLightingVec.z + (shade * *(float*) (floor + 0x98) + d3_SceneAmbientColor.z)
						);
						if ((unsigned int) blue > 0xff) {
							blue = 0xff;
						}
					}
					else {
						d3_FloatToInt(&red, shade * *(float*) (floor + 0x90) + d3_SceneAmbientColor.x);
						red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
						d3_FloatToInt(&green, shade * *(float*) (floor + 0x94) + d3_SceneAmbientColor.y);
						green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
						d3_FloatToInt(&blue, shade * *(float*) (floor + 0x98) + d3_SceneAmbientColor.z);
						blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
					}
					*(unsigned int*) (o + 0xc) = ((col << 8 | (red & 0xff)) << 8 | (green & 0xff)) << 8 | (blue & 0xff);
					*(float*) (o + 0x10) = (float) span_column + ((D3_FLOOR_MATERIAL*) patch_record)->u_scroll;
					*(float*) (o + 0x14) = (float) *span_row_field + ((D3_FLOOR_MATERIAL*) patch_record)->v_scroll;
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			span_end_field = (int*) ((char*) span_end_field + 20);
			span_row_field = (int*) ((char*) span_end_field - 8);
		} while (*span_row_field >= 0);
	}
	((IDev*) cell->vertexBuffer)->v->Unlock((IDev*) cell->vertexBuffer);
	d3_FrameFaceCount += cell->waterFaceCount;
	d3_RenderedFaceCount += cell->waterFaceCount;
	d3_FrameVertexCount += cell->waterVertexCount;
	d3_RenderedVertexCount += cell->waterVertexCount;
	((IDev*) d3_Direct3DDevice8)->v->SetVertexShader(d3_Direct3DDevice8, 0x142);
	((IDev*) d3_Direct3DDevice8)->v->SetStreamSource(d3_Direct3DDevice8, 0, cell->vertexBuffer, 0x18);
	((IDev*) d3_Direct3DDevice8)->v->SetIndices(d3_Direct3DDevice8, cell->indexBuffer, 0);
	for (draw_index = 0; draw_index < cell->waterDrawRecordCount; draw_index++) {
		material = *(char**) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 0x10);
		texture_record = (char*) ((D3_FLOOR_MATERIAL*) material)->active_texture;
		d3_SetRenderMaterialState(
			((D3_FLOOR_MATERIAL*) material)->brightness_base,
			((D3_FLOOR_MATERIAL*) material)->water_render_flags & 1,
			0,
			(((D3_FLOOR_MATERIAL*) material)->water_render_flags >> 1) & 1,
			0
		);
		((IDev*) d3_Direct3DDevice8)->v->SetRenderState(d3_Direct3DDevice8, 0x2f, 0);
		((IDev*) d3_Direct3DDevice8)->v->SetTexture(d3_Direct3DDevice8, 0, *(int*) (texture_record + 0x50));
		((IDev*) d3_Direct3DDevice8)
			->v->DrawIndexedPrimitive(
				d3_Direct3DDevice8,
				4,
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14),
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 4),
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 8),
				*(int*) ((char*) cell->waterDrawRecords + draw_index * 0x14 + 0xc)
			);
	}
}
#undef MIN
#undef MAX

/* ADDRESS: GOLDDETL 0x00439930 */
void d3_RenderWaterFloorCells(char* floor, char update_animated_materials)
{
	float floor_transform[16];
	Cell_d3_RenderWaterFloorCells(*cells)[8];
	int cell_row;
	int cell_column;

	D3DXMatrixTranslation(
		floor_transform,
		*(float*) (floor + 0x50) - *(float*) ((d3_ActiveCamera) + 0x4c),
		*(float*) (floor + 0x54) - *(float*) ((d3_ActiveCamera) + 0x50),
		*(float*) (floor + 0x58) - *(float*) ((d3_ActiveCamera) + 0x54)
	);
	D3DXMatrixMultiply(floor_transform, floor_transform, (float*) ((d3_ActiveCamera) + 0x18c));
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x100, floor_transform);
	if (update_animated_materials != 0) {
		d3_UpdateAnimatedFloorMaterials(
			gm_GameTicks,
			((D3_FLOOR_TL*) floor)->waterRegionCount,
			(char*) ((D3_FLOOR_TL*) floor)->waterRegions
		);
	}
	cells = (Cell_d3_RenderWaterFloorCells(*)[8])(floor + 0xa0);
	for (cell_row = 0; cell_row < 8; cell_row++) {
		for (cell_column = 0; cell_column < 8; cell_column++) {
			if (cells[cell_row][cell_column].water_surface_enabled != 0) {
				d3_RenderFloorCellWater(floor, &cells[cell_row][cell_column]);
			}
		}
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, 0x10);
}

/* ADDRESS: GOLDTL 0x00441050 */
/* Recomputes the two cached shadow boxes of an entity from the eight
 * surrounding placements and sums the visibility/occupancy callbacks of the
 * 8x8 cell grid. Returns the number of lit cells. */
/* ADDRESS: GOLDDETL 0x00439a10 */
int d3_UpdateFloorVisibility(D3_FLOOR_TL* floor)
{
	typedef struct {
		unsigned char lo : 6;
		unsigned char b6 : 1;
		unsigned char b7 : 1;
	} ClipResult;
	typedef struct {
		void* pad_0[4];
		D3_MESH_QUERY_FN getNumFaces;    /* +0x10 */
		D3_MESH_QUERY_FN getNumVertices; /* +0x14 */
	} D3C_87_MeshVtbl;
	typedef struct {
		D3C_87_MeshVtbl* v;
	} Mesh;
	typedef struct {
		Mesh* a;
		Mesh* b;
		unsigned char pad_8[0x2c];
	} CellPart;
	typedef struct {
		unsigned char pad_0[0x14];
		CellPart parts[8]; /* +0x014 */
		unsigned char pad_1b4[0xc];
		float center[3]; /* +0x1c0 */
		unsigned char pad_1cc[0x10];
		float distance; /* +0x1dc */
		float minDepth; /* +0x1e0 */
		float maxDepth; /* +0x1e4 */
		unsigned char pad_1e8[0x6];
		unsigned char visible; /* +0x1ee */
		unsigned char pad_1ef[0x2];
		ClipResult clip; /* +0x1f1 */
		unsigned char pad_1f2[0x2];
	} VisCell;
	typedef struct {
		unsigned char pad_0[0xa0];
		VisCell cells[8][8]; /* +0x0a0 */
	} FloorCells;
#define CELL cell
#define TESTBOX ((ClipResult (*)(float*, float*, float*)) d3_TestBoxAgainstFrustum)
#define PROJECT ((float* (*)(D3_FLOOR_TL*, VisCell*, int, int) ) d3_ProjectFloorCellBounds)
	float* m;
	float* p;
	VisCell* cell;
	int count;
	float center[4];
	unsigned int i;
	unsigned int j;
	int k;

	m = (float*) d3_ActiveCamera;
	center[0] = floor->floorOriginX.f32 - m[0x13];
	center[1] = floor->floorOriginY.f32 - m[0x14];
	center[2] = floor->floorOriginZ.f32 - m[0x15];
	count = 0;
	d3_FloorCellOriginX = center[1] * m[0x67] + center[2] * m[0x6b] + center[0] * m[0x63];
	d3_FloorCellOriginY = center[0] * m[0x64] + center[1] * m[0x68] + center[2] * m[0x6c];
	d3_FloorCellOriginZ = center[1] * m[0x69] + center[2] * m[0x6d] + center[0] * m[0x65];
	d3_FloorCellAxisXX = floor->cellXAxisY * m[0x67] + floor->cellXAxisZ * m[0x6b] + m[0x63] * floor->cellXAxisX.f32;
	d3_FloorCellAxisXY = m[0x64] * floor->cellXAxisX.f32 + m[0x68] * floor->cellXAxisY + m[0x6c] * floor->cellXAxisZ;
	d3_FloorCellAxisXZ = floor->cellXAxisY * m[0x69] + floor->cellXAxisZ * m[0x6d] + m[0x65] * floor->cellXAxisX.f32;
	d3_FloorCellAxisYX = floor->cellYAxisY * m[0x67] + floor->cellYAxisZ.f32 * m[0x6b] + m[0x63] * floor->cellYAxisX;
	d3_FloorCellAxisYY = m[0x64] * floor->cellYAxisX + m[0x68] * floor->cellYAxisY + m[0x6c] * floor->cellYAxisZ.f32;
	d3_FloorCellAxisYZ = floor->cellYAxisY * m[0x69] + floor->cellYAxisZ.f32 * m[0x6d] + m[0x65] * floor->cellYAxisX;
	d3_FloorCellAxisZ[0] = floor->cellZAxisY.f32 * m[0x67] + floor->cellZAxisZ * m[0x6b] + m[0x63] * floor->cellZAxisX;
	d3_FloorCellAxisZ[1] = m[0x64] * floor->cellZAxisX + m[0x68] * floor->cellZAxisY.f32 + m[0x6c] * floor->cellZAxisZ;
	d3_FloorCellAxisZ[2] = floor->cellZAxisY.f32 * m[0x69] + floor->cellZAxisZ * m[0x6d] + m[0x65] * floor->cellZAxisX;
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			cell = &((FloorCells*) floor)->cells[i][j];
			p = PROJECT(floor, CELL, j, i);
			CELL->clip = TESTBOX(p, &CELL->minDepth, &CELL->maxDepth);
			if (CELL->clip.b6) {
				CELL->visible = 0;
			}
			else {
				CELL->visible = 1;
				center[0] = p[0];
				center[1] = p[1];
				center[2] = p[2];
				for (k = 1; k < 8; k++) {
					center[0] += p[k * 20];
					center[1] += p[k * 20 + 1];
					center[2] += p[k * 20 + 2];
				}
				center[0] *= 0.125f;
				count++;
				center[1] *= 0.125f;
				center[2] *= 0.125f;
				CELL->center[0] = center[0];
				CELL->center[1] = center[1];
				CELL->center[2] = center[2];
				center[3] = sqrt(center[2] * center[2] + center[1] * center[1] + center[0] * center[0]);
				CELL->distance = center[3];
			}
			for (k = 0; k < 8; k++) {
				if (CELL->parts[k].b != 0) {
					if (CELL->visible > 0) {
						d3_RenderedVertexCount += CELL->parts[k].b->v->getNumVertices(CELL->parts[k].b);
						d3_RenderedFaceCount += CELL->parts[k].b->v->getNumFaces(CELL->parts[k].b);
					}
					d3_FrameFaceCount += CELL->parts[k].b->v->getNumFaces(CELL->parts[k].b);
					d3_FrameVertexCount += CELL->parts[k].b->v->getNumVertices(CELL->parts[k].b);
				}
				if (CELL->parts[k].a != 0) {
					if (CELL->visible > 0) {
						d3_RenderedVertexCount += CELL->parts[k].a->v->getNumVertices(CELL->parts[k].a);
						d3_RenderedFaceCount += CELL->parts[k].a->v->getNumFaces(CELL->parts[k].a);
					}
					d3_FrameFaceCount += CELL->parts[k].a->v->getNumFaces(CELL->parts[k].a);
					d3_FrameVertexCount += CELL->parts[k].a->v->getNumVertices(CELL->parts[k].a);
				}
			}
		}
	}
	return count;
}
#undef PROJECT
#undef TESTBOX
#undef CELL

/* ADDRESS: GOLDDETL 0x00439dc0 */
/* ADDRESS: GOLDTL 0x00441400 */
void d3_RenderFloorTerrain(Terrain* terrain)
{
	float matrix[16];
	Texture* texture;
	unsigned offset;
	Cell_d3_RenderFloorTerrain* cell;
	int rows;
	int cols;
	Mesh* mesh;

	if (d3_ActiveCamera == 0) {
		return;
	}

	D3DXMatrixTranslation(
		matrix,
		terrain->pos[0] - ((Camera*) d3_ActiveCamera)->pos[0],
		terrain->pos[1] - ((Camera*) d3_ActiveCamera)->pos[1],
		terrain->pos[2] - ((Camera*) d3_ActiveCamera)->pos[2]
	);
	D3DXMatrixMultiply(matrix, matrix, ((Camera*) d3_ActiveCamera)->matrix);
	((Device*) d3_Direct3DDevice8)->v->SetTransform(((Device*) d3_Direct3DDevice8), 0x100, matrix);
	d3_SetRenderMaterialState(0xff, 0, 0, 0, 0);

	for (offset = 0; offset < 8; ++offset) {
		texture = terrain->textures[offset];
		if (texture != 0) {
			((Device*) d3_Direct3DDevice8)->v->SetTexture(((Device*) d3_Direct3DDevice8), 0, texture->handle);
			for (rows = 0; rows < 8; ++rows) {
				for (cols = 0; cols < 8; ++cols) {
					cell = &terrain->cells[rows][cols];
					if (cell->on > 0 && cell->occ[offset].a != 0) {
						mesh = cell->occ[offset].a;
						mesh->v->draw(mesh, 0);
					}
				}
			}
		}
	}

	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x1b, 1);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x8d, 1);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x13, 5);

	for (offset = 0; offset < 8; ++offset) {
		texture = terrain->textures[offset];
		if (texture != 0) {
			((Device*) d3_Direct3DDevice8)->v->SetTexture(((Device*) d3_Direct3DDevice8), 0, texture->handle);
			for (rows = 0; rows < 8; ++rows) {
				for (cols = 0; cols < 8; ++cols) {
					cell = &terrain->cells[rows][cols];
					if (cell->on > 0 && cell->occ[offset].b != 0 && cell->occ[offset].state == 1) {
						mesh = cell->occ[offset].b;
						mesh->v->draw(mesh, 0);
					}
				}
			}
		}
	}

	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0xe, 0);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x14, 2);

	{
		unsigned offset_third;
		Texture* texture_third;
		Mesh* mesh_third;
		int rows_third;
		int cols_third;
		Cell_d3_RenderFloorTerrain* cell_third;

		for (offset_third = 0; offset_third < 8; ++offset_third) {
			texture_third = terrain->textures[offset_third];
			if (texture_third != 0) {
				((Device*) d3_Direct3DDevice8)->v->SetTexture(((Device*) d3_Direct3DDevice8), 0, texture_third->handle);
				for (rows_third = 0; rows_third < 8; ++rows_third) {
					for (cols_third = 0; cols_third < 8; ++cols_third) {
						cell_third = &terrain->cells[rows_third][cols_third];
						if (cell_third->on > 0 && cell_third->occ[offset_third].b != 0) {
							if (cell_third->occ[offset_third].state != 1) {
								mesh_third = cell_third->occ[offset_third].b;
								mesh_third->v->draw(mesh_third, 0);
							}
							if (cell_third->occ[offset_third].flag > 0) {
								mesh_third = cell_third->occ[offset_third].b;
								mesh_third->v->draw(mesh_third, 1);
							}
						}
					}
				}
			}
		}
	}

	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x1b, 0);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x13, 2);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x14, 1);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0x8d, 0);
	((Device*) d3_Direct3DDevice8)->v->SetRenderState(((Device*) d3_Direct3DDevice8), 0xe, 1);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004416e0 */
void d3_SetFloorScale(char* floor, float scale)
{
	if (floor != 0) {
		((D3_FLOOR_TL*) floor)->cellYAxisZ.f32 = -scale;
		((D3_FLOOR_TL*) floor)->cellXAxisX.f32 = scale;
		d3_BuildFloorGeometry((int*) floor);
	}
}

/* ADDRESS: GOLDTL 0x00441700 */
void d3_SetFloorHeightScale(void* p, int v)
{
	if (p) {
		*(int*) ((char*) p + 0x84) = v;
		d3_BuildFloorGeometry(p);
	}
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004463b0 */
/* ADDRESS: GOLDDE 0x004463b0 */
unsigned char d3_GetFloorHeight(
	int* floor,
	float* worldPos,
	unsigned char coarse,
	unsigned int* gridX,
	unsigned int* gridZ,
	float* heightOut
)
{
	int ix;
	int iz;
	float pp[4];
	float base;
	float hx;
	float hz;
	unsigned char* data;
	int b;
	unsigned int s;
	int gz;
	int gx;
	float diffX;
	float diffZ;

	if (floor == 0) {
		return 0;
	}
	pp[0] = worldPos[0] - *(float*) ((char*) floor + 0x90);
	pp[2] = worldPos[2] - *(float*) ((char*) floor + 0x98);
	if (*(float*) ((char*) floor + 0xa0) != 0.0f) {
		pp[0] = pp[0] / *(float*) ((char*) floor + 0xa0);
	}
	if (*(float*) ((char*) floor + 0xb8) != 0.0f) {
		pp[2] = pp[2] / *(float*) ((char*) floor + 0xb8);
	}
	ix = (int) (pp[0] + 0.5f);
	*gridX = ix;
	iz = (int) (pp[2] + 0.5f);
	*gridZ = iz;
	if ((int) *gridX < 0 || (int) *gridX >= floor[0] || (int) *gridZ < 0 || (int) *gridZ >= floor[0]) {
		return 0;
	}
	if (heightOut == 0) {
		goto success;
	}
	data = (unsigned char*) floor[9];
	s = 1;
	if (coarse != 0) {
		b = *(unsigned char*) ((char*) floor + ((iz / floor[1]) * 8 + ix / floor[1]) * 100 + 0x13e);
		if (b == 2 || b == 4) {
			s = b;
			data = (unsigned char*) floor[(b >> 1) + 9];
		}
	}
	gx = ix & ~(s - 1);
	gz = iz & ~(s - 1);
	hx = (pp[0] - (float) gx) / (float) s;
	hz = (pp[2] - (float) gz) / (float) s;
	if (data != 0 && (*(data + ((gz / s) * floor[0]) / s + gx / s) & 0x80) != 0) {
		if (hz + hx > 1.0f) {
			base = (float) ((unsigned char*) floor[4])[((gx + s) & floor[3]) + ((gz + s) & floor[3]) * floor[0]];
			diffX = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
			diffZ = (float) ((unsigned char*) floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
			hz = 1.0f - hz;
		}
		else {
			base = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx];
			diffX = (float) ((unsigned char*) floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
		}
	}
	else {
		if (1.0f - hz + hx > 1.0f) {
			base = (float) ((unsigned char*) floor[4])[((gx + s) & floor[3]) + gz * floor[0]];
			diffX = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx] - base;
			diffZ =
				(float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
		}
		else {
			base = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx];
			diffX =
				(float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx] - base;
			hz = 1.0f - hz;
		}
	}
	*heightOut = (diffX * hx + diffZ * hz + base) * *(float*) ((char*) floor + 0xc4) + *(float*) ((char*) floor + 0x94);
	goto success;
success:
	return 1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00441720 */
/* ADDRESS: GOLDDETL 0x0043a0a0 */
unsigned char d3_GetFloorHeight(
	int* floor,
	float* worldPos,
	unsigned char coarse,
	unsigned int* gridX,
	unsigned int* gridZ,
	float* heightOut
)
{
	int ix;
	int iz;
	float pp[4];
	float base;
	float hx;
	float hz;
	unsigned char* data;
	int b;
	unsigned int s;
	int gz;
	int gx;
	float diffX;
	float diffZ;

	if (floor == 0) {
		return 0;
	}
	pp[0] = worldPos[0] - *(float*) ((char*) floor + 0x50);
	pp[2] = worldPos[2] - *(float*) ((char*) floor + 0x58);
	if (*(float*) ((char*) floor + 0x60) != 0.0f) {
		pp[0] = pp[0] / *(float*) ((char*) floor + 0x60);
	}
	if (*(float*) ((char*) floor + 0x78) != 0.0f) {
		pp[2] = pp[2] / *(float*) ((char*) floor + 0x78);
	}
	ix = (int) (pp[0] + 0.5f);
	*gridX = ix;
	iz = (int) (pp[2] + 0.5f);
	*gridZ = iz;
	if ((int) *gridX < 0 || (int) *gridX >= floor[0] || (int) *gridZ < 0 || (int) *gridZ >= floor[0]) {
		return 0;
	}
	if (heightOut == 0) {
		goto success;
	}
	data = (unsigned char*) floor[9];
	s = 1;
	if (coarse != 0) {
		b = *(unsigned char*) ((char*) floor + ((iz / floor[1]) * 8 + ix / floor[1]) * 500 + 0x28e);
		if (b == 2 || b == 4) {
			s = b;
			data = (unsigned char*) floor[(b >> 1) + 9];
		}
	}
	gx = ix & ~(s - 1);
	gz = iz & ~(s - 1);
	hx = (pp[0] - (float) gx) / (float) s;
	hz = (pp[2] - (float) gz) / (float) s;
	if (data != 0 && (*(data + ((gz / s) * floor[0]) / s + gx / s) & 0x80) != 0) {
		if (hz + hx > 1.0f) {
			base = (float) ((unsigned char*) floor[4])[((gx + s) & floor[3]) + ((gz + s) & floor[3]) * floor[0]];
			diffX = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
			diffZ = (float) ((unsigned char*) floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
			hz = 1.0f - hz;
		}
		else {
			base = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx];
			diffX = (float) ((unsigned char*) floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
		}
	}
	else {
		if (1.0f - hz + hx > 1.0f) {
			base = (float) ((unsigned char*) floor[4])[((gx + s) & floor[3]) + gz * floor[0]];
			diffX = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx] - base;
			diffZ =
				(float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
		}
		else {
			base = (float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + gx];
			diffX =
				(float) ((unsigned char*) floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float) ((unsigned char*) floor[4])[gz * floor[0] + gx] - base;
			hz = 1.0f - hz;
		}
	}
	*heightOut = (diffX * hx + diffZ * hz + base) * *(float*) ((char*) floor + 0x84) + *(float*) ((char*) floor + 0x54);
	goto success;
success:
	return 1;
}

#endif

#if defined(REBREW_GOLD)
/* Inferred: pick from already projected visible floor-grid vertices. */
/* ADDRESS: GOLD 0x00446750 */
/* ADDRESS: GOLDDE 0x00446750 */
int d3_PickProjectedFloorPoint(char* floor, int mouseX, int mouseY, float radius, float* out)
{
	float radiusSquared;
	float best;
	int packed;
	int b;
	int a;
	int lod;
	int dim;
	int width;
	int height;
	int count;
	int i;
	char* vertex;
	float dx;
	float dy;
	float distanceSquared;
	float score;
	if (!floor) {
		return -1;
	}
	radiusSquared = radius * radius;
	best = 1.0f;
	packed = -1;
	for (b = 0; b < 8; b++) {
		for (a = 0; a < 8; a++) {
			lod = *(unsigned char*) (floor + (a + b * 8) * 100 + 0x13e);
			if (lod > 0) {
				dim = *(int*) (floor + 4) / lod + 1;
				width = (a == 7) ? (dim - 4 / lod) : dim;
				height = (b == 7) ? (dim - 4 / lod) : dim;
				count = height * width;
				vertex = *(char**) (floor + (a + b * 8) * 100 + 0xf8);
				for (i = 0; i < count; i++, vertex += 0x50) {
					if (*(unsigned char*) (vertex + 0x4c) & 0x80) {
						dx = (float) mouseX - *(float*) (vertex + 0x10);
						dy = (float) mouseY - *(float*) (vertex + 0x14);
						distanceSquared = dy * dy + dx * dx;
						if (distanceSquared < radiusSquared) {
							score =
								(float) sqrt(distanceSquared) / radius * (*(float*) (vertex + 8) / d3_FrameMaxDepth);
							if (score < best && (*(int*) (floor + 4) * b + (i / width) * lod) < *(int*) floor &&
								(*(int*) (floor + 4) * a + (i % width) * lod) < *(int*) floor) {
								best = score;
								packed = ((*(int*) (floor + 4) * b + (i / width) * lod) << 16) |
										 (*(int*) (floor + 4) * a + (i % width) * lod);
								out[0] = *(float*) vertex;
								out[1] = *(float*) (vertex + 4);
								out[2] = *(float*) (vertex + 8);
							}
						}
					}
				}
			}
		}
	}
	return packed;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00441ab0 */
/* ADDRESS: GOLDDETL 0x0043a430 */
int d3_PickFloorPoint(D3_FLOOR_TL* floor, int mx, int my, float radius, float* out)
{
	float world[16];
	float view[16];
	float r2;
	int packed;
	float cur[4];
	float best;
	float pos[4];
	int a;
	int b;
	int row;
	int col;
	float dx;
	float dy;
	float z;
	float p[3];
	unsigned char* height;

	if (floor == 0) {
		return -1;
	}
	D3DXMatrixTranslation(
		world,
		floor->floorOriginX.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x4c),
		floor->floorOriginY.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x50),
		floor->floorOriginZ.f32 - *(float*) (((char*) d3_ActiveCamera) + 0x54)
	);
	D3DXMatrixMultiply(world, world, (float*) (((char*) d3_ActiveCamera) + 0x18c));
	r2 = radius * radius;
	view[14] = 0.0f;
	view[13] = 0.0f;
	view[12] = 0.0f;
	view[11] = 0.0f;
	view[9] = 0.0f;
	view[8] = 0.0f;
	view[7] = 0.0f;
	view[6] = 0.0f;
	view[4] = 0.0f;
	view[3] = 0.0f;
	view[2] = 0.0f;
	view[1] = 0.0f;
	view[15] = 1.0f;
	view[10] = 1.0f;
	view[5] = 1.0f;
	view[0] = 1.0f;
	best = 1.0f;
	packed = -1;

	for (b = 0; b < 8; b++) {
		for (a = 0; a < 8; a++) {
			if (((D3_FLOOR_PICK_CELL*) (((char*) floor) + 0xa0))[b * 8 + a].active > 0) {
				pos[0] = (float) (floor->floorCellSpan * b) * floor->cellYAxisX;
				pos[1] = (float) (floor->floorCellSpan * b) * floor->cellYAxisY;
				pos[2] = (float) (floor->floorCellSpan * b) * floor->cellYAxisZ.f32;
				pos[0] += (float) (floor->floorCellSpan * a) * floor->cellXAxisX.f32;
				pos[1] += (float) (floor->floorCellSpan * a) * floor->cellXAxisY;
				pos[2] += (float) (floor->floorCellSpan * a) * floor->cellXAxisZ;
				for (row = 0; row < floor->floorCellSpan; row++) {
					height = floor->heightMap.up + (floor->floorCellSpan * b + row) * floor->heightGridSide +
							 floor->floorCellSpan * a;
					cur[0] = pos[0];
					cur[1] = pos[1];
					cur[2] = pos[2];
					for (col = 0; col < floor->floorCellSpan; height++, col++) {
						float v[3] = {cur[0], (float) *height * floor->cellZAxisY.f32 + cur[1], cur[2]};

						D3DXVec3Project(p, v, (D3_PICK_VIEWPORT*) d3_D3DViewport, d3_ProjectionMatrix, view, world);
						if (p[0] >= (float) ((D3_PICK_VIEWPORT*) d3_D3DViewport)->x &&
							p[0] <= (float) (((D3_PICK_VIEWPORT*) d3_D3DViewport)->x +
											 ((D3_PICK_VIEWPORT*) d3_D3DViewport)->width) &&
							p[1] >= (float) ((D3_PICK_VIEWPORT*) d3_D3DViewport)->y &&
							p[1] <= (float) (((D3_PICK_VIEWPORT*) d3_D3DViewport)->y +
											 ((D3_PICK_VIEWPORT*) d3_D3DViewport)->height) &&
							p[2] >= 0.0f && p[2] < 1.0f) {
							dy = (float) my - p[1];
							dx = (float) mx - p[0];
							if (dx * dx + dy * dy < r2) {
								z = (float) sqrt(dx * dx + dy * dy) / radius * (p[2] / d3_FrameMaxDepth);
								if (z < best && (floor->floorCellSpan * b + row) < floor->heightGridSide &&
									(floor->floorCellSpan * a + col) < floor->heightGridSide) {
									best = z;
									packed =
										((floor->floorCellSpan * b + row) << 16) | (floor->floorCellSpan * a + col);
									out[0] = p[0];
									out[1] = p[1];
									out[2] = p[2];
								}
							}
						}
						cur[0] += floor->cellXAxisX.f32;
						cur[1] += floor->cellXAxisY;
						cur[2] += floor->cellXAxisZ;
					}
					pos[0] += floor->cellYAxisX;
					pos[1] += floor->cellYAxisY;
					pos[2] += floor->cellYAxisZ.f32;
				}
			}
		}
	}
	return packed;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446910 */
/* ADDRESS: GOLDDE 0x00446910 */
int d3_GetFloorWaterType(int* floor, int x, int y)
{
	D3_WATER_TYPE_RUN* water_run;

	if (x > 0 && y > 0 && x < floor[0] && y < floor[0]) {
		water_run = *(D3_WATER_TYPE_RUN**) ((char*) floor + 0x114 + ((y / floor[1]) * 8 + x / floor[1]) * 0x64);
		if (water_run != 0) {
			for (; water_run != 0 && water_run->y >= 0; water_run++) {
				if (y == water_run->y && x >= water_run->first_x && x <= water_run->last_x) {
					return water_run->water_type;
				}
			}
		}
	}
	return -1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00441f10 */
/* ADDRESS: GOLDDETL 0x0043a890 */
int d3_GetFloorWaterType(int* floor, int x, int y)
{
	D3_WATER_TYPE_RUN* water_run;

	if (x > 0 && y > 0 && x < floor[0] && y < floor[0]) {
		water_run = *(D3_WATER_TYPE_RUN**) ((char*) floor + 0x258 + ((y / floor[1]) * 8 + x / floor[1]) * 0x1f4);
		if (water_run != 0) {
			for (; water_run != 0 && water_run->y >= 0; water_run++) {
				if (y == water_run->y && x >= water_run->first_x && x <= water_run->last_x) {
					return water_run->water_type;
				}
			}
		}
	}
	return -1;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef MAX
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
/* ADDRESS: GOLDTL 0x00441f90 */
void d3_ResampleHeightMapRegion(
	unsigned char* pixels,
	int image_size,
	int first_column,
	int first_row,
	int region_size,
	int sample_spacing
)
{
	int column_limit;
	int row_limit;
	int wrap_mask;
	int start_column;
	int start_row;
	int column;
	int row;
	float parameter_step;

	if (sample_spacing == 1) {
		return;
	}
	column_limit = MIN(image_size, MAX(first_column + region_size, 0));
	row_limit = MIN(image_size, MAX(first_row + region_size, 0));
	parameter_step = 1.0f / (float) sample_spacing;
	wrap_mask = image_size - 1;
	start_column = first_column;
	while (start_column + sample_spacing <= 0) {
		start_column += sample_spacing;
	}
	start_row = first_row;
	while (start_row + sample_spacing <= 0) {
		start_row += sample_spacing;
	}
	for (column = start_column; column < column_limit; column += sample_spacing) {
		if (column >= 0) {
			for (row = start_row; row < row_limit; row += sample_spacing) {
				float parameter;
				float start_height;
				float end_height;
				float start_tangent;
				float end_tangent;
				int offset;
				int wrapped_row;
				int next_wrapped_row;

				wrapped_row = row & wrap_mask;
				next_wrapped_row = (row + sample_spacing) & wrap_mask;
				start_height = pixels[wrapped_row * image_size + column];
				end_height = pixels[next_wrapped_row * image_size + column];
				start_tangent = pixels[((wrapped_row + sample_spacing) & wrap_mask) * image_size + column] -
								pixels[((wrapped_row - sample_spacing) & wrap_mask) * image_size + column];
				end_tangent = pixels[((next_wrapped_row + sample_spacing) & wrap_mask) * image_size + column] -
							  pixels[((next_wrapped_row - sample_spacing) & wrap_mask) * image_size + column];
				for (offset = 1, parameter = parameter_step; offset < sample_spacing;
					 offset++, parameter += parameter_step) {
					if (row + offset >= image_size) {
						break;
					}
					if (row + offset >= 0) {
						pixels[(row + offset) * image_size + column] = (unsigned char) CLAMP(
							d3_EvalHermiteSpline(start_height, end_height, start_tangent, end_tangent, parameter)
						);
					}
				}
			}
		}
	}
	for (row = MAX(start_row, 0); row < row_limit; row++) {
		for (column = start_column; column < column_limit; column += sample_spacing) {
			float parameter;
			float start_height;
			float end_height;
			float start_tangent;
			float end_tangent;
			int offset;
			int row_offset;
			int wrapped_column;
			int next_wrapped_column;

			row_offset = row * image_size;
			wrapped_column = column & wrap_mask;
			next_wrapped_column = (column + sample_spacing) & wrap_mask;
			start_height = pixels[row_offset + wrapped_column];
			end_height = pixels[row_offset + next_wrapped_column];
			start_tangent = pixels[row_offset + ((wrapped_column + sample_spacing) & wrap_mask)] -
							pixels[row_offset + ((wrapped_column - sample_spacing) & wrap_mask)];
			end_tangent = pixels[row_offset + ((next_wrapped_column + sample_spacing) & wrap_mask)] -
						  pixels[row_offset + ((next_wrapped_column - sample_spacing) & wrap_mask)];
			for (offset = 1, parameter = parameter_step; offset < sample_spacing;
				 offset++, parameter += parameter_step) {
				if (column + offset >= image_size) {
					break;
				}
				if (column + offset >= 0) {
					pixels[row_offset + column + offset] = (unsigned char) CLAMP(
						d3_EvalHermiteSpline(start_height, end_height, start_tangent, end_tangent, parameter)
					);
				}
			}
		}
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef MIN
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef MAX
#endif

#endif

#if defined(REBREW_GOLD)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
/* ADDRESS: GOLD 0x00446990 */
/* ADDRESS: GOLDDE 0x00446990 */
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot)
{
	float* tp;
	float t[4];
	float u[4];
	float c0;
	float c1;
	float c2;
	float plane_basis_x;
	float plane_basis_y;
	float plane_basis_z;
	float k;
	float d;
	float cross_t;
	float mn;
	float best;
	float plane[4][4];
	int i;
	int j;

	u[0] = floor[36] - camPos[0];
	u[1] = floor[37] - camPos[1];
	u[2] = floor[38] - camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];

	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = -1.0f;
	plane[0][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[0][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[0][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[0][3] = plane[0][2] * t[2] + plane[0][1] * t[1] + plane[0][0] * t[0];

	u[0] = 1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[1][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[1][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[1][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[1][3] = plane[1][2] * t[2] + plane[1][1] * t[1] + plane[1][0] * t[0];

	k = (*(int*) floor - 4);
	u[0] = k * floor[40] + floor[36];
	u[1] = k * floor[41] + floor[37];
	u[2] = k * floor[42] + floor[38];
	u[0] += k * floor[44];
	u[1] += k * floor[45];
	u[2] += k * floor[46];
	u[0] -= camPos[0];
	u[1] -= camPos[1];
	u[2] -= camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];

	u[0] = -1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[2][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[2][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[2][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[2][3] = plane[2][2] * t[2] + plane[2][1] * t[1] + plane[2][0] * t[0];

	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = 1.0f;
	plane[3][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[3][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[3][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[3][3] = plane[3][2] * t[2] + plane[3][1] * t[1] + plane[3][0] * t[0];

	mn = MIN(plane[0][3], MIN(plane[1][3], MIN(plane[2][3], plane[3][3])));
	best = 1e10;
	tp = (float*) d3_FrustumCornerRays;
	for (j = 0; j < 5; j++) {
		for (i = 0; i < 4; i++) {
			d = plane[i][0];
			d = d * tp[0] + plane[i][2] * tp[2] + tp[1] * plane[i][1];
			if (d < -1e-7f || d > 1e-7f) {
				cross_t = plane[i][3] / d;
				if (cross_t > 0.0f) {
					if (cross_t > mn) {
						if (cross_t < best) {
							best = cross_t;
						}
					}
				}
			}
		}
		tp += 4;
	}
	if (best == 1e10) {
		return fabs(mn);
	}
	return best;
}
#undef MIN

#endif

#if !defined(REBREW_GOLD)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
/* The native body multiplies by the pool literal 1.0f at 0x6628a0 as a memory
 * operand, so it is read through its address; a source-level 1.0f multiply is
 * folded away by this compiler. The 0.0f, 1e-7f and 1e10 constants are plain
 * literals. */
/* ADDRESS: GOLDTL 0x004424c0 */
/* ADDRESS: GOLDDETL 0x0043a910 */
float d3_CalcFloorFogDistance(float* floor, float* camPos, float* camRot)
{
	float* tp;
	float t[4];
	float u[4];
	float c0;
	float c1;
	float c2;
	float plane_basis_x;
	float plane_basis_y;
	float plane_basis_z;
	float k;
	float d;
	float cross_t;
	float mn;
	float best;
	float plane[4][4];
	int i;
	int j;

	u[0] = floor[20] - camPos[0];
	u[1] = floor[21] - camPos[1];
	u[2] = floor[22] - camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = -1.0f;
	plane[0][0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	plane[0][1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	plane[0][2] = u[0] * camRot[2] + u[2] * camRot[10] + u[1] * camRot[6];
	plane[0][3] = plane[0][2] * t[2] + plane[0][1] * t[1] + plane[0][0] * t[0];
	u[0] = 1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[1][0] = u[2] * camRot[8] + u[1] * camRot[4] + u[0] * camRot[0];
	plane[1][1] = u[2] * camRot[9] + u[1] * camRot[5] + u[0] * camRot[1];
	plane[1][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[1][3] = plane[1][2] * t[2] + plane[1][1] * t[1] + plane[1][0] * t[0];
	k = (*(int*) floor - 4);
	u[0] = k * floor[24] + floor[20];
	u[1] = k * floor[25] + floor[21];
	u[2] = k * floor[26] + floor[22];
	u[0] += k * floor[28];
	u[1] += k * floor[29];
	u[2] += k * floor[30];
	u[0] -= camPos[0];
	u[1] -= camPos[1];
	u[2] -= camPos[2];
	t[0] = u[0] * camRot[0] + u[2] * camRot[8] + u[1] * camRot[4];
	t[1] = u[0] * camRot[1] + u[2] * camRot[9] + u[1] * camRot[5];
	t[2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	u[0] = -1.0f;
	u[1] = 0.0f;
	u[2] = 0.0f;
	plane[2][0] = u[2] * camRot[8] + u[1] * camRot[4] + u[0] * camRot[0];
	plane[2][1] = u[2] * camRot[9] + u[1] * camRot[5] + u[0] * camRot[1];
	plane[2][2] = u[2] * camRot[10] + u[1] * camRot[6] + u[0] * camRot[2];
	plane[2][3] = plane[2][2] * t[2] + plane[2][1] * t[1] + plane[2][0] * t[0];
	u[0] = 0.0f;
	u[1] = 0.0f;
	u[2] = 1.0f;
	plane[3][0] = u[0] * camRot[0] + u[1] * camRot[4] + u[2] * camRot[8];
	plane[3][1] = u[0] * camRot[1] + u[1] * camRot[5] + u[2] * camRot[9];
	plane[3][2] = u[0] * camRot[2] + u[1] * camRot[6] + u[2] * camRot[10];
	plane[3][3] = plane[3][2] * t[2] + plane[3][1] * t[1] + plane[3][0] * t[0];
	mn = MIN(plane[0][3], MIN(plane[1][3], MIN(plane[2][3], plane[3][3])));
	best = 1e10;
	tp = d3_FrustumCornerRays;
	for (j = 0; j < 5; j++) {
		for (i = 0; i < 4; i++) {
			d = plane[i][0];
			d = d * tp[0] + plane[i][1] * tp[1] + plane[i][2] * tp[2];
			if (d < -1e-7f || d > 1e-7f) {
				cross_t = plane[i][3] / d;
				if (cross_t > 0.0f) {
					if (cross_t > mn) {
						if (cross_t < best) {
							best = cross_t;
						}
					}
				}
			}
		}
		tp += 4;
	}
	if (best == 1e10) {
		return fabs(mn);
	}
	return best;
}
#undef MIN

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00446dc0 */
/* ADDRESS: GOLDDE 0x00446dc0 */
void d3_SetFloorRenderMode(int obj, unsigned char tag, unsigned char flag)
{
	unsigned char cur;

	cur = *(unsigned char*) &((D3_FLOOR_GOLD*) obj)->chunkRenderModeFlags;
	if ((cur & 0xf) != tag) {
		d3_ReleaseFloorGeometryBuffers((char*) obj);
		cur = *(unsigned char*) &((D3_FLOOR_GOLD*) obj)->chunkRenderModeFlags;
		*(unsigned char*) &((D3_FLOOR_GOLD*) obj)->chunkRenderModeFlags = ((cur & ~0xf) | (tag & 0xf));
		d3_InitFloorGeometryBuffers((D3_FLOOR_GOLD*) obj);
		if (flag) {
			d3_UpdateFloorLighting((D3_FLOOR_GOLD*) obj);
		}
	}
}

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x1 */
/* ADDRESS: GOLDTL 0x004428d0 */
/* ADDRESS: GOLDDETL 0x0043ad20 */
void d3_SetFloorDetailLevel(char* floor, unsigned char level, char update)
{
	if (((Nibbles*) (floor + 0x8037))->lo != level) {
		((Nibbles*) (floor + 0x8037))->lo = level;
		if (update) {
			d3_UpdateFloorLighting(floor);
		}
	}
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */

#endif

#if !defined(REBREW_GOLD)
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */

#endif
