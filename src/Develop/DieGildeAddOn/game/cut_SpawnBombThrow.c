/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

/* SIZE 0x10 */
typedef struct {
	char* obj;
	int handle;
	int a;
	int b;
} Slot4cf450;

/* SIZE 0xc */
typedef struct {
	unsigned char b0;
	unsigned char r0 : 2;
	unsigned char a : 1;
	unsigned char c : 1;
	unsigned char b : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} Flags4cf450;

/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x58 - 0x20];
} Ent4cf450;

/* SIZE 0xb4 */
typedef struct {
	char pad0[0xb0];
	int map;
} Game4cf450;

extern Slot4cf450 cut_BombThrowSlots[32];

char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);
char d3_GridPointToWorld(int map, int x, int y, float* out);
int d3_CreateObjectAnimation(char* obj, Flags4cf450 fl, int n, Ent4cf450* ents);

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x004ce5d0 */
/* ADDRESS: GOLDDE 0x004ce5d0 */
/* ADDRESS: GOLDDETL 0x004bc930 */
Slot4cf450* cut_SpawnBombThrow(float* pos, int x, int y)
{
	Ent4cf450 ents[4];
	float s[4];
	float p[4];
	float d[3];
	Flags4cf450 fl;
	float w[4];
	int map;
	int i;
	char* o;

	d[0] = 0.0f;
	d[1] = 0.0f;
	d[2] = 0.0f;
	map = ((Game4cf450*) d3_ActiveScene)->map;
	for (i = 0; i < 32; i++) {
		if (cut_BombThrowSlots[i].obj == 0) {
			goto found;
		}
	}
	return 0;
found:
	p[0] = pos[0];
	p[1] = pos[1] + 60.0;
	p[2] = pos[2];
	o = d3_CreateSceneModelObject(0, p, d, "ob_BOMBE");
	cut_BombThrowSlots[i].obj = o;
#ifdef REBREW_GOLD
	o[0x211] |= 4;
#else
	o[0x215] |= 1;
#endif
	d3_GridPointToWorld(map, x, y, w);
	w[0] -= pos[0];
	w[1] -= pos[1];
	w[2] -= pos[2];
	memset(ents, 0, sizeof(ents));
	s[0] = w[0] * 0.5;
	s[1] = w[1] * 0.5;
	s[2] = w[2] * 0.5;
	s[1] += 50.0;
	{
		int dst;
		int n;

		n = 12;
		dst = (int) &fl;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
		mov edi, dst         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	fl.a = 1;
	fl.b = 1;
	fl.e = 1;
	fl.c = 1;
	ents[1].pos[0] = s[0];
	ents[1].pos[1] = s[1];
	ents[1].pos[2] = s[2];
	w[1] -= 60.0;
	ents[1].rot[0] = 3.14159274f;
	ents[1].rot[1] = 3.14159274f;
	ents[1].rot[2] = 3.14159274f;
	ents[2].pos[0] = w[0];
	ents[2].pos[1] = w[1];
	ents[2].pos[2] = w[2];
	ents[2].rot[0] = 3.14159274f;
	ents[2].rot[1] = 3.14159274f;
	ents[2].rot[2] = 3.14159274f;
	ents[3].pos[0] = w[0];
	ents[3].pos[1] = w[1];
	ents[3].pos[2] = w[2];
	ents[3].rot[0] = 3.14159274f;
	ents[3].rot[1] = 3.14159274f;
	ents[3].rot[2] = 3.14159274f;
	ents[0].type = 0x12;
	ents[1].type = 0x12;
	ents[2].type = 1;
	cut_BombThrowSlots[i].handle = d3_CreateObjectAnimation(cut_BombThrowSlots[i].obj, fl, 4, ents);
	cut_BombThrowSlots[i].a = x;
	cut_BombThrowSlots[i].b = y;
	return &cut_BombThrowSlots[i];
}
