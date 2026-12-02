#include <string.h>

#pragma intrinsic(memcpy, strcpy, strcmp)

char* __cdecl m_alloc(unsigned int size, char* file);
void __cdecl m_FreeTracked(void* p);
int __cdecl _ftol(void);

extern char* g_1052ba4;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* The reference frame keeps EBP; /O2 /Gd omits the frame pointer, so restore
 * it here instead of overriding the locked CFLAGS. */
#pragma optimize("y", off)
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x42d1a0: addresses read from its body (D18) */
#define ADDR_67A1D4 0x624e38
#define ADDR_67A1B4 0x624e18
#define ADDR_67A194 0x624df8
#define ADDR_67A174 0x624dd8
#define ADDR_67A154 0x624db8
#define ADDR_67A134 0x624d98
#else
#define ADDR_67A1D4 0x67a1d4
#define ADDR_67A1B4 0x67a1b4
#define ADDR_67A194 0x67a194
#define ADDR_67A174 0x67a174
#define ADDR_67A154 0x67a154
#define ADDR_67A134 0x67a134
#endif
/* ADDRESS: GOLDTL 0x00433be0 */
/* ADDRESS: GOLDDE 0x0042d1a0 */
char* __cdecl d3_CreateMorphAnimation(char* a0, char* a1, char* a2, char* a3, char* a4, char* a5, char* name, int a7)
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
	p = m_alloc(0x16c, (char*) ADDR_67A1D4);
	*(int*) (p + 0x140) = *(int*) (a0 + 0x44);
	*(int*) (p + 0x148) = 2;
	r = name;
	do {
		c = *r;
		p[r - name] = c;
		r++;
	} while (c != 0);

	*(char**) (p + 0x15c) = m_alloc(*(int*) (p + 0x148) * 0xc0, (char*) ADDR_67A1B4);
	**(int**) (p + 0x15c) = 0;
	*(int*) (*(int*) (p + 0x15c) + 4) = a7 * 3;
	*(int*) (*(int*) (p + 0x15c) + 0x20) = *(int*) (a2 + 0x20);
	*(int*) (*(int*) (p + 0x15c) + 0x24) = *(int*) (a2 + 0x24);
	*(int*) (*(int*) (p + 0x15c) + 0x28) = *(int*) (a2 + 0x28);
	*(int*) (*(int*) (p + 0x15c) + 0x2c) = *(int*) (a2 + 0x2c);
	*(int*) (*(int*) (p + 0x15c) + 0x30) = *(int*) (a2 + 0x30);
	*(int*) (*(int*) (p + 0x15c) + 0x34) = *(int*) (a2 + 0x34);
	if (*(int*) (a2 + 0xbc) != 0) {
		int copy_len;
		char* copy_src;
		char* copy_dst;
		*(char**) (*(int*) (p + 0x15c) + 0xbc) =
		    m_alloc(*(int*) (p + 0x140) * 0xc, (char*) ADDR_67A194);
		copy_len = *(int*) (p + 0x140) * 0xc;
		copy_src = *(char**) (a2 + 0xbc);
		copy_dst = *(char**) (*(int*) (p + 0x15c) + 0xbc);
		__asm {
			mov edi, copy_dst
			mov esi, copy_src
			mov ebx, copy_len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short copy_done_1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		copy_done_1:
			add ecx, ebx
			rep movsb
		}
		*(char**) (*(int*) (p + 0x15c) + 0x17c) =
		    m_alloc(*(int*) (p + 0x140) * 0xc, (char*) ADDR_67A174);
	}
	if (*(int*) (a2 + 0xb4) != 0) {
		*(char**) (*(int*) (p + 0x15c) + 0xb4) =
		    m_alloc(*(int*) (p + 0x140) * 3, (char*) ADDR_67A154);
		copy_len = *(int*) (p + 0x140) * 3;
		copy_src = *(char**) (a2 + 0xb4);
		copy_dst = *(char**) (*(int*) (p + 0x15c) + 0xb4);
		__asm {
			mov edi, copy_dst
			mov esi, copy_src
			mov ebx, copy_len
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short copy_done_2
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		copy_done_2:
			add ecx, ebx
			rep movsb
		}
		*(int*) (*(int*) (p + 0x15c) + 8) = *(int*) (a2 + 8);
		*(int*) (*(int*) (p + 0x15c) + 0xc) = *(int*) (a2 + 0xc);
		*(int*) (*(int*) (p + 0x15c) + 0x10) = *(int*) (a2 + 0x10);
		*(int*) (*(int*) (p + 0x15c) + 0x14) = *(int*) (a2 + 0x14);
		*(int*) (*(int*) (p + 0x15c) + 0x18) = *(int*) (a2 + 0x18);
		*(int*) (*(int*) (p + 0x15c) + 0x1c) = *(int*) (a2 + 0x1c);
		*(char**) (*(int*) (p + 0x15c) + 0x174) =
		    m_alloc(*(int*) (p + 0x140) * 3, (char*) ADDR_67A134);
	}
	*(int*) (*(int*) (p + 0x15c) + 0xc0) = a7;
	*(int*) (*(int*) (p + 0x15c) + 0xc4) = a7 * 3;
	*(int*) (p + 0x144) = *(int*) (a1 + 0x144);
	for (i = 0; i < *(int*) (p + 0x144); i++) {
		for (k = 0; ; k++) {
			c = a1[0x40 + i * 0x40 + k];
			p[0x40 + i * 0x40 + k] = c;
			if (c == 0) {
				break;
			}
		}
		*(int*) (*(int*) (p + 0x15c) + 0x54 + i * 0x18) = *(int*) (a2 + 0x54 + i * 0x18);
		*(int*) (*(int*) (p + 0x15c) + 0x58 + i * 0x18) = *(int*) (a2 + 0x58 + i * 0x18);
		*(int*) (*(int*) (p + 0x15c) + 0x5c + i * 0x18) = *(int*) (a2 + 0x5c + i * 0x18);
		*(int*) (*(int*) (p + 0x15c) + 0x60 + i * 0x18) = *(int*) (a2 + 0x60 + i * 0x18);
		*(int*) (*(int*) (p + 0x15c) + 0x64 + i * 0x18) = *(int*) (a2 + 0x64 + i * 0x18);
		*(int*) (*(int*) (p + 0x15c) + 0x68 + i * 0x18) = *(int*) (a2 + 0x68 + i * 0x18);
	}
	if (a5 != 0) {
		for (i = 0; i < *(int*) (p + 0x144); i++) {
			for (j = 0; j < 4; j++) {
				if (strcmp(p + 0x40 + i * 0x40, a5 + 0x74 + j * 0x58) == 0) {
					*(int*) (*(int*) (p + 0x15c) + 0x114 + i * 0x18) =
					    *(int*) (a5 + 0xb4 + j * 0x58);
					*(int*) (*(int*) (p + 0x15c) + 0x118 + i * 0x18) =
					    *(int*) (a5 + 0xb8 + j * 0x58);
					*(int*) (*(int*) (p + 0x15c) + 0x11c + i * 0x18) =
					    *(int*) (a5 + 0xbc + j * 0x58);
					*(int*) (*(int*) (p + 0x15c) + 0x120 + i * 0x18) =
					    *(int*) (a5 + 0xc0 + j * 0x58);
					*(int*) (*(int*) (p + 0x15c) + 0x124 + i * 0x18) =
					    *(int*) (a5 + 0xc4 + j * 0x58);
					*(int*) (*(int*) (p + 0x15c) + 0x128 + i * 0x18) =
					    *(int*) (a5 + 0xc8 + j * 0x58);
				}
			}
		}
		*(float*) (*(int*) (p + 0x15c) + 0xe0) =
		    *(float*) (a5 + 0x50) - *(float*) (a0 + 0x50);
		*(float*) (*(int*) (p + 0x15c) + 0xe4) =
		    *(float*) (a5 + 0x54) - *(float*) (a0 + 0x54);
		*(float*) (*(int*) (p + 0x15c) + 0xe8) =
		    *(float*) (a5 + 0x58) - *(float*) (a0 + 0x58);
		*(int*) (*(int*) (p + 0x15c) + 0xe4) = 0;
		*(float*) (*(int*) (p + 0x15c) + 0xec) =
		    *(float*) (a5 + 0x5c) - *(float*) (a0 + 0x5c);
		*(float*) (*(int*) (p + 0x15c) + 0xf0) =
		    *(float*) (a5 + 0x60) - *(float*) (a0 + 0x60);
		*(float*) (*(int*) (p + 0x15c) + 0xf4) =
		    *(float*) (a5 + 0x64) - *(float*) (a0 + 0x64);
		if (*(int*) (a2 + 0xbc) != 0) {
			for (i = 0; i < *(int*) (p + 0x140); i++) {
				*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc) =
				    *(float*) (*(int*) (a5 + 0x27c) + i * 0xc) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc);
				*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc + 4) =
				    *(float*) (*(int*) (a5 + 0x27c) + i * 0xc + 4) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc + 4);
				*(float*) (*(int*) (*(int*) (p + 0x15c) + 0x17c) + i * 0xc + 8) =
				    *(float*) (*(int*) (a5 + 0x27c) + i * 0xc + 8) -
				    *(float*) (*(int*) (a0 + 0x27c) + i * 0xc + 8);
			}
		}
		if (*(int*) (a2 + 0xb4) != 0) {
			r = m_alloc(*(int*) (p + 0x140) << 4, (char*) 0x67a110);
			minx = 1e10f;
			miny = 1e10f;
			minz = 1e10f;
			maxx = -1e10f;
			maxy = -1e10f;
			maxz = -1e10f;
			for (i = 0; i < *(int*) (p + 0x140); i++) {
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
			*(float*) (*(int*) (p + 0x15c) + 0xc8) = minx;
			*(float*) (*(int*) (p + 0x15c) + 0xcc) = miny;
			*(float*) (*(int*) (p + 0x15c) + 0xd0) = minz;
			rx = maxx - minx;
			ry = maxy - miny;
			rz = maxz - minz;
			*(float*) (*(int*) (p + 0x15c) + 0xd4) = rx * 0.003921568859368563f;
			*(float*) (*(int*) (p + 0x15c) + 0xd8) = ry * 0.003921568859368563f;
			*(float*) (*(int*) (p + 0x15c) + 0xdc) = rz * 0.003921568859368563f;
			invx = 1.0f / rx;
			invy = 1.0f / ry;
			invz = 1.0f / rz;
			for (i = 0; i < *(int*) (p + 0x140); i++) {
				*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3) =
				    (unsigned char) ((*(float*) (r + i * 0x10) - minx) *
					255.0f * invx);
				*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3 + 1) =
				    (unsigned char) ((*(float*) (r + i * 0x10 + 4) - miny) *
					255.0f * invy);
				*(unsigned char*) (*(int*) (*(int*) (p + 0x15c) + 0x174) + i * 3 + 2) =
				    (unsigned char) ((*(float*) (r + i * 0x10 + 8) - minz) *
					255.0f * invz);
			}
			m_FreeTracked(r);
		}
	}
	else {
		for (i = 0; i < *(int*) (p + 0x144); i++) {
			for (j = 0; j < 4; j++) {
				if (strcmp(p + 0x40 + i * 0x40, a3 + 0x40 + j * 0x40) == 0) {
					*(int*) (*(int*) (p + 0x15c) + 0x114 + i * 0x18) =
					    *(int*) (a4 + 0x54 + j * 0x18);
					*(int*) (*(int*) (p + 0x15c) + 0x118 + i * 0x18) =
					    *(int*) (a4 + 0x58 + j * 0x18);
					*(int*) (*(int*) (p + 0x15c) + 0x11c + i * 0x18) =
					    *(int*) (a4 + 0x5c + j * 0x18);
					*(int*) (*(int*) (p + 0x15c) + 0x120 + i * 0x18) =
					    *(int*) (a4 + 0x60 + j * 0x18);
					*(int*) (*(int*) (p + 0x15c) + 0x124 + i * 0x18) =
					    *(int*) (a4 + 0x64 + j * 0x18);
					*(int*) (*(int*) (p + 0x15c) + 0x128 + i * 0x18) =
					    *(int*) (a4 + 0x68 + j * 0x18);
				}
			}
		}
		*(int*) (*(int*) (p + 0x15c) + 0xe0) = *(int*) (a4 + 0x20);
		*(int*) (*(int*) (p + 0x15c) + 0xe4) = *(int*) (a4 + 0x24);
		*(int*) (*(int*) (p + 0x15c) + 0xe8) = *(int*) (a4 + 0x28);
		*(int*) (*(int*) (p + 0x15c) + 0xec) = *(int*) (a4 + 0x2c);
		*(int*) (*(int*) (p + 0x15c) + 0xf0) = *(int*) (a4 + 0x30);
		*(int*) (*(int*) (p + 0x15c) + 0xf4) = *(int*) (a4 + 0x34);
		if (*(int*) (a2 + 0xbc) != 0) {
			copy_len = *(int*) (p + 0x140) * 0xc;
			copy_src = *(char**) (a4 + 0xbc);
			copy_dst = *(char**) (*(int*) (p + 0x15c) + 0x17c);
			__asm {
				mov edi, copy_dst
				mov esi, copy_src
				mov ebx, copy_len
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short copy_done_3
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			copy_done_3:
				add ecx, ebx
				rep movsb
			}
		}
		if (*(int*) (a2 + 0xb4) != 0) {
			copy_len = *(int*) (p + 0x140) * 3;
			copy_src = *(char**) (a4 + 0xb4);
			copy_dst = *(char**) (*(int*) (p + 0x15c) + 0x174);
			__asm {
				mov edi, copy_dst
				mov esi, copy_src
				mov ebx, copy_len
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short copy_done_4
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			copy_done_4:
				add ecx, ebx
				rep movsb
			}
			*(int*) (*(int*) (p + 0x15c) + 0xc8) = *(int*) (a4 + 8);
			*(int*) (*(int*) (p + 0x15c) + 0xcc) = *(int*) (a4 + 0xc);
			*(int*) (*(int*) (p + 0x15c) + 0xd0) = *(int*) (a4 + 0x10);
			*(int*) (*(int*) (p + 0x15c) + 0xd4) = *(int*) (a4 + 0x14);
			*(int*) (*(int*) (p + 0x15c) + 0xd8) = *(int*) (a4 + 0x18);
			*(int*) (*(int*) (p + 0x15c) + 0xdc) = *(int*) (a4 + 0x1c);
		}
	}
	*(char**) (p + 0x164) = g_1052ba4;
	g_1052ba4 = p;
	*(char**) (p + 0x160) = g_1052a40;
	*(char**) (*(char**) (p + 0x164) + 0x160) = p;
	res = p;
out:
	return res;
}
#pragma optimize("", on)
