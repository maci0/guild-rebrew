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
	int width;
	int height;
	char* dst;
	char* name;
	int count;
	char* p48;
	int* v6;
	char* raw;
	char path[256];
	char msg[256];
	char prefix[256];
	int minv;
	int maxv;
	int value;

	v6 = m_alloc(0x1c78, (char*) 0x5fbcf0);
	raw = (char*) v6;
	strcpy(raw + 0x19e4, (char*) floorSpec);
	p48 = ((char*) floorSpec) + 0x48;
	strcpy(raw + 0x1a24, p48);
	*(unsigned char*) (raw + 0x1c71) =
		(*(unsigned char*) (raw + 0x1c71) ^ *(unsigned char*) 0x63373d) & 0xf ^ *(unsigned char*) (raw + 0x1c71);
	if (floorSpec->f_40 && floorSpec->f_9c > 0) {
		*v6 = floorSpec->f_9c;
		dst = (char*) m_alloc(*v6 * *v6, (char*) 0x5fbce0);
		v6[4] = (int) dst;
		name = (char*) floorSpec->f_40;
		count = *v6 * *v6;
		memcpy(dst, name, count);
	}
	else {
		vfs_BuildDirPath(*(void**) 0xfba940, *(void**) 0x6333fc, path);
		strcat(path, "floor\\");
		{
			int j = 0;
			do {
				prefix[j] = path[j];
			} while (path[j++]);
		}
		strcat(path, (char*) floorSpec);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height) {
			*v6 = width;
			dst = (char*) m_alloc(width * width, (char*) 0x5fbce0);
			v6[4] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, (char*) 0x5fbc90, path);
		}
	}
	v6[2] = (*v6 * *v6 - 1) | (*v6 - 1);
	v6[3] = *v6 - 1;
	if (floorSpec->f_98.s32 > 0 && floorSpec->f_a0) {
		if (floorSpec->f_44 && floorSpec->f_9c > 0) {
			dst = (char*) m_alloc(*v6 * *v6, (char*) 0x5fba70);
			v6[6] = (int) dst;
			name = (char*) floorSpec->f_44;
			count = *v6 * *v6;
			memcpy(dst, name, count);
		}
		else {
			{
				int j = 0;
				do {
					path[j] = prefix[j];
				} while (prefix[j++]);
			}
			strcat(path, (char*) floorSpec);
			strcat(path, "_h.bmp");
			if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *v6) {
				dst = (char*) m_alloc(*v6 * *v6, (char*) 0x5fba70);
				v6[6] = (int) dst;
				vfs_LoadBmpBuffer(path, dst, 0, 5);
			}
			else {
				sprintf(msg, (char*) 0x5fbc44, path);
			}
		}
		*(unsigned char*) (raw + 0x1c6d) = floorSpec->f_98.u8;
		count = (unsigned int) *(unsigned char*) (raw + 0x1c6d) * 0x158;
		dst = (char*) m_alloc(count, (char*) 0x5fbc2c);
		v6[0x678] = (int) dst;
		name = (char*) floorSpec->f_a0;
		count = (unsigned int) *(unsigned char*) (raw + 0x1c6d) * 0x158;
		memcpy(dst, name, count);
	}
	if (floorSpec->f_88 && floorSpec->f_9c > 0) {
		dst = (char*) m_alloc(*v6 * *v6, (char*) 0x5fbc1c);
		v6[5] = (int) dst;
		name = (char*) floorSpec->f_88;
		count = *v6 * *v6;
		memcpy(dst, name, count);
	}
	else {
		{
			int j = 0;
			do {
				path[j] = prefix[j];
			} while (prefix[j++]);
		}
		strcat(path, p48);
		strcat(path, ".bmp");
		if (vfs_ReadBmpInfo(path, &width, &height, 0) && width == height && width == *v6) {
			dst = (char*) m_alloc(*v6 * *v6, (char*) 0x5fbc1c);
			v6[5] = (int) dst;
			vfs_LoadBmpBuffer(path, dst, 0, 5);
		}
		else {
			sprintf(msg, (char*) 0x5fbbc8, path);
		}
	}

	width = 0;
	if (floorSpec->f_8c != width && floorSpec->f_9c > width) {
		dst = (char*) m_alloc(*v6 * *v6 * 4, (char*) 0x5fbb24);
		v6[8] = (int) dst;
		name = (char*) floorSpec->f_8c;
		count = *v6 * *v6 * 4;
		memcpy(dst, name, count);
	}
	if (v6[5] == width || v6[4] == width) {
		d3_DestroyFloor((char*) v6);
		return 0;
	}
	*(float*) (raw + 0x90) = (float) (-*v6) * floorSpec->f_90 * 0.5f;
	*(float*) (raw + 0x94) = floorSpec->f_94 * *(float*) 0x5ebae4;
	*(float*) (raw + 0x98) = (float) *v6 * floorSpec->f_90 * 0.5f;
	*(float*) (raw + 0xa0) = floorSpec->f_90;
	*(int*) (raw + 0xa4) = width;
	*(int*) (raw + 0xa8) = width;
	*(int*) (raw + 0xb0) = width;
	*(int*) (raw + 0xb4) = width;
	*(float*) (raw + 0xb8) = -floorSpec->f_90;
	*(int*) (raw + 0xc0) = width;
	v6[1] = *v6 / 8;
	*(int*) (raw + 0xc8) = width;
	*(float*) (raw + 0xc4) = floorSpec->f_94;
	*(float*) (raw + 0x1c64) = 20.0f;
	*(float*) (raw + 0x1c68) = 40.0f;
	*(unsigned char*) (raw + 0x1c70) = *(unsigned char*) (raw + 0x1c70) & 0xe1;
	p48 = raw + 0x1a64;
	name = ((char*) floorSpec) + 0xa4;
	count = 8;
	do {
		*p48 = *(char*) 0x631090;
		if (name && *name) {
			d3_LoadFloorTextureMipmaps((char*) v6, name, -1);
		}
		p48 += 0x40;
		name += 0x40;
	} while (--count);
	count = *v6 * *v6;
	width = 0;
	minv = 0xff;
	maxv = 0;
	if (count > 0) {
		do {
			value = *(unsigned char*) (v6[5] + width);
			if (value >= maxv) {
				maxv = value;
			}
			if (value <= minv) {
				minv = value;
			}
			width++;
		} while (width < count);
	}
	width = 0;
	if (count > 0) {
		do {
			*(char*) (v6[5] + width) = *(char*) (v6[5] + width) - (char) minv;
			width++;
		} while (width < *v6 * *v6);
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
	int n, x0, x1, y0, y1, index, zi;
	float fx0, fx1, fy0, fy1, z, qx, qy, qz, tx, ty, tz, zx, zy, zz;
	n = *(int*) (floor + 4);
	x0 = n * gridX;
	fx0 = (float) x0;
	x1 = (gridX + 1) * n;
	fx1 = (float) x1;
	y0 = n * gridY;
	fy0 = (float) y0;
	y1 = (gridY + 1) * n;
	fy1 = (float) y1;
	zi = *(unsigned char*) (chunk + 0x5c);
	z = (float) zi;
	qx = *(float*) 0xfc0d50 * fx0 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * fx0 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * fx0 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * fy0 + qx;
	ty = *(float*) 0xfbb8e4 * fy0 + qy;
	tz = *(float*) 0xfbb8e8 * fy0 + qz;
	zx = *(float*) 0xfbbd00 * z;
	zy = *(float*) 0xfbbd04 * z;
	zz = *(float*) 0xfbbd08 * z;
	*(float*) 0x6334b8 = zx + tx;
	*(float*) 0x6334bc = zy + ty;
	*(float*) 0x6334c0 = zz + tz;
	qx = *(float*) 0xfc0d50 * fx1 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * fx1 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * fx1 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * fy0 + qx;
	ty = *(float*) 0xfbb8e4 * fy0 + qy;
	tz = *(float*) 0xfbb8e8 * fy0 + qz;
	*(float*) 0x633508 = zx + tx;
	*(float*) 0x63350c = zy + ty;
	*(float*) 0x633510 = zz + tz;
	tx = *(float*) 0xfbb8e0 * fy1 + qx;
	ty = *(float*) 0xfbb8e4 * fy1 + qy;
	tz = *(float*) 0xfbb8e8 * fy1 + qz;
	*(float*) 0x633558 = zx + tx;
	*(float*) 0x63355c = zy + ty;
	*(float*) 0x633560 = zz + tz;
	tx = *(float*) 0xfbb8e0 * fy1 + qx;
	ty = *(float*) 0xfbb8e4 * fy1 + qy;
	tz = *(float*) 0xfbb8e8 * fy1 + qz;
	*(float*) 0x6335a8 = zx + tx;
	*(float*) 0x6335ac = zy + ty;
	*(float*) 0x6335b0 = zz + tz;
	index = (gridX + gridY * 8) * 25;
	zi = *(unsigned char*) (floor + 0x13d + index * 4);
	z = (float) zi;
	qx = *(float*) 0xfc0d50 * fx0 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * fx0 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * fx0 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * fy0 + qx;
	ty = *(float*) 0xfbb8e4 * fy0 + qy;
	tz = *(float*) 0xfbb8e8 * fy0 + qz;
	zx = *(float*) 0xfbbd00 * z;
	zy = *(float*) 0xfbbd04 * z;
	zz = *(float*) 0xfbbd08 * z;
	*(float*) 0x6335f8 = zx + tx;
	*(float*) 0x6335fc = zy + ty;
	*(float*) 0x633600 = zz + tz;
	qx = *(float*) 0xfc0d50 * fx1 + *(float*) 0xfbbd30;
	qy = *(float*) 0xfc0d54 * fx1 + *(float*) 0xfbbd34;
	qz = *(float*) 0xfc0d58 * fx1 + *(float*) 0xfbbd38;
	tx = *(float*) 0xfbb8e0 * fy0 + qx;
	ty = *(float*) 0xfbb8e4 * fy0 + qy;
	tz = *(float*) 0xfbb8e8 * fy0 + qz;
	*(float*) 0x633648 = zx + tx;
	*(float*) 0x63364c = zy + ty;
	*(float*) 0x633650 = zz + tz;
	tx = *(float*) 0xfbb8e0 * fy1 + qx;
	ty = *(float*) 0xfbb8e4 * fy1 + qy;
	tz = *(float*) 0xfbb8e8 * fy1 + qz;
	*(float*) 0x633698 = zx + tx;
	*(float*) 0x63369c = zy + ty;
	*(float*) 0x6336a0 = zz + tz;
	tx = *(float*) 0xfbb8e0 * fy1 + qx;
	ty = *(float*) 0xfbb8e4 * fy1 + qy;
	tz = *(float*) 0xfbb8e8 * fy1 + qz;
	*(float*) 0x6336e8 = zx + tx;
	*(float*) 0x6336ec = zy + ty;
	*(float*) 0x6336f0 = zz + tz;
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
	char *heightMap, *lightMap;
	int *span, *queue;
	int n, mask, row, x, end, i, count, faces, offset, sample;
	unsigned int temp;
	unsigned char alpha, light;
	int color, rowSample, rowOffset, limit;
	int gridX, gridY;

	float qx, qy, qz, tx, ty, tz, height, p[3];

	if (!floor || !chunk || chunk[0x5e] == 0 || chunk[0x60] == 0) {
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
	lightMap = *(char**) (floor + 0x1c);
	faces = *(int*) (chunk + 0x24);
	vertex = *(char**) (chunk + 0x1c);
	span = *(int**) (chunk + 0x34);

	while (span[1] >= 0) {

		row = span[1];
		x = span[2];

		rowSample = (row & mask) * n;
		rowOffset = row & 3;

		qx = (float) row * *(float*) 0xfbb8e0 + *(float*) 0xfbbd30;
		qy = (float) row * *(float*) 0xfbb8e4 + *(float*) 0xfbbd34;
		qz = (float) row * *(float*) 0xfbb8e8 + *(float*) 0xfbbd38;

		temp = *(unsigned char*) (span + 4);
		material = *(char**) (floor + 0x19e0) + temp * 0x158;
		base[0] = (float) x * *(float*) 0xfc0d50 + qx;
		base[1] = (float) x * *(float*) 0xfc0d54 + qy;
		base[2] = (float) x * *(float*) 0xfc0d58 + qz;

		level = direction * *(float*) (material + 0x14) + (float) temp;

		while (x <= span[3]) {
			sample = (x & mask) + rowSample;
			offset = ((x & 3) + rowOffset * 4) * 0x10;

			height = (float) (unsigned char) heightMap[sample];

			p[0] = height * ((float*) 0xfbbd00)[0];
			p[1] = height * ((float*) 0xfbbd04)[0];
			p[2] = height * ((float*) 0xfbbd08)[0];
			texture = material + 0x38 + offset;
			p[0] += *(float*) texture;
			p[1] += *(float*) (texture + 4);
			p[2] += *(float*) (material + 0x40 + offset);

			*(float*) (vertex) = base[0] + p[0];
			*(float*) (vertex + 4) = base[1] + p[1];
			*(float*) (vertex + 8) = base[2] + p[2];

			alphaValue = level + *(float*) (material + 0x44 + offset);

			if (alphaValue < 0.0f) {
				alphaValue = 0.0f;
			}
			else if (alphaValue > 255.0f) {
				alphaValue = 255.0f;
			}

			alpha = (unsigned char) (int) alphaValue;

			if ((material[0xa] & 1) != 0) {
				temp = alpha;
				packed = temp;
				packed |= temp << 8;
				packed |= temp << 16;
				*(unsigned int*) (vertex + 0x40) = packed;
			}
			else {
				light = (unsigned char) lightMap[sample];
				sample = light & 0x7f;
				shade = (float) sample * 2.0f;

				if ((char) light < 0) {
					channel = ((float*) 0xfbb860)[0] * shade + ((float*) 0xfbbd20)[0] + ((float*) 0xfbb880)[0];
					color = (int) channel;
					if (color > 255) {
						color = 255;
					}
					*(unsigned char*) (vertex + 0x42) = (unsigned char) color;

					channel = ((float*) 0xfbb864)[0] * shade + ((float*) 0xfbbd24)[0] + ((float*) 0xfbb884)[0];
					color = (int) channel;
					if (color > 255) {
						color = 255;
					}
					*(unsigned char*) (vertex + 0x41) = (unsigned char) color;

					channel = ((float*) 0xfbb868)[0] * shade + ((float*) 0xfbbd28)[0] + ((float*) 0xfbb888)[0];
					color = (int) channel;
					if (color > 255) {
						color = 255;
					}
				}
				else {
					channel = ((float*) 0xfbb860)[0] * shade + ((float*) 0xfbbd20)[0];
					color = (int) channel;
					if (color > 255) {
						color = 255;
					}
					*(unsigned char*) (vertex + 0x42) = (unsigned char) color;

					channel = ((float*) 0xfbb864)[0] * shade + ((float*) 0xfbbd24)[0];
					color = (int) channel;
					if (color > 255) {
						color = 255;
					}
					*(unsigned char*) (vertex + 0x41) = (unsigned char) color;

					channel = ((float*) 0xfbb868)[0] * shade + ((float*) 0xfbbd28)[0];
					color = (int) channel;
					if (color > 255) {
						color = 255;
					}
				}

				*(unsigned char*) (vertex + 0x40) = (unsigned char) color;
				*(unsigned char*) (vertex + 0x43) = alpha;

				temp = *(unsigned int*) (vertex + 0x40);
				*(unsigned int*) (vertex + 0x44) = temp;
			}

			base[0] += *(float*) 0xfc0d50;
			base[1] += *(float*) 0xfc0d54;
			base[2] += *(float*) 0xfc0d58;

			vertex += 0x50;
			++x;
		}
		span += 5;
	}

	d3_ClassifyMeshClipFlags(chunk[0x62], *(char**) (chunk + 0x1c), count, *(char**) (chunk + 0x2c), faces);

	state = (char*) 0xfc3020 + ((unsigned char) chunk[0x62] & 0x3f) * 0x68;

	if (*(unsigned char*) 0x6334a4) {
		vertex = *(char**) (chunk + 0x1c);
		for (i = 0; i < count; ++i) {
			if ((unsigned char) vertex[0x4c] & 0x80) {
				inverse = *(float*) 0x5eb780 / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = *(float*) vertex * *(float*) 0xfc5348 * inverse + *(float*) 0xfe75fc;
				*(float*) (vertex + 0x14) = *(float*) (vertex + 4) * *(float*) 0xfc2944 * inverse + *(float*) 0xfe7604;
				*(float*) (vertex + 0x1c) = inverse;

				*(float*) 0xfc294c = *(float*) vertex * *(float*) vertex +
									 *(float*) (vertex + 4) * *(float*) (vertex + 4) +
									 *(float*) (vertex + 8) * *(float*) (vertex + 8);

				if (*(float*) 0xfc294c > *(float*) 0xfc5330) {
					fog = (sqrt(*(float*) 0xfc294c) - *(float*) 0xfc300c) * *(float*) 0xfc2948;
					if (fog > *(double*) 0x5eb978) {
						fog = *(double*) 0x5eb978;
					}
					fog = *(double*) 0x5eb978 - fog;
				}
				else {
					fog = *(float*) 0x5eb978;
				}
				vertex[0x4f] = (unsigned char) (int) fog;
			}
			vertex += 0x50;
		}
	}
	else {
		vertex = *(char**) (chunk + 0x1c);
		for (i = 0; i < count; ++i) {
			if ((unsigned char) vertex[0x4c] & 0x80) {
				inverse = *(float*) 0x5eb780 / *(float*) (vertex + 8);
				*(float*) (vertex + 0x10) = *(float*) vertex * *(float*) 0xfc5348 * inverse + *(float*) 0xfe75fc;
				*(float*) (vertex + 0x14) = *(float*) (vertex + 4) * *(float*) 0xfc2944 * inverse + *(float*) 0xfe7604;
				*(float*) (vertex + 0x1c) = inverse;
			}
			vertex += 0x50;
		}
	}

	*(int*) 0xfc7b60 += faces;
	*(int*) 0xfe75b0 += count;
	limit = *(int*) 0xfe73f8 - *(int*) 0xfc2dcc;
	*(int*) 0xfc2dc4 += count;
	if (faces >= limit) {
		faces = limit;
	}

	face = *(char**) (chunk + 0x2c);

	for (i = 0; i < faces; ++i) {
		if ((unsigned char) face[0x24] & 0x80) {
			material = *(char**) (floor + 0x19e0) + (unsigned char) face[0x25] * 0x158;
			texture = *(char**) (material + 4);
			(*(int**) 0xfc2dc8)[1] = (int) face;

			if (texture) {
				(*(int**) 0xfc2dc8)[0] = ((int) (texture - *(char**) 0xfb9074) >> 7) + 1;
				*(int*) (texture + 0x54) = *(int*) 0x63343c;
			}
			else {
				(*(int**) 0xfc2dc8)[0] = 0;
			}

			*(char**) (face + 0x14) = texture;
			*(char**) (face + 0xc) = state;
			*(int*) (face + 0x1c) = *(int*) (material + 0x148);
			*(int*) (face + 0x20) = *(int*) (material + 0x14c);
			*(int**) 0xfc2dc8 = *(int**) 0xfc2dc8 + 2;
			++*(int*) 0xfc2dcc;
		}
		face += 0x28;
	}
}
