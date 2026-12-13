#include <stdio.h>

int toupper(int);
int inflateInit2_(void*, int, const char*, int);
int deflateInit2_(void*, int, int, int, int, int, const char*, int);
unsigned int crc32(unsigned int, const unsigned char*, unsigned int);
/* Native Gold memory-stream pool, counter and helper entries. */
#define VFS_CLIENT_GZIP_MAGIC_1F 0x5f9004
#define VFS_CLIENT_GZIP_MAGIC_8B 0x5f9008
#define vfs_StreamPool ((void *)0x633404)
#define vfs_OpenStreamCount (*(int *)0x63340c)
#define m_PoolAlloc ((void *(*)(void *, int, int))0x422a20)
#define m_pool_free ((void (*)(void *, void *))0x422b30)

typedef struct {
	unsigned char read : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char compressed : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} vfs_mode_bits_tl;

/* Inferred name: opens a plain or compressed stream over a memory buffer. */
void* vfs_OpenMemoryStream(unsigned char* buf, unsigned int size, char* mode_flags)
{
	char* stream;
	char* path_cursor;
	void* result;
	int mode14;
	int read_arg;
	int comp_arg;
	unsigned char mode13;
	unsigned char mode18;
	unsigned char stream_flags;
	unsigned char read_flag;
	unsigned char magic_byte;

	result = 0;
	*(unsigned char*) &mode14 = 1;
	mode18 = 1;
	mode13 = 1;
	if (buf == 0 || size <= 0) {
		goto done;
	}
	for (path_cursor = mode_flags; *path_cursor != 0; path_cursor++) {
		switch (toupper(*path_cursor)) {
		case 'N':
			mode18 = 0;
			mode13 = 0;
			break;
		case 'R':
			*(unsigned char*) &mode14 = 1;
			break;
		case 'W':
			*(unsigned char*) &mode14 = 0;
			break;
		case 'Z':
			mode18 = 1;
			mode13 = 0;
			break;
		default:
			break;
		}
	}
	stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
	read_flag = *(unsigned char*) &mode14;
	stream_flags = ((*(unsigned char*) (stream + 0x13c) & 0xeb) | 0x22);
	if (read_flag != 0) {
		*(unsigned char*) (stream + 0x13c) = stream_flags;
		if (mode13 != 0) {
			if (size <= 10) {
				mode18 = 0;
			}
			else if (buf[0] == *(int*) VFS_CLIENT_GZIP_MAGIC_1F && buf[1] == *(int*) VFS_CLIENT_GZIP_MAGIC_8B) {
				mode18 = 1;
				goto inflate_setup;
			}
			else {
				mode18 = 0;
			}
		}
		else if (mode18 != 0) {
			goto inflate_setup;
		}
		*(unsigned char**) (stream + 0x100) = buf;
		*(unsigned int*) (stream + 0x104) = size;
		*(int*) (stream + 0x108) = 0;
		goto finalize;
	inflate_setup:
		*(unsigned char**) (stream + 0x100) = buf + 10;
		*(unsigned int*) (stream + 0x104) = size - 10;
		*(int*) (stream + 0x10c) = 0;
		*(int*) (stream + 0x110) = 0;
		*(int*) (stream + 0x120) = 0;
		*(int*) (stream + 0x124) = 0;
		if (inflateInit2_(stream + 0x100, -0xf, "1.1.3", 0x38) == 0) {
			goto finalize;
		}
		goto cleanup;
	}
	*(unsigned char*) (stream + 0x13c) = stream_flags;
	if (mode18 != 0) {
		if (size < 0x12) {
			goto cleanup;
		}
		magic_byte = *(unsigned char*) VFS_CLIENT_GZIP_MAGIC_1F;
		buf[0] = magic_byte;
		buf[1] = *(unsigned char*) VFS_CLIENT_GZIP_MAGIC_8B;
		buf[2] = 8;
		buf[8] = 0;
		buf[7] = 0;
		buf[6] = 0;
		buf[5] = 0;
		buf[4] = 0;
		buf[3] = 0;
		buf[9] = 0xb;
		*(unsigned char**) (stream + 0x100) = 0;
		*(unsigned int*) (stream + 0x104) = 0;
		*(unsigned char**) (stream + 0x10c) = buf + 10;
		*(unsigned int*) (stream + 0x110) = size - 10;
		*(int*) (stream + 0x120) = 0;
		*(int*) (stream + 0x124) = 0;
		*(int*) (stream + 0x138) = crc32(0, 0, 0);
		if (deflateInit2_((stream + 0x100), -1, 8, -0xf, 8, 0, "1.1.3", 0x38) != 0) {
			goto cleanup;
		}
		*(int*) (stream + 0x114) = 0xa;
	}
	else {
		*(unsigned char**) (stream + 0x10c) = buf;
		*(unsigned int*) (stream + 0x110) = size;
		*(int*) (stream + 0x114) = 0;
	}
finalize:
	read_arg = (unsigned char) mode14;
	comp_arg = (unsigned char) mode18;
	vfs_OpenStreamCount++;
	((vfs_mode_bits_tl*) (stream + 0x13c))->read = *(unsigned char*) &mode14;
	((vfs_mode_bits_tl*) (stream + 0x13c))->compressed = mode18;
	sprintf(stream, "0x%08X -> length: %u, read: %u compressed: %u", buf, size, read_arg, comp_arg);
	result = stream;
done:
	return result;
cleanup:
	m_pool_free(vfs_StreamPool, stream);
	result = 0;
	goto done;
}

