#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern float d3_UnitAxisVectors[3];

void d3_TransformDirection(char* node, float* in, float* out);

static const double dbl_11pi_over_8 = 4.319690018892288;
/* ADDRESS: GOLDTL 0x005bd970 */
int d3_CollectMapLandmarkNodes(char* node, char* entries)
{
	float transformed_unit_axis[4];
	double angle;

	if (strstr(node, "ob_BRUECKE_FLUSS") != 0) {
		d3_TransformDirection(node, d3_UnitAxisVectors, transformed_unit_axis);
		angle = -d3_SignedPlanarAngle(d3_UnitAxisVectors, transformed_unit_axis);
		*(unsigned int*) (entries + *(int*) (entries + 0x400) * 4) = (unsigned int) node;
		if (angle >= 0.0 && angle < 0.39269909262657166) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1a;
		}
		if (angle >= 0.39269909262657166 && angle < 1.178097277879715) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1b;
		}
		if (angle >= 1.178097277879715 && angle < 1.9634954631328583) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1c;
		}
		if (angle >= 1.9634954631328583 && angle < 2.7488936483860016) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1d;
		}
		if (angle >= 2.7488936483860016 && angle < 3.534291833639145) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1a;
		}
		if (angle >= 3.534291833639145 && angle < 4.319690018892288) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1b;
		}
		if (angle >= 4.319690018892288 && angle < 5.1050882041454315) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1c;
		}
		if (angle >= dbl_11pi_over_8 && angle < 5.890486389398575) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1c;
		}
		if (angle >= 5.890486389398575 && angle <= 6.2831854820251465) {
			*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1a;
		}
		*(int*) (entries + 0x400) += 1;
	}
	else if (strstr(node, "dummy_GEBIRGE") != 0) {
		*(unsigned int*) (entries + *(int*) (entries + 0x400) * 4) = (unsigned int) node;
		*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1e;
		*(int*) (entries + 0x400) += 1;
	}
	else if (strstr(node, "gb_MAUER_GR") != 0) {
		*(unsigned int*) (entries + *(int*) (entries + 0x400) * 4) = (unsigned int) node;
		*(int*) (entries + 0x200 + *(int*) (entries + 0x400) * 4) = 0x1f;
		*(int*) (entries + 0x400) += 1;
	}
	return *(int*) (entries + 0x400) < 0x80;
}
