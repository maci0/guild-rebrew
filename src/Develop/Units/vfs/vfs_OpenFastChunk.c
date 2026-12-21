#include "Develop/DieGildeAddOn/game/game_data.h"

int vfs_ReadData(char* buf, int size, int count, char* stream);
int vfs_ReadStreamToken(void*);
int vfs_ReadDwordTL(void* stream, void* dst);
int vfs_fseek(void*, int, int);
#include "Develop/Units/vfs/vfs.h"
extern char str_rb[3];

#if defined(REBREW_GOLD)
/* GOLD 0x4507dc/0x4507e7/0x45081a call 0x4011d0 (vfs_ReadDword), not 0x4011f0. */
#define vfs_ReadDwordTL vfs_ReadDword
#endif
#define FAST_CHUNK_MODE str_rb
#define FAST_CHUNK_ROOT vfs_RootDir

/* ADDRESS: GOLDDETL 0x00444db0 */
/* ADDRESS: GOLDDE 0x004507a0 */
void* vfs_OpenFastChunk(char* asset_path)
{
	int file_header_dword;
	int chunk_id;
	int chunk_payload_size;
	int stream_token;
	void* stream;

	stream = vfs_Tfopen(asset_path, FAST_CHUNK_MODE, FAST_CHUNK_ROOT);
	if (stream == 0) {
		return 0;
	}
	vfs_ReadData((char*) &file_header_dword, 4, 1, stream);
	for (;;) {
		stream_token = vfs_ReadStreamToken(stream);
		if (stream_token == 0x2d) {
			vfs_ReadDwordTL(stream, &chunk_payload_size);
			vfs_ReadDwordTL(stream, &chunk_id);
			if (chunk_id == 0xfab50005) {
				return stream;
			}
			vfs_fseek(stream, chunk_payload_size - 4, 1);
		}
		else {
			if (stream_token == 0x2b) {
				CloseVfsStream(stream);
				return 0;
			}
			vfs_ReadDwordTL(stream, &chunk_payload_size);
			vfs_fseek(stream, chunk_payload_size, 1);
		}
	}
}
