#include "Develop/Units/d3/d3_anim.h"
#if defined(REBREW_GOLD)
#include <string.h>

/* ADDRESS: GOLD 0x00433f40 */
char* __cdecl d3_FindAnimByName(const char* name)
{
	char* node;

	node = *(char**) 0xfc26e0;
	while (node != (char*) 0xfe7440) {
		if (stricmp(name, node) == 0) {
			return node;
		}
		node = *(char**) (node + 0x160);
	}
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLDTL 0x00433ba0 */
/* ADDRESS: GOLDDE 0x0042d160 */
char* __cdecl d3_FindAnimByName(const char* name)
{
	char* p;

	for (p = g_1042320; p != g_1052a40; p = *(char**) (p + 0x160)) {
		if (strcmpi(name, p) == 0) {
			return p;
		}
	}
	return 0;
}
#endif

#if defined(REBREW_GOLD)
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"

/* Inferred name; C-only recovery of the native morph transition builder. */
/* ADDRESS: GOLD 0x00433f80 */
char* __cdecl d3_CreateMorphTransition(char* a0, char* a1, char* a2, char* a3, char* a4, char* a5, char* name, int a7)
{
	char* p;
	char* r;
	char* res;
	int i;
	int j;
	int k;
	char c;
	float dx;
	float dy;
	float dz;
	float minx;
	float miny;
	float minz;
	float maxx;
	float maxy;
	float maxz;
	float rx;
	float ry;
	float rz;
	float invx;
	float invy;
	float invz;
	int copy_len;
	char* copy_src;
	char* copy_dst;

	res = 0;
	if (a2 == 0 || a0 == 0 || (a5 == 0 && (a3 == 0 || a4 == 0)) || a7 <= 1) {
		goto out;
	}
	p = m_alloc(0x16c, (char*) 0x5f9378);
	((D3_ANIM*) p)->f_140 = *(int*) (a0 + 0x44);
	((D3_ANIM*) p)->f_148 = 2;
	r = name;
	do {
		c = *r;
		p[r - name] = c;
		r++;
	} while (c != 0);

	((D3_ANIM*) p)->f_15c.p = m_alloc(((D3_ANIM*) p)->f_148 * 0xc0, (char*) 0x5f9358);
	*((D3_ANIM*) p)->f_15c.ip = 0;
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 4) = a7 * 3;
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x20) = *(int*) (a2 + 0x20);
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x24) = *(int*) (a2 + 0x24);
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x28) = *(int*) (a2 + 0x28);
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x2c) = *(int*) (a2 + 0x2c);
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x30) = *(int*) (a2 + 0x30);
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x34) = *(int*) (a2 + 0x34);
	if (*(int*) (a2 + 0xbc) != 0) {
		int copy_len;
		char* copy_src;
		char* copy_dst;
		*(char**) (((D3_ANIM*) p)->f_15c.s32 + 0xbc) =
		    m_alloc(((D3_ANIM*) p)->f_140 * 0xc, (char*) 0x5f9338);
		copy_len = ((D3_ANIM*) p)->f_140 * 0xc;
		copy_src = *(char**) (a2 + 0xbc);
		copy_dst = *(char**) (((D3_ANIM*) p)->f_15c.s32 + 0xbc);
		memcpy(copy_dst, copy_src, copy_len);
		*(char**) (((D3_ANIM*) p)->f_15c.s32 + 0x17c) =
		    m_alloc(((D3_ANIM*) p)->f_140 * 0xc, (char*) 0x5f9318);
	}
	if (*(int*) (a2 + 0xb4) != 0) {
		*(char**) (((D3_ANIM*) p)->f_15c.s32 + 0xb4) =
		    m_alloc(((D3_ANIM*) p)->f_140 * 3, (char*) 0x5f92f8);
		copy_len = ((D3_ANIM*) p)->f_140 * 3;
		copy_src = *(char**) (a2 + 0xb4);
		copy_dst = *(char**) (((D3_ANIM*) p)->f_15c.s32 + 0xb4);
		memcpy(copy_dst, copy_src, copy_len);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 8) = *(int*) (a2 + 8);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xc) = *(int*) (a2 + 0xc);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x10) = *(int*) (a2 + 0x10);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x14) = *(int*) (a2 + 0x14);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x18) = *(int*) (a2 + 0x18);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x1c) = *(int*) (a2 + 0x1c);
		*(char**) (((D3_ANIM*) p)->f_15c.s32 + 0x174) =
		    m_alloc(((D3_ANIM*) p)->f_140 * 3, (char*) 0x5f92d8);
	}
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xc0) = a7;
	*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xc4) = a7 * 3;
	((D3_ANIM*) p)->f_144 = *(int*) (a1 + 0x144);
	for (i = 0; i < ((D3_ANIM*) p)->f_144; i++) {
		for (k = 0; ; k++) {
			c = a1[0x40 + i * 0x40 + k];
			p[0x40 + i * 0x40 + k] = c;
			if (c == 0) {
				break;
			}
		}
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x54 + i * 0x18) = *(int*) (a2 + 0x54 + i * 0x18);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x58 + i * 0x18) = *(int*) (a2 + 0x58 + i * 0x18);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x5c + i * 0x18) = *(int*) (a2 + 0x5c + i * 0x18);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x60 + i * 0x18) = *(int*) (a2 + 0x60 + i * 0x18);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x64 + i * 0x18) = *(int*) (a2 + 0x64 + i * 0x18);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x68 + i * 0x18) = *(int*) (a2 + 0x68 + i * 0x18);
	}
	if (a5 != 0) {
		for (i = 0; i < ((D3_ANIM*) p)->f_144; i++) {
			for (j = 0; j < 4; j++) {
				if (strcmp(p + 0x40 + i * 0x40, a5 + 0x74 + j * 0x58) == 0) {
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x114 + i * 0x18) =
					    *(int*) (a5 + 0xb4 + j * 0x58);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x118 + i * 0x18) =
					    *(int*) (a5 + 0xb8 + j * 0x58);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x11c + i * 0x18) =
					    *(int*) (a5 + 0xbc + j * 0x58);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x120 + i * 0x18) =
					    *(int*) (a5 + 0xc0 + j * 0x58);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x124 + i * 0x18) =
					    *(int*) (a5 + 0xc4 + j * 0x58);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x128 + i * 0x18) =
					    *(int*) (a5 + 0xc8 + j * 0x58);
				}
			}
		}
		*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xe0) =
		    *(float*) (a5 + 0x50) - *(float*) (a0 + 0x50);
		*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xe4) =
		    *(float*) (a5 + 0x54) - *(float*) (a0 + 0x54);
		*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xe8) =
		    *(float*) (a5 + 0x58) - *(float*) (a0 + 0x58);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xe4) = 0;
		*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xec) =
		    *(float*) (a5 + 0x5c) - *(float*) (a0 + 0x5c);
		*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xf0) =
		    *(float*) (a5 + 0x60) - *(float*) (a0 + 0x60);
		*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xf4) =
		    *(float*) (a5 + 0x64) - *(float*) (a0 + 0x64);
		if (*(int*) (a2 + 0xbc) != 0) {
			for (i = 0; i < ((D3_ANIM*) p)->f_140; i++) {
				*(float*) (*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x17c) + i * 0xc) =
				    *(float*) (*(int*) (a5 + 0x27c) + i * 0xc) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc);
				*(float*) (*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x17c) + i * 0xc + 4) =
				    *(float*) (*(int*) (a5 + 0x27c) + i * 0xc + 4) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc + 4);
				*(float*) (*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x17c) + i * 0xc + 8) =
				    *(float*) (*(int*) (a5 + 0x27c) + i * 0xc + 8) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc + 8);
			}
		}
		if (*(int*) (a2 + 0xb4) != 0) {
			r = m_alloc(((D3_ANIM*) p)->f_140 << 4, (char*) 0x5f92b4);
			minx = 1e10f;
			miny = 1e10f;
			minz = 1e10f;
			maxx = -1e10f;
			maxy = -1e10f;
			maxz = -1e10f;
			for (i = 0; i < ((D3_ANIM*) p)->f_140; i++) {
				dx = *(float*) (*(int*) (a5 + 0x27c) + i * 0xc) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc);
				dy = *(float*) (*(int*) (a5 + 0x27c) + i * 0xc + 4) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc + 4);
				dz = *(float*) (*(int*) (a5 + 0x27c) + i * 0xc + 8) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc + 8);
				*(float*) (r + i * 0x10) = dx;
				*(float*) (r + i * 0x10 + 4) = dy;
				*(float*) (r + i * 0x10 + 8) = dz;
				if (!(dx > minx)) {
					minx = dx;
				}
				if (!(dy > miny)) {
					miny = dy;
				}
				if (!(minz < dz)) {
					minz = dz;
				}
				if (!(dx < maxx)) {
					maxx = dx;
				}
				if (!(dy < maxy)) {
					maxy = dy;
				}
				if (!(maxz > dz)) {
					maxz = dz;
				}
			}
			*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xc8) = minx;
			*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xcc) = miny;
			*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xd0) = minz;
			rx = maxx - minx;
			ry = maxy - miny;
			rz = maxz - minz;
			*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xd4) = rx * 0.003921568859368563f;
			*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xd8) = ry * 0.003921568859368563f;
			*(float*) (((D3_ANIM*) p)->f_15c.s32 + 0xdc) = rz * 0.003921568859368563f;
			invx = 1.0f / rx;
			invy = 1.0f / ry;
			invz = 1.0f / rz;
			for (i = 0; i < ((D3_ANIM*) p)->f_140; i++) {
				*(unsigned char*) (*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x174) + i * 3) =
				    ((*(float*) (r + i * 0x10) - minx) *
					255.0f * invx);
				*(unsigned char*) (*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x174) + i * 3 + 1) =
				    ((*(float*) (r + i * 0x10 + 4) - miny) *
					255.0f * invy);
				*(unsigned char*) (*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x174) + i * 3 + 2) =
				    ((*(float*) (r + i * 0x10 + 8) - minz) *
					255.0f * invz);
			}
			m_FreeTracked(r);
		}
	}
	else {
		for (i = 0; i < ((D3_ANIM*) p)->f_144; i++) {
			for (j = 0; j < 4; j++) {
				if (strcmp(p + 0x40 + i * 0x40, a3 + 0x40 + j * 0x40) == 0) {
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x114 + i * 0x18) =
					    *(int*) (a4 + 0x54 + j * 0x18);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x118 + i * 0x18) =
					    *(int*) (a4 + 0x58 + j * 0x18);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x11c + i * 0x18) =
					    *(int*) (a4 + 0x5c + j * 0x18);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x120 + i * 0x18) =
					    *(int*) (a4 + 0x60 + j * 0x18);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x124 + i * 0x18) =
					    *(int*) (a4 + 0x64 + j * 0x18);
					*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0x128 + i * 0x18) =
					    *(int*) (a4 + 0x68 + j * 0x18);
				}
			}
		}
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xe0) = *(int*) (a4 + 0x20);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xe4) = *(int*) (a4 + 0x24);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xe8) = *(int*) (a4 + 0x28);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xec) = *(int*) (a4 + 0x2c);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xf0) = *(int*) (a4 + 0x30);
		*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xf4) = *(int*) (a4 + 0x34);
		if (*(int*) (a2 + 0xbc) != 0) {
			copy_len = ((D3_ANIM*) p)->f_140 * 0xc;
			copy_src = *(char**) (a4 + 0xbc);
			copy_dst = *(char**) (((D3_ANIM*) p)->f_15c.s32 + 0x17c);
			memcpy(copy_dst, copy_src, copy_len);
		}
		if (*(int*) (a2 + 0xb4) != 0) {
			copy_len = ((D3_ANIM*) p)->f_140 * 3;
			copy_src = *(char**) (a4 + 0xb4);
			copy_dst = *(char**) (((D3_ANIM*) p)->f_15c.s32 + 0x174);
			memcpy(copy_dst, copy_src, copy_len);
			*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xc8) = *(int*) (a4 + 8);
			*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xcc) = *(int*) (a4 + 0xc);
			*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xd0) = *(int*) (a4 + 0x10);
			*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xd4) = *(int*) (a4 + 0x14);
			*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xd8) = *(int*) (a4 + 0x18);
			*(int*) (((D3_ANIM*) p)->f_15c.s32 + 0xdc) = *(int*) (a4 + 0x1c);
		}
	}
	((D3_ANIM*) p)->f_164 = (*(char**)0xfe75a4);
	(*(char**)0xfe75a4) = p;
	((D3_ANIM*) p)->f_160 = ((char*)0xfe7440);
	*(char**) (((D3_ANIM*) p)->f_164 + 0x160) = p;
	res = p;
out:
	return res;
}

#endif
