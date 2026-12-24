/* clang-format off */
#include <stdlib.h>
#include "Develop/Units/d3/client_scene_resources.h"
/* clang-format on */

void* m_alloc(int size, char* tag);
void m_FreeTracked(void* block);
unsigned char d3_IsMirroredObjectVisible(char* object, char* context);

extern unsigned int d3_CurrentTick;
extern float flt_1em7;
extern char* d3_FrameVertexCount;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern float d3_FrameMaxDepth;
extern int g_fe73f8;

/* SIZE 0x50 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
	float screen_x;
	float screen_y;
	float screen_z;
	float rhw;
	char pad20[0x20];
	int color;
	char pad44[0x0c];
} D3_MIRROR_VERTEX;

/* SIZE 0x28 */
typedef struct {
	D3_MIRROR_VERTEX* vertices[3];
	int material;
	int* indices;
	SCENE_RESOURCE* resource;
	char pad18[0x0e];
	unsigned char flags;
	char pad27;
} D3_MIRROR_FACE;

typedef struct {
	char pad000[0x48];
	char bounds[0x918];
	D3_MIRROR_VERTEX* mirror_vertices;
	D3_MIRROR_FACE* mirror_faces;
	char* mirror_mesh;
	char pad96c;
	unsigned char flags;
} D3_MIRROR_INSTANCE;

/* Byte 0x211 of an object. */
typedef struct {
	unsigned char : 6;
	unsigned char visible : 1;
} D3_MIRROR_FLAGS;

/* Inferred: draws one object in the mirror plane described by context. */
/* ADDRESS: GOLD 0x004550d0 */
/* ADDRESS: GOLDDE 0x004550e0 */
char d3_RenderMirroredObject(char* object, char* context)
{
	char* mesh;
	D3_MIRROR_FACE* face;
	SCENE_RESOURCE* mirror_resource;
	SCENE_RESOURCE* resource;
	D3_MIRROR_VERTEX* a;
	D3_MIRROR_VERTEX* b;
	D3_MIRROR_VERTEX* c;
	unsigned char refresh;
	int count;
	int i;
	int k;

	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0 || object == d3_FrameVertexCount) {
		return 1;
	}
	((D3_MIRROR_FLAGS*) (object + 0x211))->visible = d3_IsMirroredObjectVisible(object, context);
	if (((D3_MIRROR_FLAGS*) (object + 0x211))->visible) {
		refresh = (context[0x28] & 2) || (object[0x210] & 8);
		if (mesh != (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_mesh) {
			if ((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_mesh != 0) {
				m_FreeTracked((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices);
				(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices = 0;
				m_FreeTracked((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces);
				(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces = 0;
			}
			(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_mesh = mesh;
			(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices =
				m_alloc(*(int*) (mesh + 8) * 0x50, "d3_mir:MirroredPoints");
			(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces =
				m_alloc(*(int*) (mesh + 0xc) * 0x28, "d3_mir:MirroredPolys");
			{
				int byte_count = *(int*) (mesh + 0xc) * 0x28;
				char* src = *(char**) (mesh + 4);
				char* dst = (char*) (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces;

#ifdef NOASM
				{
					char* copy_dst_ = (char*) (dst);
					const char* copy_src_ = (const char*) (src);
					int copy_len_ = (int) (byte_count);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
				 * 4-byte destination boundary, then dwords, then the tail. Inputs:
				 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
				 * esi and edi; the compiler saves the ebx, esi and edi it sees
				 * used. Asm because the original likely used an inline asm copy
				 * macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, byte_count  ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short CopyTail1  ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				CopyTail1:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
			face = (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces;
			for (i = 0; i < *(int*) (mesh + 0xc); i++, face++) {
				for (k = 0; k < 3; k++) {
					face->vertices[k] =
						(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices + face->indices[6 + k];
				}
			}
			refresh = 1;
		}
		if ((object[0x210] & 0x10) || ((*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->flags & 0x40)) {
			(*(void (**)(char*, char*, char*))(*(char**) (mesh + 0x10) + 0x1f0))(
				object,
				mesh,
				(*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->bounds
			);
			object[0x210] &= 0xef;
			refresh = 1;
		}
		if (refresh) {
			{
				int byte_count = *(int*) (mesh + 8) * 0x50;
				char* src = *(char**) mesh;
				char* dst = (char*) (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices;

#ifdef NOASM
				{
					char* copy_dst_ = (char*) (dst);
					const char* copy_src_ = (const char*) (src);
					int copy_len_ = (int) (byte_count);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
				 * 4-byte destination boundary, then dwords, then the tail. Inputs:
				 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
				 * esi and edi; the compiler saves the ebx, esi and edi it sees
				 * used. Asm because the original likely used an inline asm copy
				 * macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, byte_count  ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short CopyTail2  ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				CopyTail2:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
			(*(void (**)(char*, int, int))(context + 0x14))(
				(char*) (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices,
				*(int*) (mesh + 8),
				0
			);
		}
		else {
			int left = *(int*) (mesh + 8);
			D3_MIRROR_VERTEX* from = *(D3_MIRROR_VERTEX**) mesh;
			D3_MIRROR_VERTEX* to = (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_vertices;

			for (; left > 0; left--, from++, to++) {
				to->color = from->color;
				d3_FrameMaxDepth = max(d3_FrameMaxDepth, to->z);
			}
		}
		count = g_fe73f8 - g_fc2dcc;
		if (*(int*) (mesh + 0xc) < count) {
			count = *(int*) (mesh + 0xc);
		}
		mirror_resource = *(SCENE_RESOURCE**) (context + 0xc);
		face = (*(D3_MIRROR_INSTANCE**) (object + 0x1ec))->mirror_faces;
		for (; count > 0; count--, face++) {
			a = face->vertices[0];
			b = face->vertices[1];
			c = face->vertices[2];
			resource = face->resource;
			if (resource == mirror_resource) {
				continue;
			}
			if (!(a->rhw < flt_1em7) && !(b->rhw < flt_1em7) && !(c->rhw < flt_1em7)) {
				continue;
			}
			if (!(face->flags & 4) && !((a->screen_x - b->screen_x) * (a->screen_y - face->vertices[2]->screen_y) <
										(a->screen_y - face->vertices[1]->screen_y) * (a->screen_x - c->screen_x))) {
				continue;
			}
			g_fc2dc8[1] = (int) face;
			if (resource) {
				*g_fc2dc8 = resource - d3_TextureBank + 1;
				*(unsigned int*) &resource->pad54[0] = d3_CurrentTick;
			}
			else {
				*g_fc2dc8 = 0;
			}
			face->material = *(int*) (context + 8);
			g_fc2dc8 += 2;
			g_fc2dcc++;
		}
	}
	return 1;
}
