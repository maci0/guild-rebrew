typedef float* (*D3_ACCUM_BOUNDS_FN)(char*, char*, char*);

/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_UpdateObjectCameraTransform(char*, char*, int);

char d3_AccumulateObjectBounds(char* o, float* bb)
{
	float* p;
	float* row;
	int j;
	int k;

	if (*(char**) (o + 0x1cc) != 0 && *(char**) (o + 0x1ec) != 0) {
		if ((o[0x216] & 0x20) == 0) {
			d3_UpdateObjectCameraTransform(o, d3_ActiveCamera, 0);
		}
		p = (*(D3_ACCUM_BOUNDS_FN*) (*(char**) (*(char**) (o + 0x1cc) + 0x318) +
									 0x1f0))(o, *(char**) (o + 0x1cc), *(char**) (o + 0x1ec) + 8);
		for (j = 0; j < 8; j++) {
			row = p + j * 20;
			for (k = 0; k < 3; k++) {
				bb[k] = (double) bb[k] < row[k] ? bb[k] : row[k];
				bb[k + 4] = (double) bb[k + 4] > row[k] ? bb[k + 4] : row[k];
			}
		}
	}
	return 1;
}
