#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"

/* SIZE 0x1f4 */
typedef struct Cell {
	char pad[0x1ee];
	char water_surface_enabled;
	char pad2[5];
} Cell;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"

float* __stdcall D3DXMatrixTranslationDispatch(float*, float, float, float);
float* __stdcall D3DXMatrixMultiplyDispatch(float*, float*, float*);
void d3_UpdateAnimatedFloorMaterials(int, int, int);
void d3_RenderFloorCellWater(char*, Cell*);

/* ADDRESS: GOLDDE 0x00439930 */
void d3_RenderWaterFloorCells(char* floor, char update_animated_materials)
{
	float floor_transform[16];
	Cell(*cells)[8];
	int cell_row;
	int cell_column;

	D3DXMatrixTranslationDispatch(
		floor_transform,
		*(float*) (floor + 0x50) - *(float*) ((d3_ActiveCamera) + 0x4c),
		*(float*) (floor + 0x54) - *(float*) ((d3_ActiveCamera) + 0x50),
		*(float*) (floor + 0x58) - *(float*) ((d3_ActiveCamera) + 0x54)
	);
	D3DXMatrixMultiplyDispatch(floor_transform, floor_transform, (float*) ((d3_ActiveCamera) + 0x18c));
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x100, floor_transform);
	if (update_animated_materials != 0) {
		d3_UpdateAnimatedFloorMaterials(
			gm_GameTicks,
			((D3_FLOOR_TL*) floor)->waterRegionCount,
			((D3_FLOOR_TL*) floor)->waterRegions
		);
	}
	cells = (Cell(*)[8])(floor + 0xa0);
	for (cell_row = 0; cell_row < 8; cell_row++) {
		for (cell_column = 0; cell_column < 8; cell_column++) {
			if (cells[cell_row][cell_column].water_surface_enabled != 0) {
				d3_RenderFloorCellWater(floor, &cells[cell_row][cell_column]);
			}
		}
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, 0x10);
}
