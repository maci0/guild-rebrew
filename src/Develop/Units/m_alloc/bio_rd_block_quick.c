

int vfs_ReadDwordTL(void* stream, void* dst);
void* m_alloc(int, void*);
int vfs_ReadData(char* buf, int size, int count, char* stream);

int bio_rd_block_quick(void* a1, int* out)
{
	void* buf;
	void* stream;
	int size;

	stream = a1;
	vfs_ReadDwordTL(stream, &size);
	buf = m_alloc(size, (void*) 0x675040);
	*out = (int) buf;
	vfs_ReadData(buf, size, 1, stream);
	return size;
}
