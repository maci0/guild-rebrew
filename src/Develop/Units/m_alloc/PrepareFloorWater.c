#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
extern char str_EF_WASS_06A_2T_W_AN0[21];
extern char str_WASSER[7];
extern char str_d3_fl_Water_CalcRegions[25];
extern char str_d3_fl_Water_Regions[21];
extern char str_d3_fl_Water_height[20];
extern char str_d3_fl_Water_strips[20];
extern char str_d3_fl_Water_water_mask[24];
extern char str_d3fl_TileRegions[17];
extern char str_d3_fl_Water_points[20];
extern char str_d3_fl_Water_polys[19];
extern char str_PrepareFloorWater_removed_region[69];

/*
 * Floor-water layer build for one tile.
 *
 * Resolves the "WASSER" name slot, converts the water mask (n*n bytes) into
 * 8x8 strip regions, merges the water heights, cuts the alpha texture into
 * horizontal strip runs and turns the water-mask bits of the texture. Then
 * rebuilds the region pool and the per-tile strip/region tables.
 *
 * Transcribed from the native listing in address order, including the
 * per-label min/max triple pass at 0x43e7f1 and the tile teardown loop at
 * 0x43ebf7. The frame is 0x28c, matching native. The remaining prologue
 * difference is register allocation: native keeps the tile pointer in esi
 * with the name-slot counter in ebx, while this build gives the tile
 * pointer ebx and spills the counter.
 */
char* d3_FindTextureByName(const char* name);
int d3_LoadOrReuseTexture(char* name, unsigned int flags, unsigned int a3, unsigned int a4);
void d3_LoadTextureSurfaceTl(void* obj);
void d3_AddRefTexture(void* tex, char all);

extern int d3_Direct3DDevice8;
extern unsigned long d3_LastReleaseRefCount;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x0043c0d0 */
/* ADDRESS: GOLDDE 0x00434d90 */
/* ADDRESS: GOLD 0x004402f0 */
void d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1)
{
	float step;
	float v;
	int i;

	step = (float) (c1 - c0) / (x1 - x0);
	v = c0;
	for (i = x0; i <= x1; i++) {
		buf[i] = (v + 0.5f);
		v += step;
	}
}

#pragma optimize("y", off)

#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x0043db70 */
/* ADDRESS: GOLDDE 0x00436740 */
void PrepareFloorWater(char* e)
{
	char flag;
	int v17, v16, v15, v14, v13, v12, v11, v10, v9, v8, v6, v5, v4, v2, v1, v0;
	int v18, v19, v20, v21, v22, v23, v24, v25, v26, v27, v28, v29;
	char *v7, *waterMask, *v30;
	char buf[0x40];
	unsigned char used[0x100];
	char* rec;
	char fmt[0x100];

	v4 = ((D3_FLOOR_TL*) e)->waterRegionCount;
	((D3_FLOOR_TL*) e)->waterRegionCount = 0;
	if (((D3_FLOOR_TL*) e)->f_8034 == 0xff) {
		flag = 0;
		do {
			strcpy(buf, e + 0x7e24 + flag * 0x40);
			_strupr(buf);
			if (strstr(buf, str_WASSER) != 0) {
				((D3_FLOOR_TL*) e)->f_8034 = flag;
				break;
			}
			flag++;
		} while (flag < 8);
	}
	rec = e + 0x25c;
	v13 = 8;
	do {
		v14 = 8;
		do {
			*(unsigned char*) rec = 0;
			rec += 0x1f4;
			v14--;
		} while (v14 != 0);
		v13--;
	} while (v13 != 0);
	if (((D3_FLOOR_TL*) e)->f_8034 >= 0xff) {
		goto teardown;
	}

	waterMask =
		m_alloc(((D3_FLOOR_TL*) e)->heightGridSide * ((D3_FLOOR_TL*) e)->heightGridSide, str_d3_fl_Water_water_mask);
	v9 = 0;
	flag = 0;
	if (((D3_FLOOR_TL*) e)->heightGridSide - 4 > 0) {
		do {
			v11 = 0;
			if (((D3_FLOOR_TL*) e)->heightGridSide - 4 > 0) {
				do {
					v17 = ((D3_FLOOR_TL*) e)->heightGridSide * v9 + v11;
					if (*(unsigned char*) (((D3_FLOOR_TL*) e)->f_14.s32 + v17) == ((D3_FLOOR_TL*) e)->f_8034) {
						flag = 1;
						v15 = v9 / ((D3_FLOOR_TL*) e)->floorCellSpan;
						v15 = (int) (e + ((v11 / ((D3_FLOOR_TL*) e)->floorCellSpan) + v15 * 8) * 0x1f4);
						*(unsigned char*) (v15 + 0x25c) = 1;
						if (v9 % ((D3_FLOOR_TL*) e)->floorCellSpan == 0 && v9 > 0) {
							*(unsigned char*) (v15 - 0xd44) = 1;
						}
						if (v11 % ((D3_FLOOR_TL*) e)->floorCellSpan == 0 && v11 > 0) {
							*(unsigned char*) (v15 + 0x68) = 1;
						}
						if (v11 % ((D3_FLOOR_TL*) e)->floorCellSpan == 0 && v11 > 0 &&
							v9 % ((D3_FLOOR_TL*) e)->floorCellSpan == 0 && v9 > 0) {
							*(unsigned char*) (v15 - 0xf38) = 1;
						}
						waterMask[v17] = 0xff;
						v8 = v11 + 1;
						v17 = v11 - 1;
						waterMask[((D3_FLOOR_TL*) e)->heightGridSide * v9 + (v17 & ((D3_FLOOR_TL*) e)->f_c)] = 0xff;
						waterMask[((D3_FLOOR_TL*) e)->heightGridSide * v9 + (v8 & ((D3_FLOOR_TL*) e)->f_c)] = 0xff;
						waterMask
							[((v9 - 1) & ((D3_FLOOR_TL*) e)->f_c) * ((D3_FLOOR_TL*) e)->heightGridSide +
							 (v17 & ((D3_FLOOR_TL*) e)->f_c)] = 0xff;
						waterMask[((v9 - 1) & ((D3_FLOOR_TL*) e)->f_c) * ((D3_FLOOR_TL*) e)->heightGridSide + v11] =
							0xff;
						waterMask
							[((v9 - 1) & ((D3_FLOOR_TL*) e)->f_c) * ((D3_FLOOR_TL*) e)->heightGridSide +
							 (v8 & ((D3_FLOOR_TL*) e)->f_c)] = 0xff;
						waterMask
							[((v9 + 1) & ((D3_FLOOR_TL*) e)->f_c) * ((D3_FLOOR_TL*) e)->heightGridSide +
							 (v17 & ((D3_FLOOR_TL*) e)->f_c)] = 0xff;
						waterMask[((v9 + 1) & ((D3_FLOOR_TL*) e)->f_c) * ((D3_FLOOR_TL*) e)->heightGridSide + v11] =
							0xff;
						waterMask
							[((v9 + 1) & ((D3_FLOOR_TL*) e)->f_c) * ((D3_FLOOR_TL*) e)->heightGridSide +
							 (v8 & ((D3_FLOOR_TL*) e)->f_c)] = 0xff;
					}
					v11++;
				} while (v11 < ((D3_FLOOR_TL*) e)->heightGridSide - 4);
			}
			v9++;
		} while (v9 < ((D3_FLOOR_TL*) e)->heightGridSide - 4);
	}

	if (!flag) {
		((D3_FLOOR_TL*) e)->f_8034 = 0xff;
		goto free_v3;
	}
	if (((D3_FLOOR_TL*) e)->f_18.s32 != 0) {
		for (v15 = 0; v15 < ((D3_FLOOR_TL*) e)->heightGridSide * ((D3_FLOOR_TL*) e)->heightGridSide; v15++) {
			*(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + v15) &= waterMask[v15];
			if (waterMask[v15] == 0xff && *(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + v15) == 0) {
				*(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + v15) = 0xff;
			}
		}
	}
	else {
		((D3_FLOOR_TL*) e)->f_18.s32 = (int)
			m_alloc(((D3_FLOOR_TL*) e)->heightGridSide * ((D3_FLOOR_TL*) e)->heightGridSide, str_d3_fl_Water_height);
		memcpy(
			(void*) ((D3_FLOOR_TL*) e)->f_18.s32,
			waterMask,
			((D3_FLOOR_TL*) e)->heightGridSide * ((D3_FLOOR_TL*) e)->heightGridSide
		);
	}

	v13 = 0;
	if (((D3_FLOOR_TL*) e)->heightGridSide > 0) {
		do {
			flag = 0;
			v14 = 0;
			if (((D3_FLOOR_TL*) e)->heightGridSide > 0) {
				do {
					v17 = ((D3_FLOOR_TL*) e)->heightGridSide * v13 + v14;
					v16 = *(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + v17);
					if (v16 == 0xff && !flag) {
						flag = 1;
						v15 = v14;
						if (v14 > 0 && *(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + v17 - 1) > 0) {
							v10 = MAX(1, *(unsigned char*) (*(int*) (e + 0x18) + v17 - 1));
						}
						else {
							v10 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10) + v17) - 2);
						}
					}
					else if (v16 == 0xff) {
					}
					else if (flag) {
						flag = 0;
						if (v16 > 0) {
							v12 = MAX(1, v16);
						}
						else {
							v12 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10) + v17 - 1) - 2);
						}
						d3_InterpolateByteSpan(
							(unsigned char*) waterMask + ((D3_FLOOR_TL*) e)->heightGridSide * v13,
							v15,
							v14 - 1,
							v10,
							v12
						);
					}
					v14++;
				} while (v14 < ((D3_FLOOR_TL*) e)->heightGridSide);
			}
			if (flag) {
				v12 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10) + (v13 + 1) * *(int*) e - 1) - 2);
				d3_InterpolateByteSpan(
					(unsigned char*) waterMask + ((D3_FLOOR_TL*) e)->heightGridSide * v13,
					v15,
					((D3_FLOOR_TL*) e)->heightGridSide - 1,
					v10,
					v12
				);
			}
			v13++;
		} while (v13 < ((D3_FLOOR_TL*) e)->heightGridSide);
	}

	v13 = 0;
	if (((D3_FLOOR_TL*) e)->heightGridSide > 0) {
		do {
			v14 = 0;
			if (((D3_FLOOR_TL*) e)->heightGridSide > 0) {
				do {
					v8 = (v14 + 1) & ((D3_FLOOR_TL*) e)->f_c;
					v6 = ((D3_FLOOR_TL*) e)->heightGridSide * v13;
					v12 = (v13 + 1) & ((D3_FLOOR_TL*) e)->f_c;
					v16 = (*(unsigned char*) (((D3_FLOOR_TL*) e)->f_14.s32 + v6 + v14) == ((D3_FLOOR_TL*) e)->f_8034);
					v16 = (v16 << 1) |
						  (*(unsigned char*) (((D3_FLOOR_TL*) e)->f_14.s32 + v12 * ((D3_FLOOR_TL*) e)->heightGridSide +
											  v14) == ((D3_FLOOR_TL*) e)->f_8034);
					v16 = (v16 << 1) |
						  (*(unsigned char*) (((D3_FLOOR_TL*) e)->f_14.s32 + v6 + v8) == ((D3_FLOOR_TL*) e)->f_8034);
					v16 = (v16 << 1) |
						  (*(unsigned char*) (((D3_FLOOR_TL*) e)->f_14.s32 + v12 * ((D3_FLOOR_TL*) e)->heightGridSide +
											  v8) == ((D3_FLOOR_TL*) e)->f_8034);
					switch (v16) {
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						*(unsigned char*) (((D3_FLOOR_TL*) e)->f_24 + v6 + v14) |= 0x80;
						break;
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						*(unsigned char*) (((D3_FLOOR_TL*) e)->f_24 + v6 + v14) &= 0x7f;
						break;
					}
					v14++;
				} while (v14 < ((D3_FLOOR_TL*) e)->heightGridSide);
			}
			v13++;
		} while (v13 < ((D3_FLOOR_TL*) e)->heightGridSide);
	}

	v7 = m_alloc(((D3_FLOOR_TL*) e)->heightGridSide * ((D3_FLOOR_TL*) e)->heightGridSide, str_d3_fl_Water_CalcRegions);
	memset(v7, 0xff, ((D3_FLOOR_TL*) e)->heightGridSide * ((D3_FLOOR_TL*) e)->heightGridSide);
	v13 = 0;
	v17 = ((D3_FLOOR_TL*) e)->heightGridSide - 1;
	if (v17 > 0) {
		do {
			v14 = 0;
			if (v17 > 0) {
				do {
					v8 = (int) (v7 + ((D3_FLOOR_TL*) e)->heightGridSide * v13 + v14);
					if (*(unsigned char*) v8 == 0xff &&
						*(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + ((D3_FLOOR_TL*) e)->heightGridSide * v13 +
										   v14) > 0 &&
						*(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 +
										   (v13 + 1) * ((D3_FLOOR_TL*) e)->heightGridSide + v14) > 0 &&
						*(unsigned char*) (*(int*) (e + 0x18) + ((D3_FLOOR_TL*) e)->heightGridSide * v13 + v14 + 1) >
							0 &&
						*(unsigned char*) (*(int*) (e + 0x18) + (v13 + 1) * ((D3_FLOOR_TL*) e)->heightGridSide + v14 +
										   1) > 0) {
						*(unsigned char*) v8 = 0xfe;
					}
					v14++;
					v17 = ((D3_FLOOR_TL*) e)->heightGridSide - 1;
				} while (v14 < v17);
			}
			v13++;
			v17 = ((D3_FLOOR_TL*) e)->heightGridSide - 1;
		} while (v13 < v17);
	}

	v13 = 0;
	v17 = ((D3_FLOOR_TL*) e)->heightGridSide - 1;
	if (v17 > 0) {
		do {
			v14 = 0;
			if (v17 > 0) {
				do {
					if ((unsigned char) v7[((D3_FLOOR_TL*) e)->heightGridSide * v13 + v14] == 0xfe) {
						d3_FillWaterRegion(
							(unsigned char*) v7,
							((D3_FLOOR_TL*) e)->heightGridSide,
							v14,
							v13,
							0xfe,
							(((D3_FLOOR_TL*) e)->waterRegionCount)++
						);
					}
					v14++;
					v17 = ((D3_FLOOR_TL*) e)->heightGridSide - 1;
				} while (v14 < v17);
			}
			v13++;
			v17 = ((D3_FLOOR_TL*) e)->heightGridSide - 1;
		} while (v13 < v17);
	}

	if (((D3_FLOOR_TL*) e)->waterRegionCount != v4) {
		v10 = (int) m_alloc(((D3_FLOOR_TL*) e)->waterRegionCount * 0x158, str_d3_fl_Water_Regions);
		if (!(v4 > ((D3_FLOOR_TL*) e)->waterRegionCount)) {
			v9 = 0;
			if (v4 > 0) {
				memcpy((void*) v10, (void*) ((D3_FLOOR_TL*) e)->waterRegions, v4 * 0x158);
				v9 = v4;
			}
			v16 = (int) d3_FindTextureByName((const char*) str_EF_WASS_06A_2T_W_AN0);
			if (v16 == 0) {
				v16 = d3_LoadOrReuseTexture(str_EF_WASS_06A_2T_W_AN0, 0xac, 0, 0);
				if (v16 != 0) {
					d3_LoadTextureSurfaceTl((void*) v16);
				}
			}
			for (; v9 < ((D3_FLOOR_TL*) e)->waterRegionCount; v9++) {
				v17 = v10 + v9 * 0x158;
				*(int*) (v17 + 0) = v16;
				*(int*) (v17 + 4) = 0;
				*(int*) (v17 + 8) = 0;
				if (v16 != 0) {
					*(int*) (v17 + 0xc) = *(int*) (v16 + 0x58);
					if (v9 < ((D3_FLOOR_TL*) e)->waterRegionCount - 1) {
						d3_AddRefTexture((void*) v16, 1);
					}
				}
				else {
					*(int*) (v17 + 0xc) = 0;
				}
				*(float*) (v17 + 0x10) = 63.0f;
				*(float*) (v17 + 0x14) = 0.023000000044703484f;
				*(float*) (v17 + 0x18) = 0.019999999552965164f;
				*(float*) (v17 + 0x1c) = 0.027000000700354576f;
				*(float*) (v17 + 0x20) = 0.029999999329447746f;
				*(float*) (v17 + 0x24) = 1.0f;
				*(float*) (v17 + 0x28) = 1.0f;
				*(float*) (v17 + 0x2c) = 1.0f;
				*(float*) (v17 + 0x30) = 31.0f;
				*(int*) (v17 + 0x130) = 0;
				*(int*) (v17 + 0x134) = 0;
				*(int*) (v17 + 0x138) = 0;
				*(int*) (v17 + 0x13c) = 0;
				*(int*) (v17 + 0x140) = 0;
				*(int*) (v17 + 0x144) = 0;
				*(int*) (v17 + 0x148) = gm_GameTicks;
			}
		}
		else {
			memcpy((void*) v10, (void*) ((D3_FLOOR_TL*) e)->waterRegions, ((D3_FLOOR_TL*) e)->waterRegionCount * 0x158);
		}
		if (((D3_FLOOR_TL*) e)->waterRegions != 0) {
			m_FreeTracked((void*) ((D3_FLOOR_TL*) e)->waterRegions);
			((D3_FLOOR_TL*) e)->waterRegions = 0;
		}
		((D3_FLOOR_TL*) e)->waterRegions = v10;
	}

	/* Region-table build: distinct region labels per tile. */
	v13 = 0;
	do {
		v14 = 0;
		do {
			v15 = v14 + v13 * 8;
			v5 = (int) (e + 0xa0 + v15 * 0x1f4);
			if (*(unsigned char*) (v5 + 0x1bc) != 0) {
				v6 = (v5 + 0x1b8);
				if (*(int*) v6 == 0) {
					/* clang-format off */
					*(int*) v6 = (int)
						m_alloc(((D3_FLOOR_TL*) e)->floorCellSpan * ((D3_FLOOR_TL*) e)->floorCellSpan / 2 * 20, str_d3_fl_Water_strips);
					/* clang-format on */
				}
				v8 = 0;
				v11 = 0;
				v12 = ((D3_FLOOR_TL*) e)->floorCellSpan;
				v16 = (v13 == 7) ? ((D3_FLOOR_TL*) e)->heightGridSide - 4 : (v13 + 1) * v12;
				v9 = v12 * v13;
				rec = (char*) *(int*) v6;
				if (v9 <= v16) {
					do {
						flag = 0;
						v17 = (v14 == 7) ? ((D3_FLOOR_TL*) e)->heightGridSide - 4 : (v14 + 1) * v12;
						v0 = v12 * v14;
						v15 = v0;
						if (v0 <= v17) {
							do {
								v4 = ((D3_FLOOR_TL*) e)->heightGridSide * (v9 & ((D3_FLOOR_TL*) e)->f_c) +
									 (v15 & ((D3_FLOOR_TL*) e)->f_c);
								v2 = *(unsigned char*) (((D3_FLOOR_TL*) e)->f_18.s32 + v4);
								if (flag) {
									if (v2 == 0) {
										flag = 0;
										*(int*) (rec + 0xc) = v15 - 1;
										if (*(int*) (rec + 8) < v15 - 1) {
											v8 += v15 - 1 - *(int*) (rec + 8) + 1;
											rec += 20;
										}
									}
								}
								if (v2 != 0 && flag == 0) {
									if ((v9 < (v13 + 1) * v12 && v15 < v17 && (unsigned char) v7[v4] < 0xff) ||
										(v9 > v13 * v12 &&
										 (unsigned char) v7[v4 - ((D3_FLOOR_TL*) e)->heightGridSide] < 0xff) ||
										(v15 > v14 * v12 && (unsigned char) v7[v4 - 1] < 0xff)) {
										flag = 1;
										*(int*) (rec + 0) = v8;
										*(int*) (rec + 4) = v9;
										*(int*) (rec + 8) = v15;
										*(int*) (rec + 0xc) = v15;
										*(unsigned char*) (rec + 0x10) = 0xff;
									}
								}
								if (v9 < (v13 + 1) * v12 && v15 < v17 && (unsigned char) v7[v4] < 0xff) {
									v11 += 2;
								}
								v15++;
							} while (v15 <= v17);
						}
						if (flag) {
							v17 = (v14 + 1) * v12;
							*(int*) (rec + 0xc) = v17;
							if (*(int*) (rec + 8) < v17) {
								v8 += v17 - *(int*) (rec + 8) + 1;
								rec += 20;
							}
						}
						v9++;
					} while (v9 <= v16);
				}
				*(int*) (rec + 4) = -1;
				v6 = *(int*) (v5 + 0x1a4);
				if (v6 != 0 && *(int*) (v5 + 0x1ac) != v8) {
					d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) v6 + 8))(v6);
					*(int*) (v5 + 0x1a4) = 0;
				}
				*(int*) (v5 + 0x1ac) = v8;
				v6 = *(int*) (v5 + 0x1a0);
				if (v6 != 0 && *(int*) (v5 + 0x1b0) != v11) {
					d3_LastReleaseRefCount = (*(int(__stdcall**)(int))(*(int*) v6 + 8))(v6);
					*(int*) (v5 + 0x1a0) = 0;
				}
				*(int*) (v5 + 0x1b0) = v11;
				if (*(int*) (v5 + 0x1a0) == 0) {
					v0 = d3_Direct3DDevice8;
					(*(void(__stdcall**)(int, int, int, int, int, int*))(*(int*) v0 + 0x60))(
						v0,
						v11 * 6,
						8,
						0x65,
						1,
						(int*) (v5 + 0x1a0)
					);
				}
				memset(used, 0, 0x100);
				v16 = 0;
				v12 = ((D3_FLOOR_TL*) e)->floorCellSpan;
				v9 = v12 * v13;
				v6 = (v13 + 1) * v12;
				while (v9 < v6) {
					v17 = v12 * v14;
					v0 = (v14 + 1) * v12;
					while (v17 < v0) {
						v4 = ((D3_FLOOR_TL*) e)->heightGridSide * (v9 & ((D3_FLOOR_TL*) e)->f_c) +
							 (v17 & ((D3_FLOOR_TL*) e)->f_c);
						v11 = v7[v4] & 0xff;
						if (used[v11] == 0) {
							used[v11] = 1;
							if (v11 < 0xff) {
								v16++;
							}
						}
						v17++;
					}
					v9++;
				}
				if (*(int*) (v5 + 0x1b4) != 0 && *(int*) (v5 + 0x1a8) != v16) {
					m_FreeTracked((void*) *(int*) (v5 + 0x1b4));
					*(int*) (v5 + 0x1b4) = 0;
				}
				*(int*) (v5 + 0x1a8) = v16;
				if (*(int*) (v5 + 0x1b4) == 0) {
					*(int*) (v5 + 0x1b4) = (int) m_alloc(v16 * 20, str_d3fl_TileRegions);
				}
				/* Per water label: two cell triangles, base and span
				 * of the corner region indices. */
				(*(void(__stdcall**)(int, int, int, void**, int))(*(int*) *(int*) (v5 + 0x1a0) + 0x2c))(
					*(int*) (v5 + 0x1a0),
					0,
					0,
					(void**) &v30,
					0
				);
				v20 = 0;
				v18 = 0;
				v21 = 0;
				v19 = 0;
				do {
					if (used[v18] != 0) {
						v22 = v20;
						v23 = 0x40000000;
						v24 = 0;
						v25 = ((D3_FLOOR_TL*) e)->floorCellSpan * v13;
						if (v25 < ((D3_FLOOR_TL*) e)->floorCellSpan * (v13 + 1)) {
							do {
								v26 = ((D3_FLOOR_TL*) e)->floorCellSpan * v14;
								v27 = v26 + 1;
								if (v26 < ((D3_FLOOR_TL*) e)->floorCellSpan * (v14 + 1)) {
									do {
										v4 = ((D3_FLOOR_TL*) e)->heightGridSide * (v25 & ((D3_FLOOR_TL*) e)->f_c) +
											 (v26 & ((D3_FLOOR_TL*) e)->f_c);
										if (*(unsigned char*) (v7 + v4) == v18) {
											v28 = d3_MapWaterRangeIndex(
												(char*) v5,
												v26,
												v25,
												*(unsigned char*) (v7 + v4)
											);
											v29 = d3_MapWaterRangeIndex(
												(char*) v5,
												v27,
												v25 + 1,
												*(unsigned char*) (v7 + v4)
											);
											v2 = d3_MapWaterRangeIndex(
												(char*) v5,
												v26,
												v25 + 1,
												*(unsigned char*) (v7 + v4)
											);
											v23 = MIN(v28, MIN(v29, MIN(v2, v23)));
											v24 = MAX(v28, MAX(v29, MAX(v2, v24)));
											((short*) (void*) v30)[0] = v28;
											((short*) (void*) v30)[1] = v29;
											((short*) (void*) v30)[2] = v2;
											v28 = d3_MapWaterRangeIndex(
												(char*) v5,
												v26,
												v25,
												*(unsigned char*) (v7 + v4)
											);
											v29 = d3_MapWaterRangeIndex(
												(char*) v5,
												v27,
												v25,
												*(unsigned char*) (v7 + v4)
											);
											v2 = d3_MapWaterRangeIndex(
												(char*) v5,
												v27,
												v25 + 1,
												*(unsigned char*) (v7 + v4)
											);
											v23 = MIN(v28, MIN(v29, MIN(v2, v23)));
											v24 = MAX(v28, MAX(v29, MAX(v2, v24)));
											((short*) (void*) v30)[3] = v28;
											((short*) (void*) v30)[4] = v29;
											((short*) (void*) v30)[5] = v2;
											v30 += 6;
											v20 += 6;
										}
										v26++;
										v27++;
									} while (v26 < ((D3_FLOOR_TL*) e)->floorCellSpan * (v14 + 1));
								}
								v25++;
							} while (v25 < ((D3_FLOOR_TL*) e)->floorCellSpan * (v13 + 1));
						}
						*(int*) (*(int*) (v5 + 0x1b4) + v21) = v23;
						*(int*) (*(int*) (v5 + 0x1b4) + v21 + 4) = v24 - v23 + 1;
						*(int*) (*(int*) (v5 + 0x1b4) + v21 + 8) = v22;
						*(int*) (*(int*) (v5 + 0x1b4) + v21 + 0xc) = (v20 - v22) / 3;
						*(int*) (*(int*) (v5 + 0x1b4) + v21 + 0x10) = ((D3_FLOOR_TL*) e)->waterRegions + v19;
						v21 += 0x14;
					}
					v18++;
					v19 += 0x158;
				} while (v19 < 0x156a8);
				v6 = *(int*) (v5 + 0x1a0);
				if (v6 != 0) {
					(*(void(__stdcall**)(int))(*(int*) v6 + 0x30))(v6);
				}
				v6 = *(int*) (v5 + 0x1b8);
				if (v6 != 0) {
					v0 = ((D3_FLOOR_TL*) e)->floorCellSpan * ((D3_FLOOR_TL*) e)->floorCellSpan / 2 * 20;
					v1 = 20;
					rec = (char*) v6;
					while (*(int*) (rec + 4) != -1) {
						if (*(unsigned char*) (rec + 0x10) == 0xff) {
							sprintf(
								fmt,
								"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
								*(int*) (rec + 4),
								*(int*) (rec + 8),
								*(int*) (rec + 0xc),
								((D3_FLOOR_TL*) e)->heightGridSide,
								*(int*) rec
							);
							memmove(rec, rec + 20, v0 - v1);
							v0 -= 20;
						}
						else {
							rec += 20;
							v1 += 20;
						}
					}
				}
			}
			v14++;
		} while (v14 < 8);
		v13++;
	} while (v13 < 8);

	m_FreeTracked(v7);

free_v3:
	m_FreeTracked(waterMask);

teardown:
	rec = e + 0x258;
	v13 = 8;
	do {
		v14 = 8;
		do {
			if (*(unsigned char*) (rec + 4) == 0) {
				if (*(int*) rec != 0) {
					m_FreeTracked((void*) *(int*) rec);
					*(int*) rec = 0;
				}
				if (*(int*) (rec - 4) != 0) {
					m_FreeTracked((void*) *(int*) (rec - 4));
					*(int*) (rec - 4) = 0;
				}
				if (*(int*) (rec - 0x18) != 0) {
					d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) *(int*) (rec - 0x18) + 8))(*(int*) (rec - 0x18));
					*(int*) (rec - 0x18) = 0;
				}
				if (*(int*) (rec - 0x14) != 0) {
					d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) *(int*) (rec - 0x14) + 8))(*(int*) (rec - 0x14));
					*(int*) (rec - 0x14) = 0;
				}
			}
			rec += 0x1f4;
			v14--;
		} while (v14 != 0);
		v13--;
	} while (v13 != 0);

tiles:
	if (((D3_FLOOR_TL*) e)->f_8034 == 0xff) {
		if (((D3_FLOOR_TL*) e)->waterRegions != 0) {
			v13 = 0;
			if (((D3_FLOOR_TL*) e)->waterRegionCount > 0) {
				do {
					d3_ReleaseTexture(*(int*) (((D3_FLOOR_TL*) e)->waterRegions + v13 * 0x158));
					v13++;
				} while (v13 < ((D3_FLOOR_TL*) e)->waterRegionCount);
			}
			m_FreeTracked((void*) ((D3_FLOOR_TL*) e)->waterRegions);
			((D3_FLOOR_TL*) e)->waterRegions = 0;
		}
		((D3_FLOOR_TL*) e)->waterRegionCount = 0;
		if (((D3_FLOOR_TL*) e)->f_18.s32 != 0) {
			m_FreeTracked((void*) ((D3_FLOOR_TL*) e)->f_18.s32);
			((D3_FLOOR_TL*) e)->f_18.s32 = 0;
		}
	}
	((D3_FLOOR_TL*) e)->f_8036 |= 1;
}
#else
#include "Develop/Units/d3/d3_floor_gold.h"
extern volatile int gm_GameTicks;
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

char* d3_FindTextureByName(const char* name);
void d3_AddRefTexture(void* texture, char all);
int d3_FindMappedVertex(char* mesh, int x, int y, unsigned char tag);

/* Attested name; Gold's tiles own raw geometry rather than TL's COM buffers. */
/* ADDRESS: GOLD 0x00440360 */
void PrepareFloorWater(char* e)
{
	char flag;
	int v17, v16, v15, v14, v13, v12, v11, v10, v9, v8, v6, v5, v4, v2, v0;
	unsigned char *v7, *waterMask;
	char buf[64], fmt[256];
	char *rec, *pool, *entry, *point, *poly;
	SCENE_RESOURCE* texture;
	v4 = ((D3_FLOOR_GOLD*) e)->f_1c6d;
	((D3_FLOOR_GOLD*) e)->f_1c6d = 0;
	if (((D3_FLOOR_GOLD*) e)->f_1c6c.u8 == 0xff) {
		for (v14 = 0; v14 < 8; v14++) {
			strcpy(buf, e + 0x1a64 + v14 * 0x40);
			_strupr(buf);
			if (strstr(buf, str_WASSER) != 0) {
				((D3_FLOOR_GOLD*) e)->f_1c6c.u8 = v14;
				break;
			}
		}
	}
	for (v13 = 0; v13 < 8; v13++) {
		for (v14 = 0; v14 < 8; v14++) {
			*(unsigned char*) (e + 0x140 + (v13 * 8 + v14) * 0x64) = 0;
		}
	}
	if (((D3_FLOOR_GOLD*) e)->f_1c6c.u8 >= 0xff) {
		goto teardown;
	}

	waterMask = m_alloc(((D3_FLOOR_GOLD*) e)->f_0.s32 * ((D3_FLOOR_GOLD*) e)->f_0.s32, str_d3_fl_Water_water_mask);
	v9 = 0;
	flag = 0;
	if (((D3_FLOOR_GOLD*) e)->f_0.s32 - 4 > 0) {
		do {
			v11 = 0;
			if (((D3_FLOOR_GOLD*) e)->f_0.s32 - 4 > 0) {
				do {
					v17 = ((D3_FLOOR_GOLD*) e)->f_0.s32 * v9 + v11;
					if (*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_14 + v17) == ((D3_FLOOR_GOLD*) e)->f_1c6c.u8) {
						flag = 1;
						v15 = v9 / ((D3_FLOOR_GOLD*) e)->f_4.s32;
						v15 = (int) (e + ((v11 / ((D3_FLOOR_GOLD*) e)->f_4.s32) + v15 * 8) * 0x64);
						*(unsigned char*) (v15 + 0x140) = 1;
						if (v9 % ((D3_FLOOR_GOLD*) e)->f_4.s32 == 0 && v9 > 0) {
							*(unsigned char*) (v15 - 0x1e0) = 1;
						}
						if (v11 % ((D3_FLOOR_GOLD*) e)->f_4.s32 == 0 && v11 > 0) {
							*(unsigned char*) (v15 + 0xdc) = 1;
						}
						if (v11 % ((D3_FLOOR_GOLD*) e)->f_4.s32 == 0 && v11 > 0 &&
							v9 % ((D3_FLOOR_GOLD*) e)->f_4.s32 == 0 && v9 > 0) {
							*(unsigned char*) (v15 - 0x244) = 1;
						}
						waterMask[v17] = 0xff;
						v8 = v11 + 1;
						v17 = v11 - 1;
						waterMask[((D3_FLOOR_GOLD*) e)->f_0.s32 * v9 + (v17 & ((D3_FLOOR_GOLD*) e)->f_c)] = 0xff;
						waterMask[((D3_FLOOR_GOLD*) e)->f_0.s32 * v9 + (v8 & ((D3_FLOOR_GOLD*) e)->f_c)] = 0xff;
						waterMask
							[((v9 - 1) & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 +
							 (v17 & ((D3_FLOOR_GOLD*) e)->f_c)] = 0xff;
						waterMask[((v9 - 1) & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 + v11] = 0xff;
						waterMask
							[((v9 - 1) & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 +
							 (v8 & ((D3_FLOOR_GOLD*) e)->f_c)] = 0xff;
						waterMask
							[((v9 + 1) & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 +
							 (v17 & ((D3_FLOOR_GOLD*) e)->f_c)] = 0xff;
						waterMask[((v9 + 1) & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 + v11] = 0xff;
						waterMask
							[((v9 + 1) & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 +
							 (v8 & ((D3_FLOOR_GOLD*) e)->f_c)] = 0xff;
					}
					v11++;
				} while (v11 < ((D3_FLOOR_GOLD*) e)->f_0.s32 - 4);
			}
			v9++;
		} while (v9 < ((D3_FLOOR_GOLD*) e)->f_0.s32 - 4);
	}

	if (!flag) {
		((D3_FLOOR_GOLD*) e)->f_1c6c.u8 = 0xff;
		goto free_v3;
	}
	if (((D3_FLOOR_GOLD*) e)->f_18.s32 != 0) {
		for (v15 = 0; v15 < ((D3_FLOOR_GOLD*) e)->f_0.s32 * ((D3_FLOOR_GOLD*) e)->f_0.s32; v15++) {
			*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v15) &= waterMask[v15];
			if (waterMask[v15] == 0xff && *(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v15) == 0) {
				*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v15) = 0xff;
			}
		}
	}
	else {
		((D3_FLOOR_GOLD*) e)->f_18.s32 =
			(int) m_alloc(((D3_FLOOR_GOLD*) e)->f_0.s32 * ((D3_FLOOR_GOLD*) e)->f_0.s32, str_d3_fl_Water_height);
		memcpy(
			(void*) ((D3_FLOOR_GOLD*) e)->f_18.s32,
			waterMask,
			((D3_FLOOR_GOLD*) e)->f_0.s32 * ((D3_FLOOR_GOLD*) e)->f_0.s32
		);
	}

	v13 = 0;
	if (((D3_FLOOR_GOLD*) e)->f_0.s32 > 0) {
		do {
			flag = 0;
			v14 = 0;
			if (((D3_FLOOR_GOLD*) e)->f_0.s32 > 0) {
				do {
					v17 = ((D3_FLOOR_GOLD*) e)->f_0.s32 * v13 + v14;
					v16 = *(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v17);
					if (v16 == 0xff && !flag) {
						flag = 1;
						v15 = v14;
						if (v14 > 0 && *(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v17 - 1) > 0) {
							v10 = MAX(1, *(unsigned char*) (*(int*) (e + 0x18) + v17 - 1));
						}
						else {
							v10 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10) + v17) - 2);
						}
					}
					else if (v16 == 0xff) {
					}
					else if (flag) {
						flag = 0;
						if (v16 > 0) {
							v12 = MAX(1, v16);
						}
						else {
							v12 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10) + v17 - 1) - 2);
						}
						d3_InterpolateByteSpan(
							((D3_FLOOR_GOLD*) e)->f_18.up + ((D3_FLOOR_GOLD*) e)->f_0.s32 * v13,
							v15,
							v14 - 1,
							v10,
							v12
						);
					}
					v14++;
				} while (v14 < ((D3_FLOOR_GOLD*) e)->f_0.s32);
			}
			if (flag) {
				v12 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10) + (v13 + 1) * *(int*) e - 1) - 2);
				d3_InterpolateByteSpan(
					((D3_FLOOR_GOLD*) e)->f_18.up + ((D3_FLOOR_GOLD*) e)->f_0.s32 * v13,
					v15,
					((D3_FLOOR_GOLD*) e)->f_0.s32 - 1,
					v10,
					v12
				);
			}
			v13++;
		} while (v13 < ((D3_FLOOR_GOLD*) e)->f_0.s32);
	}

	v13 = 0;
	if (((D3_FLOOR_GOLD*) e)->f_0.s32 > 0) {
		do {
			v14 = 0;
			if (((D3_FLOOR_GOLD*) e)->f_0.s32 > 0) {
				do {
					v8 = (v14 + 1) & ((D3_FLOOR_GOLD*) e)->f_c;
					v6 = ((D3_FLOOR_GOLD*) e)->f_0.s32 * v13;
					v12 = (v13 + 1) & ((D3_FLOOR_GOLD*) e)->f_c;
					v16 =
						(*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_14 + v6 + v14) == ((D3_FLOOR_GOLD*) e)->f_1c6c.u8);
					v16 = (v16 << 1) |
						  (*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_14 + v12 * ((D3_FLOOR_GOLD*) e)->f_0.s32 + v14) ==
						   ((D3_FLOOR_GOLD*) e)->f_1c6c.u8);
					v16 = (v16 << 1) |
						  (*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_14 + v6 + v8) == ((D3_FLOOR_GOLD*) e)->f_1c6c.u8);
					v16 = (v16 << 1) |
						  (*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_14 + v12 * ((D3_FLOOR_GOLD*) e)->f_0.s32 + v8) ==
						   ((D3_FLOOR_GOLD*) e)->f_1c6c.u8);
					switch (v16) {
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_24.s32 + v6 + v14) |= 0x80;
						break;
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_24.s32 + v6 + v14) &= 0x7f;
						break;
					}
					v14++;
				} while (v14 < ((D3_FLOOR_GOLD*) e)->f_0.s32);
			}
			v13++;
		} while (v13 < ((D3_FLOOR_GOLD*) e)->f_0.s32);
	}

	v7 = m_alloc(((D3_FLOOR_GOLD*) e)->f_0.s32 * ((D3_FLOOR_GOLD*) e)->f_0.s32, str_d3_fl_Water_CalcRegions);
	memset(v7, 0xff, ((D3_FLOOR_GOLD*) e)->f_0.s32 * ((D3_FLOOR_GOLD*) e)->f_0.s32);
	for (v13 = 0; v13 < ((D3_FLOOR_GOLD*) e)->f_0.s32 - 1; v13++) {
		for (v14 = 0; v14 < ((D3_FLOOR_GOLD*) e)->f_0.s32 - 1; v14++) {
			v17 = ((D3_FLOOR_GOLD*) e)->f_0.s32 * v13 + v14;
			if (v7[v17] == 255 && *(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v17) > 0 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v17 + ((D3_FLOOR_GOLD*) e)->f_0.s32) > 0 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v17 + 1) > 0 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v17 + ((D3_FLOOR_GOLD*) e)->f_0.s32 + 1) > 0) {
				v7[v17] = 254;
			}
		}
	}
	for (v13 = 0; v13 < ((D3_FLOOR_GOLD*) e)->f_0.s32 - 1; v13++) {
		for (v14 = 0; v14 < ((D3_FLOOR_GOLD*) e)->f_0.s32 - 1; v14++) {
			if (v7[((D3_FLOOR_GOLD*) e)->f_0.s32 * v13 + v14] == 254) {
				d3_FillWaterRegion(v7, ((D3_FLOOR_GOLD*) e)->f_0.s32, v14, v13, 254, (((D3_FLOOR_GOLD*) e)->f_1c6d)++);
			}
		}
	}

	if (((D3_FLOOR_GOLD*) e)->f_1c6d != v4) {
		pool = m_alloc(((D3_FLOOR_GOLD*) e)->f_1c6d * 0x158, str_d3_fl_Water_Regions);
		if (v4 > ((D3_FLOOR_GOLD*) e)->f_1c6d) {
			memcpy(pool, ((D3_FLOOR_GOLD*) e)->f_19e0.vp, ((D3_FLOOR_GOLD*) e)->f_1c6d * 0x158);
		}
		else {
			if (v4 > 0) {
				memcpy(pool, ((D3_FLOOR_GOLD*) e)->f_19e0.vp, v4 * 0x158);
			}
			texture = (SCENE_RESOURCE*) d3_FindTextureByName(str_EF_WASS_06A_2T_W_AN0);
			if (texture == 0) {
				texture = d3_LoadTexture(str_EF_WASS_06A_2T_W_AN0, 0xac, 0, 0);
				if (texture != 0) {
					d3_LoadTextureSurface(texture, 0);
				}
			}
			for (v9 = v4; v9 < ((D3_FLOOR_GOLD*) e)->f_1c6d; v9++) {
				entry = pool + v9 * 0x158;
				*(SCENE_RESOURCE**) entry = texture;
				*(SCENE_RESOURCE**) (entry + 4) = texture;
				if (texture != 0) {
					*(int*) (entry + 8) = *(int*) ((char*) texture + 0x6c);
					if (v9 < ((D3_FLOOR_GOLD*) e)->f_1c6d - 1) {
						d3_AddRefTexture(texture, 1);
					}
				}
				else {
					*(int*) (entry + 8) = 0;
				}
				*(int*) (entry + 0xc) = 0;
				*(int*) (entry + 0x10) = 0;
				*(float*) (entry + 0x14) = 63.0f;
				*(float*) (entry + 0x18) = 0.023f;
				*(float*) (entry + 0x1c) = 0.02f;
				*(float*) (entry + 0x20) = 0.027f;
				*(float*) (entry + 0x24) = 0.03f;
				*(float*) (entry + 0x28) = 1.0f;
				*(float*) (entry + 0x2c) = 1.0f;
				*(float*) (entry + 0x30) = 1.0f;
				*(float*) (entry + 0x34) = 31.0f;
				*(int*) (entry + 0x138) = 0;
				*(int*) (entry + 0x13c) = 0;
				*(int*) (entry + 0x140) = 0;
				*(int*) (entry + 0x144) = 0;
				*(int*) (entry + 0x148) = 0;
				*(int*) (entry + 0x14c) = 0;
				*(int*) (entry + 0x150) = gm_GameTicks;
			}
		}
		if (((D3_FLOOR_GOLD*) e)->f_19e0.vp != 0) {
			m_FreeTracked(((D3_FLOOR_GOLD*) e)->f_19e0.vp);
			((D3_FLOOR_GOLD*) e)->f_19e0.vp = 0;
		}
		((D3_FLOOR_GOLD*) e)->f_19e0.p = pool;
	}
	v13 = 0;
	do {
		v14 = 0;
		do {
			v15 = v14 + v13 * 8;
			v5 = (int) (e + 0xe0 + v15 * 0x64);
			if (*(unsigned char*) (v5 + 0x60) != 0) {
				v6 = (v5 + 0x34);
				if (*(int*) v6 == 0) {
					*(int*) v6 = (int) m_alloc(
						((D3_FLOOR_GOLD*) e)->f_4.s32 * ((D3_FLOOR_GOLD*) e)->f_4.s32 / 2 * 20,
						str_d3_fl_Water_strips
					);
				}
				v8 = 0;
				v11 = 0;
				v12 = ((D3_FLOOR_GOLD*) e)->f_4.s32;
				v16 = (v13 == 7) ? ((D3_FLOOR_GOLD*) e)->f_0.s32 - 4 : (v13 + 1) * v12;
				v9 = v12 * v13;
				rec = (char*) *(int*) v6;
				if (v9 <= v16) {
					do {
						flag = 0;
						v17 = (v14 == 7) ? ((D3_FLOOR_GOLD*) e)->f_0.s32 - 4 : (v14 + 1) * v12;
						v0 = v12 * v14;
						v15 = v0;
						if (v0 <= v17) {
							do {
								v4 = ((D3_FLOOR_GOLD*) e)->f_0.s32 * (v9 & ((D3_FLOOR_GOLD*) e)->f_c) +
									 (v15 & ((D3_FLOOR_GOLD*) e)->f_c);
								v2 = *(unsigned char*) (((D3_FLOOR_GOLD*) e)->f_18.s32 + v4);
								if (flag) {
									if (v2 == 0) {
										flag = 0;
										*(int*) (rec + 0xc) = v15 - 1;
										if (*(int*) (rec + 8) < v15 - 1) {
											v8 += v15 - 1 - *(int*) (rec + 8) + 1;
											rec += 20;
										}
									}
								}
								if (v2 != 0 && flag == 0) {
									if ((v9 < (v13 + 1) * v12 && v15 < (v14 + 1) * v12 && v7[v4] < 0xff) ||
										(v9 > v13 * v12 && v7[v4 - ((D3_FLOOR_GOLD*) e)->f_0.s32] < 0xff) ||
										(v15 > v14 * v12 && v7[v4 - 1] < 0xff)) {
										flag = 1;
										*(int*) (rec + 0) = v8;
										*(int*) (rec + 4) = v9;
										*(int*) (rec + 8) = v15;
										*(unsigned char*) (rec + 0x10) = 0xff;
									}
								}
								if (v9 < (v13 + 1) * v12 && v15 < (v14 + 1) * v12 && v7[v4] < 0xff) {
									v11 += 2;
								}
								v15++;
							} while (v15 <= v17);
						}
						if (flag) {
							v17 = (v14 + 1) * v12;
							*(int*) (rec + 0xc) = v17;
							if (*(int*) (rec + 8) < v17) {
								v8 += v17 - *(int*) (rec + 8) + 1;
								rec += 20;
							}
						}
						v9++;
					} while (v9 <= v16);
				}
				*(int*) (rec + 4) = -1;

				if (*(void**) (v5 + 0x1c) != 0 && *(int*) (v5 + 0x14) != v8) {
					m_FreeTracked(*(void**) (v5 + 0x1c));
					*(void**) (v5 + 0x1c) = 0;
				}
				*(int*) (v5 + 0x14) = v8;
				if (*(void**) (v5 + 0x1c) == 0) {
					*(void**) (v5 + 0x1c) = m_alloc(v8 * 0x50, str_d3_fl_Water_points);
				}
				else {
					memset(*(void**) (v5 + 0x1c), 0, v8 * 0x50);
				}
				point = *(char**) (v5 + 0x1c);
				for (v9 = 0; v9 < *(int*) (v5 + 0x14); v9++, point += 0x50) {
					*(int*) (point + 0x48) = 0;
					point[0x4c] = 0;
					*(int*) (point + 0x44) = 0x7fffffff;
					*(int*) (point + 0x40) = 0x7fffffff;
				}
				if (*(void**) (v5 + 0x2c) != 0 && *(int*) (v5 + 0x24) != v11) {
					m_FreeTracked(*(void**) (v5 + 0x2c));
					*(void**) (v5 + 0x2c) = 0;
				}
				*(int*) (v5 + 0x24) = v11;
				if (*(void**) (v5 + 0x2c) == 0) {
					*(void**) (v5 + 0x2c) = m_alloc(v11 * 0x28, str_d3_fl_Water_polys);
				}
				else {
					memset(*(void**) (v5 + 0x2c), 0, v11 * 0x28);
				}
				poly = *(char**) (v5 + 0x2c);
				for (v9 = v13 * ((D3_FLOOR_GOLD*) e)->f_4.s32; v9 < (v13 + 1) * ((D3_FLOOR_GOLD*) e)->f_4.s32; v9++) {
					for (v15 = v14 * ((D3_FLOOR_GOLD*) e)->f_4.s32; v15 < (v14 + 1) * ((D3_FLOOR_GOLD*) e)->f_4.s32;
						 v15++) {
						v4 = (v9 & ((D3_FLOOR_GOLD*) e)->f_c) * ((D3_FLOOR_GOLD*) e)->f_0.s32 +
							 (v15 & ((D3_FLOOR_GOLD*) e)->f_c);
						if (v7[v4] < 255) {
							*(int*) (poly + 0x14) = 0;
							*(int*) (poly + 0x20) = 0;
							*(int*) (poly + 0x1c) = 0;
							poly[0x24] = 0;
							poly[0x25] = v7[v4];
							*(float*) (poly + 0x18) = 16.0f;
							*(int*) poly = d3_FindMappedVertex((char*) v5, v15, v9, poly[0x25]);
							*(int*) (poly + 4) = d3_FindMappedVertex((char*) v5, v15 + 1, v9 + 1, poly[0x25]);
							*(int*) (poly + 8) = d3_FindMappedVertex((char*) v5, v15, v9 + 1, poly[0x25]);
							*(void**) (poly + 0x10) = (void*) 0xfbb8a0;
							poly += 0x28;
							*(int*) (poly + 0x14) = 0;
							*(int*) (poly + 0x20) = 0;
							*(int*) (poly + 0x1c) = 0;
							poly[0x24] = 0;
							poly[0x25] = v7[v4];
							*(float*) (poly + 0x18) = 16.0f;
							*(int*) poly = d3_FindMappedVertex((char*) v5, v15, v9, poly[0x25]);
							*(int*) (poly + 4) = d3_FindMappedVertex((char*) v5, v15 + 1, v9, poly[0x25]);
							*(int*) (poly + 8) = d3_FindMappedVertex((char*) v5, v15 + 1, v9 + 1, poly[0x25]);
							*(void**) (poly + 0x10) = (void*) 0xfbb8c0;
							poly += 0x28;
						}
					}
				}
				rec = *(char**) (v5 + 0x34);
				v10 = ((D3_FLOOR_GOLD*) e)->f_4.s32 * ((D3_FLOOR_GOLD*) e)->f_4.s32 / 2 * 20;
				v0 = 20;
				while (*(int*) (rec + 4) != -1) {
					if (*(unsigned char*) (rec + 0x10) == 255) {
						sprintf(
							fmt,
							str_PrepareFloorWater_removed_region,
							*(int*) (rec + 4),
							*(int*) (rec + 8),
							*(int*) (rec + 0xc),
							*(int*) rec,
							((D3_FLOOR_GOLD*) e)->f_0.s32
						);
						memcpy(rec, rec + 20, v10 - v0);
						v10 -= 20;
					}
					else {
						rec += 20;
						v0 += 20;
					}
				}
			}
			v14++;
		} while (v14 < 8);
		v13++;
	} while (v13 < 8);
	m_FreeTracked(v7);
free_v3:
	m_FreeTracked(waterMask);
teardown:
	for (v13 = 0; v13 < 8; v13++) {
		for (v14 = 0; v14 < 8; v14++) {
			rec = e + 0x114 + (v14 + v13 * 8) * 0x64;
			if (rec[0x2c] == 0) {
				if (*(void**) rec != 0) {
					m_FreeTracked(*(void**) rec);
					*(void**) rec = 0;
				}
				if (*(void**) (rec - 0x18) != 0) {
					m_FreeTracked(*(void**) (rec - 0x18));
					*(void**) (rec - 0x18) = 0;
				}
				if (*(void**) (rec - 8) != 0) {
					m_FreeTracked(*(void**) (rec - 8));
					*(void**) (rec - 8) = 0;
				}
			}
		}
	}
	if (((D3_FLOOR_GOLD*) e)->f_1c6c.u8 == 255) {
		if (((D3_FLOOR_GOLD*) e)->f_19e0.vp != 0) {
			for (v9 = 0; v9 < ((D3_FLOOR_GOLD*) e)->f_1c6d; v9++) {
				d3_ReleaseSceneResourceRef(*(SCENE_RESOURCE**) (((D3_FLOOR_GOLD*) e)->f_19e0.p + v9 * 0x158));
			}
			m_FreeTracked(((D3_FLOOR_GOLD*) e)->f_19e0.vp);
			((D3_FLOOR_GOLD*) e)->f_19e0.vp = 0;
		}
		((D3_FLOOR_GOLD*) e)->f_1c6d = 0;
		if (((D3_FLOOR_GOLD*) e)->f_18.vp != 0) {
			m_FreeTracked(((D3_FLOOR_GOLD*) e)->f_18.vp);
			((D3_FLOOR_GOLD*) e)->f_18.vp = 0;
		}
	}
	((D3_FLOOR_GOLD*) e)->f_1c70.u8 |= 1;
}
#undef MAX
#endif
