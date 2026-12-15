#include "Develop/Units/d3/d3_object.h"

#include <string.h>

#pragma optimize("y", off)

extern char* d3_TextureBank;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x70 */
typedef struct D3_TEXTURE_REUSE_RECORD {
	char name[0x40];        /* 0x00 */
	int reference_count;    /* 0x40 */
	int idx44;              /* 0x44 */
	int animation_group_id; /* 0x48 */
	int pad4c;              /* 0x4c */
	int texture_handle;     /* 0x50 */
	unsigned char b0 : 1;   /* 0x54 */
	unsigned char b1 : 1;
	unsigned char dxt : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b67 : 2;
	unsigned char field55 : 5; /* 0x55 */
	unsigned char x55 : 3;
	unsigned char field56 : 5; /* 0x56 */
	unsigned char x56 : 3;
	char pad57;                          /* 0x57 */
	unsigned int style_key;              /* 0x58 */
	unsigned char animation_frame_count; /* 0x5c */
	unsigned char animation_frame_index; /* 0x5d */
	unsigned char field5e : 4;           /* 0x5e */
	unsigned char x5e : 4;
	char pad5f;             /* 0x5f */
	unsigned int format;    /* 0x60 */
	int width;              /* 0x64 */
	int source_width;       /* 0x68 */
	unsigned int pattern6c; /* 0x6c */
} D3_TEXTURE_REUSE_RECORD;

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} Col;

char* d3_FindTextureByName(const char*);
int d3_ResolveTexturePath(char*);
int d3_AllocTextureSlot(unsigned int, int*);
void d3_AddRefTexture(D3_TEXTURE_REUSE_RECORD*, char);
void d3_LoadAnimatedTextureFrames(D3_TEXTURE_REUSE_RECORD*, unsigned int, unsigned int, unsigned int);
unsigned char vfs_ReadBmpInfo(int, unsigned int*, int*, unsigned int*);

/* ADDRESS: GOLDTL 0x0045c5b0 */
/* ADDRESS: GOLDDE 0x00451560 */
D3_TEXTURE_REUSE_RECORD* d3_LoadOrReuseTexture(char* name, Col c, unsigned int flags, unsigned int flags2)
{
	unsigned char c26;
	unsigned char c25;
	unsigned char c24;
	unsigned char c23;
	unsigned char c22;
	unsigned char c21;
	unsigned int width;
	int height;
	D3_TEXTURE_REUSE_RECORD* found;
	int fmt;
	unsigned int index;
	int avail;
	int fn;
	D3_TEXTURE_REUSE_RECORD* t;
	D3_TEXTURE_REUSE_RECORD* p;
	char buf1[0x40];
	char buf2[0x40];

	c25 = (unsigned char) flags2 >> 4;
	c24 = (unsigned char) flags2 & 0xf;
	if (((unsigned char) flags & 0x40) != 0 && (c.a < 0xff || c.c0)) {
		c26 = 1;
	}
	else {
		c26 = 0;
	}
	c21 = ((unsigned char) flags >> 2) & 0xf;
	c23 = ((unsigned char) flags >> 1) & 1;
	c22 = (unsigned char) flags & 1;
	found = (D3_TEXTURE_REUSE_RECORD*) d3_FindTextureByName(name);
	if (found != 0) {
		index = found - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank;
		p = found;
		while (index < d3_TextureBankCount) {
			if (p->reference_count > 0) {
				if (strcmp(name, p->name) == 0 && *&p->style_key == *(unsigned int*) &c && p->b0 == c22 &&
					p->b4 == c26 && p->field56 == c24 && p->field55 == c25 && p->b3 == c23 && p->field5e == c21) {
					found = p;
					break;
				}
			}
			index++;
			p++;
		}
		if (found == p) {
			d3_AddRefTexture(found, 1);
			return found;
		}
		t = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &c, 0);
		fn = 0x70;
		__asm {
					mov edi, t
					mov ebx, fn
					xor eax, eax
					lea ecx, [edi+edi*2]
					and ecx, 3
					sub ebx, ecx
					jle short L113
					rep stosb
					mov ecx, ebx
					and ebx, 3
					shr ecx, 2
					rep stosd
				L113:
					add ecx, ebx
					rep stosb
		}
		strncpy(t->name, name, 0x3f);
		t->width = found->width;
		t->source_width = found->source_width;
		t->texture_handle = found->texture_handle;
		if (found->b1) {
			t->idx44 = found->idx44;
		}
		else {
			t->idx44 = (found - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank);
		}
		*&t->style_key = *(unsigned int*) &c;
		t->pattern6c = ((unsigned int) (c.b) << 8 | c.b) << 8 | c.b;
		t->b0 = c22;
		t->b4 = c26;
		t->field56 = c24;
		t->field55 = c25;
		t->b3 = c23;
		t->b1 = 1;
		t->dxt = found->dxt;
		t->b5 = found->b5;
		t->format = found->format;
		*(unsigned int*) &t->animation_frame_count = 0;
		t->field5e = c21;
		t->reference_count = 1;
		t->animation_group_id = -1;
		d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(t, *(unsigned int*) &c, flags, flags2);
		return t;
	}
	avail = d3_ResolveTexturePath(name);
	if (avail != 0) {
		avail = vfs_ReadBmpInfo(avail, &width, &height, (unsigned int*) &fmt);
	}
	else {
		avail = 1;
		fmt = 0;
		height = 0;
		width = 0;
	}
	t = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &c, 0);
	strcpy(buf1, name);
	strcpy(buf2, name);
	strupr(buf1);
	if (avail != 0 && t != 0 && width == (unsigned int) height) {
		fn = 0x70;
		__asm {
			mov edi, t
			mov ebx, fn
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L163
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L163:
			add ecx, ebx
			rep stosb
		}
		strncpy(t->name, name, 0x3f);
		t->width = width;
		t->source_width = width;
		t->idx44 = (t->width * t->width - 1) | (t->width - 1);
		*&t->style_key = *(unsigned int*) &c;
		t->pattern6c = ((unsigned int) (c.b) << 8 | c.b) << 8 | c.b;
		t->b4 = c26;
		t->b0 = c22;
		t->field55 = c25;
		t->field56 = c24;
		t->b3 = c23;
		t->b1 = 0;
		t->dxt = (strstr(buf1, "_NM") != 0);
		t->format = (t->dxt * 0x02000000) | 0x31545844;
		if (((Col*) &t->style_key)->c1) {
			t->b5 = 1;
		}
		else {
			t->b5 = (strstr(buf1, "_NS") != 0);
		}
		*(unsigned int*) &t->animation_frame_count = 0;
		t->field5e = c21;
		t->reference_count = 1;
		t->animation_group_id = -1;
		d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(t, *(unsigned int*) &c, flags, flags2);
		return t;
	}
	return 0;
}
