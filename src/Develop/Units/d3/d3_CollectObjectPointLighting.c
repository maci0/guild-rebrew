/* clang-format off */
#include <math.h>
#include <float.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern double dbl_0_0;
extern float flt_1;
void d3_TransformPointToView(char*, char*, float*, float*);

/* Inferred: collect lit mesh vertices into the light's contribution list. */
/* ADDRESS: GOLD 0x00452930 */
char d3_CollectObjectPointLighting(char* object, char* context)
{
	char *mesh, *light, *vertex, *node, *tail, *entry;
	float delta[3];
	float range_squared, attenuation, strength, distance_squared;
	float dot, factor, red, green, blue, maximum;
	volatile float scaled;
	volatile int index;
	char* volatile index_ptr;
	int i, count, normals;
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return 1;
	}
	d3_TransformPointToView(object, d3_ActiveCamera, (float*) (object + 0x4c), (float*) (object + 0x1d8));

	range_squared = *(float*) 0x633b18;
	*(float*) (object + 0x1e4) = (range_squared + *(float*) (*(char**) (mesh + 0x10) + 0x1d4)) *
								 (range_squared + *(float*) (*(char**) (mesh + 0x10) + 0x1d4));
	count = 0;
	light = *(char**) context;
	delta[0] = *(float*) (object + 0x1d8) - *(float*) (light + 0x1d8);
	delta[1] = *(float*) (object + 0x1dc) - *(float*) (light + 0x1dc);
	delta[2] = *(float*) (object + 0x1e0) - *(float*) (light + 0x1e0);
	if (!(sqrt(delta[2] * delta[2] + delta[1] * delta[1] + delta[0] * delta[0]) <
		  *(float*) (light + 0x1e4) + *(float*) (object + 0x1e4))) {
		return 1;
	}
	range_squared = *(float*) (light + 0x90) * *(float*) (light + 0x90);
	strength = *(float*) (*(char**) (object + 0x1ec) + 0x958) * *(float*) (light + 0x94);
	attenuation = *(float*) (light + 0x98);
	normals = context[4] != 0;
	if (normals) {
		vertex = *(char**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); ++i, vertex += 0x50) {
			vertex[0x4c] &= 0x7f;
			delta[0] = *(float*) vertex - *(float*) (light + 0x1d8);
			delta[1] = *(float*) (vertex + 4) - *(float*) (light + 0x1dc);
			delta[2] = *(float*) (vertex + 8) - *(float*) (light + 0x1e0);
			distance_squared = delta[2] * delta[2] + delta[1] * delta[1] + delta[0] * delta[0];
			if (!(distance_squared < range_squared)) {
				continue;
			}
			d3_NormalizeVector(delta);
			dot = delta[2] * *(float*) (vertex + 0x28) + delta[1] * *(float*) (vertex + 0x24) +
				  delta[0] * *(float*) (vertex + 0x20);
			if (!(dot < dbl_0_0)) {
				continue;
			}
			scaled = dot * *(float*) 0x5ebb64;
			index_ptr = (char*) &index;
			vertex[0x4c] |= 0x80;
			*(int*) index_ptr = scaled;
			factor = 1.0f / (distance_squared * attenuation);
			factor *= strength;
			factor *= *(float*) 0x5ebb68;
			factor *= ((float*) 0xfb9940)[index];
			++count;
			*(float*) (vertex + 0x30) = factor * *(float*) (light + 0x5c);
			*(float*) (vertex + 0x34) = factor * *(float*) (light + 0x60);
			*(float*) (vertex + 0x38) = factor * *(float*) (light + 0x64);
		}
	}
	else {
		vertex = *(char**) mesh;
		for (i = 0; i < *(int*) (mesh + 8); ++i, vertex += 0x50) {
			vertex[0x4c] &= 0x7f;
			delta[0] = *(float*) vertex - *(float*) (light + 0x1d8);
			delta[1] = *(float*) (vertex + 4) - *(float*) (light + 0x1dc);
			delta[2] = *(float*) (vertex + 8) - *(float*) (light + 0x1e0);
			distance_squared = delta[2] * delta[2] + delta[1] * delta[1] + delta[0] * delta[0];
			if (distance_squared < range_squared) {
				vertex[0x4c] |= 0x80;
				factor = 1.0f / (distance_squared * attenuation);
				factor *= strength;
				factor *= *(float*) 0x5ebb68;
				++count;
				*(float*) (vertex + 0x30) = factor * *(float*) (light + 0x5c);
				*(float*) (vertex + 0x34) = factor * *(float*) (light + 0x60);
				*(float*) (vertex + 0x38) = factor * *(float*) (light + 0x64);
			}
		}
	}
	if (count == 0) {
		return 1;
	}
	if (*(char**) (*(char**) (light + 0x1e8) + 0x198) != 0) {
		tail = *(char**) (*(char**) (light + 0x1e8) + 0x198);
		while (*(char**) (tail + 8) != 0) {
			tail = *(char**) (tail + 8);
		}
		node = m_alloc(count * 8 + 12, (const char*) 0x5fcc88);
		*(char**) (tail + 8) = node;
	}
	else {
		*(void**) (*(char**) (light + 0x1e8) + 0x198) = m_alloc(count * 8 + 12, (const char*) 0x5fcc88);
		node = *(char**) (*(char**) (light + 0x1e8) + 0x198);
	}
	*(int*) node = count;
	*(char**) (node + 4) = object;
	entry = node + 12;
	vertex = *(char**) mesh;
	for (i = 0; i < *(int*) (mesh + 8); ++i, vertex += 0x50) {
		if (((unsigned char) vertex[0x4c] & 0x80) == 0) {
			continue;
		}
		*(char**) entry = vertex;
		red = *(float*) (vertex + 0x30);
		green = *(float*) (vertex + 0x34);
		blue = *(float*) (vertex + 0x38);
		maximum = red;
		if (green > maximum) {
			maximum = green;
		}
		if (blue > maximum) {
			maximum = blue;
		}
		if (maximum > *(float*) 0x5eb784) {
			factor = *(float*) 0x5eb784 / maximum;
			red *= factor;
			green *= factor;
			blue *= factor;
		}
		if (*(unsigned char*) 0x633450) {
			entry[6] = (int) red;
			entry[5] = (int) green;
			entry[4] = (int) blue;
		}
		else {
			entry[6] = (int) ((blue * *(float*) 0x5ebb34 + green * *(float*) 0x5eb99c) + red * *(float*) 0x5ebb30);
		}
		entry += 8;
	}
	return 1;
}
