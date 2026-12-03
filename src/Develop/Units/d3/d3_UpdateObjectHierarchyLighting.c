void __cdecl d3_UpdateObjectLighting(void);

// d3_UpdateObjectHierarchyLighting — if(a) d3_VisitSceneNodes([a+0x208], a, 0x240, 0x453270).

int __cdecl d3_VisitSceneNodes(int, int, int, int);

void __cdecl d3_UpdateObjectHierarchyLighting(char* a)
{
	if (a != 0) {
		d3_VisitSceneNodes(*(int*) (a + 0x208), (int) a, 0x240, (int) d3_UpdateObjectLighting);
	}
}
