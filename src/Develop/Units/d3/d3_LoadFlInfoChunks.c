#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"

int vfs_ReadData(char* buf, int size, int count, char* stream);

#ifdef REBREW_GOLD
#define READ_DWORD vfs_ReadDword
#else
int vfs_ReadDwordTL(void* a, void* b);
#define READ_DWORD vfs_ReadDwordTL
#endif

/* ADDRESS: GOLD 0x0044f860 */
/* ADDRESS: GOLDTL 0x0044e190 */
/* ADDRESS: GOLDDETL 0x00443e80 */
/* ADDRESS: GOLDDE 0x0044f870 */
void d3_LoadFlInfoChunks(void* magic, int info)
{
	void* h;
	int v;

	h = magic;
	vfs_ReadData((char*) &magic, 4, 1, h);
	if (vfs_ReadStreamToken(h) == 0x2e) {
		READ_DWORD(h, &v);
		d3_DispatchBinaryChunks(h, (int*) d3_FlInfoChunkTable, 7, (void*) info);
	}
}
