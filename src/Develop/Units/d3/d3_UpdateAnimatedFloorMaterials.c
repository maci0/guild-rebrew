#include "Develop/Units/d3/d3_object.h"

#include <math.h>

extern char* d3_TextureBank;
extern int d3_TextureFramePeriodByRate[];
extern double dbl_2_4;
extern double dbl_2_5;
extern double dbl_2_6;

int d3_FindTextureVariant(int, int);

#if defined(REBREW_GOLD)
char* d3_FindTextureFrame(int, char);
#define d3_TextureFramePeriodByRate ((unsigned int*) 0x5ebc60)
#define dbl_2_4 2.4
#define dbl_2_5 (*(double*) 0x5ebaf8)
#define dbl_2_6 (*(double*) 0x5ebae8)
#define d3_FindTextureVariant(index, frame) ((int) d3_FindTextureFrame((index), (char) (frame)))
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
#define FLOOR_MATERIAL_STRIDE 0x158
#define FLOOR_MATERIAL_LAST_UPDATE_OFFSET 0x150

/* ADDRESS: GOLD 0x00442ed0 */
/* ADDRESS: GOLDTL 0x00440670 */
/* ADDRESS: GOLDDE 0x00439030 */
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
		base_texture = *(char**) material;
		if (base_texture != 0) {
			if (FLOOR_FRAME_COUNT(base_texture) > 0 &&
				(FLOOR_RATE_FLAGS(base_texture) & FLOOR_ANIMATION_RATE_MASK) > 0) {
				*(int*) (material + 4) = d3_FindTextureVariant(
					FLOOR_TEXTURE_INDEX((int) (base_texture - d3_TextureBank)),
					(animation_time /
					 d3_TextureFramePeriodByRate[FLOOR_RATE_FLAGS(base_texture) & FLOOR_ANIMATION_RATE_MASK]) %
						FLOOR_FRAME_COUNT(base_texture)
				);
			}
		}
		elapsed_ticks = animation_time - *(unsigned int*) (material + FLOOR_MATERIAL_LAST_UPDATE_OFFSET);
		if (elapsed_ticks > 0) {
			elapsed_ticks_float = elapsed_ticks;
			*(float*) (material + 0x148) =
				fmod(elapsed_ticks_float * *(float*) (material + 0xc) + *(float*) (material + 0x148), 1.0);
			*(float*) (material + 0x14c) =
				fmod(elapsed_ticks_float * *(float*) (material + 0x10) + *(float*) (material + 0x14c), 1.0);
			for (wave_index = 0; wave_index < 4; wave_index++) {
				*(float*) (material + 0x138 + wave_index * 4) = fmod(
					elapsed_ticks_float * *(float*) (material + 0x18 + wave_index * 4) +
						*(float*) (material + 0x138 + wave_index * 4),
					6.2831854820251465
				);
			}
			for (wave_index = 0; wave_index < 0x10; wave_index++) {
				wave_position = wave_index;
				wave_output = (float*) (material + 0x38 + ((wave_index & 3) + (wave_index >> 2) * 4) * 0x10);
				wave_sample[0] =
					sin((cos(2.7 * wave_position) * 6.2831854820251465 + *(float*) (material + 0x138)) + wave_position);
				wave_sample[1] =
					cos((sin(3.1415927410125732 - dbl_2_4 * wave_position) * 6.2831854820251465 +
						 *(float*) (material + 0x13c)) +
						wave_position);
				wave_sample[2] =
					sin(wave_position - cos(dbl_2_5 * wave_position) * 6.2831854820251465 +
						*(float*) (material + 0x140) + 2.2);
				wave_sample[3] =
					cos(wave_position - sin(dbl_2_6 * wave_position + 3.1415927410125732) * 6.2831854820251465 +
						*(float*) (material + 0x144) + 4.0);
				wave_output[0] = wave_sample[0] * *(float*) (material + 0x28);
				wave_output[1] = wave_sample[1] * *(float*) (material + 0x2c);
				wave_output[2] = wave_sample[2] * *(float*) (material + 0x30);
				wave_output[3] = wave_sample[3] * *(float*) (material + 0x34);
			}
			*(int*) (material + FLOOR_MATERIAL_LAST_UPDATE_OFFSET) = animation_time;
		}
		material += FLOOR_MATERIAL_STRIDE;
	} while (--remaining_materials);
}
