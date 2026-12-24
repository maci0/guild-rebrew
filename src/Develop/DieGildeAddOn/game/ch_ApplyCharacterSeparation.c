/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <stdlib.h>
/* clang-format on */


char d3sm_3D2SuperMap(float* tex, float* pt, int* col, int* row, float* out);

/* ADDRESS: GOLDTL 0x00402d00 */
void ch_ApplyCharacterSeparation(char* character)
{
	int i = 0;
	float t;
	float weight;
	float dx;
	float dz;
	float dist;
	int col;
	int row;
	float out;
	float direction[4];
	float k;
	float pt[4];
	int list[16];
	float limit = 50.0f;
	char* e;
	char* s;
	int type;
	int j;

	if ((*(unsigned short*) (character + 0x8c) & 8) != 0 || (*(unsigned short*) (character + 0x8c) & 0x10) != 0) {
		return;
	}
	if (*(int*) (character + 0x124) != 0) {
		return;
	}
	if (*(char**) (character + 0x128) != 0 && *(*(char**) (character + 0x128) + 9) == '-') {
		return;
	}
	if (*(char**) (character + 0x128) != 0 && *(*(char**) (character + 0x128) + 9) == '-') {
		limit = 100.0f;
	}
	for (j = 0; j < 0x300; j++) {
		if (i >= 0xf) {
			break;
		}
		e = ((char**) ch_CharacterSlots)[j];
		if (e != 0 && character != e && *(int*) (character + 0x2c) == *(int*) (e + 0x2c) &&
			*(int*) (character + 0x30) == *(int*) (e + 0x30) && (*(unsigned short*) (character + 0x8c) & 8) == 0 &&
			(*(unsigned short*) (character + 0x8c) & 0x10) == 0 &&
			*(int*) (character + 0x124) == 0) {
			s = *(char**) (e + 0x34);
			if (*(int*) (s + 0x218) == 1) {
				if (*(char**) (e + 0x22c) == 0) {
					continue;
				}
				if (*(int*) (*(char**) (e + 0x22c) + 0x218) == 1) {
					continue;
				}
			}
			if (CompareVector3WithinTolerance(
					(float*) (*(char**) (character + 0x34) + 0x4c),
					(float*) (s + 0x4c),
					limit
				) != 0) {
				list[i] = (int) ((char**) ch_CharacterSlots)[j];
				i++;
			}
		}
	}
	list[i] = 0;
	for (i = 0; list[i] != 0; i++) {
		if (i >= 0xf) {
			break;
		}
		e = (char*) list[i];
		s = *(char**) (character + 0x34);
		direction[0] = *(float*) (*(char**) (e + 0x34) + 0x4c) - *(float*) (s + 0x4c);
		direction[1] = *(float*) (*(char**) (e + 0x34) + 0x50) - *(float*) (s + 0x50);
		direction[2] = *(float*) (*(char**) (e + 0x34) + 0x54) - *(float*) (s + 0x54);
		dist = sqrt(direction[2] * direction[2] + direction[1] * direction[1] + direction[0] * direction[0]);
		if (dist == flt_0_0) {
			direction[0] = (rand() % 2 - 1);
			direction[1] = (rand() % 2 - 1);
			direction[2] = (rand() % 2 - 1);
			dist = sqrt(direction[2] * direction[2] + direction[1] * direction[1] + direction[0] * direction[0]);
		}
		t = (limit - (dist + dist)) / limit;
		weight = flt_0_0 > t ? 0.0f : t;
		direction[0] = -direction[0];
		direction[1] = -direction[1];
		direction[2] = -direction[2];
		d3_NormalizeVector(direction);
		k = weight * 3.0f;
		dx = k * direction[0];
		dz = k * direction[2];
		s = *(char**) (character + 0x34);
		pt[0] = *(float*) (s + 0x4c) + dx;
		pt[1] = *(float*) (s + 0x50);
		pt[2] = *(float*) (s + 0x54) + dz;
		*(unsigned short*) (character + 0x8c) |= 1;
		*(int*) (character + 0x58) = 0;
		*(float*) (character + 0x54) = dx;
		*(float*) (character + 0x5c) = dz;
		s = *(char**) (character + 0x88);
		e = *(char**) (s + 0xb0);
		if (e != 0 && d3sm_3D2SuperMap((float*) e, pt, &col, &row, &out) != 0) {
			type = *(int*) (*(char**) (e + 0x24) + (*(int*) (e + 0x20) * row + col) * 0x1c);
			if (type == 0 || type == 0xd) {
				*(unsigned short*) (character + 0x8c) &= ~1;
			}
		}
	}
}
