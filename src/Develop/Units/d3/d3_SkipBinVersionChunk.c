

int vfs_ReadDwordTL(void* stream, void* dst);

void d3_SkipBinVersionChunk(void* stream)
{
	int x;

	x = 0;
	vfs_ReadDwordTL(stream, &x);
}
