

int vfs_ReadDwordTL(void* f, void* x);
int vfs_fseek(char* f, int off, int whence);
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/m_alloc/m_alloc.h"
int vfs_ReadData(char* buf, int size, int count, char* f);

/* ADDRESS: GOLDTL 0x00401470 */
int bio_rd_array_debug(void* stream, int expected_count, void** array_out, const char* tag)
{
	int element_size;
	int stored_count;

	vfs_ReadDwordTL(stream, &element_size);
	vfs_ReadDwordTL(stream, &stored_count);
	if (stored_count != expected_count) {
		vfs_fseek(stream, stored_count * element_size, 1);
		*array_out = 0;
		ReportMessage("bio_rd_array_debug: Tried to load invalid array-sizes...");
		return 0;
	}
	*array_out = m_alloc(element_size * expected_count, tag);
	vfs_ReadData(*array_out, expected_count, element_size, stream);
	return element_size;
}
