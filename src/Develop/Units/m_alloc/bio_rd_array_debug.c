

int vfs_ReadDwordTL(void* f, void* x);
int vfs_fseek(char* f, int off, int whence);
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/m_alloc/m_alloc.h"
int vfs_ReadData(char* buf, int size, int count, char* f);

/* ADDRESS: GOLDTL 0x00401470 */
int bio_rd_array_debug(void* f, int count, void** out, const char* tag)
{
	int size;
	int n;

	vfs_ReadDwordTL(f, &size);
	vfs_ReadDwordTL(f, &n);
	if (n != count) {
		vfs_fseek(f, n * size, 1);
		*out = 0;
		ReportClientMessage("array count mismatch");
		return 0;
	}
	*out = m_alloc(size * count, tag);
	vfs_ReadData(*out, count, size, f);
	return size;
}
