/* SIZE 0xc */
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef VECTOR3 Vec3;
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* SIZE 0xc */
typedef struct {
	int color;
	float f4;
	float f8;
} Pal;

/* SIZE 0x60 */
typedef struct {
	Vec3 a;
	Vec3 b;
	Pal pal[6];
} Slot;

/* SIZE 0x3cc */
typedef struct {
	char p0[0xb4];
	int xb4;
	char pb8[0x310];
	int x3c8;
} Cfg;

extern int d3_MegaCamera;
extern VECTOR3 d3_SceneLightingVec;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern float d3_SceneFogStart;
extern float d3_SceneFogEnd;
extern char d3_CurrentLightingPreset[];

void* vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
void vfs_WriteInt(void*, int);
void vfs_WriteCString(void*, int);
void vfs_WriteInt32(void*, float);
void vfs_WriteVec3(void*, Vec3*);
void vfs_WriteByte(void*, char);
void* d3_NextVisibleSceneNode(void*);
void d3_WriteEventTable(void*, int);
/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00446f70 */
/* ADDRESS: GOLDDETL 0x0043e6f0 */
void d3_SaveScene(const char* name, void* stream)
{
	void* s;
	void* p;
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
	vfs_WriteInt32(s, 0.0f);
	vfs_WriteVec3(s, &d3_SceneAmbientColor);
	vfs_WriteVec3(s, &d3_SceneLightingVec);
	vfs_WriteInt(s, ((Cfg*) d3_ActiveScene)->xb4);
	vfs_WriteInt(s, d3_FogColor);
	vfs_WriteInt32(s, d3_SceneFogStart);
	vfs_WriteInt32(s, d3_SceneFogEnd);
	for (i = 0; i < 7; i++) {
		vfs_WriteVec3(s, (Vec3*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a);
		vfs_WriteVec3(s, (Vec3*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b);
		for (k = 0; k < 6; k++) {
			vfs_WriteInt(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].color);
			vfs_WriteInt32(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f4);
			vfs_WriteInt32(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f8);
		}
	}
	n = 0;
	for (p = (d3_ObjectListHead); p != &(*d3_SceneObjectSentinel); p = d3_NextVisibleSceneNode(p)) {
		n++;
	}
	vfs_WriteInt(s, n);
	for (p = (d3_ObjectListHead); p != &(*d3_SceneObjectSentinel); p = d3_NextVisibleSceneNode(p)) {
		d3_WriteSceneNodeTree(s, p);
	}
	vfs_WriteByte(s, d3_CurrentFloor != 0);
	if (d3_CurrentFloor != 0) {
		d3_SaveFloor(s, d3_CurrentFloor);
	}
	d3_WriteEventTable(s, ((Cfg*) d3_ActiveScene)->x3c8);
	if (stream == 0) {
		CloseVfsStream(s);
	}
}
