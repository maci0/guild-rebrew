#include "Develop/Units/d8_vesa/d3d_device_view.h"


/* SIZE 0x1f4 */
typedef struct Cell {
	char pad[0x1ee];
	char on;
	char pad2[5];
} Cell;

#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


float* __stdcall D3DXMatrixTranslationDispatch(float*, float, float, float);
float* __stdcall D3DXMatrixMultiplyDispatch(float*, float*, float*);
void d3_UpdateAnimatedFloorMaterials(int, int, int);
void d3_RenderFloorCellWater(char*, Cell*);

/* ADDRESS: GOLDDE 0x00439930 */
void d3_RenderWaterFloorCells(char* o, char flag)
{
	float m[16];
	Cell (*cells)[8];
	int a;
	int b;

	D3DXMatrixTranslationDispatch(m, *(float*) (o + 0x50) - *(float*) ((d3_ActiveCamera) + 0x4c), *(float*) (o + 0x54) - *(float*) ((d3_ActiveCamera) + 0x50),
	             *(float*) (o + 0x58) - *(float*) ((d3_ActiveCamera) + 0x54));
	D3DXMatrixMultiplyDispatch(m, m, (float*) ((d3_ActiveCamera) + 0x18c));
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x100, m);
	if (flag != 0) {
		d3_UpdateAnimatedFloorMaterials(gm_GameTicks, *(unsigned char*) (o + 0x8035), *(int*) (o + 0x7da0));
	}
	cells = (Cell (*)[8]) (o + 0xa0);
	for (a = 0; a < 8; a++) {
		for (b = 0; b < 8; b++) {
			if (cells[a][b].on != 0) {
				d3_RenderFloorCellWater(o, &cells[a][b]);
			}
		}
	}
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, 0x10);
}
