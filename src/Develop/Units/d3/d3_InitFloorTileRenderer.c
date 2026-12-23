#include "Develop/Units/d3/d3_floor_gold.h"

extern unsigned int g_fe79fc;
extern unsigned int g_fe7a00;
extern unsigned int g_fe7a04;
extern unsigned int d3_FloorBlueTable;
extern unsigned char g_63373c;
extern unsigned char g_63373d;
extern float g_fbb8a0;
extern float g_fbb8a4;
extern float g_fbb8a8;
extern float g_fbb8ac;
extern float g_fbb8b0;
extern float g_fbb8b4;
extern float g_fbb8c0;
extern float g_fbb8c4;
extern float g_fbb8c8;
extern float g_fbb8cc;
extern float g_fbb8d0;
extern float g_fbb8d4;

extern void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
extern void d3_InitFloorTileCache(int count);
extern void d3_SetFloorTextureResolution(unsigned int resolution);
extern void d3_BuildFloorTileAtlasCoordinates(float* coords);
/* ADDRESS: GOLD 0x0043fe00 */
/* ADDRESS: GOLDDE 0x0043fe00 */
void d3_InitFloorTileRenderer(int count, unsigned int resolution, unsigned char mode, unsigned char option)
{
	dd_BuildPixelChannelTables(g_fe79fc, g_fe7a00, g_fe7a04, &d3_FloorBlueTable);
	d3_InitFloorTileCache(count);
	d3_SetFloorTextureResolution(resolution);
	g_63373c = mode;
	g_63373d = option;
	g_fbb8a0 = 0.0f;
	g_fbb8a4 = 0.0f;
	g_fbb8a8 = 1.0f;
	g_fbb8ac = 1.0f;
	g_fbb8b0 = 0.0f;
	g_fbb8b4 = 1.0f;
	g_fbb8c0 = 0.0f;
	g_fbb8c4 = 0.0f;
	g_fbb8c8 = 1.0f;
	g_fbb8cc = 0.0f;
	g_fbb8d0 = 1.0f;
	g_fbb8d4 = 1.0f;
	d3_BuildFloorTileAtlasCoordinates((float*) d3_FloorTileUvs);
}
