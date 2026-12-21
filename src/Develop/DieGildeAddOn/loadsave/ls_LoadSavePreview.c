#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct VFS_DIR VFS_DIR;

unsigned char* m_alloc(int, char*);
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
unsigned short d2_PackColorForPixelFormat(unsigned char, unsigned char, unsigned char);
void m_FreeTracked(void*);
#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x005d7470 */
/* ADDRESS: GOLDTL 0x005e3fa0 */
/* ADDRESS: GOLDDETL 0x005c53b0 */
/* ADDRESS: GOLDDE 0x005d7320 */
void ls_LoadSavePreview(char* name)
{
	void* previewStream;
	unsigned char* rgbBuffer;
	int pixelIndex;
	int pixelX;
	int pixelY;

	pixelIndex = 0;
	previewStream = vfs_Tfopen(name, str_rb, vfs_RootDir);
	if (previewStream != 0) {
		rgbBuffer = m_alloc(0xe100, str_ls_tmp);
		ls_ReadVfsDataChecked(rgbBuffer, 0xe100, 1, previewStream);
		for (pixelY = 0; pixelY < 120; pixelY++) {
			for (pixelX = 0; pixelX < 160; pixelX++) {
				ls_SavePreviewPixels[pixelIndex] = d2_PackColorForPixelFormat(
					rgbBuffer[pixelIndex * 3],
					rgbBuffer[pixelIndex * 3 + 1],
					rgbBuffer[pixelIndex * 3 + 2]
				);
				pixelIndex++;
			}
		}
		if (rgbBuffer != 0) {
			m_FreeTracked(rgbBuffer);
		}
		CloseVfsStream(previewStream);
	}
}
