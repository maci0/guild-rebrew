/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0044d7e0 */
/* ADDRESS: GOLDDETL 0x00443530 */
/* ADDRESS: GOLDDE 0x0044ef10 */
void d3_DispatchBinaryChunks(void* stream, int* table, int kind, void* extra)
{
	int* rec;
	int idx;
	int token;

	token = vfs_ReadStreamToken(stream);
	if (token != 0x27) {
		do {
			if (token == 0x2f) {
				break;
			}
			if (token == 0x2b) {
				break;
			}
			if (token == 0x28) {
				idx = FindTableEntryIndex(0x28, table, kind);
				if (idx != 0x27) {
					if (table[idx * 3 + 1] != 0) {
						((void (*)(void*, void*)) table[idx * 3 + 1])(stream, extra);
					}
				}
				break;
			}
			idx = FindTableEntryIndex(token, table, kind);
			if (idx != 0x27) {
				rec = table + idx * 3;
				if (rec[1] != 0 && rec[2] == 0) {
					((void (*)(void*, void*)) rec[1])(stream, extra);
				}
				else {
					int r2;

					r2 = rec[2];
					d3_BinaryChunkDepth++;
					if (r2 == 0) {
						d3_DispatchBinaryChunks(stream, table, kind, extra);
					}
					else {
						d3_DispatchBinaryChunks(stream, (int*) rec[1], rec[2], extra);
					}
				}
			}
			token = vfs_ReadStreamToken(stream);
		} while (token != 0x27);
	}
	d3_BinaryChunkDepth--;
}
