#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_texture_formats.h"

extern unsigned int d3_FloorBlueTable;
extern unsigned char g_63373c;
extern unsigned char d3_FloorRenderModeFlags;

/* Texture coordinates of the two triangles of a water tile. */
D3_FLOOR_FACE_UV d3_FloorWaterLowerUv;
D3_FLOOR_FACE_UV d3_FloorWaterUpperUv;

extern void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
extern void d3_InitFloorTileCache(int count);
extern void d3_SetFloorTextureResolution(unsigned int resolution);
extern void d3_BuildFloorTileAtlasCoordinates(float* coords);
/* ADDRESS: GOLD 0x0043fe00 */
/* ADDRESS: GOLDDE 0x0043fe00 */
void d3_InitFloorTileRenderer(int count, unsigned int resolution, unsigned char mode, unsigned char option)
{
	dd_BuildPixelChannelTables(
		d3d_UsedTexFormat.alpha_format.red_mask,
		d3d_UsedTexFormat.alpha_format.green_mask,
		d3d_UsedTexFormat.alpha_format.blue_mask,
		&d3_FloorBlueTable
	);
	d3_InitFloorTileCache(count);
	d3_SetFloorTextureResolution(resolution);
	g_63373c = mode;
	d3_FloorRenderModeFlags = option;
	d3_FloorWaterLowerUv.u0 = 0.0f;
	d3_FloorWaterLowerUv.v0 = 0.0f;
	d3_FloorWaterLowerUv.u1 = 1.0f;
	d3_FloorWaterLowerUv.v1 = 1.0f;
	d3_FloorWaterLowerUv.u2 = 0.0f;
	d3_FloorWaterLowerUv.v2 = 1.0f;
	d3_FloorWaterUpperUv.u0 = 0.0f;
	d3_FloorWaterUpperUv.v0 = 0.0f;
	d3_FloorWaterUpperUv.u1 = 1.0f;
	d3_FloorWaterUpperUv.v1 = 0.0f;
	d3_FloorWaterUpperUv.u2 = 1.0f;
	d3_FloorWaterUpperUv.v2 = 1.0f;
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
}
