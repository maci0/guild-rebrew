#include "Develop/Units/m_alloc/m_alloc.h"
int vfs_ReadDwordTL(void* stream, void* dst);
int vfs_ReadData(char* buf, int size, int count, char* stream);
extern char str_bio_bio_rd_block_quick[23];

/* ADDRESS: GOLDTL 0x004013f0 */
int bio_rd_block_quick(void* inputStream, int* outBuffer)
{
	void* buf;
	void* stream;
	int size;

	stream = inputStream;
	vfs_ReadDwordTL(stream, &size);
	buf = m_alloc(size, str_bio_bio_rd_block_quick);
	*outBuffer = (int) buf;
	vfs_ReadData(buf, size, 1, stream);
	return size;
}
