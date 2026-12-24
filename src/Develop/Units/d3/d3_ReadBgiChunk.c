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
