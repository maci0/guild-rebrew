#include "Develop/Units/m_alloc/m_alloc.h"
extern int vfs_RootDir;

char* d3_AppendVfsAssetPath(char*, char*);
void* vfs_Tfopen(const char*, const char*, void*);
int vfs_ReadDwordTL(void*, void*);
char* vfs_ReadCString(void*, char*);
void CloseVfsStream(void*);

/* ADDRESS: GOLDTL 0x0044b340 */
/* ADDRESS: GOLDDE 0x004417e0 */
void d3_LoadTextureSet(char* name, char** tex, int* width, int* height)
{
	void* f;
	int w;
	int h;


	if (name != 0) {
		f = d3_AppendVfsAssetPath(name, ".TXS");
		if (f != 0) {
			f = vfs_Tfopen(f, "rb", vfs_RootDir);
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
