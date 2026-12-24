#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"

/* SIZE 0x3cc */
typedef struct {
	char p0[0xb4];
	int xb4;
	char pb8[0x310];
	int x3c8;
} SCENE_CONFIG;

extern int d3_MegaCamera;
extern void* vfs_RootDir;

void* vfs_Tfopen(const char* name, const char* mode, void* root);
int CloseVfsStream(void* stream);
void vfs_WriteInt(void*, int);
void vfs_WriteCString(void*, int);
void vfs_WriteVec3(void*, VECTOR3*);
void vfs_WriteByte(void*, char);
void d3_WriteEventTable(void*, int);
#ifdef REBREW_GOLD
extern float d3_SceneFogDistance;
extern int d3_SceneBackgroundColor;
extern VECTOR3 g_633b1c;
char* d3_GetNextSceneNode(char*);
void wr_object(void*, char*);
/* Gold writes integers and floats with one function. */
#define WRITE_FLOAT ((void (*)(void*, float)) vfs_WriteInt)
#define LIGHTING_VEC g_633b1c
#define FOG_DISTANCE d3_SceneFogDistance
#define FOG_COLOR d3_SceneBackgroundColor
#define NEXT_NODE d3_GetNextSceneNode
#define WRITE_NODE wr_object
#define LIST_END d3_SceneRootSentinel
#else
extern VECTOR3 d3_SceneLightingVec;
void vfs_WriteInt32(void*, float);
char* d3_NextVisibleSceneNode(char*);
void d3_WriteSceneNodeTree(void*, char*);
#define WRITE_FLOAT vfs_WriteInt32
#define LIGHTING_VEC d3_SceneLightingVec
#define FOG_DISTANCE 0.0f
#define FOG_COLOR d3_FogColor
#define NEXT_NODE d3_NextVisibleSceneNode
#define WRITE_NODE d3_WriteSceneNodeTree
#define LIST_END d3_SceneObjectSentinel
#endif
#define LIGHTING_PRESET ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)

/* ADDRESS: GOLD 0x0044aa10 */
/* ADDRESS: GOLDDE 0x0044aa10 */
/* ADDRESS: GOLDTL 0x00446f70 */
/* ADDRESS: GOLDDETL 0x0043e6f0 */
void d3_SaveScene(const char* name, void* stream)
{
	void* s;
	char* p;
	int n;
	int i;
	int k;

	s = stream;
	if (s == 0) {
		s = vfs_Tfopen(name, "wb", vfs_RootDir);
		if (s == 0) {
			return;
		}
	}
	vfs_WriteInt(s, 0x3a6c00bb);
	vfs_WriteCString(s, d3_MegaCamera);
	WRITE_FLOAT(s, FOG_DISTANCE);
	vfs_WriteVec3(s, &d3_SceneAmbientColor);
	vfs_WriteVec3(s, &LIGHTING_VEC);
	vfs_WriteInt(s, ((SCENE_CONFIG*) d3_ActiveScene)->xb4);
	vfs_WriteInt(s, FOG_COLOR);
	WRITE_FLOAT(s, d3_SceneFogStart);
	WRITE_FLOAT(s, d3_SceneFogEnd);
	for (i = 0; i < 7; i++) {
		vfs_WriteVec3(s, (VECTOR3*) &LIGHTING_PRESET[i].a);
		vfs_WriteVec3(s, (VECTOR3*) &LIGHTING_PRESET[i].b);
		for (k = 0; k < 6; k++) {
			vfs_WriteInt(s, LIGHTING_PRESET[i].pal[k].color);
			WRITE_FLOAT(s, LIGHTING_PRESET[i].pal[k].f4);
			WRITE_FLOAT(s, LIGHTING_PRESET[i].pal[k].f8);
		}
	}
	n = 0;
	for (p = d3_ObjectListHead; p != LIST_END; p = NEXT_NODE(p)) {
		n++;
	}
	vfs_WriteInt(s, n);
	for (p = d3_ObjectListHead; p != LIST_END; p = NEXT_NODE(p)) {
		WRITE_NODE(s, p);
	}
	vfs_WriteByte(s, d3_CurrentFloor != 0);
	if (d3_CurrentFloor != 0) {
		d3_SaveFloor(s, (char*) d3_CurrentFloor);
	}
	d3_WriteEventTable(s, ((SCENE_CONFIG*) d3_ActiveScene)->x3c8);
	if (stream == 0) {
		CloseVfsStream(s);
	}
}
