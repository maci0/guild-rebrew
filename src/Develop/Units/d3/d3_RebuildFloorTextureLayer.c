#include "Develop/Units/m_alloc/d3_floor_spec.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
void m_FreeTracked(void*);
int d3_LoadFloorTextureMipmaps(char *p, int a, int b);
/* ADDRESS: GOLD 0x00442210 */
int d3_RebuildFloorTextureLayer(char *p, int a, int b)
{
    void **slot;
    int count, result;
    p[0x1a64 + b * 64] = *(char *)0x631090;
    slot = (void **)(p + 0x30 + b * 4);
    count = 3;
    do {
        if (*slot) { m_FreeTracked(*slot); *slot = 0; }
        slot += 8;
    } while (--count);
    result = d3_LoadFloorTextureMipmaps(p, a, b);
    if (result >= 0) {
        d3_ResetFloorTileCache();
        d3_InvalidateFloorChunks(p);
    }
    return result;
}
#include <string.h>
char* d3_ResolveTexturePath(char* name);

/* Inferred: reload existing Gold floor bitmap planes without allocating storage. */
/* ADDRESS: GOLD 0x00442280 */
void d3_ReloadFloorTextureMipmaps(char* floor)
{
    char path[256];
    char *resolved, *pixels;
    int slot, level;
    if (floor == 0) return;
    d3_InvalidateFloorChunks(floor);
    for (slot = 0; slot < 8; ++slot) {
        for (level = 0; level < 3; ++level) {
            strcpy(path, floor + 0x1a64 + slot*64);
            strcat(path, (char*)(0x5ebaa8 + level*11));
            resolved = d3_ResolveTexturePath(path);
            if (resolved != 0) {
                pixels = *(char**)(floor + 0x30 + slot*4 + level*32);
                if (pixels != 0) vfs_LoadBmpBuffer(resolved, pixels, 0, 0x11);
            }
        }
    }
}

#include <stdio.h>
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
char* vfs_BuildDirPath(void* directory, void* root, char* path);
void d3_InitializeFloorGrid(char* floor);

/* Inferred: construct a Gold floor patch from supplied maps or bitmap paths. */
/* ADDRESS: GOLD 0x00442390 */
int* d3_LoadFloorPatchFromSpec(D3_FLOOR_SPEC* floorSpec)
{
	char path[256];
	char prefix[256];
	char msg[256];
	int width;
	int height;
	int n;
	int i;
	int count;
	int minv;
	int maxv;
	int value;
	int* v6;
	char* raw;
	void* dst;
	char* name;
	char* slot;
	char* name48;

	v6 = m_alloc(0x1c78, (char*) 0x5fbcf0);
	raw = (char*) v6;
	strcpy(raw + 0x19e4, (char*) floorSpec);
	name48 = ((char*) floorSpec) + 0x48;
	strcpy(raw + 0x1a24, name48);
	*(unsigned char*) (raw + 0x1c71) =
		(*(unsigned char*) (raw + 0x1c71) ^ *(unsigned char*) 0x63373d) & 0xf ^ *(unsigned char*) (raw + 0x1c71);
	if (floorSpec->f_40 && floorSpec->f_9c > 0) {
		n = floorSpec->f_9c;
		*v6 = n;
		dst = m_alloc(n * n, (char*) 0x5fbce0);
		v6[4] = (int) dst;
		memcpy(dst, floorSpec->f_40, *v6 * *v6);
	}
	else {
		vfs_BuildDirPath(*(void**) 0xfba940, *(void**) 0x6333fc, path);
		strcat(path, (char*) 0x5fbcd8);
		{
			int j = 0;
			do {
				prefix[j] = path[j];
			} while (path[j++]);
		}
		strcat(path, (char*) floorSpec);
		strcat(path, (char*) 0x5fbcd0);
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			*v6 = width;
			dst = m_alloc(width * width, (char*) 0x5fbce0);
			v6[4] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, (char*) 0x5fbc90, path);
		}
	}
	n = *v6;
	v6[2] = (n * n - 1) | (n - 1);
	v6[3] = n - 1;
	if (floorSpec->f_98.s32 > 0 && floorSpec->f_a0) {
		if (floorSpec->f_44 && floorSpec->f_9c > 0) {
			dst = m_alloc(*v6 * *v6, (char*) 0x5fba70);
			v6[6] = (int) dst;
			memcpy(dst, floorSpec->f_44, *v6 * *v6);
		}
		else {
			{
				int j = 0;
				do {
					path[j] = prefix[j];
				} while (prefix[j++]);
			}
			strcat(path, (char*) floorSpec);
			strcat(path, (char*) 0x5fbc84);
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *v6) {
				dst = m_alloc(*v6 * *v6, (char*) 0x5fba70);
				v6[6] = (int) dst;
				vfs_LoadBmpBuffer(path, dst, 0, 5);
			}
			else {
				sprintf(msg, (char*) 0x5fbc44, path);
			}
		}
		*(unsigned char*) (raw + 0x1c6d) = floorSpec->f_98.u8;
		dst = m_alloc((unsigned int) *(unsigned char*) (raw + 0x1c6d) * 0x158, (char*) 0x5fbc2c);
		v6[0x678] = (int) dst;
		memcpy(dst, floorSpec->f_a0, (unsigned int) *(unsigned char*) (raw + 0x1c6d) * 0x158);
	}
	if (floorSpec->f_88 && floorSpec->f_9c > 0) {
		dst = m_alloc(*v6 * *v6, (char*) 0x5fbc1c);
		v6[5] = (int) dst;
		memcpy(dst, floorSpec->f_88, *v6 * *v6);
	}
	else {
		{
			int j = 0;
			do {
				path[j] = prefix[j];
			} while (prefix[j++]);
		}
		strcat(path, name48);
		strcat(path, (char*) 0x5fbcd0);
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *v6) {
			dst = m_alloc(*v6 * *v6, (char*) 0x5fbc1c);
			v6[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, (char*) 0x5fbbc8, path);
		}
	}
	if (floorSpec->f_8c && floorSpec->f_9c > 0) {
		dst = m_alloc(*v6 * *v6 * 4, (char*) 0x5fbb24);
		v6[8] = (int) dst;
		memcpy(dst, floorSpec->f_8c, *v6 * *v6 * 4);
	}
	if (!v6[5] || !v6[4]) {
		d3_DestroyFloor((char*) v6);
		return 0;
	}
	*(float*) (raw + 0x90) = (float) (-*v6) * floorSpec->f_90 * *(float*) 0x5eb7ac;
	*(float*) (raw + 0x94) = floorSpec->f_94 * *(float*) 0x5ebae4;
	*(float*) (raw + 0x98) = (float) *v6 * floorSpec->f_90 * *(float*) 0x5eb7ac;
	*(float*) (raw + 0xa0) = floorSpec->f_90;
	*(int*) (raw + 0xa4) = 0;
	*(int*) (raw + 0xa8) = 0;
	*(int*) (raw + 0xb0) = 0;
	*(int*) (raw + 0xb4) = 0;
	*(float*) (raw + 0xb8) = -floorSpec->f_90;
	*(int*) (raw + 0xc0) = 0;
	v6[1] = *v6 / 8;
	*(int*) (raw + 0xc8) = 0;
	*(float*) (raw + 0xc4) = floorSpec->f_94;
	*(float*) (raw + 0x1c64) = 20.0f;
	*(float*) (raw + 0x1c68) = 40.0f;
	*(unsigned char*) (raw + 0x1c70) = *(unsigned char*) (raw + 0x1c70) & 0xe1;
	slot = raw + 0x1a64;
	name = ((char*) floorSpec) + 0xa4;
	i = 8;
	do {
		*slot = *(char*) 0x631090;
		if (name && *name) {
			d3_LoadFloorTextureMipmaps((char*) v6, name, -1);
		}
		slot += 0x40;
		name += 0x40;
		i--;
	} while (i);
	maxv = 0;
	count = *v6 * *v6;
	minv = 0xff;
	i = 0;
	if (count >= 1) {
		do {
			value = *(unsigned char*) (v6[5] + i);
			if (maxv <= value) {
				maxv = value;
			}
			if (minv >= value) {
				minv = value;
			}
			i++;
		} while (i < count);
	}
	i = 0;
	if (count >= 1) {
		do {
			*(char*) (v6[5] + i) = *(char*) (v6[5] + i) - (char) minv;
			i++;
		} while (i < *v6 * *v6);
	}
	d3_InitializeFloorGrid((char*) v6);
	return v6;
}

/* Inferred Gold layout: eight projected floor-chunk box corners. */
#define GOLD_FLOOR_CORNER(address, xs, ys) \
    qx = *(float*)0xfc0d50 * (xs) + *(float*)0xfbbd30; \
    qy = *(float*)0xfc0d54 * (xs) + *(float*)0xfbbd34; \
    qz = *(float*)0xfc0d58 * (xs) + *(float*)0xfbbd38; \
    tx = *(float*)0xfbb8e0 * (ys) + qx; \
    ty = *(float*)0xfbb8e4 * (ys) + qy; \
    tz = *(float*)0xfbb8e8 * (ys) + qz; \
    *(float*)(address) = *(float*)0xfbbd00 * z + tx; \
    *(float*)((address) + 4) = *(float*)0xfbbd04 * z + ty; \
    *(float*)((address) + 8) = *(float*)0xfbbd08 * z + tz
/* ADDRESS: GOLD 0x00442ac0 */
float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY)
{
	int n, x0, x1, y0, y1, index;
	float z, qx, qy, qz, tx, ty, tz;
	n = *(int*) (floor + 4);
	x0 = n * gridX;
	x1 = (gridX + 1) * n;
	y0 = n * gridY;
	y1 = (gridY + 1) * n;
	z = *(unsigned char*) (chunk + 0x5c);
	qx = *(float*) 0xfc0d50 * (float) x0 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * (float) x0 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * (float) x0 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * (float) y0 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y0 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y0 + qz;
	*(float*) 0x6334b8 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x6334bc = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x6334c0 = *(float*) 0xfbbd08 * z + tz;
	qx = *(float*) 0xfc0d50 * (float) x1 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * (float) x1 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * (float) x1 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * (float) y0 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y0 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y0 + qz;
	*(float*) 0x633508 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x63350c = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x633510 = *(float*) 0xfbbd08 * z + tz;
	tx = *(float*) 0xfbb8e0 * (float) y1 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y1 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y1 + qz;
	*(float*) 0x633558 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x63355c = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x633560 = *(float*) 0xfbbd08 * z + tz;
	tx = *(float*) 0xfbb8e0 * (float) y1 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y1 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y1 + qz;
	*(float*) 0x6335a8 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x6335ac = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x6335b0 = *(float*) 0xfbbd08 * z + tz;
	index = (gridX + gridY * 8) * 10;
	z = *(unsigned char*) (floor + 0x13d + index * 4);
	qx = *(float*) 0xfc0d50 * (float) x0 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * (float) x0 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * (float) x0 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * (float) y0 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y0 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y0 + qz;
	*(float*) 0x6335f8 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x6335fc = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x633600 = *(float*) 0xfbbd08 * z + tz;
	qx = *(float*) 0xfc0d50 * (float) x1 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * (float) x1 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * (float) x1 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * (float) y0 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y0 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y0 + qz;
	*(float*) 0x633648 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x63364c = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x633650 = *(float*) 0xfbbd08 * z + tz;
	tx = *(float*) 0xfbb8e0 * (float) y1 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y1 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y1 + qz;
	*(float*) 0x633698 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x63369c = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x6336a0 = *(float*) 0xfbbd08 * z + tz;
	tx = *(float*) 0xfbb8e0 * (float) y1 + qx;
	ty = *(float*) 0xfbb8e4 * (float) y1 + qy;
	tz = *(float*) 0xfbb8e8 * (float) y1 + qz;
	*(float*) 0x6336e8 = *(float*) 0xfbbd00 * z + tx;
	*(float*) 0x6336ec = *(float*) 0xfbbd04 * z + ty;
	*(float*) 0x6336f0 = *(float*) 0xfbbd08 * z + tz;
	return (float*) 0x6334b8;
}
#undef GOLD_FLOOR_CORNER

#include <math.h>
#include <float.h>

/* Native water lighting converts a stored float with the current FISTP mode. */
static int d3_RoundWaterChannel(float value)
{
    unsigned int mode;
    double base, fraction;
    int result;
    if (!(value >= -2147483648.0 && value < 2147483648.0)) return (-2147483647 - 1);
    mode = _controlfp(0, 0) & _MCW_RC;
    if (mode == _RC_DOWN) return floor(value);
    if (mode == _RC_UP) return ceil(value);
    if (mode == _RC_CHOP) return value;
    base = floor(value);
    result = base;
    fraction = (double)value - base;
    if (fraction > 0.5 || (fraction == 0.5 && (result & 1))) ++result;
    return result;
}

/* Inferred: transform, light and queue the Gold floor chunk's water mesh. */
/* ADDRESS: GOLD 0x004430c0 */
void d3_PrepareFloorWaterBatch(char* floor, char* chunk)
{
	float base[3];
	float level, direction, alphaValue, shade, channel, inverse, distanceSquared, fog;
	unsigned int packed;
	char *vertex, *material, *face, *texture, *state;
	int *span, *queue;
	int n, mask, row, x, i, count, faces, offset, sample;
	unsigned int alpha, temp;
	unsigned char light;
	int color;
	int gridX, gridY;
	float qx, qy, qz, px, py, pz, height;
	char *heightMap, *lightMap;
	if (!floor) {
		return;
	}
	if (!chunk) {
		return;
	}
	if (chunk[0x5e] == 0) {
		return;
	}
	if (chunk[0x60] == 0) {
		return;
	}
	base[0] = *(float*) 0xfbbd00;
	base[1] = *(float*) 0xfbbd04;
	base[2] = *(float*) 0xfbbd08;
	d3_NormalizeVector(base);
	direction =
		*(float*) 0x5eb7ac -
		(float) fabs(*(float*) 0x5ebb7c * base[2] + *(float*) 0x5ebb78 * base[1] + *(float*) 0x5ebb74 * base[0]);
	n = *(int*) floor;
	heightMap = *(char**) (floor + 0x18);
	mask = *(int*) (floor + 0xc);
	count = *(int*) (chunk + 0x14);
	vertex = *(char**) (chunk + 0x1c);
	lightMap = *(char**) (floor + 0x1c);
	span = *(int**) (chunk + 0x34);
	faces = *(int*) (chunk + 0x24);
	while (span[1] >= 0) {
		row = span[1];
		x = span[2];
		material = *(char**) (floor + 0x19e0) + *(unsigned char*) (span + 4) * 0x158;
		qx = (float) row * *(float*) 0xfbb8e0 + *(float*) 0xfbbd30;
		qy = (float) row * *(float*) 0xfbb8e4 + *(float*) 0xfbbd34;
		qz = (float) row * *(float*) 0xfbb8e8 + *(float*) 0xfbbd38;
		qx = (float) x * *(float*) 0xfc0d50 + qx;
		qy = (float) x * *(float*) 0xfc0d54 + qy;
		qz = (float) x * *(float*) 0xfc0d58 + qz;
		level = direction * *(float*) (material + 0x14) + *(unsigned char*) (span + 4);
		if (x <= span[3]) {
			do {
				sample = (row & mask) * n + (x & mask);
				offset = ((x & 3) + (row & 3) * 4) * 0x10;
				height = (float) (unsigned char) heightMap[sample];
				px = height * *(float*) 0xfbbd00;
				py = height * *(float*) 0xfbbd04;
				pz = height * *(float*) 0xfbbd08;
				px += *(float*) (material + 0x38 + offset);
				py += *(float*) (material + 0x3c + offset);
				pz += *(float*) (material + 0x40 + offset);
				*(float*) vertex = qx + px;
				*(float*) (vertex + 4) = qy + py;
				*(float*) (vertex + 8) = qz + pz;
				alphaValue = level + *(float*) (material + 0x44 + offset);
				if (alphaValue < *(float*) 0x5eb788) {
					alphaValue = *(float*) 0x5eb788;
				}
				else if (alphaValue <= *(float*) 0x5eb784) {
					alphaValue = *(float*) 0x5eb784;
				}
				alpha = (unsigned int) (int) alphaValue & 0xff;
				if ((material[0xa] & 1) != 0) {
					temp = alpha;
					packed = temp;
					packed |= temp << 8;
					packed |= temp << 16;
					*(unsigned int*) (vertex + 0x40) = packed;
				}
				else {
					light = (unsigned char) lightMap[sample];
					shade = (float) (light & 0x7f);
					shade += shade;
					if ((char) light < 0) {
						channel = *(float*) 0xfbb860 * shade + *(float*) 0xfbbd20 + *(float*) 0xfbb880;
						color = (int) channel;
						if (color > 255) {
							color = 255;
						}
						*(unsigned char*) (vertex + 0x42) = (unsigned char) color;
						channel = *(float*) 0xfbb864 * shade + *(float*) 0xfbbd24 + *(float*) 0xfbb884;
						color = (int) channel;
						if (color > 255) {
							color = 255;
						}
						*(unsigned char*) (vertex + 0x41) = (unsigned char) color;
						channel = *(float*) 0xfbb868 * shade + *(float*) 0xfbbd28 + *(float*) 0xfbb888;
						color = (int) channel;
						if (color > 255) {
							color = 255;
						}
						*(unsigned char*) (vertex + 0x40) = (unsigned char) color;
					}
					else {
						channel = *(float*) 0xfbb860 * shade + *(float*) 0xfbbd20;
						color = (int) channel;
						if (color > 255) {
							color = 255;
						}
						*(unsigned char*) (vertex + 0x42) = (unsigned char) color;
						channel = *(float*) 0xfbb864 * shade + *(float*) 0xfbbd24;
						color = (int) channel;
						if (color > 255) {
							color = 255;
						}
						*(unsigned char*) (vertex + 0x41) = (unsigned char) color;
						channel = *(float*) 0xfbb868 * shade + *(float*) 0xfbbd28;
						color = (int) channel;
						if (color > 255) {
							color = 255;
						}
						*(unsigned char*) (vertex + 0x40) = (unsigned char) color;
					}
					*(unsigned char*) (vertex + 0x43) = (unsigned char) alpha;
					*(unsigned int*) (vertex + 0x44) = *(unsigned int*) (vertex + 0x40);
				}
				qx += *(float*) 0xfc0d50;
				qy += *(float*) 0xfc0d54;
				qz += *(float*) 0xfc0d58;
				vertex += 0x50;
				++x;
			} while (x <= span[3]);
		}
		span += 5;
	}
	d3_ClassifyMeshClipFlags(chunk[0x62], *(char**) (chunk + 0x1c), count, *(char**) (chunk + 0x2c), faces);
	state = (char*) 0xfc3020 + ((unsigned char) chunk[0x62] & 0x3f) * 0x68;
	if (*(unsigned char*) 0x6334a4) {
		vertex = *(char**) (chunk + 0x1c);
		if (count > 0) {
			i = count;
			do {
				if ((unsigned char) vertex[0x4c] & 0x80) {
					inverse = *(float*) 0x5eb780 / *(float*) (vertex + 8);
					*(float*) (vertex + 0x10) = *(float*) 0xfc5348 * *(float*) vertex * inverse + *(float*) 0xfe75fc;
					*(float*) (vertex + 0x14) =
						*(float*) 0xfc2944 * *(float*) (vertex + 4) * inverse + *(float*) 0xfe7604;
					*(float*) (vertex + 0x1c) = inverse;
					distanceSquared = *(float*) vertex * *(float*) vertex +
									  *(float*) (vertex + 4) * *(float*) (vertex + 4) +
									  *(float*) (vertex + 8) * *(float*) (vertex + 8);
					*(float*) 0xfc294c = distanceSquared;
					if (distanceSquared > *(float*) 0xfc5330) {
						fog = (float) (sqrt(*(float*) 0xfc294c) - *(float*) 0xfc300c) * *(float*) 0xfc2948;
						if (fog <= *(double*) 0x5eb978) {
							fog = (float) *(double*) 0x5eb978;
						}
						fog = (float) (*(double*) 0x5eb978 - fog);
					}
					else {
						fog = (float) *(double*) 0x5eb978;
					}
					vertex[0x4f] = (unsigned char) (int) fog;
				}
				vertex += 0x50;
			} while (--i);
		}
	}
	else {
		vertex = *(char**) (chunk + 0x1c);
		if (count > 0) {
			i = count;
			do {
				if ((unsigned char) vertex[0x4c] & 0x80) {
					inverse = *(float*) 0x5eb780 / *(float*) (vertex + 8);
					*(float*) (vertex + 0x10) = *(float*) 0xfc5348 * *(float*) vertex * inverse + *(float*) 0xfe75fc;
					*(float*) (vertex + 0x14) =
						*(float*) 0xfc2944 * *(float*) (vertex + 4) * inverse + *(float*) 0xfe7604;
					*(float*) (vertex + 0x1c) = inverse;
				}
				vertex += 0x50;
			} while (--i);
		}
	}
	*(int*) 0xfc7b60 += faces;
	*(int*) 0xfe75b0 += count;
	*(int*) 0xfc2dc4 += count;
	if (faces >= *(int*) 0xfe73f8 - *(int*) 0xfc2dcc) {
		faces = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
	}
	face = *(char**) (chunk + 0x2c);
	if (faces > 0) {
		i = faces;
		do {
			if ((unsigned char) face[0x24] & 0x80) {
				material = *(char**) (floor + 0x19e0) + (unsigned char) face[0x25] * 0x158;
				texture = *(char**) (material + 4);
				*(int**) 0xfc2dc8;
				*(char**) (*(int**) 0xfc2dc8 + 1) = face;
				if (texture) {
					**(int**) 0xfc2dc8 = (texture - *(char**) 0xfb9074) / 0x80 + 1;
					*(int*) (texture + 0x54) = *(int*) 0x63343c;
				}
				else {
					**(int**) 0xfc2dc8 = 0;
				}
				*(char**) (face + 0x14) = texture;
				*(char**) (face + 0xc) = state;
				*(int*) (face + 0x1c) = *(int*) (material + 0x148);
				*(int*) (face + 0x20) = *(int*) (material + 0x14c);
				*(int**) 0xfc2dc8 = *(int**) 0xfc2dc8 + 2;
				++*(int*) 0xfc2dcc;
			}
			face += 0x28;
		} while (--i);
	}
}
