#include "Develop/Units/d3/d3_object_animation.h"
extern char g_6750e8[];
extern char vfs_RootDir[];
extern char gm_GameTicks[];
void __cdecl d3_FreeObjectAnimation(void*);
char* __cdecl d3_AppendVfsAssetPath(char*, char*);
void* __cdecl vfs_Tfopen(const char*, const char*, void*);
int __cdecl fcn_004011f0(void*, void*);
char* __cdecl m_alloc(int, char*);
int __cdecl bio_rd_array_quick(void*, int, void**);
void __cdecl ReportClientMessage(const char*);
void __cdecl CloseVfsStream(void*);

typedef struct {
	int a;
	int b;
	int c;
} T4321a0;
int __cdecl d3_StepAnimFrame(T4321a0, int, int, int, int);

/* ADDRESS: GOLDTL 0x0044c460 */
/* ADDRESS: GOLDDE 0x00442900 */
char* __cdecl d3_LoadObjectAnim(char* path, char* object, char loop)
{
	char* r;
	void* h;
	char* p;
	int hdr;
	int n;
	int i;

	r = 0;
	if (*(char**) (object + 0x1d0)) {
		d3_FreeObjectAnimation(object);
	}
	p = d3_AppendVfsAssetPath(path, ".oam");
	if ((p && *(int*) (object + 0x218) == 4) || *(int*) (object + 0x218) == 3) {
		h = vfs_Tfopen(p, (char*) &g_6750e8, *(void**) &vfs_RootDir);
		fcn_004011f0(h, &hdr);
		if (hdr == 0x3a610001) {
			r = m_alloc(0x44, "d3_io:ObjAnim");
			fcn_004011f0(h, r);
			fcn_004011f0(h, r + 0x2c);
			((unsigned char*) r)[0x2d] &= 0xdf;
			((unsigned char*) r)[0x34] =
				((((unsigned char*) r)[0x34] ^ ((unsigned char) loop << 1)) & 2)
				^ ((unsigned char*) r)[0x34];
			n = bio_rd_array_quick(h, 0x58, (void**) (r + 0x40));
			if (n != ((D3_OBJECT_ANIMATION*) r)->f_0) {
				ReportClientMessage("d3_LoadObjectAnim: Wrong number of KeyFrames in saved array!");
			}
			*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + (((D3_OBJECT_ANIMATION*) r)->f_0 - 1) * 0x58) =
				*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + (((D3_OBJECT_ANIMATION*) r)->f_0 - 2) * 0x58);
			((D3_OBJECT_ANIMATION*) r)->f_14.s32 = *(int*) (object + 0x4c);
			((D3_OBJECT_ANIMATION*) r)->f_18.s32 = *(int*) (object + 0x50);
			((D3_OBJECT_ANIMATION*) r)->f_1c.s32 = *(int*) (object + 0x54);
			((D3_OBJECT_ANIMATION*) r)->f_20.s32 = *(int*) (object + 0x84);
			((D3_OBJECT_ANIMATION*) r)->f_24.s32 = *(int*) (object + 0x88);
			((D3_OBJECT_ANIMATION*) r)->f_28.s32 = *(int*) (object + 0x8c);
			for (i = 0; i < ((D3_OBJECT_ANIMATION*) r)->f_0; i++) {
				*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + i * 0x58) *= 3;
			}
			if (((unsigned char*) r)[0x2d] & 2) {
				n = ((D3_OBJECT_ANIMATION*) r)->f_0;
				i = n - 1;
				((D3_OBJECT_ANIMATION*) r)->f_4 = i;
				((D3_OBJECT_ANIMATION*) r)->f_c =
					*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + i * 0x58) - 1;
				((D3_OBJECT_ANIMATION*) r)->f_8 =
					d3_StepAnimFrame(*(T4321a0*) (r + 0x2c), i, 0, i, n);
			}
			else {
				((D3_OBJECT_ANIMATION*) r)->f_8 = 1;
				((D3_OBJECT_ANIMATION*) r)->f_4 = 0;
				((D3_OBJECT_ANIMATION*) r)->f_c = 0;
			}
		}
		CloseVfsStream(h);
	}
	*(char**) (object + 0x1d0) = r;
	*(int*) (object + 0x40) = *(int*) &gm_GameTicks;
	return r;
}
