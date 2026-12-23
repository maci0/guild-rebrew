#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

char* d3_AppendVfsAssetPath(char*, char*);
int vfs_ReadDwordTL(void*, void*);

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif

/* ADDRESS: GOLDTL 0x0044b340 */
/* ADDRESS: GOLDDETL 0x004417e0 */
/* ADDRESS: GOLDDE 0x0044d1f0 */
void d3_LoadTextureSet(char* name, char** tex, int* width, int* height)
{
	void* f;
	int w;
	int h;

	if (name != 0) {
		f = d3_AppendVfsAssetPath(name, ".TXS");
		if (f != 0) {
			f = vfs_Tfopen((char*) f, "rb", (struct VFS_DIR*) vfs_RootDir);
			if (f != 0) {
				vfs_ReadDwordTL(f, &w);
				if (w == 0x23f209ae) {
					vfs_ReadDwordTL(f, &w);
					vfs_ReadDwordTL(f, &h);
					if (w > 0 && h > 0) {
						if (*tex != 0) {
							m_FreeTracked(*tex);
							*tex = 0;
						}
						*tex = m_alloc(w * h * 0x40, "d3_io:LoadtextureSet");
						*width = w;
						*height = h;
						for (w = 0; w < *width; w++) {
							for (h = 0; h < *height; h++) {
								vfs_ReadCString(f, *tex + (w * *height + h) * 0x40);
							}
						}
					}
				}
				CloseVfsStream(f);
			}
		}
	}
}
