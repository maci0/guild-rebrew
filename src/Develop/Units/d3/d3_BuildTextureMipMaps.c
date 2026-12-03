#include <string.h>
#include <stdlib.h>
#include <stdio.h>
extern int dd_ComResult;
void __cdecl dd_SetSurfaceStringTag(void *, char *, unsigned char);
void __cdecl d3_ConvertSurfaceFormat(void *, void *, void *, void *);
char __cdecl vfs_LoadBmpBuffer(const char *, char *, char *, int);
#include "Develop/Units/Error/error_message.h"

#include "Develop/Units/d3/d3_d3d.h"
extern char str_D_develop_Units_d3_d3_d3d_c[];

void __cdecl d3_ScaleSurface(unsigned int*, unsigned int*);
#define TEX_VTBL(t) (*(int**) (t))

/* ADDRESS: GOLD 0x004371d0 */
void __cdecl d3_BuildTextureMipMaps(void* tex, unsigned int* back)
{
	unsigned int ddsd_back[31];
	unsigned int ddsd2[31];
	unsigned int query[4];
	void* surf;
	unsigned char locked;
	char* x8;
	char* xc;

	surf = tex;
	locked = 0;
	if (surf == 0) {
		return;
	}
	query[0] = 0x401000;
	if (((int (__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(surf)[12])(surf, query, &tex) != 0) {
		return;
	}
	if (back == 0) {
		back = (unsigned int*) 0x7c;
		x8 = (char*) ddsd_back;
		__asm {
			mov edi, x8
			mov ebx, back
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
		ddsd_back[0] = 0x7c;
		d3d_LastResult = ((int (__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(surf)[25])(surf, 0, ddsd_back, 1, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x30e, (char*) 0x5fa450);
		}
		locked = 1;
		back = ddsd_back;
	}
	x8 = (char*) 0x7c;
	xc = (char*) ddsd2;
	__asm {
		mov edi, xc
		mov ebx, x8
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L2
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L2:
		add ecx, ebx
		rep stosb
	}
	ddsd2[0] = 0x7c;
	d3d_LastResult = ((int (__stdcall*)(void*, int, void*, int, int)) TEX_VTBL(tex)[25])(tex, 0, ddsd2, 1, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x316, (char*) 0x5fa418);
	}
	d3_ScaleSurface(ddsd2, back);
	d3_BuildTextureMipMaps(tex, ddsd2);
	d3d_LastResult = ((int (__stdcall*)(void*, int)) TEX_VTBL(tex)[32])(tex, 0);
	if (d3d_LastResult != 0) {
		d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x31b, (char*) 0x5fa3f4);
	}
	if (locked) {
		d3d_LastResult = ((int (__stdcall*)(void*, int)) TEX_VTBL(surf)[32])(surf, 0);
		if (d3d_LastResult != 0) {
			d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x31e, (char*) 0x5fa3d4);
		}
	}
}

/* Inferred name; uploads BMP pixels and attached mip levels to DirectDraw textures. */
/* ADDRESS: GOLD 0x00437390 */
void __cdecl d3d_LoadTextureResources(char *a0,int *a1,int *a2,int *a3,unsigned int a4,unsigned int width,unsigned int height)
{
  int *a5;
  int *a6;
  unsigned char v1;
  unsigned int (__stdcall *v3)(int *);
  int *v4;
  int *v5;
  int v6;
  int v7;
  unsigned int *v8;
  unsigned int v9;
  unsigned char rgba[1024];
  unsigned char rgb[768];
  int mainDesc[31];
  int sourceDesc[31];
  int resizeDesc[31];
  int nextDesc[31];
  int *v18;
  char v19 [512];
  int *v21;
  unsigned int key[2];
  int *v23;
  unsigned int v24 [4];
  int v25 [128];
  char v27 [12];
  char *v31;
  unsigned int v32;
  int *v55;
  int *v56;
  int *v58;
  
  a5 = (int *)width;
  a6 = (int *)height;
  v4 = a2;
  key[0] = 0;
  key[1] = 0;
  v18 = NULL;
  if (!(*(unsigned char *)0x633434))
    a4 &= 0xffffff00;
  v5 = (int *)*a2;
  if (v5) {
    v3 = *(unsigned int (__stdcall **)(int *))(*v5 + 8);
    dd_ComResult = (*v3)(v5);
    *v4 = 0;
  }
  v5 = a3;
  v4 = (int *)*a3;
  if (v4) {
    v3 = *(unsigned int (__stdcall **)(int *))(*v4 + 8);
    dd_ComResult = (*v3)(v4);
    *v5 = 0;
  }
  memset(rgb, 0, sizeof(rgb));
  memset(mainDesc, 0, sizeof(mainDesc));
  mainDesc[0] = 0x7c;
  mainDesc[26] = 0x1000;
  memcpy(mainDesc + 18, a1, 32);
  mainDesc[1] = 0x1007;
  v4 = (int *)((unsigned int)a5 >> ((*(unsigned char *)0x63342c) & 0x1f));
  if (v4 <= (*(unsigned int *)0xfe7998)) {
    mainDesc[3] = (*(unsigned int *)0xfe7990);
    if ((*(unsigned int *)0xfe7990) <= v4)
      mainDesc[3] = v4;
  }
  else {
    mainDesc[3] = (*(unsigned int *)0xfe7998);
  }
  v4 = (int *)((unsigned int)a6 >> ((*(unsigned char *)0x63342c) & 0x1f));
  if (v4 <= (*(unsigned int *)0xfe799c)) {
    mainDesc[2] = (*(unsigned int *)0xfe7994);
    if ((*(unsigned int *)0xfe7994) <= v4)
      mainDesc[2] = v4;
  }
  else {
    mainDesc[2] = (*(unsigned int *)0xfe799c);
  }
  if (*(unsigned char *)&a1[1] & 0x20) {
    memset(sourceDesc, 0, sizeof(sourceDesc));
    sourceDesc[0] = 0x7c;
    v58 = (int *)0x7c;
    sourceDesc[1] = 0x1007;
    sourceDesc[2] = a6;
    sourceDesc[26] = 0x840;
    sourceDesc[3] = a5;
    sourceDesc[18] = 0x20;
    sourceDesc[19] = 0x60;
    sourceDesc[21] = 8;
    v56 = sourceDesc;
    v55 = resizeDesc;
    memcpy(resizeDesc, sourceDesc, sizeof(resizeDesc));
    d3d_LastResult = (**(int (__stdcall **)(int *,void *,void *,unsigned int))(*(*(int * *)0x631204) + 0x18))((*(int * *)0x631204),sourceDesc,&v18,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x368,((char *)0x5faae0));
    dd_SetSurfaceStringTag(v18,((char *)0x5faad8),0);
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*v18 + 100))(v18,0,sourceDesc,0x801,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x36a,((char *)0x5faa88));
    v32 = 7;
  }
  else {
    memset(sourceDesc, 0, sizeof(sourceDesc));
    sourceDesc[0] = 0x7c;
    v55 = (int *)0x7c;
    sourceDesc[1] = 0x1007;
    sourceDesc[2] = a6;
    sourceDesc[3] = a5;
    sourceDesc[26] = 0x840;
    sourceDesc[18] = 0x20;
    sourceDesc[19] = 0x40;
    sourceDesc[21] = 0x18;
    sourceDesc[22] = 0xff;
    sourceDesc[23] = 0xff00;
    sourceDesc[24] = 0xff0000;
    v58 = sourceDesc;
    v56 = resizeDesc;
    memcpy(resizeDesc, sourceDesc, sizeof(resizeDesc));
    d3d_LastResult = (**(int (__stdcall **)(int *,void *,void *,unsigned int))(*(*(int * *)0x631204) + 0x18))((*(int * *)0x631204),sourceDesc,&v18,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x37c,((char *)0x5faae0));
    dd_SetSurfaceStringTag(v18,((char *)0x5faa7c),0);
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*v18 + 100))(v18,0,sourceDesc,0x801,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x37e,((char *)0x5faa88));
    v32 = 9;
  }
  vfs_LoadBmpBuffer(a0,sourceDesc[9],rgb,v32);
  if ((a5 != mainDesc[2]) || (a6 != mainDesc[2])) {
    resizeDesc[2] = mainDesc[2];
    resizeDesc[3] = mainDesc[3];
    resizeDesc[26] = 0x840;
    d3d_LastResult = (**(int (__stdcall **)(int *,void *,void *,unsigned int))(*(*(int * *)0x631204) + 0x18))((*(int * *)0x631204),resizeDesc,&a6,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x388,((char *)0x5faa40));
    dd_SetSurfaceStringTag(a6,((char *)0x5faa34),0);
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*a6 + 100))(a6,0,resizeDesc,0x821,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x38a,((char *)0x5fa9d0));
    d3_ScaleSurface(resizeDesc,sourceDesc);
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*v18 + 0x80))(v18,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x38c,((char *)0x5fa9a8));
    v3 = *(unsigned int (__stdcall **)(int *))(*v18 + 8);
    dd_ComResult = (*v3)(v18);
    v18 = a6;
    a5 = (int *)0x7c;
    v55 = resizeDesc;
    v58 = sourceDesc;
    memcpy(sourceDesc, resizeDesc, sizeof(sourceDesc));
  }
  d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*v18 + 0x80))(v18,0);
  if (d3d_LastResult)
    d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x391,((char *)0x5fa9a8));
  v4 = a2;
  v5 = mainDesc[2];
  if (mainDesc[2] <= mainDesc[3])
    v5 = mainDesc[3];
  if ((*(unsigned int *)0x5f942c) <= (int *)((unsigned int)v5 >> ((unsigned char)a4 & 0x1f))) {
    v7 = (a4 & 0xff) + 1;
label_437925:
    a5 = (int *)v7;
    if (2 <= v7) {
      mainDesc[26] |= 0x400008;
      mainDesc[1] |= 0x20000;
      mainDesc[6] = v7;
    }
  }
  else {
    v5 = mainDesc[2];
    if (mainDesc[2] <= mainDesc[3])
      v5 = mainDesc[3];
    a5 = NULL;
    if ((*(unsigned int *)0x5f942c) <= v5) {
      do {
        v5 = (int *)((int)v5 >> 1);
        v7 = (int)a5 + 1;
        a5 = (int *)v7;
      } while ((*(unsigned int *)0x5f942c) <= v5);
      goto label_437925;
    }
    v7 = 0;
  }
  mainDesc[27] = 0x10;
  d3d_LastResult = (**(int (__stdcall **)(int *,void *,int *,unsigned int))(*(*(int * *)0x631204) + 0x18))((*(int * *)0x631204),&mainDesc[0],a2,0);
  if (d3d_LastResult)
    d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3a3,((char *)0x5fa970));
  v23 = (int *)*v4;
  if (!v23) {
    sprintf(v19,((char *)0x5fa948),a0);
    ReportClientMessage(v19);
    return;
  }
  dd_SetSurfaceStringTag(v23,a0,0);
  d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,int *))*v23)(v23,0x5eeeb0,a3);
  if (d3d_LastResult)
    d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3b0,((char *)0x5fa8f0));
  v4 = a1;
  v6 = 0;
  v8 = ((unsigned int *)(rgb + 1));
  while (v6 < 0x100) {
    v1 = ((unsigned char *)v8)[-1];
    rgba[v6 * 4 + 3] = 0xff;
    rgba[v6 * 4] = v1;
    rgba[v6 * 4 + 1] = *(unsigned char *)v8;
    rgba[v6 * 4 + 2] = ((unsigned char *)v8)[1];
    v6 += 1;
    v8 = (unsigned int *)((int)v8 + 3);
  }
  rgba[3] = 0;
  if ((9 <= (unsigned int)a1[3]) || (!(*(unsigned char *)&a1[1] & 0x20))) {
    key[0] = ((unsigned int)rgb[0] << 8 | (*(unsigned int *)(rgb + 1)) & 0xff) << 8 | (*(unsigned int *)(rgb + 1)) >> 8 & 0xff;
    key[1] = key[0];
  }
  else {
    v21 = NULL;
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,void *,unsigned int))(*(*(int * *)0x631204) + 0x14))((*(int * *)0x631204),0x444,rgba,&v21,0);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3bd,((char *)0x5fa880));
    d3d_LastResult = (**(int (__stdcall **)(int *,int *))(*v23 + 0x7c))(v23,v21);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3be,((char *)0x5fa84c));
    v3 = *(unsigned int (__stdcall **)(int *))(*v21 + 8);
    dd_ComResult = (*v3)(v21);
    v21 = NULL;
  }
  d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *))(*v18 + 0x74))(v18,8,&key[0]);
  if (d3d_LastResult)
    d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3c7,((char *)0x5fa814));
  if (*(unsigned char *)&v4[1] & 4) {
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,int *,unsigned int,unsigned int,unsigned int))(*v23 + 0x14))(v23,0,v18,0,0x1000000,0);
    if (!d3d_LastResult) goto label_437c9f;
    v31 = ((char *)0x5fa7d0);
    v32 = 0x3ca;
  }
  else {
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *))(*v23 + 0x74))(v23,8,&key[0]);
    if (d3d_LastResult)
      d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3cd,((char *)0x5fa794));
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*v18 + 100))(v18,0,sourceDesc,0x811,0);
    if ((d3d_LastResult) && (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3ce,((char *)0x5fa730)), d3d_LastResult)) goto label_437c9f;
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*v23 + 100))(v23,0,&mainDesc[0],0x821,0);
    if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3d1,((char *)0x5fa6c8)), !d3d_LastResult)) {
      d3_ConvertSurfaceFormat(&mainDesc[0],0,sourceDesc,rgba);
      d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*v23 + 0x80))(v23,0);
      if (d3d_LastResult)
        d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3d5,((char *)0x5fa69c));
    }
    d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*v18 + 0x80))(v18,0);
    if (!d3d_LastResult) goto label_437c9f;
    v31 = ((char *)0x5fa9a8);
    v32 = 0x3d7;
  }
  d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),v32,v31);
label_437c9f:
  if (2 <= v7) {
    v24[0] = 0x401000;
    d3d_LastResult = (**(int (__stdcall **)(int *,void *,void *))(*v23 + 0x30))(v23,v24,&v23);
    if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3e0,((char *)0x5fa658)), !d3d_LastResult))
      (**(void (__stdcall **)(int *))(*v23 + 8))(v23);
    a4 = 1;
    if (2 <= v7) {
      a2 = (int *)((int)v25 - (int)a0);
      a1 = resizeDesc;
      v55 = nextDesc;
      v58 = (int *)(v7 + -1);
      a3 = (int *)0x7c;
      v4 = a2;
      while (1) {
        _itoa(a4,v27,10);
        strcpy((char *)v25, a0);
        *(unsigned short *)((char *)v25 + strlen((char *)v25)) = *(unsigned short *)0x5fa650;
        strcat((char *)v25, v27);
        dd_SetSurfaceStringTag(v23,v25,0);
        v9 = a4;
        memcpy(nextDesc, resizeDesc, sizeof(nextDesc));
        nextDesc[3] = (unsigned int)sourceDesc[3] >> ((unsigned char)a4 & 0x1f);
        nextDesc[2] = (unsigned int)sourceDesc[2] >> ((unsigned char)a4 & 0x1f);
        nextDesc[26] = 0x840;
        d3d_LastResult = (**(int (__stdcall **)(int *,void *,void *,unsigned int))(*(*(int * *)0x631204) + 0x18))((*(int * *)0x631204),nextDesc,&a6,0);
        if (d3d_LastResult)
          d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3f5,((char *)0x5fa610));
        dd_SetSurfaceStringTag(a6,((char *)0x5fa600),0);
        d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*v18 + 100))(v18,0,sourceDesc,0x811,0);
        if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3f8,((char *)0x5fa730)), !d3d_LastResult)) {
          d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*a6 + 100))(a6,0,nextDesc,0x821,0);
          if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3fb,((char *)0x5fa598)), !d3d_LastResult)) {
            d3_ScaleSurface(nextDesc,sourceDesc);
            d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*a6 + 0x80))(a6,0);
            if (d3d_LastResult)
              d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x3ff,((char *)0x5fa574));
          }
          d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*v18 + 0x80))(v18,0);
          if (d3d_LastResult)
            d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x401,((char *)0x5fa9a8));
        }
        d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *))(*a6 + 0x74))(a6,8,&key[0]);
        if (d3d_LastResult)
          d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x403,((char *)0x5fa53c));
        if ((mainDesc + 18)[2]) {
          d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,int *,unsigned int,unsigned int,unsigned int))(*v23 + 0x14))(v23,0,a6,0,0x1000000,0);
          if (d3d_LastResult) {
            v31 = ((char *)0x5fa4f8);
            v32 = 0x405;
            d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),v32,v31);
          }
        }
        else {
          d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *))(*v23 + 0x74))(v23,8,&key[0]);
          if (d3d_LastResult)
            d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x408,((char *)0x5fa794));
          d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*v23 + 100))(v23,0,&mainDesc[0],0x821,0);
          if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x409,((char *)0x5fa6c8)), !d3d_LastResult)) {
            d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int,void *,unsigned int,unsigned int))(*a6 + 100))(a6,0,nextDesc,0x811,0);
            if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x40c,((char *)0x5fa490)), !d3d_LastResult)) {
              d3_ConvertSurfaceFormat(&mainDesc[0],0,nextDesc,rgba);
              d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*a6 + 0x80))(a6,0);
              if (d3d_LastResult)
                d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x410,((char *)0x5fa574));
            }
            d3d_LastResult = (**(int (__stdcall **)(int *,unsigned int))(*v23 + 0x80))(v23,0);
            if (d3d_LastResult) {
              v31 = ((char *)0x5fa69c);
              v32 = 0x412;
              d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),v32,v31);
            }
          }
        }
        v3 = *(unsigned int (__stdcall **)(int *))(*a6 + 8);
        dd_ComResult = (*v3)(a6);
        a6 = NULL;
        if ((int)v9 < (int)v58) {
          v24[0] = 0x401000;
          d3d_LastResult = (**(int (__stdcall **)(int *,void *,void *))(*v23 + 0x30))(v23,v24,&v23);
          if ((!d3d_LastResult) || (d3d_LogResultError((str_D_develop_Units_d3_d3_d3d_c),0x41e,((char *)0x5fa658)), !d3d_LastResult))
            (**(void (__stdcall **)(int *))(*v23 + 8))(v23);
        }
        a4 = v9 + 1;
        if ((int)a5 <= (int)a4) break;
        v4 = a2;
      }
    }
  }
  v3 = *(unsigned int (__stdcall **)(int *))(*v18 + 8);
  dd_ComResult = (*v3)(v18);
}

/* Inferred name; applies an RGB palette and color key throughout a mip chain. */
/* ADDRESS: GOLD 0x00438180 */
void __cdecl d3d_SetTexturePaletteAndColorKey(unsigned int* desc, void* surface, unsigned int count, unsigned char* rgb)
{
    unsigned int localDesc[31];
    unsigned char rgba[1024];
    unsigned int key[2];
    unsigned int caps[4];
    unsigned int i;
    void* palette;
    void* dd;

    key[0] = 0;
    key[1] = 0;
    if (surface == 0) {
        return;
    }
    if (desc == 0) {
        localDesc[0] = 124;
        d3d_LastResult = ((int (__stdcall*)(void*, unsigned int*)) TEX_VTBL(surface)[22])(surface, localDesc);
        if (d3d_LastResult != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x441, (char*)0x5fabb8);
        }
        desc = localDesc;
    }
    if (count != 0 && desc[21] <= 8 && (desc[19] & 0x20) != 0) {
        memset(rgba, 0, sizeof(rgba));
        for (i = 0; i < count; ++i) {
            rgba[i * 4 + 3] = 255;
            rgba[i * 4] = rgb[i * 3];
            rgba[i * 4 + 1] = rgb[i * 3 + 1];
            rgba[i * 4 + 2] = rgb[i * 3 + 2];
        }
        rgba[3] = 0;
        dd = *(void**)0x631204;
        d3d_LastResult = ((int (__stdcall*)(void*, int, void*, void**, int)) TEX_VTBL(dd)[5])(dd, 0x444, rgba, &palette, 0);
        if (d3d_LastResult != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x452, (char*)0x5fa880);
        }
        d3d_LastResult = ((int (__stdcall*)(void*, void*)) TEX_VTBL(surface)[31])(surface, palette);
        if (d3d_LastResult != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x453, (char*)0x5fab90);
        }
        dd_ComResult = ((int (__stdcall*)(void*)) TEX_VTBL(palette)[2])(palette);
    }
    while (surface != 0) {
        d3d_LastResult = ((int (__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, 0);
        if (d3d_LastResult != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x45c, (char*)0x5fab58);
        }
        if (desc[21] <= 8 && (desc[19] & 0x20) != 0) {
            if (count != 0) {
                d3d_LastResult = ((int (__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, key);
                if (d3d_LastResult != 0) {
                    d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x460, (char*)0x5fab20);
                }
            }
        } else {
            key[0] = 0;
            key[1] = 0;
            d3d_LastResult = ((int (__stdcall*)(void*, int, unsigned int*)) TEX_VTBL(surface)[29])(surface, 8, key);
            if (d3d_LastResult != 0) {
                d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x466, (char*)0x5fab20);
            }
        }
        caps[0] = 0x401000;
        if (((int (__stdcall*)(void*, unsigned int*, void**)) TEX_VTBL(surface)[12])(surface, caps, &surface) != 0) {
            break;
        }
        ((int (__stdcall*)(void*)) TEX_VTBL(surface)[2])(surface);
    }
}

/* Inferred name; creates a square DirectDraw texture with optional mip levels. */
/* ADDRESS: GOLD 0x004383d0 */
void __cdecl d3d_CreateSquareTexture(unsigned int size, unsigned int* format, void** surface, void** texture, unsigned int paletteCount, unsigned char* rgb, unsigned int requestedLevels)
{
    unsigned int desc[31];
    unsigned int dimension;
    int levels;
    int remaining;
    void* dd;

    if (*surface != 0) {
        dd_ComResult = ((int (__stdcall*)(void*)) TEX_VTBL(*surface)[2])(*surface);
        *surface = 0;
    }
    if (*texture != 0) {
        dd_ComResult = ((int (__stdcall*)(void*)) TEX_VTBL(*texture)[2])(*texture);
        *texture = 0;
    }
    if (*(unsigned char*)0x633434 == 0) {
        requestedLevels &= 0xffffff00;
    }
    if ((format[1] & 4) != 0) {
        ReportClientMessage((char*)0x5fac58);
    }
    memset(desc, 0, sizeof(desc));
    desc[0] = 124;
    if (size > *(unsigned int*)0xfe7998) {
        desc[3] = *(unsigned int*)0xfe7998;
        desc[2] = *(unsigned int*)0xfe7998;
    } else if (size < *(unsigned int*)0xfe7990) {
        desc[3] = *(unsigned int*)0xfe7990;
        desc[2] = *(unsigned int*)0xfe7990;
    } else {
        desc[3] = size;
        desc[2] = size;
    }
    desc[1] = 0x1007;
    memcpy(desc + 18, format, 32);
    desc[26] = 0x1000;
    dimension = desc[2] > desc[3] ? desc[2] : desc[3];
    levels = requestedLevels & 255;
    if ((int)(dimension >> (levels & 31)) > 0) {
        ++levels;
    } else {
        remaining = (desc[2] > desc[3] ? desc[2] : desc[3]);
        levels = 0;
        while (remaining > 0) {
            remaining >>= 1;
            ++levels;
        }
    }
    if (levels > 1) {
        desc[26] = 0x401008;
        desc[1] = 0x21007;
        desc[6] = levels;
        desc[27] = 0x10;
    } else {
        desc[27] = 0x14;
    }
    dd = *(void**)0x631204;
    d3d_LastResult = ((int (__stdcall*)(void*, unsigned int*, void**, int)) TEX_VTBL(dd)[6])(dd, desc, surface, 0);
    if (d3d_LastResult != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4b8, (char*)0x5fa970);
    }
    dd_SetSurfaceStringTag(*surface, (char*)0x5fac3c, 0);
    d3d_SetTexturePaletteAndColorKey(desc, *surface, paletteCount, rgb);
    d3d_LastResult = ((int (__stdcall*)(void*, void*, void**)) TEX_VTBL(*surface)[0])(*surface, (void*)0x5eeeb0, texture);
    if (d3d_LastResult != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4bb, (char*)0x5fabe8);
    }
}
