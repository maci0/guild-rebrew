extern int d3_UniverseStateFlags;
extern int d3_CurrentContextIndex;
extern int d3_ActiveScene;
extern int d3_CurrentTick;
extern int d3_CurrentFloor;
extern int g_633df8;

int sprintf(char* buf, const char* fmt, ...);
void d3_InitFloorGeometryBuffers(int a);
void d3_TraverseSceneObjects(int a, int b, int c, void* cb);
void d3_InflateObject(int object);
void d3sm_Rebuild(int a, int b);
/* ADDRESS: GOLD 0x0043deb0 */
/* ADDRESS: GOLDDE 0x0043deb0 */
char d3_InitUniverse(int flags)
{
	char buf[256];

	sprintf(
		buf,
		"iu %i %s (%i df: %i) -> %i",
		d3_CurrentTick,
		d3_ActiveScene,
		d3_CurrentContextIndex,
		d3_UniverseStateFlags,
		flags
	);

	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		d3_InitFloorGeometryBuffers(d3_CurrentFloor);
	}

	if ((flags & 1) != 0) {
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1ff, (void*) d3_InflateObject);
	}

	d3_UniverseStateFlags = ~flags & 3;

	if (d3_UniverseStateFlags == 0 && g_633df8 != 0 && d3_CurrentFloor == 0) {
		d3sm_Rebuild(g_633df8, 0);
	}

	return 1;
}
