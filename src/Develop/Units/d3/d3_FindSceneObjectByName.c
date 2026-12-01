extern int d3_FoundSceneObject;
extern int d3_ActiveScene;



void __cdecl d3_VisitSceneObjects(int, int, int, void*, int);
char __cdecl d3_MatchObjectNameCallback(int a1, int a2);

/* ADDRESS: GOLDDE 0x00411620 */
int __cdecl d3_FindSceneObjectByName(int a1, int flags)
{
	d3_FoundSceneObject = 0;
	if (flags & 2) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e0, d3_MatchObjectNameCallback, a1);
		return d3_FoundSceneObject;
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x60, d3_MatchObjectNameCallback, a1);
	return d3_FoundSceneObject;
}
