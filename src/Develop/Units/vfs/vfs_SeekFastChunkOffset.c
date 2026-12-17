/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

extern char str_rb[3];
int vfs_ReadData(char* buf, int size, int count, char* stream);
int vfs_ReadStreamToken(void* h);
int vfs_ReadDwordTL(void* a, void* x);
int vfs_fseek(char* s, int off, int whence);

/* ADDRESS: GOLDTL 0x0044f010 */
int vfs_SeekFastChunkOffset(char* a1)
{
	char* stream;
	int local[2];
	int result;
	int marker;

	stream = vfs_Tfopen(a1, str_rb, vfs_RootDir);
	if (stream == 0) {
		return -1;
	}
	vfs_ReadData((char*) &local[1], 4, 1, stream);
	for (;;) {
		result = vfs_TellStream(stream);
		marker = vfs_ReadStreamToken(stream);
		if (marker == 0x2d) {
			vfs_ReadDwordTL(stream, &a1);
			vfs_ReadDwordTL(stream, &local[0]);
			if (local[0] == 0xfab50005) {
				CloseVfsStream(stream);
				return result;
			}
			vfs_fseek(stream, a1 - 4, 1);
		}
		else if (marker == 0x2b) {
			CloseVfsStream(stream);
			return -1;
		}
		else {
			vfs_ReadDwordTL(stream, &a1);
			vfs_fseek(stream, a1, 1);
		}
	}
}
