int vfs_ReadDwordTL(void* stream, void* dst);
extern void* m_alloc(unsigned int size, const char* tag);
int vfs_ReadData(char* buf, int size, int count, char* stream);

/* ADDRESS: GOLDTL 0x004013b0 */
int bio_rd_buffer(void* a1, int* outBuffer, void* a3)
{
	void* p;
	void* stream;
	int size;

	stream = a1;
	vfs_ReadDwordTL(stream, &size);
	p = m_alloc(size, a3);
	*outBuffer = (int) p;
	vfs_ReadData(p, size, 1, stream);
	return size;
}
