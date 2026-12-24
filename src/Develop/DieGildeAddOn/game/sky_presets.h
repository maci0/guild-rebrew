#ifndef SKY_PRESETS_H
#define SKY_PRESETS_H

/* A sky layer texture with the arguments of its d3_CreateSkyLayer call. */
typedef struct SKY_LAYER_PRESET {
	char texture_name[0x40];
	float scale;
	float v_scale;
	float v_offset;
} SKY_LAYER_PRESET;
/* SIZE 0x4c */

/* Sets for fine, cloudy and dark weather; the names of the sets are inferred. */
extern SKY_LAYER_PRESET gm_FineSkyPresets[4];
extern SKY_LAYER_PRESET gm_CloudySkyPresets[3];
extern SKY_LAYER_PRESET gm_DarkSkyPresets[3];

#endif
