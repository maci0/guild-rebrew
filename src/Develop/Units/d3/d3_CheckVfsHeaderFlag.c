#include "Develop/DieGildeAddOn/game/game_data.h"

int vfs_ReadData(char* buf, int size, int count, char* stream);
int vfs_ReadByte(void* stream, void* dst);
int vfs_ReadDwordTL(void* stream, void* dst);
#include "Develop/Units/vfs/vfs.h"

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif

/* ADDRESS: GOLDDETL 0x00444d00 */
/* ADDRESS: GOLDDE 0x004506f0 */
char d3_CheckVfsHeaderFlag(char* name)
{
	int v;
	int magic;
	char c;
	char ok;
	void* h;

	ok = 1;
	h = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (h != 0) {
		vfs_ReadData((char*) &magic, 4, 1, h);
		vfs_ReadByte(h, &c);
		vfs_ReadDwordTL(h, &v);
		vfs_ReadByte(h, &c);
		vfs_ReadDwordTL(h, &v);
		vfs_ReadByte(h, &c);
		if (c == 2) {
			vfs_ReadByte(h, &c);
			if ((c & 2) == 2) {
				ok = 0;
			}
		}
		CloseVfsStream(h);
	}
	return ok;
}
