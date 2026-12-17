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

extern VECTOR3 d3_SceneLightingVec;
extern char d3_CurrentLightingPreset[];

void* vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
int vfs_ReadDwordTL(void* stream, void* dst);
int vfs_ReadDword(void* stream, void* dst);
void vfs_ReadVec3(void* stream, void* dst);
int vfs_ReadByte(void* stream, void* dst);
int d3_GetSceneVersionSlotCount(int);
void rd_object(void*, int, int, int);
/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00446df0 */
void d3_LoadSceneHeaderAndObjects(const char* name, void* stream)
{
	void* s;
	int ver;
	float f;
	float g;
	int color;
	int col;
	int n;
	int i;
	int k;
	char more;

	if (stream != 0) {
		s = stream;
	}
	else {
		s = vfs_Tfopen(name, "rb", vfs_RootDir);
	}
	if (s == 0) {
		return;
	}
	vfs_ReadDwordTL(s, &ver);
	if ((ver & 0xffff0000) == 0x3a6c0000 && ver >= 0x3a6c00b9) {
		n = d3_GetSceneVersionSlotCount(ver);
		vfs_ReadDword(s, &f);
		vfs_ReadVec3(s, &d3_SceneAmbientColor);
		vfs_ReadVec3(s, &d3_SceneLightingVec);
		vfs_ReadDwordTL(s, &color);
		vfs_ReadDword(s, &f);
		vfs_ReadDword(s, &g);
		d3_SetFog(f, g, color);
		for (i = 0; i < n; i++) {
			vfs_ReadVec3(s, &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a);
			vfs_ReadVec3(s, &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b);
			for (k = 0; k < 6; k++) {
				vfs_ReadDwordTL(s, &col);
				((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].color = col;
				vfs_ReadDword(s, &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f4);
				vfs_ReadDword(s, &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f8);
			}
		}
		vfs_ReadByte(s, &more);
		while (more) {
			rd_object(s, 0, ver, 0);
			vfs_ReadByte(s, &more);
		}
	}
	if (stream == 0) {
		CloseVfsStream(s);
	}
}
