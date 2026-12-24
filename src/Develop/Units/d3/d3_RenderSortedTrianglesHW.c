#include "Develop/Units/d3/d3_sorted_triangles.h"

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
extern int g_6334a0;
extern unsigned char d3_FogEnabled;
extern float d3_TextureScrollUOffsets[32];
extern float d3_TextureScrollVOffsets[32];
extern int d3_FrameTextureBytes;
extern unsigned char d3_TexturingDisabled;
extern float d3_DepthScale;
extern float d3_TriangleDepthOffset;
extern float d3_TriangleOffsetU;
extern float d3_TriangleOffsetV;

void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_EndScene(void);
int d3d_GetVertexBufferStorage(void** out_ptr, int* out_count);
void d3d_DrawTriangleList(int a, int b, unsigned int c);
void d3d_LogResultError(const char*, int, const char*);
void d3d_SetBlendAndAlphaState(char blend, char additive, unsigned char test);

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

/* Writes one screen vertex of a clipped triangle; vertex_ names a pointer variable. Clobbers eax, ecx, edx, esi and edi.
 * Asm because the original is (docs/handwritten-asm.md). A macro because native reads the caller's variable, not a
 * copy. */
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
		__asm { fdiv dword ptr [esi+8] } /* 1 / z while the integer moves run */ \
		__asm { mov eax, [ecx] } /* u */ \
		__asm { mov [edi+24], eax } \
		__asm { mov eax, [edx] } /* v */ \
		__asm { mov [edi+28], eax } \
		__asm { mov eax, [esi+16] } /* screen x and y */ \
		__asm { mov [edi], eax } \
		__asm { mov eax, [esi+20] } \
		__asm { mov [edi+4], eax } \
		__asm { mov eax, [esi+64] } /* color */ \
		__asm { mov [edi+16], eax } \
		__asm { mov eax, [esi+76] } /* specular */ \
		__asm { mov [edi+20], eax } \
		__asm { fstp dword ptr [edi+12] } /* 1 / z */ \
		__asm { fld dword ptr [esi+8] } /* depth */ \
		__asm { fadd d3_TriangleDepthOffset } \
		__asm { fmul d3_DepthScale } \
		__asm { fstp dword ptr [edi+8] } \
	} while (0)
/* clang-format on */
#endif

/* Draws the sorted queue from the first entry to the last, one batch per texture. */
/* ADDRESS: GOLD 0x0043a7d0 */
/* ADDRESS: GOLDDE 0x0043a7d0 */
void d3_RenderSortedTrianglesHW(void)
{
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
						/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
