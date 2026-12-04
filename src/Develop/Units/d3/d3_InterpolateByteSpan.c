
extern int gm_GameTicks;
/* ADDRESS: GOLDTL 0x0043c0d0 */
/* ADDRESS: GOLDDE 0x00434d90 */
void __cdecl d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1)
{
	float step;
	float v;
	int i;

	step = (float) (c1 - c0) / (x1 - x0);
	v = c0;
	for (i = x0; i <= x1; i++) {
		buf[i] = (unsigned char) (v + 0.5f);
		v += step;
	}
}

#if defined(REBREW_GOLD)
#include <stdio.h>
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/client_scene_resources.h"

char* __cdecl d3_FindTextureByName(const char* name);
void __cdecl d3_AddRefTexture(void* texture, char all);
int __cdecl d3_FindMappedVertex(char* mesh, int x, int y, unsigned char tag);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Attested name; Gold's tiles own raw geometry rather than TL's COM buffers. */
/* ADDRESS: GOLD 0x00440360 */
void __cdecl PrepareFloorWater(char* e)
{
	char flag;
	int v17, v16, v15, v14, v13, v12, v11, v10, v9, v8, v6, v5, v4, v2, v0;
	unsigned char *v7, *waterMask;
	char buf[64], fmt[256];
	char *rec, *pool, *entry, *point, *poly;
	SCENE_RESOURCE* texture;
	v4 = *(unsigned char*) (e + 0x1c6d);
	*(unsigned char*) (e + 0x1c6d) = 0;
	if (*(unsigned char*) (e + 0x1c6c) == 0xff) {
		for (v14 = 0; v14 < 8; v14++) {
			strcpy(buf, e + 0x1a64 + v14 * 0x40);
			_strupr(buf);
			if (strstr(buf, (char*) 0x5fba9c) != 0) {
				*(unsigned char*) (e + 0x1c6c) = (unsigned char) v14;
				break;
			}
		}
	}
	for (v13 = 0; v13 < 8; v13++) {
		for (v14 = 0; v14 < 8; v14++) {
			*(unsigned char*) (e + 0x140 + (v13 * 8 + v14) * 0x64) = 0;
		}
	}
	if (*(unsigned char*) (e + 0x1c6c) >= 0xff) {
		goto teardown;
	}

	waterMask = (unsigned char*) m_alloc(*(int*) e * *(int*) e, (char*) 0x5fba84);
	v9 = 0;
	flag = 0;
	if (*(int*) e - 4 > 0) {
		do {
			v11 = 0;
			if (*(int*) e - 4 > 0) {
				do {
					v17 = *(int*) e * v9 + v11;
					if (*(unsigned char*) (*(int*) (e + 0x14) + v17)
					    == *(unsigned char*) (e + 0x1c6c)) {
						flag = 1;
						v15 = v9 / *(int*) (e + 4);
						v15 = (int) (e + ((v11 / *(int*) (e + 4)) + v15 * 8) * 0x64);
						*(unsigned char*) (v15 + 0x140) = 1;
						if (v9 % *(int*) (e + 4) == 0 && v9 > 0) {
							*(unsigned char*) (v15 - 0x1e0) = 1;
						}
						if (v11 % *(int*) (e + 4) == 0 && v11 > 0) {
							*(unsigned char*) (v15 + 0xdc) = 1;
						}
						if (v11 % *(int*) (e + 4) == 0 && v11 > 0
						    && v9 % *(int*) (e + 4) == 0 && v9 > 0) {
							*(unsigned char*) (v15 - 0x244) = 1;
						}
						waterMask[v17] = 0xff;
						v8 = v11 + 1;
						v17 = v11 - 1;
						waterMask[*(int*) e * v9 + (v17 & *(int*) (e + 0xc))] = 0xff;
						waterMask[*(int*) e * v9 + (v8 & *(int*) (e + 0xc))] = 0xff;
						waterMask[((v9 - 1) & *(int*) (e + 0xc)) * *(int*) e
						    + (v17 & *(int*) (e + 0xc))] = 0xff;
						waterMask[((v9 - 1) & *(int*) (e + 0xc)) * *(int*) e + v11] = 0xff;
						waterMask[((v9 - 1) & *(int*) (e + 0xc)) * *(int*) e
						    + (v8 & *(int*) (e + 0xc))] = 0xff;
						waterMask[((v9 + 1) & *(int*) (e + 0xc)) * *(int*) e
						    + (v17 & *(int*) (e + 0xc))] = 0xff;
						waterMask[((v9 + 1) & *(int*) (e + 0xc)) * *(int*) e + v11] = 0xff;
						waterMask[((v9 + 1) & *(int*) (e + 0xc)) * *(int*) e
						    + (v8 & *(int*) (e + 0xc))] = 0xff;
					}
					v11++;
				} while (v11 < *(int*) e - 4);
			}
			v9++;
		} while (v9 < *(int*) e - 4);
	}

	if (!flag) {
		*(unsigned char*) (e + 0x1c6c) = 0xff;
		goto free_v3;
	}
	if (*(int*) (e + 0x18) != 0) {
		for (v15 = 0; v15 < *(int*) e * *(int*) e; v15++) {
			*(unsigned char*) (*(int*) (e + 0x18) + v15) &= waterMask[v15];
			if (waterMask[v15] == 0xff
			    && *(unsigned char*) (*(int*) (e + 0x18) + v15) == 0) {
				*(unsigned char*) (*(int*) (e + 0x18) + v15) = 0xff;
			}
		}
	} else {
		*(int*) (e + 0x18) = (int) m_alloc(*(int*) e * *(int*) e, (char*) 0x5fba70);
		memcpy((void*) *(int*) (e + 0x18), waterMask, *(int*) e * *(int*) e);
	}

	v13 = 0;
	if (*(int*) e > 0) {
		do {
			flag = 0;
			v14 = 0;
			if (*(int*) e > 0) {
				do {
					v17 = *(int*) e * v13 + v14;
					v16 = *(unsigned char*) (*(int*) (e + 0x18) + v17);
					if (v16 == 0xff && !flag) {
						flag = 1;
						v15 = v14;
						if (v14 > 0
						    && *(unsigned char*) (*(int*) (e + 0x18) + v17 - 1) > 0) {
							v10 = MAX(1,
							    *(unsigned char*) (*(int*) (e + 0x18) + v17 - 1));
						} else {
							v10 = MAX(1,
							    *(unsigned char*) (*(int*) (e + 0x10) + v17) - 2);
						}
					} else if (v16 == 0xff) {
					} else if (flag) {
						flag = 0;
						if (v16 > 0) {
							v12 = MAX(1, v16);
						} else {
							v12 = MAX(1,
							    *(unsigned char*) (*(int*) (e + 0x10) + v17 - 1) - 2);
						}
						d3_InterpolateByteSpan(*(unsigned char**) (e + 0x18) + *(int*) e * v13,
						    v15, v14 - 1, (unsigned char) v10, (unsigned char) v12);
					}
					v14++;
				} while (v14 < *(int*) e);
			}
			if (flag) {
				v12 = MAX(1, *(unsigned char*) (*(int*) (e + 0x10)
					+ (v13 + 1) * *(int*) e - 1) - 2);
				d3_InterpolateByteSpan(*(unsigned char**) (e + 0x18) + *(int*) e * v13,
				    v15, *(int*) e - 1, (unsigned char) v10, (unsigned char) v12);
			}
			v13++;
		} while (v13 < *(int*) e);
	}

	v13 = 0;
	if (*(int*) e > 0) {
		do {
			v14 = 0;
			if (*(int*) e > 0) {
				do {
					v8 = (v14 + 1) & *(int*) (e + 0xc);
					v6 = *(int*) e * v13;
					v12 = (v13 + 1) & *(int*) (e + 0xc);
					v16 = (*(unsigned char*) (*(int*) (e + 0x14) + v6 + v14)
					    == *(unsigned char*) (e + 0x1c6c));
					v16 = (v16 << 1)
					    | (*(unsigned char*) (*(int*) (e + 0x14) + v12 * *(int*) e + v14)
						== *(unsigned char*) (e + 0x1c6c));
					v16 = (v16 << 1)
					    | (*(unsigned char*) (*(int*) (e + 0x14) + v6 + v8)
						== *(unsigned char*) (e + 0x1c6c));
					v16 = (v16 << 1)
					    | (*(unsigned char*) (*(int*) (e + 0x14) + v12 * *(int*) e + v8)
						== *(unsigned char*) (e + 0x1c6c));
					switch (v16) {
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						*(unsigned char*) (*(int*) (e + 0x24) + v6 + v14) |= 0x80;
						break;
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						*(unsigned char*) (*(int*) (e + 0x24) + v6 + v14) &= 0x7f;
						break;
					}
					v14++;
				} while (v14 < *(int*) e);
			}
			v13++;
		} while (v13 < *(int*) e);
	}

	v7 = (unsigned char*) m_alloc(*(int*) e * *(int*) e, (char*) 0x5fba54);
	memset(v7, 0xff, *(int*) e * *(int*) e);
	for (v13 = 0; v13 < *(int*) e - 1; v13++) {
		for (v14 = 0; v14 < *(int*) e - 1; v14++) {
			v17 = *(int*) e * v13 + v14;
			if (v7[v17] == 255
			    && *(unsigned char*) (*(int*) (e + 0x18) + v17) > 0
			    && *(unsigned char*) (*(int*) (e + 0x18) + v17 + *(int*) e) > 0
			    && *(unsigned char*) (*(int*) (e + 0x18) + v17 + 1) > 0
			    && *(unsigned char*) (*(int*) (e + 0x18) + v17 + *(int*) e + 1) > 0) {
				v7[v17] = 254;
			}
		}
	}
	for (v13 = 0; v13 < *(int*) e - 1; v13++) {
		for (v14 = 0; v14 < *(int*) e - 1; v14++) {
			if (v7[*(int*) e * v13 + v14] == 254) {
				d3_FillWaterRegion(v7, *(int*) e, v14, v13,
				    254, (*(unsigned char*) (e + 0x1c6d))++);
			}
		}
	}

	if (*(unsigned char*) (e + 0x1c6d) != v4) {
		pool = (char*) m_alloc(*(unsigned char*) (e + 0x1c6d) * 0x158,
		    (char*) 0x5fba3c);
		if (v4 > *(unsigned char*) (e + 0x1c6d)) {
			memcpy(pool, *(void**) (e + 0x19e0),
			    *(unsigned char*) (e + 0x1c6d) * 0x158);
		} else {
			if (v4 > 0) {
				memcpy(pool, *(void**) (e + 0x19e0), v4 * 0x158);
			}
			texture = (SCENE_RESOURCE*) d3_FindTextureByName((char*) 0x5fba24);
			if (texture == 0) {
				texture = d3_LoadTexture((char*) 0x5fba24, 0xac, 0, 0);
				if (texture != 0) d3_LoadTextureSurface(texture, 0);
			}
			for (v9 = v4; v9 < *(unsigned char*) (e + 0x1c6d); v9++) {
				entry = pool + v9 * 0x158;
				*(SCENE_RESOURCE**) entry = texture;
				*(SCENE_RESOURCE**) (entry + 4) = texture;
				if (texture != 0) {
					*(int*) (entry + 8) = *(int*) ((char*) texture + 0x6c);
					if (v9 < *(unsigned char*) (e + 0x1c6d) - 1)
						d3_AddRefTexture(texture, 1);
				} else *(int*) (entry + 8) = 0;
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
		if (*(void**) (e + 0x19e0) != 0) {
			m_FreeTracked(*(void**) (e + 0x19e0));
			*(void**) (e + 0x19e0) = 0;
		}
		*(char**) (e + 0x19e0) = pool;
	}
	v13 = 0;
	do {
		v14 = 0;
		do {
			v15 = v14 + v13 * 8;
			v5 = (int) (e + 0xe0 + v15 * 0x64);
			if (*(unsigned char*) (v5 + 0x60) != 0) {
				v6 = (int) (v5 + 0x34);
				if (*(int*) v6 == 0) {
					*(int*) v6 = (int) m_alloc(
					    *(int*) (e + 4) * *(int*) (e + 4) / 2 * 20, (char*) 0x5fba10);
				}
				v8 = 0;
				v11 = 0;
				v12 = *(int*) (e + 4);
				v16 = (v13 == 7) ? *(int*) e - 4 : (v13 + 1) * v12;
				v9 = v12 * v13;
				rec = (char*) *(int*) v6;
				if (v9 <= v16) {
					do {
						flag = 0;
						v17 = (v14 == 7) ? *(int*) e - 4 : (v14 + 1) * v12;
						v0 = v12 * v14;
						v15 = v0;
						if (v0 <= v17) {
							do {
								v4 = *(int*) e * (v9 & *(int*) (e + 0xc))
								    + (v15 & *(int*) (e + 0xc));
								v2 = *(unsigned char*) (*(int*) (e + 0x18) + v4);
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
									if ((v9 < (v13 + 1) * v12 && v15 < (v14 + 1) * v12
										&& v7[v4] < 0xff)
									    || (v9 > v13 * v12
										&& v7[v4 - *(int*) e] < 0xff)
									    || (v15 > v14 * v12 && v7[v4 - 1] < 0xff)) {
										flag = 1;
										*(int*) (rec + 0) = v8;
										*(int*) (rec + 4) = v9;
										*(int*) (rec + 8) = v15;
										*(unsigned char*) (rec + 0x10) = 0xff;
									}
								}
								if (v9 < (v13 + 1) * v12 && v15 < (v14 + 1) * v12
								    && v7[v4] < 0xff) {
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
				if (*(void**) (v5 + 0x1c) == 0)
					*(void**) (v5 + 0x1c) = m_alloc(v8 * 0x50, (char*) 0x5fb9fc);
				else memset(*(void**) (v5 + 0x1c), 0, v8 * 0x50);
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
				if (*(void**) (v5 + 0x2c) == 0)
					*(void**) (v5 + 0x2c) = m_alloc(v11 * 0x28, (char*) 0x5fb9e8);
				else memset(*(void**) (v5 + 0x2c), 0, v11 * 0x28);
				poly = *(char**) (v5 + 0x2c);
				for (v9 = v13 * *(int*) (e + 4); v9 < (v13 + 1) * *(int*) (e + 4); v9++) {
					for (v15 = v14 * *(int*) (e + 4); v15 < (v14 + 1) * *(int*) (e + 4); v15++) {
						v4 = (v9 & *(int*) (e + 0xc)) * *(int*) e + (v15 & *(int*) (e + 0xc));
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
				v10 = *(int*) (e + 4) * *(int*) (e + 4) / 2 * 20;
				v0 = 20;
				while (*(int*) (rec + 4) != -1) {
					if (*(unsigned char*) (rec + 0x10) == 255) {
						sprintf(fmt, (char*) 0x5fb9a0, *(int*) (rec + 4),
						    *(int*) (rec + 8), *(int*) (rec + 0xc), *(int*) rec, *(int*) e);
						memcpy(rec, rec + 20, v10 - v0);
						v10 -= 20;
					} else {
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
	if (*(unsigned char*) (e + 0x1c6c) == 255) {
		if (*(void**) (e + 0x19e0) != 0) {
			for (v9 = 0; v9 < *(unsigned char*) (e + 0x1c6d); v9++)
				d3_ReleaseSceneResourceRef(*(SCENE_RESOURCE**) (*(char**) (e + 0x19e0) + v9 * 0x158));
			m_FreeTracked(*(void**) (e + 0x19e0));
			*(void**) (e + 0x19e0) = 0;
		}
		*(unsigned char*) (e + 0x1c6d) = 0;
		if (*(void**) (e + 0x18) != 0) {
			m_FreeTracked(*(void**) (e + 0x18));
			*(void**) (e + 0x18) = 0;
		}
	}
	*(unsigned char*) (e + 0x1c70) |= 1;
}
#undef MAX
#endif
