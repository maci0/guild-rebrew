#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
extern char d3_FlInfoChunkTable[];
int vfs_ReadData(char* buf, int size, int count, char* stream);
int vfs_ReadDwordTL(void* a, void* b);

/* ADDRESS: GOLDTL 0x0044e190 */
/* ADDRESS: GOLDDETL 0x00443e80 */
void d3_LoadFlInfoChunks(void* magic, int info)
{
	void* h;
	int v;

	h = magic;
	vfs_ReadData((char*) &magic, 4, 1, h);
	if (vfs_ReadStreamToken(h) == 0x2e) {
		vfs_ReadDwordTL(h, &v);
		d3_DispatchBinaryChunks(h, (char*) &d3_FlInfoChunkTable, 7, info);
	}
}
