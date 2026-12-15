#ifndef D3_FLOOR_MATERIAL_H
#define D3_FLOOR_MATERIAL_H

/* Texture selection, UV scrolling and wave data in the native 0x158-byte record. */
typedef struct D3_FLOOR_MATERIAL {
	char* base_texture;
	int active_texture;
	unsigned char brightness_base;
	unsigned char unknown_09;
	unsigned char water_render_flags;
	unsigned char unknown_0b;
	float u_scroll_rate;
	float v_scroll_rate;
	float brightness_scale;
	float wave_phase_rate[4];
	float wave_amplitude[4];
	float wave_output[16][4];
	float wave_phase[4];
	float u_scroll;
	float v_scroll;
	unsigned int last_update_time;
	unsigned char unknown_154[4];
} D3_FLOOR_MATERIAL;

typedef char D3_FLOOR_MATERIAL_size_check[(sizeof(D3_FLOOR_MATERIAL) == 0x158) ? 1 : -1];

#endif
