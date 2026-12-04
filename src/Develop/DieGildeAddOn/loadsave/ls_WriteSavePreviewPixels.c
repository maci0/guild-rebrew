

#include "Develop/DieGildeAddOn/game/game_data.h"
extern struct VFS_DIR* vfs_RootDir;
extern char str_ls_tmp[];

void d2_SetBackdropResource(int);
void ls_CaptureSavePreview(void);
void* vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
unsigned char* m_alloc(int, char*);
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
int vfs_fwrite(void*, int, int, void*);
void m_FreeTracked(void*);
#include "Develop/Units/vfs/vfs.h"

void ls_WriteSavePreviewPixels(int previewModeArg, char* name)
{
	void* fh;
	unsigned char* buf;
	int n;
	int x;
	int y;

	n = 0;
	d2_SetBackdropResource(previewModeArg);
	ls_CaptureSavePreview();
	fh = vfs_Tfopen(name, str_wb, vfs_RootDir);
	if (fh != 0) {
		buf = m_alloc(0xe100, str_ls_tmp);
		for (y = 0; y < 120; y++) {
			for (x = 0; x < 160; x++) {
				gfx_UnpackPixelRgb(ls_SavePreviewPixels[n], &buf[n * 3], &buf[n * 3 + 1], &buf[n * 3 + 2]);
				n++;
			}
		}
		vfs_fwrite(buf, 0xe100, 1, fh);
		if (buf != 0) {
			m_FreeTracked(buf);
		}
		CloseVfsStream(fh);
	}
}
