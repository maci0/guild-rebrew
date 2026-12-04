

void vfs_WriteInt(int, int);
void vfs_fwrite(int, int, int, int);

void bio_wr_buffer(int stream, int size, int buf)
{
	vfs_WriteInt(stream, size);
	vfs_fwrite(buf, size, 1, stream);
}
