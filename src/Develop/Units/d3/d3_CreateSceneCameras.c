extern int d3_MegaCamera;
extern char* d3_TopViewCamera;
extern char* d3_FrontViewCamera;
extern char* d3_SideViewCamera;
extern char d3_EditorModeEnabled;
extern char s_67a9ac[];
extern char s_67a9c4[];
extern char s_67a9bc[];
extern char s_67a9b4[];

char* __cdecl d3_SpawnObject(int kind, char* name);
void __cdecl d3_SetNodePositionXYZ(char* o, float x, float y, float z);
void __cdecl d3_SetObjectEulerRotation(char* o, float x, float y, float z);
void __cdecl d3_RegisterSceneObjectTl(char* o);

#if defined(REBREW_GOLD)
#define CAM_VIS_OFF 0x211
#define CAM_VIS_MASK 0xfd
#else
#define CAM_VIS_OFF 0x214
#define CAM_VIS_MASK 0x7f
#endif

/* ADDRESS: GOLDTL 0x00444040 */
/* ADDRESS: GOLDDE 0x0043c320 */
void __cdecl d3_CreateSceneCameras(void)
{
	(*(char**)&d3_MegaCamera) = d3_SpawnObject(3, s_67a9ac);
	d3_SetNodePositionXYZ((*(char**)&d3_MegaCamera), 0.0f, 0.0f, -256.0f);
	d3_SetObjectEulerRotation((*(char**)&d3_MegaCamera), 0.0f, 0.0f, 0.0f);
	d3_RegisterSceneObjectTl((*(char**)&d3_MegaCamera));
	if (d3_EditorModeEnabled != 0) {
		d3_TopViewCamera = d3_SpawnObject(3, s_67a9c4);
		d3_SetNodePositionXYZ(d3_TopViewCamera, 0.0f, 256.0f, 0.0f);
		d3_SetObjectEulerRotation(d3_TopViewCamera, -1.5707964f, 0.0f, 0.0f);
		d3_RegisterSceneObjectTl(d3_TopViewCamera);
		d3_TopViewCamera[CAM_VIS_OFF] &= CAM_VIS_MASK;
		d3_FrontViewCamera = d3_SpawnObject(3, s_67a9bc);
		d3_SetNodePositionXYZ(d3_FrontViewCamera, 0.0f, 0.0f, -256.0f);
		d3_SetObjectEulerRotation(d3_FrontViewCamera, 0.0f, 0.0f, 0.0f);
		d3_RegisterSceneObjectTl(d3_FrontViewCamera);
		d3_FrontViewCamera[CAM_VIS_OFF] &= CAM_VIS_MASK;
		d3_SideViewCamera = d3_SpawnObject(3, s_67a9b4);
		d3_SetNodePositionXYZ(d3_SideViewCamera, 256.0f, 0.0f, 0.0f);
		d3_SetObjectEulerRotation(d3_SideViewCamera, 0.0f, 1.5707964f, 0.0f);
		d3_RegisterSceneObjectTl(d3_SideViewCamera);
		d3_SideViewCamera[CAM_VIS_OFF] &= CAM_VIS_MASK;
	}
}
