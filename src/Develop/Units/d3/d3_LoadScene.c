/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
/* clang-format on */

struct VFS_DIR;

extern struct VFS_DIR* vfs_RootDir;
extern VECTOR3 d3_SceneLightingVec;
extern int d3_ActiveScene;
extern char* d3_MegaCamera;
extern int d3_CurrentFloor;
extern int* d3_InteriorSupermap;

void* vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
int CloseVfsStream(void* stream);
int vfs_ReadByte(void* stream, void* dst);
char* vfs_ReadCString(void* stream, char* dst);
int vfs_ReadDword(void* stream, void* dst);
void vfs_ReadVec3(void* stream, void* dst);
void ReportMessage(const char* msg);
void d3_SetNodePosition(char* object, int* vector);
void d3_SetObjectRotation(char* object, int* vector);
char* d3_GetNextSceneNode(char* object);
void d3_DisposeObject(char* object);
void d3_RegisterSceneObject(char* object);
char* d3_CloneObject(char* object);
int d3_GetSceneVersionSlotCount(unsigned version);
char* rd_object(void* stream, char* parent, unsigned int version, unsigned char resources);
char* d3_int_io_LoadFloor(void* stream, int version);
void d3sm_Rebuild(char* resource, int mode);
void d3sm_Destroy(char* object);
int _strcmpi(const char* a, const char* b);

#ifdef REBREW_GOLD
#define d3_GetSceneVersionSlotCount d3_GetScenePresetCount
#define vfs_ReadDwordTL vfs_ReadDword
#define OBJECT_NEXT 0x1f0
#define CAMERA_FLAG_BYTE 0x211
#define CAMERA_FLAG 1
#define FLOOR_CLONE_FLAG_BYTE 0x211
#define FLOOR_CLONE_FLAG 0x10
#define RELOAD_ALL_TEXTURES(progress) d3_ReloadAllTextures(0, progress)
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#define OBJECT_NEXT 0x1f4
#define CAMERA_FLAG_BYTE 0x214
#define CAMERA_FLAG 0x40
#define FLOOR_CLONE_FLAG_BYTE 0x215
#define FLOOR_CLONE_FLAG 4
#define RELOAD_ALL_TEXTURES(progress) d3_ReloadAllTextures(progress)
#endif

/* Reader scratch. The reference frame reserves sixteen bytes for it and never
 * touches the fourth float; only x/y/z reach the scene tables. */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} VEC4;

/* ADDRESS: GOLD 0x0044be60 */
/* ADDRESS: GOLDTL 0x00448360 */
/* ADDRESS: GOLDDETL 0x0043fae0 */
/* ADDRESS: GOLDDE 0x0044be60 */
char d3_LoadScene(const char* filename, void* stream, SCENE_PROGRESS progress)
{
	char name[256];
	VEC4 vec;
	float discarded;
	float fog_a;
	float fog_b;
	int version;
	int count;
	int index;
	int rows;
	int color;
	int fog_color;
	char* s;
	char* obj;
	char* clone;
	char* universe;
	unsigned char present;

	d3_MissingLodFlag = 0;
	if (stream != 0) {
		s = stream;
	}
	else {
		s = vfs_Tfopen(filename, "rb", vfs_RootDir);
	}
	if (s == 0) {
		return 0;
	}
	vfs_ReadDwordTL(s, &version);
	if ((version & 0xffff0000) != 0x3a6c0000 || version < 0x3a6c0001) {
		if (stream == 0) {
			CloseVfsStream(s);
		}
		return 0;
	}
	d3_SceneRenderLock++;
	if (version >= 0x3a6c000b) {
		vfs_ReadCString(s, name);
		vfs_ReadDword(s, &discarded);
		vfs_ReadVec3(s, &vec);
#ifdef REBREW_GOLD
		d3_SceneFogDistance = discarded;
#endif
		d3_SceneAmbientColor.x = vec.x;
		d3_SceneAmbientColor.y = vec.y;
		d3_SceneAmbientColor.z = vec.z;
		if (version >= 0x3a6c00b5) {
			vfs_ReadVec3(s, &vec);
			d3_SceneLightingVec.x = vec.x;
			d3_SceneLightingVec.y = vec.y;
			d3_SceneLightingVec.z = vec.z;
		}
		if (version >= 0x3a6c00b3) {
			/* index doubles as the scene value written below, then as the
			 * row counter of the geometry loop. */
			index = 0;
			if (version >= 0x3a6c00b7) {
				vfs_ReadDwordTL(s, &index);
			}
			*(int*) ((char*) d3_ActiveScene + 0xb4) = index;
			vfs_ReadDwordTL(s, &fog_color);
			vfs_ReadDword(s, &fog_a);
			vfs_ReadDword(s, &fog_b);
			d3_SetFog(fog_a, fog_b, fog_color);
		}
		/* The reference writes the row count into index before the loop
		 * and never reads it back. */
		index = 7;
		for (index = 0; index < 7; index++) {
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].a.x = d3_SceneAmbientColor.x;
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].a.y = d3_SceneAmbientColor.y;
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].a.z = d3_SceneAmbientColor.z;
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].b.x = 0.0f;
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].b.y = 0.0f;
			((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].b.z = 0.0f;
		}
		if (version >= 0x3a6c00a2) {
			rows = d3_GetSceneVersionSlotCount(version);
			index = 0;
			if (rows > 0) {
				do {
					vfs_ReadVec3(s, &vec);
					((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].a.x = vec.x;
					((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].a.y = vec.y;
					((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].a.z = vec.z;
					if (version >= 0x3a6c00b3) {
						if (version >= 0x3a6c00b5) {
							vfs_ReadVec3(s, &vec);
							((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].b.x = vec.x;
							((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].b.y = vec.y;
							((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].b.z = vec.z;
						}
						/* count is the per-row entry counter and later the
						 * object count read after the geometry block. */
						count = 0;
						do {
							vfs_ReadDwordTL(s, &color);
							vfs_ReadDword(s, &discarded);
							((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].pal[count].color = color;
							((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].pal[count].f4 = discarded;
							vfs_ReadDword(s, &discarded);
							((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[index].pal[count].f8 = discarded;
							count = count + 1;
						} while (count < 6);
					}
					index = index + 1;
				} while (index < rows);
			}
		}
		if (d3_MegaCamera != 0) {
			d3_DisposeObject(d3_MegaCamera);
		}
		vfs_ReadDwordTL(s, &count);
		index = 0;
		if (count > 0) {
			do {
				rd_object(s, 0, version, 0);
				if (progress != 0) {
					progress(0, index, count);
				}
				index++;
			} while (index < count);
		}
		vfs_ReadByte(s, &present);
		if (present != 0) {
			d3_CurrentFloor = (int) d3_int_io_LoadFloor(s, version);
		}
		obj = d3_ObjectListHead;
		while (obj != d3_SceneRootSentinel) {
			if (*(int*) (obj + 0x218) == 3 && _strcmpi(name, obj) == 0) {
				d3_MegaCamera = obj;
				if ((obj[CAMERA_FLAG_BYTE] & CAMERA_FLAG) != 0) {
					d3_SetNodePosition(obj, (int*) (obj + 0x5c));
					d3_SetObjectRotation(obj, (int*) (obj + 0x90));
				}
				d3_SetActiveCamera(obj);
				break;
			}
			obj = *(char**) (obj + OBJECT_NEXT);
		}
		if (version >= 0x3a6c00a7) {
			d3e_ReadSceneEvents(s);
		}
	}
	else {
		ReportMessage("Scene too old... Sorry!");
	}
	if (stream == 0) {
		CloseVfsStream(s);
	}
	if (version < 0x3a6c00b1 && d3_CurrentFloor != 0) {
		obj = d3_ObjectListHead;
		while (obj != d3_SceneRootSentinel) {
			if (*(int*) (obj + 0x218) == 7) {
				clone = d3_CloneObject(obj);
				clone[FLOOR_CLONE_FLAG_BYTE] |= FLOOR_CLONE_FLAG;
				strcat(clone, "boden");
				d3_RegisterSceneObject(clone);
				break;
			}
			obj = d3_GetNextSceneNode(obj);
		}
	}
	if (d3_CurrentFloor == 0) {
		if (d3_InteriorSupermap != 0) {
			d3sm_Rebuild((char*) d3_InteriorSupermap, 0);
		}
		else {
			d3_InteriorSupermap = (int*) d3sm_CreateMap(0, -d3_ShadowSupermapDepth, 1);
		}
	}
	else if (d3_InteriorSupermap != 0) {
		d3sm_Destroy((char*) d3_InteriorSupermap);
		d3_InteriorSupermap = 0;
	}
	universe = (char*) d3_ActiveScene;
	if (*(int*) (universe + 0xb4) == 0) {
		*(int*) (universe + 0xb4) = d3_CurrentFloor != 0 ? 128 : 64;
		universe = (char*) d3_ActiveScene;
	}
	if (d3_CurrentFloor != 0) {
		*(char**) (universe + 0xac) = (char*) d3_CurrentFloor;
	}
	RELOAD_ALL_TEXTURES(progress);
	d3_SceneRenderLock--;
	if (filename != 0) {
		strncpy((char*) d3_ActiveScene, filename, 0x7f);
	}
	*(unsigned char*) ((char*) d3_ActiveScene + 0x3d4) = 1;
	*(int*) ((char*) d3_ActiveScene + 0x3d8) = 0;
	return 1;
}
