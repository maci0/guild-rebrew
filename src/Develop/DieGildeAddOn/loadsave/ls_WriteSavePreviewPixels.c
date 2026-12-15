#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_ls_tmp[];

void d2_SetBackdropResource(int);
void ls_CaptureSavePreview(void);
unsigned char* m_alloc(int, char*);
void gfx_UnpackPixelRgb(int, unsigned char*, unsigned char*, unsigned char*);
void m_FreeTracked(void*);
#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLDTL 0x005e3ed0 */
void ls_WriteSavePreviewPixels(int previewMode, char* name)
{
	void* previewStream;
	unsigned char* rgbBuffer;
	int pixelIndex;
	int pixelX;
	int pixelY;

	pixelIndex = 0;
	d2_SetBackdropResource(previewMode);
	ls_CaptureSavePreview();
	previewStream = vfs_Tfopen(name, str_wb, vfs_RootDir);
	if (previewStream != 0) {
		rgbBuffer = m_alloc(0xe100, str_ls_tmp);
		for (pixelY = 0; pixelY < 120; pixelY++) {
			for (pixelX = 0; pixelX < 160; pixelX++) {
				gfx_UnpackPixelRgb(
					ls_SavePreviewPixels[pixelIndex],
					&rgbBuffer[pixelIndex * 3],
					&rgbBuffer[pixelIndex * 3 + 1],
					&rgbBuffer[pixelIndex * 3 + 2]
				);
				pixelIndex++;
			}
		}
		vfs_fwrite(rgbBuffer, 0xe100, 1, previewStream);
		if (rgbBuffer != 0) {
			m_FreeTracked(rgbBuffer);
		}
		CloseVfsStream(previewStream);
	}
}
