

void __cdecl d3_VisitSceneObjects(int, int, int, int, int);

extern int d3_ActiveScene;
void __cdecl d3_VisitSceneMeshesNoop(void)
{
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, 0x42e3c0, 0);
}
