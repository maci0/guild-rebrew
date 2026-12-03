
// fcn_0044c510 — *(void**)0xfba940 = vfs_FindPathNode(a, [0x6333fc]).

int __cdecl vfs_FindPathNode(int, int);

extern void* vfs_RootDir;
void __cdecl d3_SetAnimDir(int a)
{
	*(void**) 0xfba940 = (void*) vfs_FindPathNode(a, *(int*) &vfs_RootDir);
}
