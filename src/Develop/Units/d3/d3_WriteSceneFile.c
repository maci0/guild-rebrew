#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"
extern char* d3_MegaCamera;
#include "Develop/client_types.h"
extern float d3_SceneFogDistance;
extern int d3_SceneBackgroundColor;
extern VECTOR3 g_633b1c;
extern void* vfs_RootDir;
int vfs_Tfopen(char*, const char*, int);
void vfs_WriteInt(int, unsigned int);
void vfs_WriteCString(int, char*);
void vfs_WriteVec3(int, int*);
void vfs_WriteByte(int, unsigned char);
int d3_GetNextSceneNode(int);
void wr_object(int, int);
struct Event;
void d3_WriteEventTable(int, struct Event*);
void CloseVfsStream(int);

/* ADDRESS: GOLD 0x0044aa10 */
/* ADDRESS: GOLDDE 0x0044aa10 */
void d3_WriteSceneFile(char* path, int supplied)
{
	int stream;
	int node;
	int count;
	int i;
	int k;
	unsigned int* p;

	stream = supplied;
	if (!stream && !(stream = vfs_Tfopen(path, "wb", *(int*) &vfs_RootDir))) {
		return;
	}
	vfs_WriteInt(stream, 0x3a6c00bb);
	vfs_WriteCString(stream, d3_MegaCamera);
	vfs_WriteInt(stream, *(unsigned int*) &d3_SceneFogDistance);
	vfs_WriteVec3(stream, (int*) &d3_SceneAmbientColor);
	vfs_WriteVec3(stream, (int*) &g_633b1c);
	vfs_WriteInt(stream, *(unsigned int*) (d3_ActiveScene + 0xb4));
	vfs_WriteInt(stream, *(unsigned int*) &d3_SceneBackgroundColor);
	vfs_WriteInt(stream, *(unsigned int*) &d3_SceneFogStart);
	vfs_WriteInt(stream, *(unsigned int*) &d3_SceneFogEnd);
	for (k = 0; k < 7; k++) {
		vfs_WriteVec3(stream, (int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[k].a);
		vfs_WriteVec3(stream, (int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[k].b);
		p = (unsigned int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[k].pal[0].f4;
		for (i = 0; i < 6; i++) {
			vfs_WriteInt(stream, p[-1]);
			vfs_WriteInt(stream, p[0]);
			vfs_WriteInt(stream, p[1]);
			p += 3;
		}
	}
	count = 0;
	for (node = (int) d3_ObjectListHead; node != (int) d3_SceneRootSentinel; node = d3_GetNextSceneNode(node)) {
		count++;
	}
	vfs_WriteInt(stream, count);
	node = (int) d3_ObjectListHead;
	while (node != (int) d3_SceneRootSentinel) {
		wr_object(stream, node);
		node = d3_GetNextSceneNode(node);
	}
	vfs_WriteByte(stream, d3_CurrentFloor != 0);
	if (d3_CurrentFloor) {
		d3_SaveFloor((void*) stream, (char*) d3_CurrentFloor);
	}
	d3_WriteEventTable(stream, *(struct Event**) (d3_ActiveScene + 0x3c8));
	if (!supplied) {
		CloseVfsStream(stream);
	}
}
