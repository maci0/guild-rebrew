#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
extern char d3_FlInfoChunkTable[];
/* clang-format on */
int vfs_ReadData(void* buf, int size, int count, void* stream);
int d3_DispatchBinaryChunks(void* stream, void* table, int kind, int extra);

/* ADDRESS: GOLD 0x0044f860 */
/* ADDRESS: GOLDDE 0x0044f870 */
void d3_LoadFlInfoChunks(void* stream, int value)
{
	void* saved;
	int field;

	saved = stream;
	vfs_ReadData(&stream, 4, 1, saved);
	if (vfs_ReadStreamToken(saved) == 0x2e) {
		vfs_ReadDword(saved, &field);
		d3_DispatchBinaryChunks(saved, (char*) d3_FlInfoChunkTable, 7, value);
	}
}
#else
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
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
#endif
