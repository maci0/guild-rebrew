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
#else
#define FLOOR_TEXTURE_FRAME_COUNT 0x5c
#define FLOOR_TEXTURE_FRAME_RATE 0x5e
#define FLOOR_TEXTURE_RECORD_SIZE 0x70
#define FLOOR_TEXTURE_INDEX(exp) ((exp) / FLOOR_TEXTURE_RECORD_SIZE)
#endif
/* ADDRESS: GOLD 0x00442ed0 */
/* ADDRESS: GOLDTL 0x00440670 */
/* ADDRESS: GOLDDE 0x00439030 */
void d3_UpdateAnimatedFloorMaterials(unsigned int time, unsigned int count, char* matList)
{
	char* e;
	float dt;
	float t[4];
	int elapsed;
	int i;
	unsigned int c;
	float di;
	float* o;
	if (count <= 0) {
		return;
	}
	c = count;
	do {
		e = *(char**) matList;
		if (e != 0) {
			if (*(unsigned char*) (e + FLOOR_TEXTURE_FRAME_COUNT) > 0 &&
				(*(unsigned char*) (e + FLOOR_TEXTURE_FRAME_RATE) & 0xf) > 0) {
				*(int*) (matList + 4) = d3_FindTextureVariant(
					FLOOR_TEXTURE_INDEX((int) (e - d3_TextureBank)),
					(time / d3_TextureFramePeriodByRate[*(unsigned char*) (e + FLOOR_TEXTURE_FRAME_RATE) & 0xf]) %
						*(unsigned char*) (e + FLOOR_TEXTURE_FRAME_COUNT)
				);
			}
		}
		elapsed = time - *(unsigned int*) (matList + 0x150);
		if (elapsed > 0) {
			dt = elapsed;
			*(float*) (matList + 0x148) = fmod(dt * *(float*) (matList + 0xc) + *(float*) (matList + 0x148), 1.0);
			*(float*) (matList + 0x14c) = fmod(dt * *(float*) (matList + 0x10) + *(float*) (matList + 0x14c), 1.0);
			for (i = 0; i < 4; i++) {
				*(float*) (matList + 0x138 + i * 4) = fmod(
					dt * *(float*) (matList + 0x18 + i * 4) + *(float*) (matList + 0x138 + i * 4),
					6.2831854820251465
				);
			}
			for (i = 0; i < 0x10; i++) {
				di = i;
				o = (float*) (matList + 0x38 + ((i & 3) + (i >> 2) * 4) * 0x10);
				t[0] = sin((cos(2.7 * di) * 6.2831854820251465 + *(float*) (matList + 0x138)) + di);
				t[1] =
					cos((sin(3.1415927410125732 - dbl_2_4 * di) * 6.2831854820251465 + *(float*) (matList + 0x13c)) +
						di);
				t[2] = sin(di - cos(dbl_2_5 * di) * 6.2831854820251465 + *(float*) (matList + 0x140) + 2.2);
				t[3] =
					cos(di - sin(dbl_2_6 * di + 3.1415927410125732) * 6.2831854820251465 + *(float*) (matList + 0x144) +
						4.0);
				o[0] = t[0] * *(float*) (matList + 0x28);
				o[1] = t[1] * *(float*) (matList + 0x2c);
				o[2] = t[2] * *(float*) (matList + 0x30);
				o[3] = t[3] * *(float*) (matList + 0x34);
			}
			*(int*) (matList + 0x150) = time;
		}
		matList += 0x158;
	} while (--c);
}
