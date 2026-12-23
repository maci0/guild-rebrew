#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_floor_cell.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/client_types.h"

#include <math.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern float d3_FloorCellAxisZ[3];
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;
extern int d3_RenderedVertexCount;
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

void d3_NormalizeVector(float* v);
extern float d3_UnitAxisVectors[3];
static const float flt_255_0 = 255.0f;
extern VECTOR3 d3_SceneAmbientColor;
extern float d3_SceneAmbientColorG;
extern float d3_SceneAmbientColorB;
extern VECTOR3 d3_SceneLightingVec;
extern void* d3_Direct3DDevice8;
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x439230: addresses read from its body (D18) */
#define FLOOR_CELL_AXIS_Z_X_VA ((int) d3_FloorCellAxisZ)
#define SCENE_LIGHTING_Y_VA 0x6619e8
#define SCENE_AMBIENT_BLUE_VA 0x62649c
#else
#define FLOOR_CELL_AXIS_Z_X_VA ((int) d3_FloorCellAxisZ)
#define SCENE_LIGHTING_Y_VA 0x6b86c8
#define SCENE_AMBIENT_BLUE_VA 0x67bbe4
#endif
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x439230: paired native operands (D18) */
#define WATER_COLOR_CHANNEL_MAX_VA ((int) &flt_255_0)
#define UNIT_AXIS_X_VA ((int) d3_UnitAxisVectors)
#define UNIT_AXIS_Y_VA 0x615c44
#define UNIT_AXIS_Z_VA 0x615c48
#define SCENE_AMBIENT_RED_VA ((int) &d3_SceneAmbientColor)
#define SCENE_AMBIENT_GREEN_VA 0x626498
#define DIRECT3D_DEVICE_VA ((int) &d3_Direct3DDevice8)
#define SCENE_LIGHTING_X_VA ((int) &d3_SceneLightingVec)
#define SCENE_LIGHTING_Z_VA 0x6619ec
#define FLOOR_CELL_AXIS_Z_Y_VA ((int) d3_FloorCellAxisZ + 0x4)
#define FLOOR_CELL_AXIS_Z_Z_VA 0xfe7478
#define FRAME_VERTEX_COUNT_VA ((int) &d3_FrameVertexCount)
#define RENDERED_FACE_COUNT_VA 0xfe7908
#define FRAME_FACE_COUNT_VA ((int) &d3_FrameFaceCount)
#define RENDERED_VERTEX_COUNT_VA ((int) &d3_RenderedVertexCount)
#else
#define WATER_COLOR_CHANNEL_MAX_VA ((int) &flt_255_0)
#define UNIT_AXIS_X_VA ((int) d3_UnitAxisVectors)
#define UNIT_AXIS_Y_VA 0x662d44
#define UNIT_AXIS_Z_VA 0x662d48
#define SCENE_AMBIENT_RED_VA ((int) &d3_SceneAmbientColor)
#define SCENE_AMBIENT_GREEN_VA 0x67bbe0
#define DIRECT3D_DEVICE_VA ((int) &d3_Direct3DDevice8)
#define SCENE_LIGHTING_X_VA ((int) &d3_SceneLightingVec)
#define SCENE_LIGHTING_Z_VA 0x6b86cc
#define FLOOR_CELL_AXIS_Z_Y_VA ((int) d3_FloorCellAxisZ + 0x4)
#define FLOOR_CELL_AXIS_Z_Z_VA 0x1042168
#define FRAME_VERTEX_COUNT_VA ((int) &d3_FrameVertexCount)
#define RENDERED_FACE_COUNT_VA 0x1042a08
#define FRAME_FACE_COUNT_VA ((int) &d3_FrameFaceCount)
#define RENDERED_VERTEX_COUNT_VA ((int) &d3_RenderedVertexCount)
#endif
/* ADDRESS: GOLDTL 0x00440870 */
/* ADDRESS: GOLDDETL 0x00439230 */
void d3_RenderFloorCellWater(char* o, D3_FLOOR_CELL* cell)
{
	char* floor;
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
	char lighting_sample;
	int patch_row_index;
	int last_column;
	int red;
	int green;
	int blue;
	unsigned int col;
	float cell_normal[4];
	float vertex_position[4];
	float h2;
	int height_sample;
	float f;
	float d;
	float shade;

	floor = o;
	if (floor == 0 || cell == 0 || cell->waterSurfaceEnabled == 0 || cell->waterCellEnabled == 0 ||
		cell->indexBuffer == 0 || cell->vertexBuffer == 0) {
		return;
	}
	cell_normal[0] = *(float*) FLOOR_CELL_AXIS_Z_X_VA;
	cell_normal[1] = *(float*) FLOOR_CELL_AXIS_Z_Y_VA;
	cell_normal[2] = *(float*) FLOOR_CELL_AXIS_Z_Z_VA;
	d3_NormalizeVector(cell_normal);
	height_map_stride = *(int*) floor;
	height_map_mask = *(int*) (floor + 0xc);
	height_map = *(char**) (floor + 0x18);
	d = 0.5f - (float) fabs(
				   d3_UnitAxisVectors[2] * cell_normal[2] + d3_UnitAxisVectors[1] * cell_normal[1] +
				   d3_UnitAxisVectors[0] * cell_normal[0]
			   );
	((IDev*) cell->vertexBuffer)->v->Lock(cell->vertexBuffer, 0, 0, (void**) &o, 0x2000);
	water_spans = cell->waterSpanMap;
	span_row_field = (int*) (water_spans + 4);
	span_end_field = (int*) (water_spans + 12);
	if (*span_row_field >= 0) {
		do {
			a = span_end_field[-2];
			row = *((unsigned char*) span_end_field + 4);
			rowbase = (a & height_map_mask) * height_map_stride;
			patch_row_index = a & 3;
			vertex_position[0] = a * *(float*) (floor + 0x70);
			vertex_position[1] = a * *(float*) (floor + 0x74);
			vertex_position[2] = a * *(float*) (floor + 0x78);
			vertex_position[0] = vertex_position[0] + span_end_field[-1] * *(float*) (floor + 0x60);
			vertex_position[1] = vertex_position[1] + span_end_field[-1] * *(float*) (floor + 0x64);
			vertex_position[2] = vertex_position[2] + span_end_field[-1] * *(float*) (floor + 0x68);
			patch_record = (char*) ((D3_FLOOR_TL*) floor)->waterRegions + row * sizeof(D3_FLOOR_MATERIAL);
			bd = ((D3_FLOOR_MATERIAL*) patch_record)->brightness_base;
			h2 = d * ((D3_FLOOR_MATERIAL*) patch_record)->brightness_scale + (float) bd;
			if ((((D3_FLOOR_MATERIAL*) patch_record)->water_render_flags & 1) != 0) {
				last_column = *span_end_field;
				for (span_column = span_end_field[-1]; span_column <= last_column; span_column++) {
					idx = (span_column & height_map_mask) + rowbase;
					height_sample = *((unsigned char*) height_map + idx);
					*(float*) o =
						vertex_position[0] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][0];
					*(float*) (o + 4) =
						height_sample * *(float*) (floor + 0x84) +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][1] +
						vertex_position[1];
					*(float*) (o + 8) =
						vertex_position[2] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][2];
					col = (int) MIN(
						255.0f,
						MAX(0.0f,
							h2 + ((D3_FLOOR_MATERIAL*) patch_record)
									 ->wave_output[(span_column & 3) + patch_row_index * 4][3])
					);
					*(unsigned int*) (o + 0xc) = ((col | 0xffffff00) << 8 | (col & 0xff)) << 8 | (col & 0xff);
					*(float*) (o + 0x10) = (float) span_column + ((D3_FLOOR_MATERIAL*) patch_record)->u_scroll;
					*(float*) (o + 0x14) = (float) span_end_field[-2] + ((D3_FLOOR_MATERIAL*) patch_record)->v_scroll;
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			else {
				last_column = *span_end_field;
				for (span_column = span_end_field[-1]; span_column <= last_column; span_column++) {
					idx = (span_column & height_map_mask) + rowbase;
					height_sample = *((unsigned char*) height_map + idx);
					*(float*) o =
						vertex_position[0] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][0];
					*(float*) (o + 4) =
						height_sample * *(float*) (floor + 0x84) +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][1] +
						vertex_position[1];
					*(float*) (o + 8) =
						vertex_position[2] +
						((D3_FLOOR_MATERIAL*) patch_record)->wave_output[(span_column & 3) + patch_row_index * 4][2];
					col = (int) MIN(
						255.0f,
						MAX(0.0f,
							h2 + ((D3_FLOOR_MATERIAL*) patch_record)
									 ->wave_output[(span_column & 3) + patch_row_index * 4][3])
					);
					lighting_sample = *((unsigned char*) ((D3_FLOOR_TL*) floor)->lightMask + idx);
					shade = (float) (unsigned char) (lighting_sample & 0x7f) * 2.0f;
					if (lighting_sample < 0) {
						d3_FloatToInt(
							&red,
							d3_SceneLightingVec.x + (shade * *(float*) (floor + 0x90) + d3_SceneAmbientColor.x)
						);
						if ((unsigned int) red > 0xff) {
							red = 0xff;
						}
						d3_FloatToInt(
							&green,
							d3_SceneLightingVec.y + (shade * *(float*) (floor + 0x94) + d3_SceneAmbientColorG)
						);
						if ((unsigned int) green > 0xff) {
							green = 0xff;
						}
						d3_FloatToInt(
							&blue,
							d3_SceneLightingVec.z + (shade * *(float*) (floor + 0x98) + d3_SceneAmbientColorB)
						);
						if ((unsigned int) blue > 0xff) {
							blue = 0xff;
						}
					}
					else {
						d3_FloatToInt(&red, shade * *(float*) (floor + 0x90) + d3_SceneAmbientColor.x);
						red = ((unsigned int) red > 0xff ? 0xff : red) & 0xff;
						d3_FloatToInt(&green, shade * *(float*) (floor + 0x94) + d3_SceneAmbientColorG);
						green = ((unsigned int) green > 0xff ? 0xff : green) & 0xff;
						d3_FloatToInt(&blue, shade * *(float*) (floor + 0x98) + d3_SceneAmbientColorB);
						blue = ((unsigned int) blue > 0xff ? 0xff : blue) & 0xff;
					}
					*(unsigned int*) (o + 0xc) = ((col << 8 | (red & 0xff)) << 8 | (green & 0xff)) << 8 | (blue & 0xff);
					*(float*) (o + 0x10) = (float) span_column + ((D3_FLOOR_MATERIAL*) patch_record)->u_scroll;
					*(float*) (o + 0x14) = (float) span_end_field[-2] + ((D3_FLOOR_MATERIAL*) patch_record)->v_scroll;
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			span_end_field = (int*) ((char*) span_end_field + 20);
			span_row_field = (int*) ((char*) span_end_field - 8);
		} while (*span_row_field >= 0);
	}
	((IDev*) cell->vertexBuffer)->v->Unlock(cell->vertexBuffer);
	row = *(volatile int*) FRAME_FACE_COUNT_VA + cell->waterFaceCount;
	*(volatile int*) FRAME_FACE_COUNT_VA = row;
	idx = *(volatile int*) RENDERED_FACE_COUNT_VA + cell->waterFaceCount;
	*(volatile int*) RENDERED_FACE_COUNT_VA = idx;
	a = *(volatile int*) FRAME_VERTEX_COUNT_VA + cell->waterVertexCount;
	*(volatile int*) FRAME_VERTEX_COUNT_VA = a;
	rowbase = *(volatile int*) RENDERED_VERTEX_COUNT_VA + cell->waterVertexCount;
	*(volatile int*) RENDERED_VERTEX_COUNT_VA = rowbase;
	((IDev*) d3_Direct3DDevice8)->v->SetVertexShader(d3_Direct3DDevice8, 0x142);
	((IDev*) d3_Direct3DDevice8)->v->SetStreamSource(d3_Direct3DDevice8, 0, cell->vertexBuffer, 0x18);
	((IDev*) d3_Direct3DDevice8)->v->SetIndices(d3_Direct3DDevice8, cell->indexBuffer, 0);
	for (draw_index = 0; draw_index < cell->waterDrawRecordCount; draw_index++) {
		material = *(char**) (cell->waterDrawRecords + draw_index * 0x14 + 0x10);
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
				*(int*) (cell->waterDrawRecords + draw_index * 0x14),
				*(int*) (cell->waterDrawRecords + draw_index * 0x14 + 4),
				*(int*) (cell->waterDrawRecords + draw_index * 0x14 + 8),
				*(int*) (cell->waterDrawRecords + draw_index * 0x14 + 0xc)
			);
	}
}
