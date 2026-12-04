extern int g_1041d08;
extern char vfs_RootDir[];


int vfs_FindPathNode(int, int);

/* ADDRESS: GOLDDE 0x00440180 */
void d3_SetObjectBasePath(int path)
{
	*&g_1041d08 = vfs_FindPathNode(path, *(int*) &vfs_RootDir);
}
