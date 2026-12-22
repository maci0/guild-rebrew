#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

extern char* d3_TextureBank;
extern int d3_TextureFramePeriodByRate[];
extern double dbl_2_4;
extern double dbl_2_5;
extern double dbl_2_6;

#if !defined(REBREW_GOLD)
int d3_FindTextureVariant(int, int);
#endif

#if defined(REBREW_GOLD)
#define d3_TextureFramePeriodByRate ((unsigned int*) ((char*) d3_TextureScrollSpeeds + 0x38))
#define dbl_2_4 2.4
#define dbl_2_5 (2.5)
#define dbl_2_6 (2.6)
#define d3_FindTextureVariant(index, frame) ((int) d3_FindTextureVariant((index), (char) (frame)))
#define FLOOR_TEXTURE_FRAME_COUNT 0x70
#define FLOOR_TEXTURE_FRAME_RATE 0x72
#define FLOOR_TEXTURE_RECORD_SIZE 0x80
#define FLOOR_TEXTURE_INDEX(exp) ((exp) >> 7)
#define FLOOR_FRAME_COUNT(texture) (*(unsigned char*) ((texture) + FLOOR_TEXTURE_FRAME_COUNT))
#define FLOOR_RATE_FLAGS(texture) (*(unsigned char*) ((texture) + FLOOR_TEXTURE_FRAME_RATE))
#else
#include "Develop/Units/d3/d3_texture_tl.h"
#define FLOOR_FRAME_COUNT(texture) (((D3_TEXTURE_TL*) (texture))->animation_frame_count)
#define FLOOR_RATE_FLAGS(texture) (((D3_TEXTURE_TL*) (texture))->animation_rate_flags)
#define FLOOR_TEXTURE_RECORD_SIZE ((int) sizeof(D3_TEXTURE_TL))
#define FLOOR_TEXTURE_INDEX(exp) ((exp) / FLOOR_TEXTURE_RECORD_SIZE)
#endif
#define FLOOR_ANIMATION_RATE_MASK 0xf

/* ADDRESS: GOLD 0x00442ed0 */
/* ADDRESS: GOLDTL 0x00440670 */
/* ADDRESS: GOLDDETL 0x00439030 */
/* ADDRESS: GOLDDE 0x00442ed0 */
void d3_UpdateAnimatedFloorMaterials(unsigned int animation_time, unsigned int material_count, char* material)
{
	char* base_texture;
	float elapsed_ticks_float;
	float wave_sample[4];
	int elapsed_ticks;
	int wave_index;
	unsigned int remaining_materials;
	float wave_position;
	float* wave_output;
	if (material_count <= 0) {
		return;
	}
	remaining_materials = material_count;
	do {
		base_texture = ((D3_FLOOR_MATERIAL*) material)->base_texture;
		if (base_texture != 0) {
			if (FLOOR_FRAME_COUNT(base_texture) > 0 &&
				(FLOOR_RATE_FLAGS(base_texture) & FLOOR_ANIMATION_RATE_MASK) > 0) {
				((D3_FLOOR_MATERIAL*) material)->active_texture = d3_FindTextureVariant(
					FLOOR_TEXTURE_INDEX((int) (base_texture - d3_TextureBank)),
					(animation_time /
					 d3_TextureFramePeriodByRate[FLOOR_RATE_FLAGS(base_texture) & FLOOR_ANIMATION_RATE_MASK]) %
						FLOOR_FRAME_COUNT(base_texture)
				);
			}
		}
		elapsed_ticks = animation_time - ((D3_FLOOR_MATERIAL*) material)->last_update_time;
		if (elapsed_ticks > 0) {
			elapsed_ticks_float = elapsed_ticks;
			((D3_FLOOR_MATERIAL*) material)->u_scroll = fmod(
				elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->u_scroll_rate +
					((D3_FLOOR_MATERIAL*) material)->u_scroll,
				1.0
			);
			((D3_FLOOR_MATERIAL*) material)->v_scroll = fmod(
				elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->v_scroll_rate +
					((D3_FLOOR_MATERIAL*) material)->v_scroll,
				1.0
			);
			for (wave_index = 0; wave_index < 4; wave_index++) {
				((D3_FLOOR_MATERIAL*) material)->wave_phase[wave_index] = fmod(
					elapsed_ticks_float * ((D3_FLOOR_MATERIAL*) material)->wave_phase_rate[wave_index] +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[wave_index],
					6.2831854820251465
				);
			}
			for (wave_index = 0; wave_index < 0x10; wave_index++) {
				wave_position = wave_index;
				wave_output = ((D3_FLOOR_MATERIAL*) material)->wave_output[(wave_index & 3) + (wave_index >> 2) * 4];
				wave_sample[0] = sin(
					(cos(2.7 * wave_position) * 6.2831854820251465 + ((D3_FLOOR_MATERIAL*) material)->wave_phase[0]) +
					wave_position
				);
				wave_sample[1] =
					cos((sin(3.1415927410125732 - dbl_2_4 * wave_position) * 6.2831854820251465 +
						 ((D3_FLOOR_MATERIAL*) material)->wave_phase[1]) +
						wave_position);
				wave_sample[2] =
					sin(wave_position - cos(dbl_2_5 * wave_position) * 6.2831854820251465 +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[2] + 2.2);
				wave_sample[3] =
					cos(wave_position - sin(dbl_2_6 * wave_position + 3.1415927410125732) * 6.2831854820251465 +
						((D3_FLOOR_MATERIAL*) material)->wave_phase[3] + 4.0);
				wave_output[0] = wave_sample[0] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[0];
				wave_output[1] = wave_sample[1] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[1];
				wave_output[2] = wave_sample[2] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[2];
				wave_output[3] = wave_sample[3] * ((D3_FLOOR_MATERIAL*) material)->wave_amplitude[3];
			}
			((D3_FLOOR_MATERIAL*) material)->last_update_time = animation_time;
		}
		material += sizeof(D3_FLOOR_MATERIAL);
	} while (--remaining_materials);
}
