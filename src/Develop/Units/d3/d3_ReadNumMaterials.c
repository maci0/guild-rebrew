extern void vfs_ReadDwordTL(void* p, void* field);
extern void* m_alloc(int size, void* pool);
extern char str_d3_io_b_BGIMaterialBuffer;

/* ADDRESS: GOLDTL 0x0044dcf0 */
/* ADDRESS: GOLDDETL 0x00443a30 */
/* ADDRESS: GOLDDE 0x0044f420 */
/* ADDRESS: GOLD 0x0044f3c0 */
void d3_ReadNumMaterials(void* p, char* obj)
{
	int count;

	vfs_ReadDwordTL(p, obj + 0xc);
	count = *(int*) (obj + 0xc);
	*(int*) (obj + 8) = 0;
	if (count > 0) {
		*(void**) (obj + 0x10) = m_alloc(count * 224, &str_d3_io_b_BGIMaterialBuffer);
	}
}
