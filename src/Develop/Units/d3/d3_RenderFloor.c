#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"

#include <math.h>
#include <string.h>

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

extern VECTOR3 d3_SceneLightingVec;
extern float g_fc294c;

extern D3_CLIP_PLANE_SET d3_FrustumPlaneSets[64];
extern unsigned int gm_GameTicks;
extern unsigned char g_633450;
extern unsigned char g_63373c;
extern int* g_fc2dc8;
extern int g_fc2dcc;
extern int g_fc2dc4;
extern int g_fc7b60;
extern int g_fe75b0;
extern int g_fe73f8;

unsigned char d3_UpdateFloorChunkLods(FLOOR* floor);
char* d3_AcquireFloorTileTexture(unsigned char*, unsigned int, unsigned int, unsigned int, unsigned int, void*);
void d3_UpdateAnimatedFloorMaterials(unsigned int animation_time, unsigned int material_count, char* material);
char* d3_EnsureTextureSurface(char* texture);
void* d3_LockSurface(void* surface, unsigned int flags);
void d3_BlitFloorTileCells(void* buffer, char* cells);
void d3_BuildTextureMipMaps(void* surface, int back);
void d3_PrepareFloorWaterBatch(D3_FLOOR_GOLD* floor, D3_FLOOR_CHUNK* chunk);

__inline static void copy0(void* dst, void* src, unsigned int len)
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
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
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
	/* clang-format on */
#endif
}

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

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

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
		changed = d3_UpdateFloorChunkLods(floor);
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
							texture = d3_AcquireFloorTileTexture(
								textures,
								side,
								x0 + j * step,
								y0 + i * step,
								step,
								(char*) floor + 0x30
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
								copy0(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
								if (face->diagonal) {
									u = (uv->u1 + uv->u2) * 0.5f;
									v = (uv->v1 + uv->v2) * 0.5f;
									uv->u2 = u;
									uv->v2 = v;
									copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[2] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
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
									copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[0] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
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
									copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->vertices[0] = vertex;
									face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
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
									copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->vertices[0] = vertex;
									face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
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
									copy0(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
									u = (uv->u1 + uv->u0) * 0.5f;
									v = (uv->v1 + uv->v0) * 0.5f;
									uv->u0 = u;
									uv->v0 = v;
									copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
									split_face->vertices[0] = vertex;
									split_face->uv = uv;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
									new_face->uv = uv;
									uv->u1 = u;
									uv->v1 = v;
									new_face->vertices[1] = vertex;
								}
								else {
									split_face = face;
									copy0(uv, face->uv, sizeof(D3_FLOOR_FACE_UV));
									u = (uv->u1 + uv->u2) * 0.5f;
									v = (uv->v1 + uv->v2) * 0.5f;
									uv->u2 = u;
									uv->v2 = v;
									copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
									face->uv = uv;
									face->vertices[2] = vertex;
									floor->chunks[row][col].uv_count++;
									uv++;
									copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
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
								copy0(uv, split_face->uv, sizeof(D3_FLOOR_FACE_UV));
								u = (uv->u1 + uv->u2) * 0.5f;
								v = (uv->v1 + uv->v2) * 0.5f;
								uv->u2 = u;
								uv->v2 = v;
								copy0(new_face, split_face, sizeof(D3_FLOOR_FACE));
								split_face->vertices[2] = vertex;
								split_face->uv = uv;
								floor->chunks[row][col].uv_count++;
								uv++;
								copy0(uv, new_face->uv, sizeof(D3_FLOOR_FACE_UV));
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
		d3_UpdateAnimatedFloorMaterials(gm_GameTicks, floor->water_region_count, floor->water_regions);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			chunk = &floor->chunks[row][col];
			if (chunk->step == 0) {
				continue;
			}
			d3_FrameMinDepth = MIN(chunk->min_depth, d3_FrameMinDepth);
			d3_FrameMaxDepth = MAX(chunk->max_depth, d3_FrameMaxDepth);
			clip_planes = &d3_FrustumPlaneSets[chunk->clip_mask & 0x3f];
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
