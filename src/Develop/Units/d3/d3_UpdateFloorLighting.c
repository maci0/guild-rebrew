#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"

#include <math.h>

extern float d3_UnitAxisVectors[3];
extern VECTOR3 d3_SceneLightingVec;
extern float d3_FloorLightFalloffTable[0x400];

void d3_TransformDirection(char* node, float* in, float* out);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx);
char d3_CollectFloorLightCallback(char* node, void* ctx);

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

/* Light colour of the floor, 0..1, or 255 without a light. */
typedef struct {
	float unused, red, green, blue;
} FLOOR_LIGHT;

/* The handler stores the first light it finds. */
typedef struct {
	D3_FLOOR_TL* floor;
	char* light;
} LIGHT_SEARCH;

#pragma optimize("y", off)

/* Sets size bytes at dst to 0. */
__inline static void fill0(void* dst, int count)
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
	/* clang-format off */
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
	/* clang-format on */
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
	/* clang-format off */
	__asm {
		fld value               ; st0 = value
		mov edx, out            ; edx = destination
		fistp dword ptr [edx]   ; store rounded, pop
	}
	/* clang-format on */
#endif
}

/* Rebuilds the light mask from the slopes of the height map, then the positions, colours and texture coordinates of
 * all floor meshes. */
/* ADDRESS: GOLDTL 0x0043ef20 */
/* ADDRESS: GOLDDETL 0x00437af0 */
void d3_UpdateFloorLighting(char* floor_data)
{
	D3_FLOOR_TL* floor = (D3_FLOOR_TL*) floor_data;
	LIGHT_SEARCH search;
	int cell_y, cell_x, texture;
	int value;

	if ((floor->renderFlags & 2) || floor->lightMask == 0) {
		return;
	}
	d3_InvalidateFloorChunks((char*) floor);
	{
		int size = floor->heightGridSide;

		fill0((void*) floor->lightMask, floor->heightGridSide * floor->heightGridSide);
		search.floor = floor;
		search.light = 0;
		d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0xe, d3_CollectFloorLightCallback, &search);
		if (search.light != 0) {
			unsigned char *heights, *mask;
			float normal[4];
			float direction[4];
			float strength, slope_x_scale, slope_y_scale, up, dx, dy, scale, dot;
			int x, y, wrap;

			strength = *(float*) (search.light + 0x94) * 0.5f;
			((FLOOR_LIGHT*) floor->pad_8c)->red = *(float*) (search.light + 0x5c) * 0.003921569f;
			((FLOOR_LIGHT*) floor->pad_8c)->green = *(float*) (search.light + 0x60) * 0.003921569f;
			((FLOOR_LIGHT*) floor->pad_8c)->blue = *(float*) (search.light + 0x64) * 0.003921569f;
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
			((FLOOR_LIGHT*) floor->pad_8c)->red = 255.0f;
			((FLOOR_LIGHT*) floor->pad_8c)->green = 255.0f;
			((FLOOR_LIGHT*) floor->pad_8c)->blue = 255.0f;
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
								d3_SceneLightingVec.x +
									(shade * ((FLOOR_LIGHT*) floor->pad_8c)->red + d3_SceneAmbientColor.x),
								&red
							);
							if ((unsigned int) red > 0xff) {
								red = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.y +
									(shade * ((FLOOR_LIGHT*) floor->pad_8c)->green + d3_SceneAmbientColor.y),
								&green
							);
							if ((unsigned int) green > 0xff) {
								green = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.z +
									(shade * ((FLOOR_LIGHT*) floor->pad_8c)->blue + d3_SceneAmbientColor.z),
								&blue
							);
							if ((unsigned int) blue > 0xff) {
								blue = 0xff;
							}
						}
						else {
							round_to_int(shade * ((FLOOR_LIGHT*) floor->pad_8c)->red + d3_SceneAmbientColor.x, &red);
							red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
							round_to_int(
								shade * ((FLOOR_LIGHT*) floor->pad_8c)->green + d3_SceneAmbientColor.y,
								&green
							);
							green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
							round_to_int(shade * ((FLOOR_LIGHT*) floor->pad_8c)->blue + d3_SceneAmbientColor.z, &blue);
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
								d3_SceneLightingVec.x +
									(shade * ((FLOOR_LIGHT*) floor->pad_8c)->red + d3_SceneAmbientColor.x),
								&red
							);
							if ((unsigned int) red > 0xff) {
								red = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.y +
									(shade * ((FLOOR_LIGHT*) floor->pad_8c)->green + d3_SceneAmbientColor.y),
								&green
							);
							if ((unsigned int) green > 0xff) {
								green = 0xff;
							}
							round_to_int(
								d3_SceneLightingVec.z +
									(shade * ((FLOOR_LIGHT*) floor->pad_8c)->blue + d3_SceneAmbientColor.z),
								&blue
							);
							if ((unsigned int) blue > 0xff) {
								blue = 0xff;
							}
						}
						else {
							round_to_int(shade * ((FLOOR_LIGHT*) floor->pad_8c)->red + d3_SceneAmbientColor.x, &red);
							red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
							round_to_int(
								shade * ((FLOOR_LIGHT*) floor->pad_8c)->green + d3_SceneAmbientColor.y,
								&green
							);
							green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
							round_to_int(shade * ((FLOOR_LIGHT*) floor->pad_8c)->blue + d3_SceneAmbientColor.z, &blue);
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
