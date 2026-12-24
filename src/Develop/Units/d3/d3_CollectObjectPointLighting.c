/* clang-format off */
#include <math.h>
#include <float.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_float_to_int.h"
#include "Develop/Units/d3/d3_object.h"
extern float d3_MorphLightRadius;
extern unsigned char g_633450;
/* clang-format on */
extern double dbl_0_0;
void d3_TransformPointToRef(char*, char*, float*, float*);

/* Inferred: collect lit mesh vertices into the light's contribution list. */
extern float d3_FloorLightFalloffTable[1024];
/* ADDRESS: GOLD 0x00452930 */
/* ADDRESS: GOLDDE 0x00452940 */
char d3_CollectObjectPointLighting(char* object, char* context)
{
	char *mesh, *light, *vertex, *node, *tail, *entry;
	float delta[4];
	float range_squared, attenuation, strength, distance_squared;
	float dot, factor, maximum;
	float color[4];
	int index;
	int i, count, normals;
	mesh = *(char**) (object + 0x1cc);
	if (mesh == 0) {
		return 1;
	}
	d3_TransformPointToRef(object, d3_ActiveCamera, (float*) (object + 0x4c), (float*) (object + 0x1d8));

	range_squared = d3_MorphLightRadius;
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
			vertex[0x4c] |= 0x80;
			d3_FloatToInt(&index, dot * -1023.0f);
			factor = attenuation;
			factor *= distance_squared;
			factor = 1.0f / factor;
			factor *= strength;
			factor *= 10.0f;
			factor *= d3_FloorLightFalloffTable[index];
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
				factor = 1.0f / (attenuation * distance_squared);
				factor *= strength;
				factor *= 10.0f;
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
		node = m_alloc(count * 8 + 12, "d3_light:rlight_object");
		*(char**) (tail + 8) = node;
	}
	else {
		*(void**) (*(char**) (light + 0x1e8) + 0x198) = m_alloc(count * 8 + 12, "d3_light:rlight_object");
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
		color[0] = *(float*) (vertex + 0x30);
		color[1] = *(float*) (vertex + 0x34);
		color[2] = *(float*) (vertex + 0x38);
		maximum = color[0];
		if (color[1] > maximum) {
			maximum = color[1];
		}
		if (color[2] > maximum) {
			maximum = color[2];
		}
		if (maximum > 255.0f) {
			factor = 255.0f / maximum;
			color[0] *= factor;
			color[1] *= factor;
			color[2] *= factor;
		}
		if (g_633450) {
			entry[6] = (int) color[0];
			entry[5] = (int) color[1];
			entry[4] = (int) color[2];
		}
		else {
			entry[6] = (int) ((color[2] * 0.11f + color[1] * 0.59f) + color[0] * 0.3f);
		}
		entry += 8;
	}
	return 1;
}
