#include <math.h>
#include <float.h>
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* d3_ActiveCamera;
extern float flt_1;
void __cdecl d3_TransformPointToView(char*, char*, float*, float*);
void __cdecl d3_NormalizeVector(float*);

/* Inferred: collect lit mesh vertices into the light's contribution list. */
/* ADDRESS: GOLD 0x00452930 */
char __cdecl d3_CollectObjectPointLighting(char* object, char* context)
{
    char *mesh, *light, *vertex, *node, *tail, *entry;
    float delta[3];
    float radius, range_squared, attenuation, strength, distance_squared;
    float dot, scaled, factor, red, green, blue, maximum;
    double rounded, fraction;
    unsigned int rounding;
    int i, count, index, normals;
    mesh = *(char**)(object + 0x1cc);
    if (mesh == 0) return 1;
    d3_TransformPointToView(object, d3_ActiveCamera,
        (float*)(object + 0x4c), (float*)(object + 0x1d8));
    radius = *(float*)0x633b18 + *(float*)(*(char**)(mesh + 0x10) + 0x1d4);
    *(float*)(object + 0x1e4) = radius * radius;
    light = *(char**)context;
    delta[0] = *(float*)(object + 0x1d8) - *(float*)(light + 0x1d8);
    delta[1] = *(float*)(object + 0x1dc) - *(float*)(light + 0x1dc);
    delta[2] = *(float*)(object + 0x1e0) - *(float*)(light + 0x1e0);
    if (!(sqrt(delta[2]*delta[2] + delta[1]*delta[1] + delta[0]*delta[0]) <
        *(float*)(light + 0x1e4) + *(float*)(object + 0x1e4))) return 1;
    range_squared = *(float*)(light + 0x90) * *(float*)(light + 0x90);
    attenuation = *(float*)(light + 0x98);
    strength = *(float*)(*(char**)(object + 0x1ec) + 0x958) * *(float*)(light + 0x94);
    normals = context[4] != 0;
    vertex = *(char**)mesh;
    count = 0;
    for (i = 0; i < *(int*)(mesh + 8); ++i, vertex += 0x50) {
        vertex[0x4c] &= 0x7f;
        delta[0] = *(float*)vertex - *(float*)(light + 0x1d8);
        delta[1] = *(float*)(vertex + 4) - *(float*)(light + 0x1dc);
        delta[2] = *(float*)(vertex + 8) - *(float*)(light + 0x1e0);
        distance_squared = delta[2]*delta[2] + delta[1]*delta[1] + delta[0]*delta[0];
        if (!(distance_squared < range_squared)) continue;
        if (normals) {
            d3_NormalizeVector(delta);
            dot = delta[2] * *(float*)(vertex + 0x28) +
                delta[1] * *(float*)(vertex + 0x24) + delta[0] * *(float*)(vertex + 0x20);
            if (!(dot < *(double*)0x5eb830)) continue;
            scaled = dot * *(float*)0x5ebb64;
            vertex[0x4c] |= 0x80;
            /* Native fistp uses the current rounding mode, unlike a C cast. */
            rounding = _controlfp(0, 0) & _MCW_RC;
            if (rounding == _RC_DOWN) index = (int)floor(scaled);
            else if (rounding == _RC_UP) index = (int)ceil(scaled);
            else if (rounding == _RC_CHOP) index = (int)scaled;
            else {
                rounded = floor(scaled);
                index = (int)rounded;
                fraction = (double)scaled - rounded;
                if (fraction > 0.5 || (fraction == 0.5 && (index & 1))) ++index;
            }
            factor = flt_1 / (attenuation * distance_squared) * strength * *(float*)0x5ebb68;
            factor *= ((float*)0xfb9940)[index];
        } else {
            vertex[0x4c] |= 0x80;
            factor = flt_1 / (attenuation * distance_squared) * strength * *(float*)0x5ebb68;
        }
        ++count;
        *(float*)(vertex + 0x30) = factor * *(float*)(light + 0x5c);
        *(float*)(vertex + 0x34) = factor * *(float*)(light + 0x60);
        *(float*)(vertex + 0x38) = factor * *(float*)(light + 0x64);
    }
    if (count == 0) return 1;
    tail = *(char**)(*(char**)(light + 0x1e8) + 0x198);
    if (tail != 0) {
        while (*(char**)(tail + 8) != 0) tail = *(char**)(tail + 8);
        node = m_alloc(count * 8 + 12, (const char*)0x5fcc88);
        *(char**)(tail + 8) = node;
    } else {
        *(void**)(*(char**)(light + 0x1e8) + 0x198) = m_alloc(count * 8 + 12, (const char*)0x5fcc88);
        node = *(char**)(*(char**)(light + 0x1e8) + 0x198);
    }
    *(int*)node = count;
    *(char**)(node + 4) = object;
    entry = node + 12;
    vertex = *(char**)mesh;
    for (i = 0; i < *(int*)(mesh + 8); ++i, vertex += 0x50) {
        if (((unsigned char)vertex[0x4c] & 0x80) == 0) continue;
        *(char**)entry = vertex;
        red = *(float*)(vertex + 0x30);
        green = *(float*)(vertex + 0x34);
        blue = *(float*)(vertex + 0x38);
        maximum = red;
        if (green > maximum) maximum = green;
        if (blue > maximum) maximum = blue;
        if (maximum > *(float*)0x5eb784) {
            factor = *(float*)0x5eb784 / maximum;
            red *= factor; green *= factor; blue *= factor;
        }
        if (*(unsigned char*)0x633450) {
            entry[6] = (char)(int)red;
            entry[5] = (char)(int)green;
            entry[4] = (char)(int)blue;
        } else {
            entry[6] = (char)(int)(blue * *(float*)0x5ebb34 +
                green * *(float*)0x5eb99c + red * *(float*)0x5ebb30);
        }
        entry += 8;
    }
    return 1;
}
