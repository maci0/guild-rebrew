#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(REBREW_GOLD)

#include "Develop/Units/d3/client_scene_resources.h"

int __cdecl vfs_FileExists(int);
int __cdecl d3_ResolveTexturePath(char*);

/* ADDRESS: GOLD 0x00460370 */
void __cdecl d3_LoadAnimatedTextureFrames(SCENE_RESOURCE* t, unsigned int style, unsigned int flags, unsigned int flags2)
{
	char name[0x100];
	char buf2[0x40];
	char buf1[0x40];
	char buf0[0x40];
	unsigned int outStyle;
	char found;
	char* p;
	char* q;
	unsigned int len;
	unsigned int i;
	int n;
	SCENE_RESOURCE* e;
	unsigned int k;

	found = 0;
	strcpy(buf0, t->name);
	strcpy(buf1, buf0);
	strcpy(buf2, buf0);
	strupr(buf2);
	i = strlen(buf0);
	while (isdigit((unsigned char) buf0[--i]) && i > 0) {
		found = 1;
	}
	len = strlen(buf0);
	if (i < len - 1 && i > 1 && buf2[i - 1] == 'A' && buf2[i - 2] == '_'
	    && found != 0) {
		n = atoi(&buf0[i + 1]);
		if (n == 0 || (style & 0x40000) != 0) {
			outStyle = style | 0x40000;
			t->id = *(int*) 0xfb91a0;
			t->byte71 = (unsigned char) n;
			buf1[i + 1] = 0;
			p = (char*) d3_ResolveTexturePath(buf0);
			if (p != 0) {
				q = strrchr(p, '/');
				if (q != 0) {
					*q = 0;
				}
				sprintf(name, "%s/%s%i.bmp", p, buf1, n + 1);
				if (vfs_FileExists((int) name) != 0) {
					sprintf(name, "%s%i", buf1, n + 1);
					d3_LoadTexture(name, outStyle, (unsigned char) flags, (unsigned char) flags2);
				} else {
					e = d3_TextureBank;
					for (k = 0; k < d3_TextureBankCount; k++, e++) {
						if (e->level > 0 && e->id == *(int*) 0xfb91a0) {
							if (strstr(e->name, buf1) != 0) {
								e->byte70 = (unsigned char) (n + 1);
							}
						}
					}
					(*(int*) 0xfb91a0)++;
				}
			}
		}
	}
}

#else

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int g_10405c0;

/* SIZE 0x70 */
typedef struct Tex {
	char name[0x40];          /* 0x00 */
	int refs;                 /* 0x40 */
	int idx44;                /* 0x44 */
	int color48;              /* 0x48 */
	int pad4c;                /* 0x4c */
	int field50;              /* 0x50 */
	unsigned char b0 : 1;     /* 0x54 */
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
	char pad57;               /* 0x57 */
	unsigned int id;          /* 0x58 */
	unsigned char field5c;    /* 0x5c */
	unsigned char field5d;    /* 0x5d */
	unsigned char field5e : 4; /* 0x5e */
	unsigned char x5e : 4;
	char pad5f;               /* 0x5f */
	unsigned int format60;    /* 0x60 */
	int field64;              /* 0x64 */
	int field68;              /* 0x68 */
	unsigned int pattern6c;   /* 0x6c */
} Tex;

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char fl;
	unsigned char d;
} Col;

char __cdecl vfs_FileExists(char*);
char* __cdecl d3_FindTextureByName(const char*);
int __cdecl d3_ResolveTexturePath(char*);
Tex* __cdecl d3_LoadOrReuseTexture(char*, Col, unsigned int, unsigned int);

/* ADDRESS: GOLDTL 0x0045c380 */
/* ADDRESS: GOLDDE 0x00451330 */
void __cdecl d3_LoadAnimatedTextureFrames(Tex* t, Col c, unsigned int flags, unsigned int flags2)
{
	char name[0x100];
	char buf2[0x40];
	char buf1[0x40];
	char buf0[0x40];
	Col out;
	char found;
	char* p;
	char* q;
	unsigned int len;
	unsigned int i;
	int n;
	Tex* e;
	unsigned int k;

	found = 0;
	strcpy(buf0, t->name);
	strcpy(buf1, buf0);
	strcpy(buf2, buf0);
	strupr(buf2);
	i = strlen(buf0);
	while (isdigit(buf0[--i]) && i > 0) {
		found = 1;
	}
	len = strlen(buf0);
	if (i < len - 1 && i > 1 && buf2[i - 1] == 'A' && buf2[i - 2] == '_'
	    && found != 0) {
		n = atoi(&buf0[i + 1]);
		if (n == 0 || (c.fl & 4) != 0) {
			out = c;
			out.fl |= 4;
			t->color48 = g_10405c0;
			t->field5d = (unsigned char) n;
			buf1[i + 1] = 0;
			p = (char*) d3_ResolveTexturePath(buf0);
			if (p != 0) {
				q = strrchr(p, '/');
				if (q != 0) {
					*q = 0;
				}
				sprintf(name, "%s/%s%i.bmp", p, buf1, n + 1);
				if (vfs_FileExists(name) != 0) {
					sprintf(name, "%s%i", buf1, n + 1);
					d3_LoadOrReuseTexture(name, out, flags, flags2);
				} else {
					e = (Tex*) d3_TextureBank;
					k = 0;
					while (k < d3_TextureBankCount) {
						if (e->refs > 0
						    && e->color48 == g_10405c0) {
							if (strstr((char*) e, buf1) != 0) {
								e->field5c = (unsigned char) (n + 1);
							}
						}
						k++;
						e = (Tex*) ((char*) e + 0x70);
					}
					g_10405c0++;
				}
			}
		}
	}
}

#endif
