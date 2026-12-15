#include "Develop/Units/m_alloc/m_alloc.h"
extern int vfs_ReadDwordTL(void* stream, void* dst);
extern int vfs_ReadData(char* buf, int size, int count, char* stream);

/* ADDRESS: GOLDTL 0x004013b0 */
int bio_rd_buffer(void* inputStream, int* outBuffer, void* allocationTag)
{
	void* p;
	void* stream;
	int size;

	stream = inputStream;
	vfs_ReadDwordTL(stream, &size);
	p = m_alloc(size, allocationTag);
	*outBuffer = (int) p;
	vfs_ReadData(p, size, 1, stream);
	return size;
}
