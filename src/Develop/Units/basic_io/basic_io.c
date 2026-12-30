/* clang-format off */
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
/* clang-format on */

#if defined(REBREW_GOLD)
#define stream_write bio_wr_int
#else
#define stream_write vfs_WriteInt32
#endif

int vfs_fread(char* buffer, int size, int count, char* stream);
int vfs_fseek(char* stream, int offset, int origin);
void vfs_WriteInt32(int stream, int value);
void bio_wr_int(int stream, int value);

/* ADDRESS: GOLDTL 0x00401180 */
/* ADDRESS: GOLDDETL 0x00401180 */
/* ADDRESS: GOLD 0x00401180 */
/* ADDRESS: GOLDDE 0x00401180 */
int bio_rd_byte(void* stream, void* destination)
{
	return vfs_fread(destination, 1, 1, stream);
}

/* ADDRESS: GOLDTL 0x004011a0 */
/* ADDRESS: GOLDDETL 0x004011a0 */
/* ADDRESS: GOLD 0x004011a0 */
/* ADDRESS: GOLDDE 0x004011a0 */
void bio_rd_string(void* stream, char* text)
{
	char* cursor;

	cursor = text - 1;
	do {
		bio_rd_byte(stream, cursor + 1);
		cursor = cursor + 1;
	} while (*cursor != 0);
}

/* ADDRESS: GOLD 0x004011d0 */
/* ADDRESS: GOLDTL 0x004011d0 */
/* ADDRESS: GOLDDETL 0x004011d0 */
/* ADDRESS: GOLDDE 0x004011d0 */
int bio_rd_int(void* stream, void* destination)
{
	return vfs_fread(destination, 4, 1, stream);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004011f0 */
int vfs_ReadDwordTL(void* stream, void* destination)
{
	return vfs_fread(destination, 4, 1, stream);
}

#endif
/* ADDRESS: GOLD 0x004011f0 */
/* ADDRESS: GOLDTL 0x00401210 */
/* ADDRESS: GOLDDETL 0x004011f0 */
/* ADDRESS: GOLDDE 0x004011f0 */
void bio_wr_byte(int stream, int value)
{
	vfs_fwrite(&value, 1, 1, (char*) stream);
}

/* ADDRESS: GOLDDETL 0x00401210 */
/* ADDRESS: GOLD 0x00401210 */
/* ADDRESS: GOLDTL 0x00401230 */
/* ADDRESS: GOLDDE 0x00401210 */
void bio_wr_string(int stream, char* text)
{
	vfs_fwrite(text, strlen(text) + 1, 1, (char*) stream);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00401260 */
void vfs_WriteInt32(int stream, int value)
{
	vfs_fwrite(&value, 4, 1, (char*) stream);
}
#endif

#if defined(REBREW_GOLDDE)
/* The German link places this writer before the vector readers. */
/* ADDRESS: GOLDDE 0x00401240 */
void bio_wr_int(int stream, int value)
{
	vfs_fwrite(&value, 4, 1, (char*) stream);
}

#endif

/* ADDRESS: GOLDDETL 0x00401240 */
/* ADDRESS: GOLD 0x00401240 */
/* ADDRESS: GOLDTL 0x00401280 */
/* ADDRESS: GOLDDE 0x00401260 */
void bio_rd_vec(void* stream, void* dst)
{
	bio_rd_int(stream, dst);
	bio_rd_int(stream, (char*) dst + 4);
	bio_rd_int(stream, (char*) dst + 8);
}

/* ADDRESS: GOLDDETL 0x00401270 */
/* ADDRESS: GOLD 0x00401270 */
/* ADDRESS: GOLDTL 0x004012b0 */
/* ADDRESS: GOLDDE 0x00401290 */
void bio_rd_vec4(void* stream, void* dst)
{
	bio_rd_int(stream, dst);
	bio_rd_int(stream, (char*) dst + 4);
	bio_rd_int(stream, (char*) dst + 8);
	bio_rd_int(stream, (char*) dst + 0xc);
}

/* ADDRESS: GOLD 0x4012b0 */
/* ADDRESS: GOLDDETL 0x004012b0 */
/* ADDRESS: GOLDTL 0x004012f0 */
/* ADDRESS: GOLDDE 0x004012d0 */
void bio_wr_vec(int stream, int* values)
{
	stream_write(stream, values[0]);
	stream_write(stream, values[1]);
	stream_write(stream, values[2]);
}

/* ADDRESS: GOLDDETL 0x004012e0 */
/* ADDRESS: GOLD 0x004012e0 */
/* ADDRESS: GOLDTL 0x00401320 */
/* ADDRESS: GOLDDE 0x00401300 */
void bio_wr_vec4(int stream, int* values)
{
	stream_write(stream, values[0]);
	stream_write(stream, values[1]);
	stream_write(stream, values[2]);
	stream_write(stream, values[3]);
}

#if defined(REBREW_GOLDDETL)
void vfs_WriteInt32(int stream, int value)
{
	vfs_fwrite(&value, 4, 1, (char*) stream);
}
#endif

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x00401320 */
/* ADDRESS: GOLDDETL 0x00401320 */
/* ADDRESS: GOLDTL 0x00401360 */
void bio_wr_int(int stream, int value)
{
	vfs_fwrite(&value, 4, 1, (char*) stream);
}

#endif

#if !defined(REBREW_GOLD)
void bio_wr_buffer(int stream, int size, int buf)
{
	bio_wr_int(stream, size);
	vfs_fwrite((void*) buf, size, 1, (char*) stream);
}

/* ADDRESS: GOLDTL 0x004013b0 */
int bio_rd_buffer(void* inputStream, int* outBuffer, void* allocationTag)
{
	void* buffer;
	void* stream;
	int size;

	stream = inputStream;
	vfs_ReadDwordTL(stream, &size);
	buffer = m_alloc(size, allocationTag);
	*outBuffer = (int) buffer;
	vfs_fread(buffer, size, 1, stream);
	return size;
}

/* ADDRESS: GOLDTL 0x004013f0 */
int bio_rd_block_quick(void* inputStream, int* outBuffer)
{
	void* buf;
	void* stream;
	int size;

	stream = inputStream;
	vfs_ReadDwordTL(stream, &size);
	buf = m_alloc(size, "bio:bio_rd_block_quick");
	*outBuffer = (int) buf;
	vfs_fread(buf, size, 1, stream);
	return size;
}

#endif
/* ADDRESS: GOLDDETL 0x00401340 */
/* ADDRESS: GOLD 0x00401340 */
/* ADDRESS: GOLDTL 0x00401430 */
/* ADDRESS: GOLDDE 0x00401340 */
int bio_wr_array(int stream, int size, int count, int buffer)
{
	bio_wr_int(stream, count);
	bio_wr_int(stream, size);
	return vfs_fwrite((void*) buffer, size, count, (char*) stream);
}

#if !defined(REBREW_GOLD)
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
		err_Inform("bio_rd_array_debug: Tried to load invalid array-sizes...");
		return 0;
	}
	*array_out = m_alloc(element_size * expected_count, tag);
	vfs_fread(*array_out, expected_count, element_size, stream);
	return element_size;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00401380 */
/* ADDRESS: GOLDDE 0x00401380 */
int bio_rd_array_quick(void* inputStream, int count, void** arrayOut)
{
	void* stream;
	int storedCount;

	stream = inputStream;
	bio_rd_int(stream, &inputStream);
	bio_rd_int(stream, &storedCount);
	if (storedCount != count) {
		vfs_fseek(stream, storedCount * *(int*) &inputStream, 1);
		*arrayOut = 0;
		err_Inform("bio_rd_array_quick: Tried to load invalid array-sizes...");
		return 0;
	}
	*arrayOut = m_alloc(*(int*) &inputStream * count, "bio:bio_rd_array_quick");
	vfs_fread(*arrayOut, count, *(int*) &inputStream, stream);
	return *(int*) &inputStream;
}
#else
/* ADDRESS: GOLDTL 0x00401500 */
/* ADDRESS: GOLDDETL 0x00401380 */
int bio_rd_array_quick(void* inputStream, int count, void** arrayOut)
{
	int size;
	int storedCount;

	vfs_ReadDwordTL(inputStream, &size);
	vfs_ReadDwordTL(inputStream, &storedCount);
	if (storedCount != count) {
		vfs_fseek(inputStream, storedCount * size, 1);
		*arrayOut = 0;
		err_Inform("bio_rd_array_quick: Tried to load invalid array-sizes...");
		return 0;
	}
	*arrayOut = m_alloc(size * count, "bio:bio_rd_array_quick");
	vfs_fread(*arrayOut, count, size, inputStream);
	return size;
}
#endif
