/* clang-format off */
#include "Develop/Units/d3/d3_anim.h"
#include "Units/d3/d3_storage.h"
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
#if !defined(REBREW_GOLD)
#include "Develop/Units/Error/error_message.h"
#endif
#include "Develop/Units/d3/client_d3_dialog.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_texture_formats.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#if !defined(REBREW_GOLD)
#include "Develop/Units/vfs/vfs.h"
#endif
#include <windows.h>
#include "Develop/Units/d3/d3_sorted_triangles.h"
/* clang-format on */

/* --- d3_RenderSortedTrianglesHW.c --- */
#if defined(REBREW_GOLD)
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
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

extern int d3_FogColor;
int d3_FrameTextureBytes;
extern unsigned char d3_TexturingDisabled;
float d3_DepthScale;
float d3_TriangleDepthOffset;
float d3_TriangleOffsetU;
float d3_TriangleOffsetV;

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
	near_depth = d3_FrameDepthBuffers.d3_FrameMinDepth > 0.0f ? d3_FrameDepthBuffers.d3_FrameMinDepth : 0.0f;
	d3_DepthScale = 1.0f / (d3_FrameDepthBuffers.d3_FrameMaxDepth + 50.0f - near_depth);
	d3d_BeginScene(d3_FogEnabled, d3_FogColor, 1);
	storage = d3d_GetVertexBufferStorage(&buffer, &limit);
	limit -= 0x80;
	next = (D3_SCREEN_VERTEX*) buffer;
	count = 0;
	for (i = 0; i < d3_PolyListCount; i++) {
#if defined(REBREW_GOLD)
		triangle = ((D3_QUEUE_ENTRY*) d3_PolyList1)[i].triangle;
#else
		triangle = g_fc2de0[i].triangle;
#endif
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

			d3_TriangleOffsetU =
				ts_texture_Globals.d3_TextureScrollVOffsets[texture->scroll_u & 0x1f] + triangle->offset_u;
			scroll = ts_texture_Globals.d3_TextureScrollUOffsets[texture->scroll_v & 0x1f];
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
						vertex->screen_x = d3_FrameDepthBuffers.d3_ProjectionDist * vertex->x * reciprocal +
										   d3_SceneCtxData.d3_ViewportCenterX;
						vertex->screen_y =
							d3_ScanHeadStorage.d3_ProjectionScaleY * vertex->y * reciprocal + d3_ViewportCenterY;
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

/* ADDRESS: GOLD 0x004315c0 */
/* ADDRESS: GOLDTL 0x004311a0 */
/* ADDRESS: GOLDDETL 0x0042a8b0 */
/* ADDRESS: GOLDDE 0x004315c0 */
void d3_ApplyAnimDelta(char* node, char* anim, int from_frame, int to_frame, int flags)
{
	float delta[4];
	float new_position[4];

	if ((flags & 1) == 1) {
		delta[0] = ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[to_frame].position[0] -
				   ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[from_frame].position[0];
		delta[1] = ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[to_frame].position[1] -
				   ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[from_frame].position[1];
		delta[2] = ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[to_frame].position[2] -
				   ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[from_frame].position[2];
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
		delta[0] = ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[to_frame].rotation[0] -
				   ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[from_frame].rotation[0];
		delta[1] = ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[to_frame].rotation[1] -
				   ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[from_frame].rotation[1];
		delta[2] = ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[to_frame].rotation[2] -
				   ((struct D3_ANIM_FRAME*) (*(D3_ANIM**) ((anim) + 0x68))->frame_data)[from_frame].rotation[2];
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

	keylen = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key].len;
	cur = ((D3_BUILDING_ANIM_SLOT*) an)->f_c;
	curt = ((D3_BUILDING_ANIM_SLOT*) an)->f_10;
	curlen = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur].len;
	if (t == curt && key == cur) {
		return;
	}
	if ((flags & 1) == 1) {
		if (cur < key) {
			f = 1.0f - (float) curt / curlen;
			d[0] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur + 1].pos[0] -
				   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur].pos[0];
			d[1] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur + 1].pos[1] -
				   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur].pos[1];
			d[2] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur + 1].pos[2] -
				   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[cur].pos[2];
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
			d[0] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[i + 1].pos[0] -
				   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[i].pos[0];
			d[1] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[i + 1].pos[1] -
				   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[i].pos[1];
			d[2] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[i + 1].pos[2] -
				   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[i].pos[2];
			acc[0] += d[0];
			acc[1] += d[1];
			acc[2] += d[2];
		}
		f = (cur == key ? (float) (t - curt) : (float) t) / keylen;
		d[0] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key + 1].pos[0] -
			   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key].pos[0];
		d[1] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key + 1].pos[1] -
			   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key].pos[1];
		d[2] = (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key + 1].pos[2] -
			   (*(struct AnimFrame**) (*(char**) ((an) + 0x68) + 0x15c))[key].pos[2];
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
#if defined(REBREW_GOLDTL) || defined(REBREW_GOLD)
int strcmp(const char* a, const char* b);
#endif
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
			f = (float) (t - curt) / (float) keylen;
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

/* Byte 8 of the options. */

/* The two axis bits of the options as a signed field. */

/* Building parts: animation records at +0xf4 and three slots per part. */
#if defined(REBREW_GOLD)
#define PART_COUNT(data) (*(unsigned char*) ((data) + 0x96c))
#define PART_FLAGS(data) ((data)[0x96d])
#define PART_STRIDE 0x198
#define PART_SLOTS_OFFSET 0x110
void d3_EvaluateAnimationPosition(D3_ANIMATION_CAMERA_STATE*, D3_ANIMATION_PATH_STATE*, int, int, float*);
void d3_UpdateAnimatedObjectLighting(char* object, char* morph_frame);
#define d3_EvalAnimSlotPosition d3_EvaluateAnimationPosition
#else
#define PART_COUNT(data) (*(unsigned char*) ((data) + 0x163c))
#define PART_FLAGS(data) ((data)[0x163d])
#define PART_STRIDE 0x4a4
#define PART_SLOTS_OFFSET 0x41c
void d3_EvalAnimSlotPosition(
	D3_ANIMATION_CAMERA_STATE* cam,
	D3_ANIMATION_PATH_STATE* path,
	int frame,
	int time,
	float* out
);
#endif

/* forward decl removed: d3_SetNodePosition defined below */
/* forward decl removed: d3_SetObjectRotation defined below */
void d3_TransformDirection(char*, float*, float*);
typedef struct D3_SPLINE_KEY D3_SPLINE_KEY;
void d3_ComputeSplineTangents(D3_SPLINE_KEY*, D3_SPLINE_KEY*, D3_SPLINE_KEY*);

/* Second argument of the scene walk: clock in milliseconds, top bit set = leave the textures alone. */
/* SIZE 0x4 */
typedef struct SCENE_CLOCK {
	unsigned int time : 31;
	unsigned int keep_textures : 1;
} SCENE_CLOCK;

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
	s = 1.0f / (float) previous->i;
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	e[0] = next->f[0] - current->f[0];
	e[1] = next->f[1] - current->f[1];
	e[2] = next->f[2] - current->f[2];
	n1 = current->i;
	s = 1.0f / n1;
	e[0] *= s;
	e[1] *= s;
	e[2] *= s;
	d[0] = e[0] + d[0];
	d[1] = e[1] + d[1];
	d[2] = e[2] + d[2];
	d[0] = d[0] * 0.5f;
	d[1] = d[1] * 0.5f;
	d[2] = d[2] * 0.5f;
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
	s = 1.0f / n0;
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	e[0] = next->f[4] - current->f[4];
	e[1] = next->f[5] - current->f[5];
	e[2] = next->f[6] - current->f[6];
	n1 = current->i;
	s = 1.0f / n1;
	e[0] *= s;
	e[1] *= s;
	e[2] *= s;
	d[0] = e[0] + d[0];
	d[1] = e[1] + d[1];
	d[2] = e[2] + d[2];
	d[0] = d[0] * 0.5f;
	d[1] = d[1] * 0.5f;
	d[2] = d[2] * 0.5f;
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
	char completed;
#if defined(REBREW_GOLD)
	unsigned char slot_expired;
	unsigned char walk_expired;
	char* morph_frame;
#endif
	float vec[4];
	float current;
	float next;
	int i;
	int j;
	WALK_STATE* walk;

	now = (*(SCENE_CLOCK*) &(ctx)).time;
	keep_textures = (*(SCENE_CLOCK*) &(ctx)).keep_textures;
	delta = now - (*(unsigned int*) ((o) + 0x40));
	(*(unsigned int*) ((o) + 0x40)) = now;
	if (delta == 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	slot_expired = 0;
	walk_expired = 0;
	morph_frame = 0;
#endif
	if ((*(char**) ((o) + 0x1ec)) != 0) {
		if (!keep_textures && *(int*) (o + 0x1cc) != 0 && !(PART_FLAGS((*(char**) ((o) + 0x1ec))) & 0x40) &&
			(*(int*) ((o) + 0x218)) == 4) {
			d3_UpdateAnimatedTextures(o, now);
		}
		for (i = 0; i < PART_COUNT((*(char**) ((o) + 0x1ec))); i++) {
			if ((((*(char**) ((o) + 0x1ec)))[(i) *PART_STRIDE + PART_SLOTS_OFFSET + 0x178]) != 0) {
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

					slot = ((ANIM_SLOT*) (((*(char**) ((o) + 0x1ec))) + (i) *PART_STRIDE + PART_SLOTS_OFFSET)) + j;
					anim = slot->anim;
					if (anim != 0 && ((*(unsigned char*) ((char*) &(slot)->options + 8)) & 2) > 0) {
#if defined(REBREW_GOLD)
						if (now - (*(unsigned int*) ((o) + 0x44)) > slot->update_interval) {
							slot_expired = 1;
						}
#endif
						lo = anim->first_frame;
						if (slot->options.layer & 0x10) {
							hi = anim->frame_count - 1;
							if (anim->loop == 0) {
								slot->start_frame = 0;
							}
						}
						else {
							hi = anim->last_frame;
						}
						max = anim->frame_count;
						slot->options.layer &= ~0x20;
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

						status = (*(unsigned char*) ((char*) &(slot)->options + 8));
						slot->time_rest = (float) ((status >> 1) & 1) * slot->speed * (float) delta + slot->time_rest;
						if (slot->options.layer & 2) {
							slot->time -= (int) slot->time_rest;
						}
						else {
							slot->time += (int) slot->time_rest;
						}
						slot->time_rest -= (float) (int) slot->time_rest;

						do {
							if (slot->options.layer & 2) {
								if (slot->time < 0) {
									if (slot->next_frame <= lo) {
										if (slot->options.layer & 1) {
											/* Both arms are equal in the native code. The test is inferred: it
											 * leaves no instruction, but native's registers need it. */
											if (lo < hi) { /* NOLINT(bugprone-branch-clone) */
												status &= ~0x10;
												(*(unsigned char*) ((char*) &(slot)->options + 8)) = status;
												slot->time = -slot->time;
											}
											else {
												status &= ~0x10;
												(*(unsigned char*) ((char*) &(slot)->options + 8)) = status;
												slot->time = -slot->time;
											}
											slot->options.layer &= ~2;
											slot->frame = lo;
											slot->next_frame = d3_StepAnimFrame(slot->options, lo, lo, hi, max);
											if (slot->options.mode > 0) {
												slot->options.mode--;
												if (slot->options.mode == 1) {
													slot->options.layer |= 0x10;
												}
											}
										}
										else {
											status &= ~0x10;
											(*(unsigned char*) ((char*) &(slot)->options + 8)) = status;
											if (slot->options.mode > 0) {
												slot->options.mode--;
												if (slot->options.mode == 1) {
													slot->options.layer |= 0x10;
												}
											}
											slot->frame = hi;
											slot->time += ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration;
											slot->next_frame =
												d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
										}
									}
									else {
										slot->frame--;
										slot->next_frame = d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
										slot->time += ((ANIM_FRAME*) (anim)->frame_data)[slot->next_frame].duration;
									}
								}
							}
							else if (slot->time >= ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration) {
								if (slot->frame + 1 >= hi) {
									if (slot->options.layer & 0x10) {
										completed = 1;
										last = hi;
										slot->time = ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration - 1;
									}
									else if (slot->options.layer & 1) {
										slot->options.layer |= 2;
										slot->time = ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration -
													 ((status >> 1) & 1) - 1;
										slot->frame = slot->next_frame;
										if (slot->options.mode > 0) {
											slot->options.mode--;
											if (slot->options.mode == 1) {
												slot->options.layer |= 0x10;
											}
										}
									}
									else {
										status &= ~0x10;
										(*(unsigned char*) ((char*) &(slot)->options + 8)) = status;
										if (slot->options.mode > 0) {
											slot->options.mode--;
											if (slot->options.mode == 1) {
												slot->options.layer |= 0x10;
											}
										}
										slot->time -= ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration;
										slot->frame = lo;
										if (anim->loop == 0) {
											d3_ApplyAnimDelta(
												o,
												(char*) slot,
												slot->start_frame,
												hi,
												((*(int*) ((char*) &(slot)->options + 4) << 30) >> 30)
											);
										}
									}
								}
								else {
									slot->time -= ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration;
									slot->frame++;
								}
								slot->next_frame = d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
							}

							status = (*(unsigned char*) ((char*) &(slot)->options + 8));
							if (status & 4) {
								float position[4];

								time = ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration / 2;
								if (slot->time >= 0 &&
									slot->time < ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration) {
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
									(*(unsigned char*) ((char*) &(slot)->options + 8)) |= 8;
									completed = 1;
								}
							}
						} while (!completed &&
								 (slot->time < 0 ||
								  (slot->time >= ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration &&
								   !(slot->options.layer & 2)) ||
								  (slot->time >= ((ANIM_FRAME*) (anim)->frame_data)[slot->next_frame].duration &&
								   (slot->options.layer & 2))));

						if (anim->loop != 0) {
							d3_AccumulateAnimDelta(
								o,
								(char*) slot,
								slot->time,
								slot->frame,
								((*(int*) ((char*) &(slot)->options + 4) << 30) >> 30)
							);
						}
						if (slot->grab_frame != -1 && slot->release_frame != -1 && slot->track != -1 &&
							slot->node != 0 && slot->frame >= slot->grab_frame) {
							char* node;
							float offset[4];

							node = slot->node;
							if (slot->frame >= slot->release_frame) {
								if ((*(unsigned char*) ((char*) &(slot)->options + 8)) & 0x40) {
									(*(unsigned char*) ((char*) &(slot)->options + 8)) &= ~0x40;
									slot->node = 0;
									slot->grab_frame = slot->release_frame = slot->track = -1;
								}
							}
							else {
								float point[4];
								float world[4];
								float grab[4];

								if (!((*(unsigned char*) ((char*) &(slot)->options + 8)) & 0x40)) {
									(*(unsigned char*) ((char*) &(slot)->options + 8)) |= 0x40;
									slot->node_position[0] = *(float*) (node + 0x4c);
									slot->node_position[1] = *(float*) (node + 0x50);
									slot->node_position[2] = *(float*) (node + 0x54);
								}
								d3_LerpVec3(
									((ANIM_FRAME*) (anim)->frame_data)[slot->frame].tracks[slot->track].position,
									((ANIM_FRAME*) (anim)->frame_data)[slot->next_frame].tracks[slot->track].position,
									(float) slot->time /
										(float) ((ANIM_FRAME*) (anim)->frame_data)[slot->frame].duration,
									point
								);
								grab[0] = ((ANIM_FRAME*) (anim)->frame_data)[slot->grab_frame]
											  .tracks[slot->track]
											  .position[0];
								grab[1] = ((ANIM_FRAME*) (anim)->frame_data)[slot->grab_frame]
											  .tracks[slot->track]
											  .position[1];
								grab[2] = ((ANIM_FRAME*) (anim)->frame_data)[slot->grab_frame]
											  .tracks[slot->track]
											  .position[2];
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
							(*(unsigned char*) ((char*) &(slot)->options + 8)) &= ~2;
							if (!(slot->options.layer & 8)) {
#if defined(REBREW_GOLD)
								removed = 1;
#endif
								if (anim->loop == 0) {
									d3_ApplyAnimDelta(
										o,
										(char*) slot,
										slot->start_frame,
										last,
										((*(int*) ((char*) &(slot)->options + 4) << 30) >> 30)
									);
								}
								d3_RemoveObjectAnimation(
									(((*(char**) ((o) + 0x1ec))) + (i) *PART_STRIDE + 0xf4),
									(char*) anim
								);
							}
							else {
								slot->options.layer |= 0x20;
							}
						}
#if defined(REBREW_GOLD)
						if (slot_expired && !removed) {
							ANIM_FRAME* frames;

							/* The null test is inferred: anim is set here, so it leaves no
							 * instruction, but native's registers need a test. */
							frames = anim != 0 ? ((ANIM_FRAME*) (slot->anim)->frame_data) : 0;
							morph_frame = (char*) &frames[slot->frame];
						}
#endif
					}
				}
			}
		}
	}

	d3_UpdateObjectAnimPose((int) o);
	walk = (*(WALK_STATE**) ((o) + 0x1d0));
	if (walk != 0 && ((*(unsigned char*) ((char*) &(walk)->options + 8)) & 2)) {
		unsigned char reverse;
		int next_frame;

		max = walk->count;
		reverse = walk->options.layer & ~0x20;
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

		if (walk->options.layer & 4) {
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
				if ((*(int*) ((o) + 0x218)) < 5) {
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
				if ((*(int*) ((o) + 0x218)) < 5) {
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
			if ((*(int*) ((o) + 0x218)) < 5) {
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
		if ((walk->options.layer & 4) && (walk->options.layer & 0x10) && !(walk->options.layer & 1) &&
			!((*(unsigned char*) ((char*) &(walk)->options + 8)) & 0x20) && walk->frame < walk->count - 1) {
			(*(unsigned char*) ((char*) &(walk)->options + 8)) |= 0x20;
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
		if (now - (*(unsigned int*) ((o) + 0x44)) > walk->update_interval) {
			walk_expired = 1;
		}
#endif
		walk->time_rest =
			(float) (((*(unsigned char*) ((char*) &(walk)->options + 8)) >> 1) & 1) * walk->speed * (float) delta +
			walk->time_rest;
		if (walk->options.layer & 2) {
			walk->time -= (int) walk->time_rest;
		}
		else {
			walk->time += (int) walk->time_rest;
		}
		walk->time_rest -= (float) (int) walk->time_rest;

		do {
			if (walk->options.layer & 2) {
				if (walk->time >= 0) {
					continue;
				}
				next_frame = walk->next_frame;
				if (next_frame <= 0) {
					if (walk->options.layer & 0x10) {
						walk->frame = 0;
						walk->time = 0;
						completed = 1;
					}
					else if (walk->options.layer & 1) {
						walk->time = -walk->time;
						(*(unsigned char*) ((char*) &(walk)->options + 8)) &= ~0x10;
						walk->frame = 0;
						walk->options.layer &= ~2;
						if (walk->options.mode > 0) {
							walk->options.mode--;
							if (walk->options.mode == 1) {
								walk->options.layer |= 0x10;
							}
						}
					}
					else {
						walk->frame = max - 1;
						walk->time += walk->keys[walk->frame].duration;
						(*(unsigned char*) ((char*) &(walk)->options + 8)) &= ~0x10;
						if (walk->options.mode > 0) {
							walk->options.mode--;
							if (walk->options.mode == 1) {
								walk->options.layer |= 0x10;
							}
						}
					}
				}
				else if (walk->frame - 1 == 0 && (walk->options.layer & 0x10)) {
					completed = 1;
					walk->frame = 0;
					walk->time = 0;
				}
				else {
					(*(unsigned char*) ((char*) &(walk)->options + 8)) &= ~0x10;
					walk->time += walk->keys[next_frame].duration;
					walk->frame--;
				}
				walk->next_frame = d3_StepAnimFrame(walk->options, walk->frame, 0, max - 1, max);
			}
			else {
				if (walk->time < walk->keys[walk->frame].duration) {
					continue;
				}
				if (walk->frame + 1 >= max - 1 && (walk->options.layer & 1)) {
					walk->options.layer |= 2;
					walk->time = walk->keys[walk->frame].duration -
								 (((*(unsigned char*) ((char*) &(walk)->options + 8)) >> 1) & 1) - 1;
					walk->frame = walk->next_frame;
				}
				else if (
					walk->frame < max - 1 &&
					(walk->frame + 1 < max - 1 || !(walk->options.layer & 0x10) || (walk->options.layer & 1))
				) {
					if (((*(unsigned char*) ((char*) &(walk)->options + 8)) & 0x10) &&
						!(walk->options.layer & (0x10 | 1)) && (walk->options.layer & 4)) {
						d3_ComputeSplineTangents(
							(D3_SPLINE_KEY*) &walk->keys[walk->count - 1],
							(D3_SPLINE_KEY*) &walk->keys[0],
							(D3_SPLINE_KEY*) &walk->keys[1]
						);
						(*(unsigned char*) ((char*) &(walk)->options + 8)) &= ~0x10;
					}
					walk->time -= walk->keys[walk->frame].duration;
					walk->frame++;
				}
				else if (walk->options.layer & 0x10) {
					if (walk->options.layer & 1) {
					turn:
						walk->options.layer |= 2;
						walk->time = walk->keys[walk->frame].duration -
									 (((*(unsigned char*) ((char*) &(walk)->options + 8)) >> 1) & 1) - 1;
						walk->frame = walk->next_frame;
					}
					else {
						completed = 1;
						walk->frame = walk->count - 1;
						walk->time = walk->keys[walk->frame].duration - 1;
					}
				}
				else if (walk->options.layer & 1) {
					goto turn;
				}
				else {
					walk->time -= walk->keys[walk->frame].duration;
					walk->frame = 0;
					if (walk->options.mode > 0) {
						walk->options.mode--;
						if (walk->options.mode == 1) {
							walk->options.layer |= 0x10;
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
				if (!(walk->options.layer & 8)) {
					d3_FreeObjectAnimation(o);
				}
				else {
					(*(unsigned char*) ((char*) &(walk)->options + 8)) &= ~2;
					walk->options.layer |= 0x20;
				}
#if !defined(REBREW_GOLD)
				return 1;
#else
				break;
#endif
			}
		} while (walk->time < 0 || (walk->time >= walk->keys[walk->frame].duration && !(walk->options.layer & 2)) ||
				 (walk->time >= walk->keys[walk->next_frame].duration && (walk->options.layer & 2)));
#if defined(REBREW_GOLD)
	}
	if ((walk_expired || slot_expired) && !keep_textures && (*(int*) ((o) + 0x218)) == 4 &&
		(*(char**) ((o) + 0x1ec)) != 0 && *(char**) (o + 0x1cc) != 0 &&
		!(PART_FLAGS((*(char**) ((o) + 0x1ec))) & 0x40)) {
		if (morph_frame != 0) {
			ANIM_SLOT* base;

			base = (ANIM_SLOT*) d3_SelectBaseMorphSlot(*(char**) (o + 0x1cc));
			if (base != 0) {
				morph_frame = (char*) &((ANIM_FRAME*) (base->anim)->frame_data)[base->frame];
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
	if ((walk->options.layer & 4) == 0) {
		return;
	}
	if (walk->count <= 2) {
		i = 0;
		if (walk->count > 0) {
			for (; i < walk->count; i++) {
				if (((*(unsigned char*) ((char*) &(walk)->options + 8)) & 1) != 0 && i < walk->count - 1) {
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
			if (((*(unsigned char*) ((char*) &(walk)->options + 8)) & 1) != 0 && i < walk->count - 1) {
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
					if ((walk->options.layer & 0x10) || (walk->options.layer & 1)) {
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
				if ((walk->options.layer & 0x10) == 0 && (walk->options.layer & 1) == 0) {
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
	if ((*(WALK_STATE**) ((object) + 0x1d0)) != 0) {
		d3_FreeObjectAnimation(object);
	}
	if (D3_OBJECT_TAKES_ANIMATION(object)) {
		animation = (WALK_STATE*) m_alloc(sizeof(WALK_STATE), "d3_int:CreateObjAnim");
		animation->count = frameCount;
		animation->options = flags;
		animation->update_interval = 100;
		animation->options.layer &= ~0x20;
		(*(unsigned char*) ((char*) &(animation)->options + 8)) =
			(*(unsigned char*) ((char*) &(animation)->options + 8)) & ~0x20 | 0x10;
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
		if ((animation->options.layer & 2) == 0) {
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
	(*(WALK_STATE**) ((object) + 0x1d0)) = animation;
	(*(unsigned int*) ((object) + 0x40)) = gm_GameTicks;
	return (int*) animation;
}

/* d3_AttachAnimationToContext (GOLD 0x00435550) is placed after d3_CalculateAnimNormals below. */

/* --- d3_FindAnimByName.c --- */
#if defined(REBREW_GOLD)
extern char d3_AnimListTailSentinel[360];

/* ADDRESS: GOLD 0x00433f40 */
/* ADDRESS: GOLDDE 0x00433f40 */
char* d3_FindAnimByName(const char* name)
{
	char* node;

	node = (*(char**) (d3_AnimListTailSentinel + 0x160));
	while (node != (char*) d3_SceneCtxData.d3_AnimListSentinel) {
		if (stricmp(name, node) == 0) {
			return node;
		}
		node = *(char**) (node + 0x160);
	}
	return 0;
}
#else

/* ADDRESS: GOLDTL 0x00433ba0 */
/* ADDRESS: GOLDDETL 0x0042d160 */
char* d3_FindAnimByName(const char* name)
{
	char* p;

	for (p = (*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)); p != d3_SceneCtxData.d3_AnimListSentinel;
		 p = *(char**) (p + 0x160)) {
		if (strcmpi(name, p) == 0) {
			return p;
		}
	}
	return 0;
}
#endif

#if defined(REBREW_GOLD)

#define MORPH_MIN(a, b) ((a) < (b) ? (a) : (b))
#define MORPH_MAX(a, b) ((a) > (b) ? (a) : (b))

/* Native morph frame and attachment layouts (SIZE 0x18, 0xc0, 0x58). */
typedef struct D3_MORPH_ATTACHMENT_POSE {
	float pos_x;
	float pos_y;
	float pos_z;
	float rot_x;
	float rot_y;
	float rot_z;
} D3_MORPH_ATTACHMENT_POSE;

typedef struct D3_MORPH_FRAME {
	int start_tick;
	int duration;
	float min_x;
	float min_y;
	float min_z;
	float scale_x;
	float scale_y;
	float scale_z;
	float pos_x;
	float pos_y;
	float pos_z;
	float rot_x;
	float rot_y;
	float rot_z;
	char pad38[0x1c];
	D3_MORPH_ATTACHMENT_POSE slots[4];
	unsigned char* wpoints;
	void* pad_b8;
	float* points;
} D3_MORPH_FRAME;

struct D3_MORPH_MESH_SLOT {
	char name[0x40];
	float pos_x;
	float pos_y;
	float pos_z;
	float rot_x;
	float rot_y;
	float rot_z;
};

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

		*(char**) (animation + 0x15c) =
			m_alloc(*(int*) (animation + 0x148) * sizeof(D3_MORPH_FRAME), "d3_anim:CreateMorphAnimFrame");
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
					if (strcmp(
							animation + 0x40 + i * 0x40,
							target_mesh + 0x74 + j * sizeof(struct D3_MORPH_MESH_SLOT)
						) == 0) {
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
		((D3_ANIM*) animation)->previous = (*(char**) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x164));
		(*(char**) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x164)) = animation;
		((D3_ANIM*) animation)->next = d3_SceneCtxData.d3_AnimListSentinel;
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
#if defined(REBREW_GOLDDETL)
void m_FreeTracked(void* p);
#endif

/* Native 3D morph vertex record (SIZE 0xc). */
struct D3_MORPH_POINT {
	float x;
	float y;
	float z;
};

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

		*(char**) (p + 0x15c) = m_alloc(*(int*) (p + 0x148) * 0xc0, "d3_anim:CreateMorphAnimFrame");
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
				m_alloc(*(int*) (p + 0x140) * sizeof(struct D3_MORPH_POINT), "d3_anim:CreateMorphAnimPoints0");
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
				m_alloc(*(int*) (p + 0x140) * 3, "d3_anim:CreateMorphAnimWPoints0");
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
				m_alloc(*(int*) (p + 0x140) * 3, "d3_anim:CreateMorphAnimWPoints1");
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
				points = (float*) m_alloc(*(int*) (p + 0x140) << 4, "d3_anim:CreateMorph(TempWPoints)");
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
		*(char**) (p + 0x164) = (*(char**) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x164));
		(*(char**) ((char*) d3_SceneCtxData.d3_AnimListSentinel + 0x164)) = p;
		*(char**) (p + 0x160) = d3_SceneCtxData.d3_AnimListSentinel;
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
		for (e = *(char**) ((char*) &(*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160)));
			 e != d3_SceneCtxData.d3_AnimListSentinel;
			 e = *(char**) (e + 0x160)) {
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
#if defined(REBREW_GOLD)
		for (animation = (*(char**) (d3_AnimListTailSentinel + 0x160));
			 animation != d3_SceneCtxData.d3_AnimListSentinel;
			 animation = ((D3_ANIM*) animation)->next) {
#else
		for (animation = (*(char**) ((char*) d3_RootData.d3_AnimListEndSentinel + 0x160));
			 animation != d3_SceneCtxData.d3_AnimListSentinel;
			 animation = ((D3_ANIM*) animation)->next) {
#endif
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
		for (e = (*(char**) (d3_AnimListTailSentinel + 0x160)); e != (char*) d3_SceneCtxData.d3_AnimListSentinel;
			 e = *(char**) (e + 0x160)) {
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
/* Vertex and triangle records of a mesh. */
typedef int MESH_INDEX;
#define MESH_VERTICES f_40
#define MESH_VERTEX_SIZE 0x18
#define MESH_TRIANGLES f_48
#define MESH_TRIANGLE_SIZE 0x38
#define MESH_TRIANGLE_INDEX(i) (0x18 + (i) * 4)
#else
float d3_GetMaxVertexDistance(D3_DISTANCE_VERTEX* v, int n);

/* Vertex and triangle records of a mesh. */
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

/* --- d3_CreateObjectMesh.c --- */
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
	for (slotIndex = 3; slotIndex != 0; slotIndex--, animationSlot += 0x7c) {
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
		for (slotIndex = 3; slotIndex != 0; slotIndex--) {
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

/* ADDRESS: GOLDTL 0x004356c0 */
/* ADDRESS: GOLDDETL 0x0042ec80 */
/* ADDRESS: GOLDDE 0x00435900 */
char* d3_SelectBaseMorphSlot(char* a)
{
	float best;
	char* res;
	char* e;
	int i;

	best = 0.0f;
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

/* Scale vector v by f into o. */

#if !defined(REBREW_GOLD)
char* d3_SelectBaseMorphSlot(char* a);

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
	mesh = (*(D3_MESH**) ((char*) (object) + 0x318));
	uv = (int*) mesh->vertexIdPairs;
	count = 1;
	/*
	 * The binary shows that the layer is read both through the object and through
	 * the pointer. Which field takes which path is inferred: several mixtures give
	 * the same bytes.
	 */
	for (i = 0; i < 3; i++) {
		layer = &((MORPH_LAYER*) ((char*) (object) + 0x328))[i];
		if (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].anim != 0 &&
			((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight != 0.0f) {
			int index;
			MORPH_ANIM* anim;
			int n;

			index = base == layer ? 0 : count;
			anim = ((MORPH_LAYER*) ((char*) (object) + 0x328))[i].anim;
			n = ((MORPH_LAYER*) ((char*) (object) + 0x328))[i].frame;
			((scale[index][0])[0] =
				 (anim->frames[n].scale)[0] * (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight),
			 (scale[index][0])[1] =
				 (anim->frames[n].scale)[1] * (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight),
			 (scale[index][0])[2] =
				 (anim->frames[n].scale)[2] * (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight));
			((offset[index][0])[0] =
				 (anim->frames[n].offset)[0] * (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight),
			 (offset[index][0])[1] =
				 (anim->frames[n].offset)[1] * (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight),
			 (offset[index][0])[2] =
				 (anim->frames[n].offset)[2] * (((MORPH_LAYER*) ((char*) (object) + 0x328))[i].weight));
			((scale[index][1])[0] = (anim->frames[layer->next_frame].scale)[0] * (layer->weight),
			 (scale[index][1])[1] = (anim->frames[layer->next_frame].scale)[1] * (layer->weight),
			 (scale[index][1])[2] = (anim->frames[layer->next_frame].scale)[2] * (layer->weight));
			((offset[index][1])[0] = (anim->frames[layer->next_frame].offset)[0] * (layer->weight),
			 (offset[index][1])[1] = (anim->frames[layer->next_frame].offset)[1] * (layer->weight),
			 (offset[index][1])[2] = (anim->frames[layer->next_frame].offset)[2] * (layer->weight));
			d3_CalcMorphFrameWeights(layer, &weight[index][1], &weight[index][0]);
			((scale[index][0])[0] = (scale[index][0])[0] * (weight[index][0]),
			 (scale[index][0])[1] = (scale[index][0])[1] * (weight[index][0]),
			 (scale[index][0])[2] = (scale[index][0])[2] * (weight[index][0]));
			((offset[index][0])[0] = (offset[index][0])[0] * (weight[index][0]),
			 (offset[index][0])[1] = (offset[index][0])[1] * (weight[index][0]),
			 (offset[index][0])[2] = (offset[index][0])[2] * (weight[index][0]));
			((scale[index][1])[0] = (scale[index][1])[0] * (weight[index][1]),
			 (scale[index][1])[1] = (scale[index][1])[1] * (weight[index][1]),
			 (scale[index][1])[2] = (scale[index][1])[2] * (weight[index][1]));
			((offset[index][1])[0] = (offset[index][1])[0] * (weight[index][1]),
			 (offset[index][1])[1] = (offset[index][1])[1] * (weight[index][1]),
			 (offset[index][1])[2] = (offset[index][1])[2] * (weight[index][1]));
			position[index][0] = anim->frames[n].positions;
			position[index][1] = anim->frames[layer->next_frame].positions;
			normal[index][0] = anim->frames[n].normals;
			normal[index][1] = anim->frames[layer->next_frame].normals;
			if (radius != 0) {
				*radius =
					((*radius) > (((anim->frames[n].radius) > (anim->frames[layer->next_frame].radius)
									   ? (anim->frames[n].radius)
									   : (anim->frames[layer->next_frame].radius)))
						 ? (*radius)
						 : (((anim->frames[n].radius) > (anim->frames[layer->next_frame].radius)
								 ? (anim->frames[n].radius)
								 : (anim->frames[layer->next_frame].radius))));
			}
			if (index > 0) {
				count++;
			}
		}
	}

	switch (count) {
	case 1:
		for (i = 0; i < (*(int*) ((char*) (object) + 0x310)); i++) {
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
		for (i = 0; i < (*(int*) ((char*) (object) + 0x310)); i++) {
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
		for (i = 0; i < (*(int*) ((char*) (object) + 0x310)); i++) {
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

/* --- d3_GetObjectMesh.c --- */

typedef struct D3_MESH_VERTEX_INTERFACE D3_MESH_VERTEX_INTERFACE;

typedef struct {
	void* methods[14];
	long(__stdcall* LockVertexBuffer)(D3_MESH_VERTEX_INTERFACE* mesh, int flags, void** data); /* 0x38 */
	long(__stdcall* UnlockVertexBuffer)(D3_MESH_VERTEX_INTERFACE* mesh);                       /* 0x3c */
} D3_MESH_VERTEX_METHODS;

struct D3_MESH_VERTEX_INTERFACE {
	D3_MESH_VERTEX_METHODS* methods;
};

D3_MESH_INTERFACE* d3_CreateObjectMesh(char* e);
/* forward decl removed: d3_BlendMeshVertices defined above */

/* Returns the mesh to draw: the blended copy when the object is morphed, else the original. */
/* ADDRESS: GOLDTL 0x00436930 */
/* ADDRESS: GOLDDETL 0x0042fe50 */
void* d3_GetObjectMesh(char* sceneObject, float* out)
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
	mesh = (*(D3_MESH**) ((sceneObject) + 0x318));
	if (mesh == 0) {
		goto done;
	}
	if (sceneObject[0x4a0] != 0) {
		if (mesh->originalMesh != 0 && (mesh->flags & 2) != 0 && mesh->blendedMesh == 0) {
			(*(D3_MESH**) ((sceneObject) + 0x318))->blendedMesh = (char*) d3_CreateObjectMesh((char*) mesh);
		}
		if (sceneObject[0x4a0] != 0) {
			if ((*(D3_MESH**) ((sceneObject) + 0x318))->blendedMesh != 0) {
				mesh = (*(D3_MESH**) ((sceneObject) + 0x318));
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
	result = (D3_MESH_VERTEX_INTERFACE*) (*(D3_MESH**) ((sceneObject) + 0x318))->originalMesh;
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
