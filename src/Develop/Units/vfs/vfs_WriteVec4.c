

// Client twin of GOLD's fcn_00401320 (0x401320, 23 B): the client calls
// vfs_WriteInt32 on four consecutive ints; GOLD calls vfs_fwrite once.

#ifdef REBREW_GOLD
void __cdecl vfs_WriteDword(int, int);
#define stream_write vfs_WriteDword
#else
void __cdecl vfs_WriteInt32(int, int);
#define stream_write vfs_WriteInt32
#endif

/* ADDRESS: GOLDDE 0x004012e0 */
void __cdecl vfs_WriteVec4(int stream, int* values)
{
	stream_write(stream, values[0]);
	stream_write(stream, values[1]);
	stream_write(stream, values[2]);
	stream_write(stream, values[3]);
}
