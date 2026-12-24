#include "Develop/Units/d3/d3_sorted_triangles.h"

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
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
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
