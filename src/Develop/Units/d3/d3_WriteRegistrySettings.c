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
extern unsigned int d3_ModelDetailMode;
int io_OpenRegistryKey(int, int);
void io_WriteRegistryDword(int, char*, int);
void io_WriteRegistryString(int, char*, char*);
void io_WriteRegistryFloat(int, char*, int);
void io_CloseRegistryKey(int);

/* ADDRESS: GOLDTL 0x0044c6f0 */
void d3_WriteRegistrySettings(
	int screen_width,
	int screen_height,
	int color_depth,
	int use_triple_buffering,
	int windowed,
	int max_polygons,
	int max_textures,
	int max_mipmaps,
	int z_buffer_depth,
	int static_texture_fourcc,
	int unused_config_word_11,
	int floor_texture_divider,
	int unused_config_word_13,
	int unused_config_word_14,
	int unused_config_word_15,
	int window_width_bits,
	int window_height_bits,
	int window_x_offset_bits,
	int window_y_offset_bits,
	int near_z_bits,
	int far_z_bits,
	int view_distance_bits,
	int registry_subkey
)
{
	char* lodText;
	char buf[0x100];
	int sectionId;

	sectionId = io_OpenRegistryKey(registry_subkey, 2);
	if (sectionId == -1) {
		return;
	}
	io_WriteRegistryDword(sectionId, str_d3_screen_res_x, screen_width);
	io_WriteRegistryDword(sectionId, str_d3_screen_res_y, screen_height);
	io_WriteRegistryDword(sectionId, str_d3_screen_res_depth, color_depth);
	io_WriteRegistryDword(sectionId, str_d3d_use_triple, use_triple_buffering);
	io_WriteRegistryDword(sectionId, str_d3_max_polys, max_polygons);
	io_WriteRegistryDword(sectionId, str_d3_max_textures, max_textures);
	io_WriteRegistryDword(sectionId, str_d3_max_mipmaps, max_mipmaps);
	io_WriteRegistryDword(sectionId, str_d3d_floortex_divider, floor_texture_divider);
	io_WriteRegistryDword(sectionId, str_d3d_z_buffer_depth, z_buffer_depth);
	io_WriteRegistryDword(sectionId, str_d3d_static_texture_fourcc, static_texture_fourcc);
	io_WriteRegistryDword(sectionId, str_d3d_windowed, windowed);
	lodText = buf;
	switch (d3_ModelDetailMode) {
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
	io_WriteRegistryFloat(sectionId, str_d3_window_width, window_width_bits);
	io_WriteRegistryFloat(sectionId, str_d3_window_height, window_height_bits);
	io_WriteRegistryFloat(sectionId, str_d3_window_x_offset, window_x_offset_bits);
	io_WriteRegistryFloat(sectionId, str_d3_window_y_offset, window_y_offset_bits);
	io_WriteRegistryFloat(sectionId, str_d3_window_near_z, near_z_bits);
	io_WriteRegistryFloat(sectionId, str_d3_window_far_z, far_z_bits);
	io_WriteRegistryFloat(sectionId, str_d3_window_viewdistance, view_distance_bits);
	io_WriteRegistryDword(sectionId, str_d3_registry_version, 3);
	io_CloseRegistryKey(sectionId);
}
