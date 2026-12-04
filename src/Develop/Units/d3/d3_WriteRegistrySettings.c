#include <string.h>
extern char str_d3_screen_res_x[16];
extern char str_d3_screen_res_y[16];
extern char str_d3_screen_res_depth[20];
extern char str_d3d_use_triple[15];
extern char str_d3_max_polys[13];
extern char str_d3_max_textures[16];
extern char str_d3_max_mipmaps[15];
extern char str_d3d_floortex_divider[21];
extern char str_d3d_z_buffer_depth[19];
extern char str_d3d_static_texture_fourcc[26];
extern char str_d3d_windowed[13];
extern char str_d3io_LODMode[13];
extern char str_d3_window_width[16];
extern char str_d3_window_height[17];
extern char str_d3_window_x_offset[19];
extern char str_d3_window_y_offset[19];
extern char str_d3_window_near_z[17];
extern char str_d3_window_far_z[16];
extern char str_d3_window_viewdistance[23];
extern char str_d3_registry_version[20];
extern char str_empty[];
int __cdecl io_OpenRegistryKey(int, int);
void __cdecl io_WriteRegistryDword(int, char*, int);
void __cdecl io_WriteRegistryString(int, char*, char*);
void __cdecl io_WriteRegistryFloat(int, char*, int);
void __cdecl io_CloseRegistryKey(int);

/* ADDRESS: GOLDTL 0x0044c6f0 */
void __cdecl d3_WriteRegistrySettings(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
			  int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16,
			  int a17, int a18, int a19, int a20, int a21, int a22, int sectionName)
{
	char* lodText;
	char buf[0x100];
	int sectionId;

	sectionId = io_OpenRegistryKey(sectionName, 2);
	if (sectionId == -1) {
		return;
	}
	io_WriteRegistryDword(sectionId, str_d3_screen_res_x, a1);
	io_WriteRegistryDword(sectionId, str_d3_screen_res_y, a2);
	io_WriteRegistryDword(sectionId, str_d3_screen_res_depth, a3);
	io_WriteRegistryDword(sectionId, str_d3d_use_triple, a4);
	io_WriteRegistryDword(sectionId, str_d3_max_polys, a6);
	io_WriteRegistryDword(sectionId, str_d3_max_textures, a7);
	io_WriteRegistryDword(sectionId, str_d3_max_mipmaps, a8);
	io_WriteRegistryDword(sectionId, str_d3d_floortex_divider, a12);
	io_WriteRegistryDword(sectionId, str_d3d_z_buffer_depth, a9);
	io_WriteRegistryDword(sectionId, str_d3d_static_texture_fourcc, a10);
	io_WriteRegistryDword(sectionId, str_d3d_windowed, a5);
	lodText = buf;
	switch (*(int*) 0x67ac90) {
	case 1:
		strcpy(lodText, "d3io_LOD_SWITCH");
		break;
	case 2:
		strcpy(lodText, "d3io_LOD_LOW");
		break;
	case 4:
		strcpy(lodText, "d3io_LOD_HIGH");
		break;
	default:
		lodText[0] = str_empty[0];
		break;
	}
	io_WriteRegistryString(sectionId, str_d3io_LODMode, lodText);
	io_WriteRegistryFloat(sectionId, str_d3_window_width, a16);
	io_WriteRegistryFloat(sectionId, str_d3_window_height, a17);
	io_WriteRegistryFloat(sectionId, str_d3_window_x_offset, a18);
	io_WriteRegistryFloat(sectionId, str_d3_window_y_offset, a19);
	io_WriteRegistryFloat(sectionId, str_d3_window_near_z, a20);
	io_WriteRegistryFloat(sectionId, str_d3_window_far_z, a21);
	io_WriteRegistryFloat(sectionId, str_d3_window_viewdistance, a22);
	io_WriteRegistryDword(sectionId, str_d3_registry_version, 3);
	io_CloseRegistryKey(sectionId);
}
