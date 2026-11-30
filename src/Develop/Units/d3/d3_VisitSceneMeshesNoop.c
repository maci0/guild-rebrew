

void __cdecl d3_VisitSceneObjects(int, int, int, int, int);

void __cdecl d3_VisitSceneMeshesNoop(void)
{
	d3_VisitSceneObjects(*(int*) 0x67a370, 0, 0x40, 0x42e3c0, 0);
}
