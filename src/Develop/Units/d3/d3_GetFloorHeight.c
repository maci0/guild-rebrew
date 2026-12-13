#define I32(p) (*(int*)(p))
#define U32(p) (*(unsigned int*)(p))
#define F32(p) (*(float*)(p))

long _ftol(double);
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004463b0 */
char d3_GetFloorHeight(char* terrain, float* position, char coarse, int* outX, int* outY, float* height)
{
    float x;
    float z;
    float u;
    float v;
    unsigned int step;
    unsigned int ix;
    unsigned int iz;


    int size;
    unsigned char* triangles;
    int kind;
    float base;
    float dx;
    float dz;
    if (!terrain)
        return 0;
    x = position[0];
    x -= F32(terrain + 0x90);
    z = position[2];
    z -= F32(terrain + 0x98);
    if (F32(terrain + 0xa0) != 0.0f)
        x = ((double) x / F32(terrain + 0xa0));
    if (F32(terrain + 0xb8) != 0.0f)
        z = ((double) z / F32(terrain + 0xb8));
    *outX = (x + 0.5f);
    *outY = (z + 0.5f);
    size = I32(terrain);
    if (*outX < 0 || *outX >= size || *outY < 0 || *outY >= size)
        return 0;
    if (!height)
        goto fail_1;
    triangles = *(unsigned char**)(terrain + 0x24);
    step = 1;
    if (coarse) {
        kind = *(unsigned char*)(terrain + (*outX / I32(terrain + 4) + *outY / I32(terrain + 4) * 8) * 100 + 0x13e);
        if (kind == 2 || kind == 4) {
            triangles = *(unsigned char**)(terrain + 0x24 + (kind >> 1) * 4);
            step = kind;
        }
    }
    ix = ~(step - 1) & *outX;
    u = (x - (int)ix) / (float)step;
    iz = ~(step - 1) & *outY;
    v = (z - (int)iz) / (float)step;



    if (triangles && (triangles[ix / step + ((iz / step) * size) / step] & 0x80)) {
        if (v + u > 1.0f) {
            base = (*(unsigned char**)(terrain + 0x10))[((ix + step) & U32(terrain + 0xc)) + ((iz + step) & U32(terrain + 0xc)) * size];
            dx = (*(unsigned char**)(terrain + 0x10))[ix + ((iz + step) & U32(terrain + 0xc)) * size] - base;
            dz = (*(unsigned char**)(terrain + 0x10))[((ix + step) & U32(terrain + 0xc)) + iz * size] - base;
            u = 1.0f - u;
            v = 1.0f - v;
        } else {
            base = (*(unsigned char**)(terrain + 0x10))[ix + iz * size];
            dx = (*(unsigned char**)(terrain + 0x10))[((ix + step) & U32(terrain + 0xc)) + iz * size] - base;
            dz = (*(unsigned char**)(terrain + 0x10))[ix + ((iz + step) & U32(terrain + 0xc)) * size] - base;
        }
    } else {
        if ((1.0f - v) + u > 1.0f) {
            base = (*(unsigned char**)(terrain + 0x10))[((ix + step) & U32(terrain + 0xc)) + iz * size];
            dx = (*(unsigned char**)(terrain + 0x10))[ix + iz * size] - base;
            dz = (*(unsigned char**)(terrain + 0x10))[((ix + step) & U32(terrain + 0xc)) + ((iz + step) & U32(terrain + 0xc)) * size] - base;
            u = 1.0f - u;
        } else {
            base = (*(unsigned char**)(terrain + 0x10))[ix + ((iz + step) & U32(terrain + 0xc)) * size];
            dx = (*(unsigned char**)(terrain + 0x10))[((ix + step) & U32(terrain + 0xc)) + ((iz + step) & U32(terrain + 0xc)) * size] - base;
            dz = (*(unsigned char**)(terrain + 0x10))[ix + iz * size] - base;
            v = 1.0f - v;
        }
    }
    *height = (dx * u + dz * v + base) * F32(terrain + 0xc4) + F32(terrain + 0x94);
    goto fail_1;
fail_1:
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00441720 */
/* ADDRESS: GOLDDE 0x0043a0a0 */
unsigned char d3_GetFloorHeight(int* floor, float* worldPos, unsigned char coarse, unsigned int* gridX, unsigned int* gridZ, float* heightOut)
{
	int ix;
	int iz;
	float pp[4];
	float base;
	float hx;
	float hz;
	unsigned char* data;
	int b;
	unsigned int s;
	int gz;
	int gx;
	float diffX;
	float diffZ;

	if (floor == 0) {
		return 0;
	}
	pp[0] = worldPos[0] - *(float*)((char*)floor + 0x50);
	pp[2] = worldPos[2] - *(float*)((char*)floor + 0x58);
	if (*(float*)((char*)floor + 0x60) != 0.0f) {
		pp[0] = pp[0] / *(float*)((char*)floor + 0x60);
	}
	if (*(float*)((char*)floor + 0x78) != 0.0f) {
		pp[2] = pp[2] / *(float*)((char*)floor + 0x78);
	}
	ix = (int)(pp[0] + 0.5f);
	*gridX = ix;
	iz = (int)(pp[2] + 0.5f);
	*gridZ = iz;
	if ((int)*gridX < 0 || (int)*gridX >= floor[0] || (int)*gridZ < 0 || (int)*gridZ >= floor[0]) {
		return 0;
	}
	if (heightOut == 0) {
		goto success;
	}
	data = (unsigned char*)floor[9];
	s = 1;
	if (coarse != 0) {
		b = *(unsigned char*)((char*)floor + ((iz / floor[1]) * 8 + ix / floor[1]) * 500 + 0x28e);
		if (b == 2 || b == 4) {
			s = b;
			data = (unsigned char*)floor[(b >> 1) + 9];
		}
	}
	gx = ix & ~(s - 1);
	gz = iz & ~(s - 1);
	hx = (pp[0] - (float)gx) / (float)s;
	hz = (pp[2] - (float)gz) / (float)s;
	if (data != 0 && (*(data + ((gz / s) * floor[0]) / s + gx / s) & 0x80) != 0) {
		if (hz + hx > 1.0f) {
			base = (float)((unsigned char*)floor[4])[((gx + s) & floor[3]) + ((gz + s) & floor[3]) * floor[0]];
			diffX = (float)((unsigned char*)floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
			diffZ = (float)((unsigned char*)floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
			hz = 1.0f - hz;
		} else {
			base = (float)((unsigned char*)floor[4])[gz * floor[0] + gx];
			diffX = (float)((unsigned char*)floor[4])[gz * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float)((unsigned char*)floor[4])[((gz + s) & floor[3]) * floor[0] + gx] - base;
		}
	} else {
		if (1.0f - hz + hx > 1.0f) {
			base = (float)((unsigned char*)floor[4])[((gx + s) & floor[3]) + gz * floor[0]];
			diffX = (float)((unsigned char*)floor[4])[gz * floor[0] + gx] - base;
			diffZ = (float)((unsigned char*)floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			hx = 1.0f - hx;
		} else {
			base = (float)((unsigned char*)floor[4])[((gz + s) & floor[3]) * floor[0] + gx];
			diffX = (float)((unsigned char*)floor[4])[((gz + s) & floor[3]) * floor[0] + ((gx + s) & floor[3])] - base;
			diffZ = (float)((unsigned char*)floor[4])[gz * floor[0] + gx] - base;
			hz = 1.0f - hz;
		}
	}
	*heightOut = (diffX * hx + diffZ * hz + base) * *(float*)((char*)floor + 0x84) + *(float*)((char*)floor + 0x54);
	goto success;
success:
	return 1;
}
#endif

#if defined(REBREW_GOLD)
#include <math.h>
/* Inferred: pick from already projected visible floor-grid vertices. */
/* ADDRESS: GOLD 0x00446750 */
int d3_PickProjectedFloorPoint(char* floor, int mouseX, int mouseY, float radius, float* out)
{
    float radiusSquared;
    float best;
    int packed;
    int b;
    int a;
    int lod;
    int dim;
    int width;
    int height;
    int count;
    int i;
    char* vertex;
    float dx;
    float dy;
    float distanceSquared;
    float score;
    if (!floor) return -1;
    radiusSquared = radius * radius;
    best = 1.0f;
    packed = -1;
    for (b = 0; b < 8; b++) {
        for (a = 0; a < 8; a++) {
            lod = *(unsigned char*)(floor + (a + b * 8) * 100 + 0x13e);
            if (lod > 0) {
                dim = *(int*)(floor + 4) / lod + 1;
                width = (a == 7) ? (dim - 4 / lod) : dim;
                height = (b == 7) ? (dim - 4 / lod) : dim;
                count = height * width;
                vertex = *(char**)(floor + (a + b * 8) * 100 + 0xf8);
                for (i = 0; i < count; i++, vertex += 0x50) {
                    if (*(unsigned char*)(vertex + 0x4c) & 0x80) {
                        dx = (float)mouseX - *(float*)(vertex + 0x10);
                        dy = (float)mouseY - *(float*)(vertex + 0x14);
                        distanceSquared = dy * dy + dx * dx;
                        if (distanceSquared < radiusSquared) {
                            score = (float)sqrt(distanceSquared) / radius * (*(float*)(vertex + 8) / *(float*)0xfc5338);
                            if (score < best &&
                                (*(int*)(floor + 4) * b + (i / width) * lod) < *(int*)floor &&
                                (*(int*)(floor + 4) * a + (i % width) * lod) < *(int*)floor) {
                                best = score;
                                packed = ((*(int*)(floor + 4) * b + (i / width) * lod) << 16) |
                                         (*(int*)(floor + 4) * a + (i % width) * lod);
                                out[0] = *(float*)vertex;
                                out[1] = *(float*)(vertex + 4);
                                out[2] = *(float*)(vertex + 8);
                            }
                        }
                    }
                }
            }
        }
    }
    return packed;
}
#endif
