extern int g_10405cc;
extern char vfs_RootDir[];


int vfs_FindPathNode(int, int);

/* ADDRESS: GOLDDE 0x00451010 */
void d3_SetTextureRootPath(int path)
{
	*&g_10405cc = vfs_FindPathNode(path, *(int*) &vfs_RootDir);
}
