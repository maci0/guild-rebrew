extern int vfs_RootDir;




typedef struct VFS_FILE VFS_FILE;
typedef struct VFS_DIR VFS_DIR;
VFS_FILE* __cdecl vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);

/* ADDRESS: GOLDDE 0x00401090 */
int __cdecl vfs_FileExists(int a)
{
	return vfs_LookupPath((char*) a, (VFS_DIR*) vfs_RootDir, (VFS_DIR**) &a) != 0;
}
