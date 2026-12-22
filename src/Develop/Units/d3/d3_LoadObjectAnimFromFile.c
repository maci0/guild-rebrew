/* clang-format off */
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/Error/error_message.h"
extern volatile int gm_GameTicks;
extern void* vfs_RootDir;

/* clang-format on */

void d3_FreeObjectAnimation(void*);
char* d3_AppendVfsAssetPath(char*, char*);

int d3_StepAnimFrame(D3_ANIMATION_OPTIONS, int, int, int, int);

/* ADDRESS: GOLD 0x0044e2e0 */
/* ADDRESS: GOLDDE 0x0044e2e0 */
char* d3_LoadObjectAnimFromFile(char* path, char* object, int flag)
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
		h = vfs_Tfopen(p, "rb", vfs_RootDir);
		vfs_ReadDword(h, &hdr);
		if (hdr == 0x3a610001) {
			r = m_alloc(0x44, "d3_io:ObjAnim");
			vfs_ReadDword(h, r);
			vfs_ReadDword(h, r + 0x2c);
			((unsigned char*) r)[0x2d] &= 0xdf;
			((unsigned char*) r)[0x34] =
				((((unsigned char*) r)[0x34] ^ ((unsigned char) flag << 1)) & 2) ^ ((unsigned char*) r)[0x34];
			n = bio_rd_array_quick(h, 0x58, (void**) (r + 0x40));
			if (n != *(int*) r) {
				ReportClientMessage("d3_LoadObjectAnim: Wrong number of KeyFrames in saved array!");
			}
			*(int*) (*(char**) (r + 0x40) + (*(int*) r - 1) * 0x58) =
				*(int*) (*(char**) (r + 0x40) + (*(int*) r - 2) * 0x58);
			*(int*) (r + 0x14) = *(int*) (object + 0x4c);
			*(int*) (r + 0x18) = *(int*) (object + 0x50);
			*(int*) (r + 0x1c) = *(int*) (object + 0x54);
			*(int*) (r + 0x20) = *(int*) (object + 0x84);
			*(int*) (r + 0x24) = *(int*) (object + 0x88);
			*(int*) (r + 0x28) = *(int*) (object + 0x8c);
			for (i = 0; i < *(int*) r; i++) {
				*(int*) (*(char**) (r + 0x40) + i * 0x58) *= 3;
			}
			if (((unsigned char*) r)[0x2d] & 2) {
				n = *(int*) r;
				i = n - 1;
				*(int*) (r + 4) = i;
				*(int*) (r + 0xc) = *(int*) (*(char**) (r + 0x40) + i * 11 * 8) - 1;
				*(int*) (r + 8) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (r + 0x2c), i, 0, i, n);
			}
			else {
				*(int*) (r + 8) = 1;
				*(int*) (r + 4) = 0;
				*(int*) (r + 0xc) = 0;
			}
		}
		CloseVfsStream(h);
	}
	*(char**) (object + 0x1d0) = r;
	*(int*) (object + 0x40) = *(int*) &gm_GameTicks;
	return r;
}
