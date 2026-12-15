#include "Develop/Units/d3/d3_floor_cell.h"

#include <math.h>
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
void d3_SetRenderMaterialState(int, int, int, int, int);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x439230: addresses read from its body (D18) */
#define FLOOR_CELL_AXIS_Z_X_VA 0xfe7470
#define SCENE_LIGHTING_Y_VA 0x6619e8
#define SCENE_AMBIENT_BLUE_VA 0x62649c
#else
#define FLOOR_CELL_AXIS_Z_X_VA 0x1042160
#define SCENE_LIGHTING_Y_VA 0x6b86c8
#define SCENE_AMBIENT_BLUE_VA 0x67bbe4
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x439230: paired native operands (D18) */
#define WATER_COLOR_CHANNEL_MAX_VA 0x6157c4
#define UNIT_AXIS_X_VA 0x615c40
#define UNIT_AXIS_Y_VA 0x615c44
#define UNIT_AXIS_Z_VA 0x615c48
#define SCENE_AMBIENT_RED_VA 0x626494
#define SCENE_AMBIENT_GREEN_VA 0x626498
#define DIRECT3D_DEVICE_VA 0x65f100
#define SCENE_LIGHTING_X_VA 0x6619e4
#define SCENE_LIGHTING_Z_VA 0x6619ec
#define FLOOR_CELL_AXIS_Z_Y_VA 0xfe7474
#define FLOOR_CELL_AXIS_Z_Z_VA 0xfe7478
#define FRAME_VERTEX_COUNT_VA 0xfe7904
#define RENDERED_FACE_COUNT_VA 0xfe7908
#define FRAME_FACE_COUNT_VA 0xfe81a8
#define RENDERED_VERTEX_COUNT_VA 0xff7aac
#else
#define WATER_COLOR_CHANNEL_MAX_VA 0x6628a4
#define UNIT_AXIS_X_VA 0x662d40
#define UNIT_AXIS_Y_VA 0x662d44
#define UNIT_AXIS_Z_VA 0x662d48
#define SCENE_AMBIENT_RED_VA 0x67bbdc
#define SCENE_AMBIENT_GREEN_VA 0x67bbe0
#define DIRECT3D_DEVICE_VA 0x6b5de0
#define SCENE_LIGHTING_X_VA 0x6b86c4
#define SCENE_LIGHTING_Z_VA 0x6b86cc
#define FLOOR_CELL_AXIS_Z_Y_VA 0x1042164
#define FLOOR_CELL_AXIS_Z_Z_VA 0x1042168
#define FRAME_VERTEX_COUNT_VA 0x1042a04
#define RENDERED_FACE_COUNT_VA 0x1042a08
#define FRAME_FACE_COUNT_VA 0x10432a8
#define RENDERED_VERTEX_COUNT_VA 0x1052bac
#endif
/* ADDRESS: GOLDTL 0x00440870 */
/* ADDRESS: GOLDDE 0x00439230 */
void d3_RenderFloorCellWater(char* o, D3_FLOOR_CELL* cell)
{
	char* floor;
	char* map;
	char* bmp;
	char* r;
	char* ent;
	char* obj;
	int* t;
	int* e;
	int i;
	int j;
	int a;
	int row;
	int rowbase;
	int stride;
	int mask;
	int bd;
	int idx;
	char lighting_sample;
	int patch_row_index;
	char* fp;
	int end;
	volatile unsigned int red;
	volatile unsigned int green;
	volatile unsigned int blue;
	unsigned int col;
	float vertex_position[3];
	float h2;
	unsigned int height_sample;
	float f;
	float v[3];
	float d;
	float base;

	floor = o;
	if (floor == 0 || cell == 0 || cell->waterSurfaceEnabled == 0 || cell->waterCellEnabled == 0 ||
		cell->indexBuffer == 0 || cell->vertexBuffer == 0) {
		return;
	}
	v[0] = *(float*) FLOOR_CELL_AXIS_Z_X_VA;
	v[1] = *(float*) FLOOR_CELL_AXIS_Z_Y_VA;
	v[2] = *(float*) FLOOR_CELL_AXIS_Z_Z_VA;
	d3_NormalizeVector(v);
	stride = *(int*) floor;
	bmp = *(char**) (floor + 0x18);
	mask = *(int*) (floor + 0xc);
	d = 0.5f - (float) fabs(
				   *(float*) UNIT_AXIS_Z_VA * v[2] + *(float*) UNIT_AXIS_Y_VA * v[1] + *(float*) UNIT_AXIS_X_VA * v[0]
			   );
	((IDev*) cell->vertexBuffer)->v->Lock(cell->vertexBuffer, 0, 0, (void**) &o, 0x2000);
	map = cell->waterSpanMap;
	e = (int*) (map + 4);
	t = (int*) (map + 12);
	if (*e >= 0) {
		do {
			a = t[-2];
			row = *((unsigned char*) t + 4);
			rowbase = (a & mask) * stride;
			patch_row_index = a & 3;
			vertex_position[0] = a * *(float*) (floor + 0x70);
			vertex_position[1] = a * *(float*) (floor + 0x74);
			vertex_position[2] = a * *(float*) (floor + 0x78);
			vertex_position[0] = vertex_position[0] + t[-1] * *(float*) (floor + 0x60);
			vertex_position[1] = vertex_position[1] + t[-1] * *(float*) (floor + 0x64);
			vertex_position[2] = vertex_position[2] + t[-1] * *(float*) (floor + 0x68);
			r = *(char**) (floor + 0x7da0) + row * 0x158;
			bd = *((unsigned char*) r + 8);
			h2 = d * *(float*) (r + 0x14) + (float) bd;
			if ((*((unsigned char*) r + 0xa) & 1) != 0) {
				end = *t;
				for (j = t[-1]; j <= end; j++) {
					idx = (j & mask) + rowbase;
					height_sample = *((unsigned char*) bmp + idx);
					*(float*) o = vertex_position[0] + *(float*) (r + 0x38 + ((j & 3) + patch_row_index * 4) * 0x10);
					*(float*) (o + 4) = height_sample * *(float*) (floor + 0x84) +
										*(float*) (r + 0x3c + ((j & 3) + patch_row_index * 4) * 0x10) +
										vertex_position[1];
					*(float*) (o + 8) =
						vertex_position[2] + *(float*) (r + 0x40 + ((j & 3) + patch_row_index * 4) * 0x10);
					f = h2 + *(float*) (r + 0x44 + ((j & 3) + patch_row_index * 4) * 0x10);
					if (f < 0.0f) {
						f = 0.0f;
					}
					else if (*(float*) WATER_COLOR_CHANNEL_MAX_VA < f) {
						f = *(float*) WATER_COLOR_CHANNEL_MAX_VA;
					}
					col = (int) f;
					*(unsigned int*) (o + 0xc) = ((col | 0xffffff00) << 8 | (col & 0xff)) << 8 | (col & 0xff);
					*(float*) (o + 0x10) = (float) j + *(float*) (r + 0x148);
					*(float*) (o + 0x14) = (float) t[-2] + *(float*) (r + 0x14c);
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			else {
				end = *t;
				for (j = t[-1]; j <= end; j++) {
					idx = (j & mask) + rowbase;
					height_sample = *((unsigned char*) bmp + idx);
					*(float*) o = vertex_position[0] + *(float*) (r + 0x38 + ((j & 3) + patch_row_index * 4) * 0x10);
					*(float*) (o + 4) = height_sample * *(float*) (floor + 0x84) +
										*(float*) (r + 0x3c + ((j & 3) + patch_row_index * 4) * 0x10) +
										vertex_position[1];
					*(float*) (o + 8) =
						vertex_position[2] + *(float*) (r + 0x40 + ((j & 3) + patch_row_index * 4) * 0x10);
					f = h2 + *(float*) (r + 0x44 + ((j & 3) + patch_row_index * 4) * 0x10);
					if (f < 0.0f) {
						f = 0.0f;
					}
					else if (*(float*) WATER_COLOR_CHANNEL_MAX_VA < f) {
						f = *(float*) WATER_COLOR_CHANNEL_MAX_VA;
					}
					col = (int) f;
					lighting_sample = *((unsigned char*) *(char**) (floor + 0x1c) + idx);
					base = (float) (unsigned char) (lighting_sample & 0x7f) * 2.0f;
					if (lighting_sample < 0) {
						f = base * *(float*) (floor + 0x90) + *(float*) SCENE_AMBIENT_RED_VA +
							*(float*) SCENE_LIGHTING_X_VA;
						red = (int) f;
						if (red > 0xff) {
							red = 0xff;
						}
						f = base * *(float*) (floor + 0x94) + *(float*) SCENE_AMBIENT_GREEN_VA +
							*(float*) SCENE_LIGHTING_Y_VA;
						green = (int) f;
						if (green > 0xff) {
							green = 0xff;
						}
						f = base * *(float*) (floor + 0x98) + *(float*) SCENE_AMBIENT_BLUE_VA +
							*(float*) SCENE_LIGHTING_Z_VA;
						blue = (int) f;
						if (blue > 0xff) {
							blue = 0xff;
						}
					}
					else {
						f = base * *(float*) (floor + 0x90) + *(float*) SCENE_AMBIENT_RED_VA;
						red = (int) f;
						if (red > 0xff) {
							red = 0xff;
						}
						f = base * *(float*) (floor + 0x94) + *(float*) SCENE_AMBIENT_GREEN_VA;
						green = (int) f;
						if (green > 0xff) {
							green = 0xff;
						}
						f = base * *(float*) (floor + 0x98) + *(float*) SCENE_AMBIENT_BLUE_VA;
						blue = (int) f;
						if (blue > 0xff) {
							blue = 0xff;
						}
					}
					*(unsigned int*) (o + 0xc) = ((col << 8 | (red & 0xff)) << 8 | (green & 0xff)) << 8 | (blue & 0xff);
					*(float*) (o + 0x10) = (float) j + *(float*) (r + 0x148);
					*(float*) (o + 0x14) = (float) t[-2] + *(float*) (r + 0x14c);
					vertex_position[0] = vertex_position[0] + *(float*) (floor + 0x60);
					o += 0x18;
				}
			}
			t = (int*) ((char*) t + 20);
			e = (int*) ((char*) t - 8);
		} while (*e >= 0);
	}
	((IDev*) cell->vertexBuffer)->v->Unlock(cell->vertexBuffer);
	row = *(volatile int*) FRAME_FACE_COUNT_VA + cell->f_1b0;
	*(volatile int*) FRAME_FACE_COUNT_VA = row;
	idx = *(volatile int*) RENDERED_FACE_COUNT_VA + cell->f_1b0;
	*(volatile int*) RENDERED_FACE_COUNT_VA = idx;
	a = *(volatile int*) FRAME_VERTEX_COUNT_VA + cell->f_1ac;
	*(volatile int*) FRAME_VERTEX_COUNT_VA = a;
	rowbase = *(volatile int*) RENDERED_VERTEX_COUNT_VA + cell->f_1ac;
	*(volatile int*) RENDERED_VERTEX_COUNT_VA = rowbase;
	((IDev*) *(void**) DIRECT3D_DEVICE_VA)->v->SetVertexShader(*(void**) DIRECT3D_DEVICE_VA, 0x142);
	((IDev*) *(void**) DIRECT3D_DEVICE_VA)
		->v->SetStreamSource(*(void**) DIRECT3D_DEVICE_VA, 0, cell->vertexBuffer, 0x18);
	((IDev*) *(void**) DIRECT3D_DEVICE_VA)->v->SetIndices(*(void**) DIRECT3D_DEVICE_VA, cell->indexBuffer, 0);
	for (i = 0; i < cell->waterDrawRecordCount; i++) {
		ent = *(char**) (cell->waterDrawRecords + i * 0x14 + 0x10);
		obj = *(char**) (ent + 4);
		d3_SetRenderMaterialState(
			*((unsigned char*) ent + 8),
			*((unsigned char*) ent + 0xa) & 1,
			0,
			(*((unsigned char*) ent + 0xa) >> 1) & 1,
			0
		);
		((IDev*) *(void**) DIRECT3D_DEVICE_VA)->v->SetRenderState(*(void**) DIRECT3D_DEVICE_VA, 0x2f, 0);
		((IDev*) *(void**) DIRECT3D_DEVICE_VA)->v->SetTexture(*(void**) DIRECT3D_DEVICE_VA, 0, *(int*) (obj + 0x50));
		((IDev*) *(void**) DIRECT3D_DEVICE_VA)
			->v->DrawIndexedPrimitive(
				*(void**) DIRECT3D_DEVICE_VA,
				4,
				*(int*) (cell->waterDrawRecords + i * 0x14),
				*(int*) (cell->waterDrawRecords + i * 0x14 + 4),
				*(int*) (cell->waterDrawRecords + i * 0x14 + 8),
				*(int*) (cell->waterDrawRecords + i * 0x14 + 0xc)
			);
	}
}
