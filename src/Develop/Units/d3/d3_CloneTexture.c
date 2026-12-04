#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
/* SIZE 0x80 */
typedef struct {
	char pad0[0x40];
	int x40;
	char pad44[8];
	int x4c;
	int x50;
	char pad54[8];
	int x5c;
	char pad60[8];
	unsigned char flags;
	char p69[3];
	int x6c;
	unsigned char x70;
	char pad71[0xf];
} Tex;

#include "tex_slot.h"
extern TexSlot* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern unsigned int d3_TextureCount;
#else
/* SIZE 0x70 */
typedef struct {
	char name[0x40];
	int x40;
	int x44;
	int x48;
	int x4c;
	int x50;
	unsigned char flags;
	char p55[3];
	int x58;
	unsigned char x5c;
	char p5d[3];
	int x60;
	int x64;
	int x68;
	int x6c;
} Tex;

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_NextTextureId;
#endif

Tex* __cdecl d3_AllocTextureSlot(int, int);

/* ADDRESS: GOLDTL 0x0045d1e0 */
/* ADDRESS: GOLDDE 0x00452190 */
Tex* __cdecl d3_CloneTexture(Tex* src, int color, char recurse)
{
	Tex* p;
	int n;
	unsigned int i;
#if !defined(REBREW_GOLD)
	int c;
#endif

	if (src == 0) {
		return 0;
	}
	p = d3_AllocTextureSlot(color, 0);
	if (p != 0) {
#if defined(REBREW_GOLD)
		n = 0x80;
#else
		n = 0x70;
#endif
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C copy probes did not emit the prelude
		 * (archived docs/codegen-walls.md section 6b).
		 */
		__asm {
			mov edi, p
			mov esi, src
			mov ebx, n
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep movsb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep movsd
		L1:
			add ecx, ebx
			rep movsb
		}
#if defined(REBREW_GOLD)
		p->x6c = color;
		p->x40 = 1;
		p->flags |= 2;
		p->x5c = (int) src;
		if (src->flags & 2) {
			p->x4c = src->x4c;
		} else {
			p->x4c = src - ((Tex*) d3_TextureBank);
		}
		d3_TextureCount++;
		if (p->x50 != -1 && p->x70 > 0 && recurse) {
			p->x50 = *(int*) 0xfb91a0;
			for (i = 0; i < d3_TextureBankCount; i++) {
				if (((Tex*) d3_TextureBank)[i].x40 > 0 && ((Tex*) d3_TextureBank)[i].x50 == src->x50) {
					d3_CloneTexture(&((Tex*) d3_TextureBank)[i], color, 0);
				}
			}
			++(*(int*) 0xfb91a0);
		}
#else
		p->x58 = color;
		c = ((unsigned char*) &color)[1];
		p->x40 = 1;
		p->x4c = (int) src;
		p->x6c = (((c << 8) | c) << 8) | c;
		p->flags |= 2;
		if (src->flags & 2) {
			p->x44 = src->x44;
		} else {
			p->x44 = src - ((Tex*)d3_TextureBank);
		}
		d3_TextureCount++;
		if (p->x48 != -1 && p->x5c > 0 && recurse) {
			p->x48 = d3_NextTextureId;
			for (i = 0; i < d3_TextureBankCount; i++) {
				if (((Tex*)d3_TextureBank)[i].x40 > 0 && ((Tex*)d3_TextureBank)[i].x48 == src->x48) {
					d3_CloneTexture(&((Tex*)d3_TextureBank)[i], color, 0);
				}
			}
			d3_NextTextureId++;
		}
#endif
	}
	return p;
}
