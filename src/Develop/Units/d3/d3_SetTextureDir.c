
// d3_SetTextureDir — *(void**)0xfb91b8 = vfs_FindPathNode(a, [0x6333fc]).

int __cdecl vfs_FindPathNode(int, int);

void __cdecl d3_SetTextureDir(int a)
{
	*(void**) 0xfb91b8 = (void*) vfs_FindPathNode(a, *(int*) 0x6333fc);
}
