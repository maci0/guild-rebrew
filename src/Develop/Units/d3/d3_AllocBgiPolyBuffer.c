#if defined(REBREW_GOLD)
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f680 */
/* ADDRESS: GOLDDE 0x0044f6b0 */
void d3_AllocBgiPolyBuffer(void* stream, char* object)
{
	int* count;

	count = (int*) (object + 0x14);
	vfs_ReadDword(stream, count);
	if (*count > 0 && *(void**) (object + 0x20) == 0) {
		*(int*) (object + 0x18) = 0;
		*(int*) (object + 0x1c) = 0;
		*(void**) (object + 0x20) = m_alloc(0xe0000, "d3_io_b:BGIPolyBuffer");
	}
}
#else
int vfs_ReadDwordTL(void* a, void* b);
void* m_alloc(int size, char* tag);

/* ADDRESS: GOLDTL 0x0044dfb0 */
/* ADDRESS: GOLDDETL 0x00443cc0 */
void d3_AllocBgiPolyBuffer(void* a, char* s)
{
	int* n;

	n = (int*) (s + 0x14);
	vfs_ReadDwordTL(a, n);
	if (*n > 0 && *(void**) (s + 0x20) == 0) {
		*(int*) (s + 0x18) = 0;
		*(int*) (s + 0x1c) = 0;
		*(void**) (s + 0x20) = m_alloc(0xe0000, "d3_io_b:BGIPolyBuffer");
	}
}
#endif
