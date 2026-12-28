/* clang-format off */
#include <ctype.h>
#include "Units/units_storage.h"
#include "Units/d3/d3_storage.h"
#include <stdio.h>
#include <string.h>
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

extern int d3_MegaCamera;
extern VECTOR3 d3_SceneLightingVec;

/* --- rd_object.c --- */
#define RD_DRAW(o) (*(char**) ((o) + 0x1ec))
#define RD_LIGHTS(o) (*(char**) ((o) + 0x1e8))

#define RD_LIGHT_NINE(dst, src)                                                                                        \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x28) = *(int*) (RD_LIGHTS(object) + (src) + 0x28);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x24) = *(int*) (RD_LIGHTS(object) + (src) + 0x24);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x2c) = *(int*) (RD_LIGHTS(object) + (src) + 0x2c);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x18) = *(int*) (RD_LIGHTS(object) + (src) + 0x18);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x1c) = *(int*) (RD_LIGHTS(object) + (src) + 0x1c);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x20) = *(int*) (RD_LIGHTS(object) + (src) + 0x20);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x00) = *(int*) (RD_LIGHTS(object) + (src) + 0x00);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x04) = *(int*) (RD_LIGHTS(object) + (src) + 0x04);                           \
	*(int*) (RD_LIGHTS(object) + (dst) + 0x08) = *(int*) (RD_LIGHTS(object) + (src) + 0x08);

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view.h"
int vfs_ReadByte(void* stream, void* dst);
int vfs_ReadDword(void* stream, void* dst);
void vfs_ReadVec3(void* stream, void* dst);
void ReportMessage(const char* msg);
void d3_SetNodePosition(char* object, void* vector);
void d3_SetObjectRotation(char* object, void* vector);
void d3_RegisterSceneObject(char* object);
void d3_AppendObjectSibling(char* object, char* sibling);
void d3_AttachSceneNode(char* object, char* child);
void d3_AddObjectDrawData(char* object);
char d3_SetObjectVisible(char* object, char on);
int d3_LoadModel(char* a, char* b);
void d3_LoadTextureSurface(void* resource, int selector);

/* ADDRESS: GOLD 0x0044abb0 */
/* ADDRESS: GOLDDE 0x0044abb0 */
char* rd_object(void* stream, char* parent, unsigned int version, unsigned char resources)
{
	/* The flag bytes at object +0x210..+0x212. */
	typedef struct RD_FLAGS {
		unsigned char bit_0_0 : 1;
		unsigned char bit_0_1 : 4;
		unsigned char bit_0_5 : 1;
		unsigned char bit_0_6 : 1;
		unsigned char bit_0_7 : 1;
		unsigned char bit_1_0 : 1;
		unsigned char bit_1_1 : 1;
		unsigned char bit_1_2 : 1;
		unsigned char bit_1_3 : 1;
		unsigned char bit_1_4 : 1;
		unsigned char bit_1_5 : 3;
		unsigned char bit_2_0 : 2;
		unsigned char bit_2_2 : 2;
		unsigned char bit_2_4 : 1;
		unsigned char bit_2_5 : 1;
		unsigned char bit_2_6 : 1;
		unsigned char bit_2_7 : 1;
	} RD_FLAGS;
	unsigned char b;
	unsigned char synthetic_parent;
	unsigned char marker;
	unsigned char sibling;
	int type;
	int aux_a;
	int aux_b;
	int start;
	char name[256];
	char tmp[256];
	char* object;
	char* lights;
	int kind;
	int i;
	int off;
	int count;

	object = 0;
	synthetic_parent = 0;
	aux_b = 0;
	aux_a = 0;
	if (version >= 0x3a6c000bu) {
		vfs_ReadByte(stream, &b);
		if (b != 0) {
			vfs_ReadCString(stream, name);
			if (version >= 0x3a6c00b2u) {
				vfs_ReadDword(stream, &aux_a);
			}
			if (version >= 0x3a6c00abu) {
				vfs_ReadDword(stream, &aux_b);
			}
			vfs_ReadDword(stream, &type);
			if (version < 0x3a6c00a6u) {
				marker = 0;
				switch (type) {
				case 0:
					kind = 0;
					break;
				case 1:
					kind = d3_OBJECT_HIDDEN;
					break;
				case 2:
					kind = d3_OBJECT_CAMERA;
					break;
				case 3:
				case 4:
					kind = d3_OBJECT_MODEL;
					break;
				case 5:
					kind = 5;
					break;
				case 6:
					kind = 6;
					break;
				case 7:
					kind = 7;
					break;
				case 8:
					kind = 8;
					break;
				default:
					kind = 2;
					break;
				}
			}
			else {
				kind = type;
				vfs_ReadByte(stream, &marker);
				if (name[0] == '!' && marker == 0) {
					strcpy(tmp, name + 1);
					strcpy(name, tmp);
				}
			}
			object = d3_SpawnObject(kind, name);
			kind = ((D3_OBJECT_VIEW_GOLD*) object)->f_218.s32;
			((D3_OBJECT_VIEW_GOLD*) object)->f_200 = aux_a;
			((D3_OBJECT_VIEW_GOLD*) object)->scene_kind = aux_b;
			((D3_OBJECT_VIEW_GOLD*) object)->parent.p = parent;
			if (parent != 0) {
				object[0x210] = (object[0x210] & 0xfe);
			}
			switch (kind) {
			case d3_OBJECT_HIDDEN:
			case d3_OBJECT_MODEL:
				vfs_ReadByte(stream, &b);
				((RD_FLAGS*) (object + 0x210))->bit_0_7 = b;
				vfs_ReadByte(stream, &b);
				((RD_FLAGS*) (object + 0x210))->bit_0_5 = b;
				if (version >= 0x3a6c000du) {
					vfs_ReadByte(stream, &b);
					((RD_FLAGS*) (object + 0x210))->bit_1_2 = b;
					if (version >= 0x3a6c00a6u) {
						vfs_ReadByte(stream, &b);
						((RD_FLAGS*) (object + 0x210))->bit_2_2 = b;
						if (version <= 0x3a6c00b8u) {
							object[0x212] = (object[0x212] | ((object[0x212] & 0x04) << 1));
						}
						vfs_ReadByte(stream, &b);
						((RD_FLAGS*) (object + 0x210))->bit_2_4 = b;
						if (version >= 0x3a6c00b4u) {
							vfs_ReadByte(stream, &b);
							((RD_FLAGS*) (object + 0x210))->bit_2_5 = b;
						}
						if (version >= 0x3a6c00b9u) {
							vfs_ReadByte(stream, &b);
							((RD_FLAGS*) (object + 0x210))->bit_2_6 = b;
						}
					}
				}
				vfs_ReadDword(stream, &type);
				((D3_OBJECT_VIEW_GOLD*) object)->f_214.s32 = type;
				vfs_ReadDword(stream, &type);
				if (version >= 0x3a6c00a4u) {
					if (type > 0) {
						vfs_ReadCString(stream, name);
						if (d3_LoadModel(name, name) != 0) {
							d3_AttachCachedModelParts(object, 0, name);
						}
						else {
							sprintf(tmp, "Missing LOD for Object \"%s\": [\"%s.bgf\"].", object, name);
							d3_MissingLodFlag = 1;
						}
					}
				}
				else {
					if (RD_DRAW(object) == 0) {
						d3_AddObjectDrawData(object);
					}
					for (i = 0; i < type; i++) {
						vfs_ReadCString(stream, name);
						d3_LoadModel(name, name);
						d3_AttachCachedModelParts(object, (int) (RD_DRAW(object) + i * 0x198 + 0xf4), name);
					}
					if (version >= 0x3a6c00a3u) {
						vfs_ReadByte(stream, &b);
						if (b != 0) {
							vfs_ReadCString(stream, name);
							d3_LoadModel(name, name);
							d3_AttachCachedModelParts(object, (int) (RD_DRAW(object) + 0x5bc), name);
						}
					}
					else {
						if (*(char**) (RD_DRAW(object) + 0x104) != 0) {
							strcpy(name, *(char**) (RD_DRAW(object) + 0x104));
							strcat(name, "_s");
							if (d3_LoadModel(name, name) != 0) {
								d3_AttachCachedModelParts(object, (int) (RD_DRAW(object) + 0x5bc), name);
							}
						}
					}
				}
				/* FALLTHROUGH */
			case 2:
			case d3_OBJECT_CAMERA:
				vfs_ReadVec3(stream, object + 0x4c);
				vfs_ReadVec3(stream, object + 0x84);
				vfs_ReadByte(stream, &b);
				((RD_FLAGS*) (object + 0x210))->bit_1_0 = b;
				if (b != 0) {
					vfs_ReadVec3(stream, object + 0x5c);
					vfs_ReadVec3(stream, object + 0x90);
				}
				if (version >= 0x3a6c00afu) {
					for (i = 0, lights = object + 0xa8; i < 10; i++) {
						vfs_ReadVec3(stream, lights - 0x0c);
						vfs_ReadVec3(stream, lights);
						lights += 0x18;
					}
				}
				break;
			case 0:
				vfs_ReadByte(stream, &b);
				((RD_FLAGS*) (object + 0x210))->bit_1_0 = b;
				if (version < 0x3a6c00a0u) {
					object[0x211] = (object[0x211] | 0x01);
				}
				vfs_ReadDword(stream, object + 0x68);
				vfs_ReadVec3(stream, object + 0x4c);
				vfs_ReadVec3(stream, object + 0x5c);
				vfs_ReadVec3(stream, object + 0x90);
				break;
			case 5:
			case 6:
			case 7:
			case 8:
				vfs_ReadByte(stream, &b);
				((RD_FLAGS*) (object + 0x210))->bit_0_5 = b;
				if (version >= 0x3a6c00a8u) {
					count = d3_GetScenePresetCount(version);
					if (version >= 0x3a6c00a9u) {
						vfs_ReadByte(stream, &b);
						((RD_FLAGS*) (object + 0x210))->bit_1_4 = b;
					}
					vfs_ReadDword(stream, object + 0x90);
					vfs_ReadDword(stream, object + 0x94);
					vfs_ReadDword(stream, object + 0x98);
					vfs_ReadVec3(stream, object + 0x5c);
					vfs_ReadVec3(stream, object + 0x4c);
					vfs_ReadVec3(stream, object + 0x84);
					if (version >= 0x3a6c00acu) {
						vfs_ReadDword(stream, RD_LIGHTS(object) + 0x19c);
						vfs_ReadDword(stream, RD_LIGHTS(object) + 0x1a0);
					}
					off = 0;
					for (start = 0; start < count; start++) {
						vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x28);
						vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x24);
						vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x2c);
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38 + 0x18);
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38);
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38 + 0x0c);
						if (version >= 0x3a6c00acu) {
							vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x30);
							vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x34);
						}
						off++;
					}
					if (start < 7) {
						for (i = start; i < 7; i++) {
							RD_LIGHT_NINE(i * 0x38, (count - 1) * 0x38)
						}
					}
				}
				else {
					vfs_ReadDword(stream, object + 0x84);
					vfs_ReadDword(stream, object + 0x88);
					if (version >= 0x3a6c000cu) {
						vfs_ReadDword(stream, object + 0x8c);
					}
					else {
						((D3_OBJECT_VIEW_GOLD*) object)->f_8c = 0x3f800000;
					}
					((D3_OBJECT_VIEW_GOLD*) object)->f_90 = ((D3_OBJECT_VIEW_GOLD*) object)->f_84;
					((D3_OBJECT_VIEW_GOLD*) object)->f_94 = ((D3_OBJECT_VIEW_GOLD*) object)->rotationY.s32;
					((D3_OBJECT_VIEW_GOLD*) object)->f_98 = ((D3_OBJECT_VIEW_GOLD*) object)->f_8c;
					((D3_OBJECT_VIEW_GOLD*) object)->f_84 = 0;
					((D3_OBJECT_VIEW_GOLD*) object)->rotationY.s32 = 0;
					((D3_OBJECT_VIEW_GOLD*) object)->f_8c = 0;
					vfs_ReadVec3(stream, object + 0x5c);
					vfs_ReadVec3(stream, object + 0x4c);
					if (version >= 0x3a6c00a1u) {
						count = d3_GetScenePresetCount(version);
						off = 0;
						for (start = 0; start < count; start++) {
							vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x28);
							vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x24);
							vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x2c);
							vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38 + 0x18);
							vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38);
							off++;
						}
						if (start < 7) {
							for (i = start; i < 7; i++) {
								RD_LIGHT_NINE(i * 0x38, (count - 1) * 0x38)
							}
						}
					}
					else {
						for (i = 0; i < 7; i++) {
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x28) = ((D3_OBJECT_VIEW_GOLD*) object)->f_90;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x24) = ((D3_OBJECT_VIEW_GOLD*) object)->f_94;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x2c) = ((D3_OBJECT_VIEW_GOLD*) object)->f_98;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x00) =
								((D3_OBJECT_VIEW_GOLD*) object)->positionX.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x04) =
								((D3_OBJECT_VIEW_GOLD*) object)->positionY.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x08) =
								((D3_OBJECT_VIEW_GOLD*) object)->positionZ.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x18) = ((D3_OBJECT_VIEW_GOLD*) object)->f_5c;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x1c) = ((D3_OBJECT_VIEW_GOLD*) object)->f_60;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x20) = ((D3_OBJECT_VIEW_GOLD*) object)->f_64;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x0c) = ((D3_OBJECT_VIEW_GOLD*) object)->f_90;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x10) = ((D3_OBJECT_VIEW_GOLD*) object)->f_94;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x14) = ((D3_OBJECT_VIEW_GOLD*) object)->f_98;
						}
					}
				}
				break;
			default:
				ReportMessage("Unkown Object-Type in rd_object()!");
				break;
			}
			d3_SetObjectRotation(object, object + 0x84);
			d3_SetNodePosition(object, object + 0x4c);
			if (((D3_OBJECT_VIEW_GOLD*) object)->scene_kind == 1) {
				object[0x210] = (object[0x210] & 0xdf);
			}
			object[0x211] = (object[0x211] | 0x02);
			if (marker != 0) {
				d3_SetObjectVisible(object, 0);
				if (object[0] != '!') {
					strcpy(name, object);
					strcpy(object, "!");
					strcat(object, name);
				}
			}
		}
		else {
			object = d3_SpawnObject(1, "STRANGEFUCK");
			((D3_OBJECT_VIEW_GOLD*) object)->parent.p = parent;
			if (parent != 0) {
				object[0x210] = (object[0x210] & 0xfe);
			}
			synthetic_parent = 1;
			object[0x211] = (object[0x211] & 0xfd);
		}
		vfs_ReadByte(stream, &b);
		if (b != 0) {
			d3_AttachSceneNode(object, rd_object(stream, object, version, resources));
		}
		if (((D3_OBJECT_VIEW_GOLD*) object)->parent.p == 0 && synthetic_parent == 0) {
			d3_RegisterSceneObject(object);
		}
		vfs_ReadByte(stream, &sibling);
		if (sibling != 0) {
			d3_AppendObjectSibling(object, rd_object(stream, parent, version, resources));
		}
		if (b == 0 && sibling == 0 && synthetic_parent == 1) {
			m_FreeTracked(object);
			object = 0;
		}
		else if (synthetic_parent != 0) {
			d3_RegisterSceneObject(object);
		}
		if (version >= 0x3a6c00a7u) {
			d3_ReadObjectEvents(stream, object);
		}
		if (object != 0) {
			if (((D3_OBJECT_VIEW_GOLD*) object)->f_218.s32 != 0 && ((D3_OBJECT_VIEW_GOLD*) object)->scene_kind != 4 &&
				((D3_OBJECT_VIEW_GOLD*) object)->scene_kind != 3 && ((D3_OBJECT_VIEW_GOLD*) object)->scene_kind != 2) {
				((D3_OBJECT_VIEW_GOLD*) object)->pick_mask = 0;
			}
			else {
				((D3_OBJECT_VIEW_GOLD*) object)->pick_mask = -1;
			}
			if (resources != 0 && RD_DRAW(object) != 0) {
				for (off = 0; off < 3; off++) {
					char* entries;
					if (*(char**) (RD_DRAW(object) + off * 0x198 + 0x104) != 0) {
						entries = *(char**) (RD_DRAW(object) + off * 0x198 + 0x108);
						if (entries != 0) {
							count = *(int*) (*(char**) (RD_DRAW(object) + off * 0x198 + 0x104) + 0x1e0);
							for (type = 0; type < count; type++) {
								if (*(char**) (entries + type * 4) != 0) {
									d3_LoadTextureSurface(*(char**) (entries + type * 4), 0);
								}
							}
						}
					}
				}
			}
		}
	}
	return object;
}
#else
#include "Develop/Units/d3/d3_object_view.h"
void ReportMessage(const char* msg);
void d3_SetNodePosition(char* object, void* vector);
void d3_SetObjectRotation(char* object, void* vector);
void d3_RegisterSceneObject(char* object);
void d3_AppendObjectSibling(char* object, char* sibling);
void d3_AttachSceneNode(char* object, char* child);
void d3_AddObjectDrawData(char* object);
char d3_SetObjectVisible(char* object, char on);
int d3_GetSceneVersionSlotCount(unsigned int version);
int d3_LoadModel(char* a, char* b);
void d3_LoadTextureSurface(void* resource);

/* ADDRESS: GOLDTL 0x00447110 */
/* ADDRESS: GOLDDETL 0x0043e890 */
char* rd_object(void* stream, char* parent, unsigned int version, unsigned char resources)
{
	unsigned char b;
	unsigned char synthetic_parent;
	unsigned char marker;
	unsigned char sibling;
	int type;
	int aux_a;
	int aux_b;
	int start;
	char name[256];
	char tmp[256];
	char* object;
	char* lights;
	int kind;
	int i;
	int off;
	int count;

	object = 0;
	synthetic_parent = 0;
	aux_b = 0;
	aux_a = 0;
	if (version >= 0x3a6c000bu) {
		vfs_ReadByte(stream, &b);
		if (b != 0) {
			vfs_ReadCString(stream, name);
			if (version >= 0x3a6c00b2u) {
				vfs_ReadDwordTL(stream, &aux_a);
			}
			if (version >= 0x3a6c00abu) {
				vfs_ReadDwordTL(stream, &aux_b);
			}
			vfs_ReadDwordTL(stream, &type);
			if (version < 0x3a6c00a6u) {
				marker = 0;
				switch (type) {
				case 0:
					kind = 0;
					break;
				case 1:
					kind = d3_OBJECT_HIDDEN;
					break;
				case 2:
					kind = d3_OBJECT_CAMERA;
					break;
				case 3:
				case 4:
					kind = d3_OBJECT_MODEL;
					break;
				case 5:
					kind = 5;
					break;
				case 6:
					kind = 6;
					break;
				case 7:
					kind = 7;
					break;
				case 8:
					kind = 8;
					break;
				default:
					kind = 2;
					break;
				}
			}
			else {
				kind = type;
				vfs_ReadByte(stream, &marker);
				if (name[0] == '!' && marker == 0) {
					strcpy(tmp, name + 1);
					strcpy(name, tmp);
				}
			}
			object = d3_SpawnObject(kind, name);
			kind = ((D3_OBJECT_VIEW_TL*) object)->flags2.s32;
			((D3_OBJECT_VIEW_TL*) object)->f_204.s32 = aux_a;
			((D3_OBJECT_VIEW_TL*) object)->scene_kind = aux_b;
			((D3_OBJECT_VIEW_TL*) object)->eltern.p = parent;
			if (parent != 0) {
				object[0x214] = (object[0x214] & 0xfe);
			}
			switch (kind) {
			case d3_OBJECT_HIDDEN:
			case d3_OBJECT_MODEL:
				vfs_ReadByte(stream, &b);
				object[0x214] = ((object[0x214] & ~0x20) | ((b << 5) & 0x20));
				vfs_ReadByte(stream, &b);
				if (version >= 0x3a6c000du) {
					vfs_ReadByte(stream, &b);
					object[0x215] = ((object[0x215] & ~0x01) | (b & 0x01));
					if (version >= 0x3a6c00a6u) {
						vfs_ReadByte(stream, &b);
						object[0x216] = ((object[0x216] & ~0x03) | (b & 0x03));
						if (version <= 0x3a6c00b8u) {
							object[0x216] = (object[0x216] | ((object[0x216] & 0x01) << 1));
						}
						vfs_ReadByte(stream, &b);
						object[0x216] = ((object[0x216] & ~0x04) | ((b << 2) & 0x04));
						if (version >= 0x3a6c00b4u) {
							vfs_ReadByte(stream, &b);
							object[0x216] = ((object[0x216] & ~0x08) | ((b << 3) & 0x08));
						}
						if (version >= 0x3a6c00b9u) {
							vfs_ReadByte(stream, &b);
							object[0x216] = ((object[0x216] & ~0x10) | ((b << 4) & 0x10));
						}
					}
				}
				vfs_ReadDwordTL(stream, &type);
				vfs_ReadDwordTL(stream, &type);
				if (version >= 0x3a6c00a4u) {
					if (type > 0) {
						vfs_ReadCString(stream, name);
						if (d3_LoadModel(name, name) != 0) {
							d3_AttachCachedModelParts(object, 0, name);
						}
						else {
							sprintf(tmp, "Missing LOD for Object \"%s\": [\"%s.bgf\"].", object, name);
							d3_MissingLodFlag = 1;
						}
					}
				}
				else {
					if (RD_DRAW(object) == 0) {
						d3_AddObjectDrawData(object);
					}
					for (i = 0; i < type; i++) {
						vfs_ReadCString(stream, name);
						d3_LoadModel(name, name);
						d3_AttachCachedModelParts(object, (int) (RD_DRAW(object) + i * 0x4a4 + 0xf4), name);
					}
					if (version >= 0x3a6c00a3u) {
						vfs_ReadByte(stream, &b);
						if (b != 0) {
							vfs_ReadCString(stream, name);
							d3_LoadModel(name, name);
							d3_AttachCachedModelParts(object, (int) (RD_DRAW(object) + 0xee0), name);
						}
					}
					else {
						if (*(char**) (RD_DRAW(object) + 0x40c) != 0) {
							strcpy(name, *(char**) (RD_DRAW(object) + 0x40c));
							strcat(name, "_s");
							if (d3_LoadModel(name, name) != 0) {
								d3_AttachCachedModelParts(object, (int) (RD_DRAW(object) + 0xee0), name);
							}
						}
					}
				}
				/* FALLTHROUGH */
			case 2:
			case d3_OBJECT_CAMERA:
				vfs_ReadVec3(stream, object + 0x4c);
				vfs_ReadVec3(stream, object + 0x84);
				vfs_ReadByte(stream, &b);
				object[0x214] = ((object[0x214] & ~0x40) | ((b << 6) & 0x40));
				if (b != 0) {
					vfs_ReadVec3(stream, object + 0x5c);
					vfs_ReadVec3(stream, object + 0x90);
				}
				if (version >= 0x3a6c00afu) {
					for (i = 0, lights = object + 0xa8; i < 10; i++) {
						vfs_ReadVec3(stream, lights - 0x0c);
						vfs_ReadVec3(stream, lights);
						lights += 0x18;
					}
				}
				break;
			case 0:
				vfs_ReadByte(stream, &b);
				object[0x214] = ((object[0x214] & ~0x40) | ((b << 6) & 0x40));
				if (version < 0x3a6c00a0u) {
					object[0x214] = (object[0x214] | 0x40);
				}
				vfs_ReadDword(stream, object + 0x68);
				vfs_ReadVec3(stream, object + 0x4c);
				vfs_ReadVec3(stream, object + 0x5c);
				vfs_ReadVec3(stream, object + 0x90);
				break;
			case 5:
			case 6:
			case 7:
			case 8:
				vfs_ReadByte(stream, &b);
				if (version >= 0x3a6c00a8u) {
					count = d3_GetSceneVersionSlotCount(version);
					if (version >= 0x3a6c00a9u) {
						vfs_ReadByte(stream, &b);
						object[0x215] = ((object[0x215] & ~0x04) | ((b << 2) & 0x04));
					}
					vfs_ReadDword(stream, object + 0x90);
					vfs_ReadDword(stream, object + 0x94);
					vfs_ReadDword(stream, object + 0x98);
					vfs_ReadVec3(stream, object + 0x5c);
					vfs_ReadVec3(stream, object + 0x4c);
					vfs_ReadVec3(stream, object + 0x84);
					if (version >= 0x3a6c00acu) {
						vfs_ReadDword(stream, RD_LIGHTS(object) + 0x198);
						vfs_ReadDwordTL(stream, RD_LIGHTS(object) + 0x19c);
					}
					off = 0;
					for (start = 0; start < count; start++) {
						vfs_ReadDword(stream, (char*) ((off * 0x38 + 0x28) + (unsigned int) RD_LIGHTS(object)));
						vfs_ReadDword(stream, (char*) ((off * 0x38 + 0x24) + (unsigned int) RD_LIGHTS(object)));
						vfs_ReadDword(stream, (char*) ((off * 0x38 + 0x2c) + (unsigned int) RD_LIGHTS(object)));
						vfs_ReadVec3(stream, (char*) ((off * 0x38 + 0x18) + (unsigned int) RD_LIGHTS(object)));
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38);
						vfs_ReadVec3(stream, (char*) ((off * 0x38 + 0x0c) + (unsigned int) RD_LIGHTS(object)));
						if (version >= 0x3a6c00acu) {
							vfs_ReadDword(stream, (char*) ((off * 0x38 + 0x30) + (unsigned int) RD_LIGHTS(object)));
							vfs_ReadDwordTL(stream, (char*) ((off * 0x38 + 0x34) + (unsigned int) RD_LIGHTS(object)));
						}
						off++;
					}
					if (start < 7) {
						for (i = start; i < 7; i++) {
							RD_LIGHT_NINE(i * 0x38, (count - 1) * 0x38)
						}
					}
				}
				else {
					vfs_ReadDword(stream, object + 0x84);
					vfs_ReadDword(stream, object + 0x88);
					if (version >= 0x3a6c000cu) {
						vfs_ReadDword(stream, object + 0x8c);
					}
					else {
						((D3_OBJECT_VIEW_TL*) object)->rotationZ.s32 = 0x3f800000;
					}
					((D3_OBJECT_VIEW_TL*) object)->lightRange.s32 = ((D3_OBJECT_VIEW_TL*) object)->rotationX.s32;
					((D3_OBJECT_VIEW_TL*) object)->lightIntensity.s32 = ((D3_OBJECT_VIEW_TL*) object)->rotationY.s32;
					((D3_OBJECT_VIEW_TL*) object)->lightAttenuationScale.s32 =
						((D3_OBJECT_VIEW_TL*) object)->rotationZ.s32;
					((D3_OBJECT_VIEW_TL*) object)->rotationX.s32 = 0;
					((D3_OBJECT_VIEW_TL*) object)->rotationY.s32 = 0;
					((D3_OBJECT_VIEW_TL*) object)->rotationZ.s32 = 0;
					vfs_ReadVec3(stream, object + 0x5c);
					vfs_ReadVec3(stream, object + 0x4c);
					if (version >= 0x3a6c00a1u) {
						count = d3_GetSceneVersionSlotCount(version);
						off = 0;
						for (start = 0; start < count; start++) {
							vfs_ReadDword(stream, (char*) (off * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x28));
							vfs_ReadDword(stream, (char*) (off * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x24));
							vfs_ReadDword(stream, (char*) (off * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x2c));
							vfs_ReadVec3(stream, (char*) (off * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x18));
							vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38);
							off++;
						}
						if (start < 7) {
							for (i = start; i < 7; i++) {
								RD_LIGHT_NINE(i * 0x38, (count - 1) * 0x38)
							}
						}
					}
					else {
						for (i = 0; i < 7; i++) {
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x28) =
								((D3_OBJECT_VIEW_TL*) object)->lightRange.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x24) =
								((D3_OBJECT_VIEW_TL*) object)->lightIntensity.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x2c) =
								((D3_OBJECT_VIEW_TL*) object)->lightAttenuationScale.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x00) =
								((D3_OBJECT_VIEW_TL*) object)->positionX.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x04) =
								((D3_OBJECT_VIEW_TL*) object)->positionY.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x08) =
								((D3_OBJECT_VIEW_TL*) object)->positionZ.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x18) =
								((D3_OBJECT_VIEW_TL*) object)->lightColorRed.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x1c) =
								((D3_OBJECT_VIEW_TL*) object)->lightColorGreen.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x20) =
								((D3_OBJECT_VIEW_TL*) object)->lightColorBlue.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x0c) =
								((D3_OBJECT_VIEW_TL*) object)->lightRange.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x10) =
								((D3_OBJECT_VIEW_TL*) object)->lightIntensity.s32;
							*(int*) (i * 0x38 + (unsigned int) RD_LIGHTS(object) + 0x14) =
								((D3_OBJECT_VIEW_TL*) object)->lightAttenuationScale.s32;
						}
					}
				}
				break;
			default:
				ReportMessage("Unkown Object-Type in rd_object()!");
				break;
			}
			d3_SetObjectRotation(object, object + 0x84);
			d3_SetNodePosition(object, object + 0x4c);
			object[0x214] = (object[0x214] | 0x80);
			if (marker != 0) {
				d3_SetObjectVisible(object, 0);
				if (object[0] != '!') {
					strcpy(name, object);
					strcpy(object, "!");
					strcat(object, name);
				}
			}
		}
		else {
			object = d3_SpawnObject(1, "STRANGEFUCK");
			((D3_OBJECT_VIEW_TL*) object)->eltern.p = parent;
			if (parent != 0) {
				object[0x214] = (object[0x214] & 0xfe);
			}
			synthetic_parent = 1;
			object[0x214] = (object[0x214] & 0x7f);
		}
		vfs_ReadByte(stream, &b);
		if (b != 0) {
			d3_AttachSceneNode(object, rd_object(stream, object, version, resources));
		}
		if (((D3_OBJECT_VIEW_TL*) object)->eltern.p == 0 && synthetic_parent == 0) {
			d3_RegisterSceneObject(object);
		}
		vfs_ReadByte(stream, &sibling);
		if (sibling != 0) {
			d3_AppendObjectSibling(object, rd_object(stream, parent, version, resources));
		}
		if (b == 0 && sibling == 0 && synthetic_parent == 1) {
			m_FreeTracked(object);
			object = 0;
		}
		else if (synthetic_parent != 0) {
			d3_RegisterSceneObject(object);
		}
		if (version >= 0x3a6c00a7u) {
			d3_ReadObjectEvents(stream, object);
		}
		if (object != 0) {
			if (((D3_OBJECT_VIEW_TL*) object)->flags2.s32 != 0 && ((D3_OBJECT_VIEW_TL*) object)->scene_kind != 4 &&
				((D3_OBJECT_VIEW_TL*) object)->scene_kind != 3 && ((D3_OBJECT_VIEW_TL*) object)->scene_kind != 2) {
				((D3_OBJECT_VIEW_TL*) object)->pick_mask.s32 = 0;
			}
			else {
				((D3_OBJECT_VIEW_TL*) object)->pick_mask.s32 = -1;
			}
			if (resources != 0 && RD_DRAW(object) != 0) {
				for (off = 0; off < 3; off++) {
					char* entries;
					if (*(char**) (RD_DRAW(object) + off * 0x4a4 + 0x40c) != 0) {
						entries = *(char**) (RD_DRAW(object) + off * 0x4a4 + 0x410);
						if (entries != 0) {
							count = *(int*) (*(char**) (RD_DRAW(object) + off * 0x4a4 + 0x40c) + 0x1e4);
							for (type = 0; type < count; type++) {
								if (*(char**) (entries + type * 4) != 0) {
									d3_LoadTextureSurface(*(char**) (entries + type * 4));
								}
							}
						}
					}
				}
			}
		}
	}
	return object;
}
#endif

/* --- d3_int_io_LoadFloor.c --- */

/*
 * Versioned binary record loader for the "kugel" scene description.
 *
 * The stream is read sequentially and the version word decides which fields
 * exist. A leading name selects an object; optional byte/dword tables follow
 * for newer versions, then a record array of 0x158 bytes per entry. Each
 * record carries two equal handles, a two bit field packed across four bytes,
 * three floats and two 16 byte blocks, plus a trailing dword from the newest
 * format. The older formats scale the first block by dat_662a68 and default
 * the middle float to 63.0. Strings are read NUL terminated into 0x40 byte
 * slots.
 */

/* Same layout as the Col argument of d3_LoadOrReuseTexture (GOLDTL 0x0045c5b0). */
typedef struct FLOOR_COLOR_BITS {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} FLOOR_COLOR_BITS;

typedef struct FLOOR_WATER_REC {
	int h0;
	int h1;
	FLOOR_COLOR_BITS bits;
	float f0c;
	float f10;
	float f14;
	float block[4];
	int extra[4];
	char pad[0x11c];
	int tail;
} FLOOR_WATER_REC;

typedef struct FLOOR_DESC {
	char name[0x40];
	int listB;
	int listD;
	char texture[0x40];
	int listE;
	int listC;
	float scale;
	float height;
	int count;
	int listA;
	FLOOR_WATER_REC* recs;
	char strings[8][0x40];
} FLOOR_DESC;

typedef struct FLOOR_VEC3 {
	int x;
	int y;
	int z;
} FLOOR_VEC3;

typedef struct FLOOR_OBJ {
	char pad[0x50];
	int x;
	int y;
	int z;
} FLOOR_OBJ;

int ReadVfsFourDwords(char*, void*);
int d3_LoadOrReuseTexture(char* name, FLOOR_COLOR_BITS style, unsigned char flags, unsigned int control);
#ifdef REBREW_GOLD
#define vfs_ReadDwordTL vfs_ReadDword
char* d3_LoadFloorPatchFromSpec(char*);
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture, 0)
#define d3_LoadFloorPatch d3_LoadFloorPatchFromSpec
#else
#define LOAD_TEXTURE_SURFACE(texture) d3_LoadTextureSurface(texture)
char* d3_LoadFloorPatch(char*);
#endif

/* ADDRESS: GOLD 0x0044b920 */
/* ADDRESS: GOLDDE 0x0044b920 */
/* ADDRESS: GOLDTL 0x00447e30 */
/* ADDRESS: GOLDDETL 0x0043f5b0 */
int d3_int_io_LoadFloor(char* stream, unsigned int version)
{
	typedef struct FLOOR_VECTOR4 {
		float x;
		float y;
		float z;
		float w;
	} FLOOR_VECTOR4;
	typedef struct FLOOR_PATCH_OBJ {
#ifdef REBREW_GOLD
		char pad[0x90];
#else
		char pad[0x50];
#endif
		FLOOR_VECTOR4 position;
	} FLOOR_PATCH_OBJ;
	int result;
	FLOOR_DESC desc;
	char skip[0x100];
	int i;
	int saved;
	int last;

	FLOOR_PATCH_OBJ* obj;

	FLOOR_COLOR_BITS bits;

	last = 0;
	obj = 0;
	if (version >= 0x3a6c0009) {
		{
			void* fill_dst;
			int fill_size;
			fill_size = sizeof(desc);
			fill_dst = &desc;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_dst);
				int fill_len_ = (int) (fill_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			__asm {
				mov edi, fill_dst     ; edi = destination
				mov ebx, fill_size    ; ebx = byte count
				xor eax, eax          ; fill value 0
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short L447e30fill ; too short for the aligned path: do it all bytewise
				rep stosb             ; fill one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep stosd             ; fill four bytes at a time
			L447e30fill:
				add ecx, ebx          ; ecx = remaining bytes
				rep stosb             ; fill one byte at a time
			}
#endif
		}
		vfs_ReadCString(stream, desc.name);
		if (desc.name[0] != 0 && version >= 0x3a6c00ad) {
			vfs_ReadDwordTL(stream, &desc.listA);
			bio_rd_array_quick(stream, desc.listA, (void**) &desc.listB);
			if (version >= 0x3a6c00bb) {
				bio_rd_array_quick(stream, desc.listA * 4, (void**) &desc.listC);
			}
		}
		if (version >= 0x3a6c00aa) {
			char flag;

			vfs_ReadByte(stream, &flag);
			if (flag != 0) {
				vfs_ReadDwordTL(stream, &desc.count);
				if (desc.count > 0) {
					if (version >= 0x3a6c00ad) {
						bio_rd_array_quick(stream, desc.listA, (void**) &desc.listD);
					}
					desc.recs = m_alloc(desc.count * 0x158, "d3_int_io:FloorWaterRegions");
					saved = 0;

					while (saved < desc.count) {
						char recName[0x40];
						char kind;
						unsigned char b1;
						unsigned char b2;
						last = 0;

						vfs_ReadCString(stream, recName);
						vfs_ReadByte(stream, &kind);
						vfs_ReadByte(stream, (char*) &b1);
						vfs_ReadByte(stream, (char*) &b2);
						if (recName[0] != 0) {
							memset(&bits, 0, sizeof(bits));
							bits.a = 0x7f;
							last = d3_LoadOrReuseTexture(recName, bits, (((b1 & 0x0f) << 2) | (b2 & 1)), 0);
							if (last != 0) {
								LOAD_TEXTURE_SURFACE((void*) last);
							}
						}
						memset(&bits, 0, sizeof(bits));
						vfs_ReadByte(stream, &flag);
						bits.a = flag;
						vfs_ReadByte(stream, &flag);
						bits.b = flag;
						vfs_ReadByte(stream, &flag);
						bits.c0 = flag;
						vfs_ReadByte(stream, &flag);
						bits.c1 = flag;
						desc.recs[saved].h1 = last;
						desc.recs[saved].h0 = last;
						desc.recs[saved].bits = bits;
						if (version >= 0x3a6c00b6) {
							vfs_ReadDword(stream, &desc.recs[saved].f14);
						}
						else {
							desc.recs[saved].f14 = 63.0f;
						}
						vfs_ReadDword(stream, &desc.recs[saved].f0c);
						vfs_ReadDword(stream, &desc.recs[saved].f10);
						ReadVfsFourDwords(stream, desc.recs[saved].block);
						if (version < 0x3a6c00ac) {
							desc.recs[saved].block[0] *= 0.33333334f;
							desc.recs[saved].block[1] *= 0.33333334f;
							desc.recs[saved].block[2] *= 0.33333334f;
							desc.recs[saved].block[3] *= 0.33333334f;
						}
						ReadVfsFourDwords(stream, desc.recs[saved].extra);
						if (version >= 0x3a6c00b9) {
							int handle;

							vfs_ReadDwordTL(stream, &handle);
							desc.recs[saved].tail = handle;
						}
						else {
							desc.recs[saved].tail = 0;
						}
						saved++;
					}
				}
			}
		}
		vfs_ReadCString(stream, desc.texture);
		if (version >= 0x3a6c00ad && desc.texture[0] != 0) {
			bio_rd_array_quick(stream, desc.listA, (void**) &desc.listE);
		}
		if (version <= 0x3a6c000f) {
			for (i = 0; i < 5; i++) {
				vfs_ReadCString(stream, skip);
			}
		}
		if (version >= 0x3a6c00b0) {
			for (i = 0; i < 8; i++) {
				vfs_ReadCString(stream, desc.strings[i]);
			}
		}
		else {
			for (i = 0; i < 6; i++) {
				vfs_ReadCString(stream, desc.strings[i]);
			}
		}
		vfs_ReadDword(stream, &desc.scale);
		vfs_ReadDword(stream, &desc.height);
		if (version <= 0x3a6c000f) {
			for (i = 0; i < 0x100; i++) {
				vfs_ReadCString(stream, skip);
			}
		}
		obj = (FLOOR_PATCH_OBJ*) d3_LoadFloorPatch((char*) &desc);
		if (version >= 0x3a6c000e) {
			FLOOR_VECTOR4 tri;

			vfs_ReadVec3(stream, &tri);
			if (obj != 0) {
				obj->position.x = tri.x;
				obj->position.y = tri.y;
				obj->position.z = tri.z;
			}
		}
		if (desc.recs != 0) {
			m_FreeTracked(desc.recs);
			desc.recs = 0;
		}
		if (desc.listE != 0) {
			m_FreeTracked((void*) desc.listE);
			desc.listE = 0;
		}
		if (desc.listD != 0) {
			m_FreeTracked((void*) desc.listD);
			desc.listD = 0;
		}
		if (desc.listB != 0) {
			m_FreeTracked((void*) desc.listB);
			desc.listB = 0;
		}
		if (desc.listC != 0) {
			m_FreeTracked((void*) desc.listC);
			desc.listC = 0;
			result = (int) obj;
			goto done;
		}
	}
	else {
		ReportMessage("Incompatible Floor-Versions... Sorry!");
	}
	result = (int) obj;
done:
	return result;
}

/* --- d3_LoadScene.c --- */

struct VFS_DIR;

extern int* d3_InteriorSupermap;

#if !defined(REBREW_GOLD)
int vfs_ReadByte(void* stream, void* dst);
int vfs_ReadDword(void* stream, void* dst);
#endif
char* d3_GetNextSceneNode(char* object);
void d3_DisposeObject(char* object);
#if !defined(REBREW_GOLD)
void d3_RegisterSceneObject(char* object);
#endif
char* d3_CloneObject(char* object);
int d3_GetSceneVersionSlotCount(unsigned version);
void d3sm_Rebuild(char* resource, int mode);
void d3sm_Destroy(char* object);
int strcmpi(const char* a, const char* b);

#ifdef REBREW_GOLD
#define d3_GetSceneVersionSlotCount d3_GetScenePresetCount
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
			d3_DisposeObject((char*) d3_MegaCamera);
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
		obj = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
		while (obj != d3_RootData.d3_SceneRootSentinel) {
			if (*(int*) (obj + 0x218) == 3 && strcmpi(name, obj) == 0) {
				d3_MegaCamera = (int) obj;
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
		obj = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
		while (obj != d3_RootData.d3_SceneRootSentinel) {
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

/* --- d3_LoadObjectFile.c --- */
int vfs_ReadDwordTL(void* stream, void* dst);
void d3_AppendObjectSibling(char* object, char* sibling);
void d3_AttachSceneNode(char* object, char* child);

/* Reads one object, or a list of objects, and attaches them under the parent. */

/* ADDRESS: GOLDTL 0x004488e0 */
/* ADDRESS: GOLDDETL 0x00440060 */
/* ADDRESS: GOLDDE 0x0044c3f0 */
/* ADDRESS: GOLD 0x0044c3f0 */
int d3_LoadObjectFile(char* path, void* stream, char* parent)
{
	int magic;
	int count;
	int i;
	void* s;
	char* result;
	char* object;

	if (stream != 0) {
		result = 0;
		s = stream;
	}
	else {
		result = 0;
		s = vfs_Tfopen(path, "rb", vfs_RootDir);
	}
	if (s != 0) {
		vfs_ReadDwordTL(s, &magic);
		if ((magic & 0xffff0000) == 0x3a6c0000) {
			if (magic >= 0x3a6c00ae) {
				d3_MissingLodFlag = 0;
				vfs_ReadDwordTL(s, &count);
				for (i = 0; i < count; i++) {
					object = rd_object(s, parent, magic, 1);
					if (result != 0 && object != 0 && parent != 0) {
						d3_AppendObjectSibling(result, object);
					}
					if (object != 0 && result == 0) {
						result = object;
					}
				}
			}
			else {
				result = rd_object(s, parent, magic, 1);
			}
			if (stream == 0) {
				CloseVfsStream(s);
			}
		}
		else {
			if (stream == 0) {
				CloseVfsStream(s);
			}
		}
		if (result != 0 && parent != 0) {
			d3_AttachSceneNode(parent, result);
		}
	}
	return (int) result;
}

unsigned char d3_MissingLodFlag = 0;
char d3_DebugHotkeyLastScancode = 0;
int d3_FreeCamLastMouseX = 0;
int d3_FreeCamLastMouseY = 0;
int d3_DebugObjLastMouseX = 0;
int d3_DebugObjLastMouseY = 0;
int d3_DebugObjLeftDragActive = 0;
int d3_DebugObjRightDragActive = 0;

#if defined(REBREW_GOLD)
/* /OPT:REF-discarded literal-placement evidence: in GOLD/GOLDDE orig,
 * __real@42c80000 (100.0f, 0x5ebb40) and __real@43800000 (256.0f,
 * 0x5ebb44) are emitted by d3_scene_read.c.obj between d3_interface.c.obj
 * and d3_io.c.obj, with 0 xrefs in d3_scene_read.c and 0 -256.0f in
 * GOLD orig. TL's d3_UpdateFreeCameraInput references 8 DX8/TL-only
 * symbols absent from GOLD. */
float d3_FreeCameraScaleDiscarded(float a, float b)
{
	return a * 256.0f + b * 100.0f;
}
#endif

#if !defined(REBREW_GOLD)
/* --- d3_debug_object_input.c --- */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_d3d_device.h"
#include "Develop/Units/d3/d3_object_view.h"

#include <math.h>

typedef struct {
	char pad_000[0x1fc];
	void* kinder;
} ITEM_448a00;
typedef unsigned char u8;
typedef struct STEP_VEC4 {
	float x;
	float y;
	float z;
	float w;
} STEP_VEC4;

extern unsigned char d3_NoTextures;
extern int d3_TopViewCamera;

#define activeCursorX (((short*) &io_MouseTable.io_ActiveCursorX)[0])
#define activeCursorY (((short*) &io_MouseTable.io_ActiveCursorX)[1])
extern int d3_FrontViewCamera;
extern int d3_SideViewCamera;
extern const float d3_UnitAxisVectors[3];

struct VFS_DIR;

void vfs_WriteInt(int, int);
void ReportMessage(const char*);

#define FreeCamScaleStep 30.0f
#define FreeCamScaleMax 3.0f
#define DebugScaleBias 1.0f
#define DebugScaleMax 3.0f
#define DebugScaleStep 30.0f

void d3_SetZEnableMode(char on);
void d3_TraverseSceneObjects(int list, char* p, int mask, void (*fn)(char*));
void d3_InvalidateSceneRenderCache(unsigned char a);
void io_SetMouseCursorPos(int x, int y);
char d3_StepObjectBasisTransform(void* selfArg, float* dir, float* pos, void* view, float* outA, float* outB);
int d3_SelectDebugLightAxis(int a);
char d3_HandleDebugCameraHotkeys(void);

int CompareVector3WithinTolerance(float*, float*, float);
void d3_ComposeObserverMatrix(void*, void*, int, float*);
float* __stdcall D3DXMatrixTranspose(float*, const float*);
void d3_BuildEulerRotationMatrix(float*, float*);
float* __stdcall D3DXMatrixMultiply(float*, const float*, const float*);
void d3_MatrixToEulerAngles(float*, float*);

/* ADDRESS: GOLDTL 0x00448a00 */
void SaveGroup(void* name, int count, ITEM_448a00** list)
{
	void* cont;
	ITEM_448a00* p;
	int i;
	char found;
	void* kinder;

	if (count <= 0) {
		return;
	}
	found = 0;
	for (i = 0; i < count; i++) {
		p = list[i];
		if (found != 0) {
			if (kinder != p->kinder) {
				ReportMessage("SaveGroup is not possible, because root-objects have different parents!");
				return;
			}
		}
		else {
			kinder = p->kinder;
			found = 1;
		}
	}
	if (kinder == 0) {
		cont = vfs_Tfopen(name, "wb", vfs_RootDir);
		vfs_WriteInt((int) cont, 0x3a6c00bb);
		vfs_WriteInt((int) cont, count);
		for (i = 0; i < count; i++) {
			d3_WriteSceneNodeTree((int) cont, (struct Node*) list[i]);
		}
		CloseVfsStream(cont);
		return;
	}
	for (i = 0; i < count; i++) {
		d3_UnlinkObject((D3_OBJECT*) list[i]);
		d3_AttachSceneNode((char*) kinder, (char*) list[i]);
	}
	cont = vfs_Tfopen(name, "wb", vfs_RootDir);
	vfs_WriteInt((int) cont, 0x3a6c00bb);
	vfs_WriteInt((int) cont, 1);
	d3_WriteSceneNodeTree((int) cont, (struct Node*) list[0]);
	CloseVfsStream(cont);
}

/* --- d3_HandleDebugCameraHotkeys.c --- */
/* ADDRESS: GOLDTL 0x00448b10 */
char d3_HandleDebugCameraHotkeys(void)
{
	unsigned char flags[8];
	char* node;
	void* dst;
	int count;
	int redraw;

	if ((char) io_LastKeyCode != d3_DebugHotkeyLastScancode) {
		count = 8;
		dst = flags;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (dst);
			const char* copy_src_ = (const char*) (&d3_RenderQualityFlags);
			int copy_len_ = (int) (count);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, dst                          ; edi = destination
			mov esi, offset d3_d3d_Storage ; esi = source
			mov ebx, count                        ; ebx = byte count
			lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
			and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                          ; bytes left after the head
			jle short L_copy_tail                 ; too short for the aligned path: do it all bytewise
			rep movsb                             ; copy one byte at a time
			mov ecx, ebx                          ; ecx = bytes after the head
			and ebx, 3                            ; ebx = tail bytes
			shr ecx, 2                            ; ecx = whole dwords
			rep movsd                             ; copy four bytes at a time
		L_copy_tail:
			add ecx, ebx                          ; ecx = remaining bytes
			rep movsb                             ; copy one byte at a time
		}
		/* clang-format on */
#endif
		d3_DebugHotkeyLastScancode = *(volatile char*) &io_LastKeyCode;
		redraw = 0;
		switch ((unsigned char) d3_DebugHotkeyLastScancode) {
		case 0x30:
			flags[0] ^= ((unsigned char) (~(flags[0] >> 1) << 1) ^ flags[0]) & 2;
			redraw = 1;
			break;
		case 0x2e:
			node = d3_ActiveCamera;
			if (d3_DebugSelectedNode == (int) node) {
				for (node = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
					 *(int*) (node + 0x218) != 4;
					 node = d3_GetNextSceneNode(node)) {
					if (node == d3_RootData.d3_SceneRootSentinel) {
						return 0;
					}
				}
				if (node == d3_RootData.d3_SceneRootSentinel) {
					return 0;
				}
			}
			d3_DebugSelectedNode = (int) node;
			return 0;
		case 0x1f:
			if (flags[0] & 0x1c) {
				if (d3_shadow_Storage.d3_ShadowRenderEnabled) {
					flags[0] &= 0xe3;
				}
				else {
					d3_shadow_Storage.d3_ShadowRenderEnabled = 1;
				}
			}
			else {
				d3_shadow_Storage.d3_ShadowRenderEnabled = 0;
				flags[0] = (flags[0] & 0xe7) | 4;
			}
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1ff, d3_ClearAuxSlotState);
			redraw = 1;
			break;
		case 0x14:
			d3_NoTextures = !d3_NoTextures;
			break;
		case 0x15:
			d3_SetZEnableMode(!d3_WBufferEnabled);
			break;
		}
		if (redraw) {
			d3_InvalidateSceneRenderCache(0);
			d3_ResetRenderStates(flags);
		}
	}
	return 0;
}

/* Project one entity point through the active camera basis. The view matrix is built from the
 * entity's own view object (or the pass-through view when it has none), the direction vector is
 * rotated into that basis and both out-points receive the tracker and the position marker. */
/* ADDRESS: GOLDTL 0x00448cc0 */
char d3_StepObjectBasisTransform(void* selfArg, float* dir, float* pos, void* view, float* outA, float* outB)
{
	D3_OBJECT_VIEW_TL* self = (D3_OBJECT_VIEW_TL*) selfArg;
	STEP_VEC4 t;
	STEP_VEC4 v;
	float m[4][4];
	float p[16];
	float q[16];
	float r[16];
	float x;
	float y;
	float z;
	float len;
	float s;
	float c;
	float ang;
	unsigned char same;
	unsigned char valid;
	unsigned char written;
	unsigned char flag;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	same = (CompareVector3WithinTolerance(dir, &v.x, 0.001f) == 0);
	written = 0;
	valid = (CompareVector3WithinTolerance(pos, &v.x, 0.001f) == 0 && self->flags2.s32 != 0);
	flag = 0;
	if (self->eltern.s32 != 0) {
		d3_ComposeObserverMatrix(self->eltern.vp, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
		D3DXMatrixTranspose(m[0], p);
	}
	else {
		D3DXMatrixTranspose(m[0], (float*) ((unsigned char*) view + 0x18c));
	}
	if (self->flags2.s32 == 3) {
		if (valid) {
			outB[0] = self->rotationX.f32 + pos[0];
			outB[1] = self->rotationY.f32 + pos[1];
			outB[2] = self->rotationZ.f32 + pos[2];
			flag = 1;
		}
		if (same) {
			if (((unsigned char*) self) == *(unsigned char**) &d3_MegaCamera && d3_QuadViewEnabled == 0) {
				t.x =
					m[0][0] * d3_UnitAxisVectors[0] + m[1][0] * d3_UnitAxisVectors[1] + m[2][0] * d3_UnitAxisVectors[2];
				z = m[2][2];
				t.z = m[0][2] * d3_UnitAxisVectors[0] + m[1][2] * d3_UnitAxisVectors[1] + z * d3_UnitAxisVectors[2];
				t.y = 0.0f;
				len = sqrt(t.x * t.x + t.z * t.z);
				if (len < 0.1f) {
					y = dir[1];
					t.x = dir[0];
					t.y = y;
					x = t.x * m[0][0] + t.y * m[1][0] + 0.0f * m[2][0];
					c = t.x;
					z = t.y * m[1][2];
					z += c * m[0][2];
					z += 0.0f * m[2][2];
				}
				else {
					ang = -d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) &t.x);
					y = dir[1];
					t.x = dir[0];
					t.z = y;
					s = (float) sin(ang);
					c = (float) cos(ang);
					x = c * t.x;
					x += s * t.z;
					z = c * t.z - s * t.x;
				}
				outA[0] = x + self->positionX.f32;
				outA[1] = self->positionY.f32;
				outA[2] = z + self->positionZ.f32;
				t.x = 0.0f;
				t.y = dir[2];
				t.z = 0.0f;
				outA[0] = t.x + outA[0];
				outA[1] = t.y + outA[1];
				outA[2] = t.z + outA[2];
			}
			else {
				x = m[2][0] * dir[2];
				x += m[0][0] * dir[0];
				x += m[1][0] * dir[1];
				t.x = x;
				y = m[2][1] * dir[2];
				y += m[0][1] * dir[0];
				y += m[1][1] * dir[1];
				t.y = y;
				z = m[2][2] * dir[2];
				z += m[0][2] * dir[0];
				z += m[1][2] * dir[1];
				t.z = z;
				outA[0] = t.x + self->positionX.f32;
				outA[1] = t.y + self->positionY.f32;
				outA[2] = t.z + self->positionZ.f32;
			}
			written = 1;
		}
	}
	else {
		if (same) {
			x = m[2][0] * dir[2];
			x += m[0][0] * dir[0];
			x += m[1][0] * dir[1];
			t.x = x;
			y = m[2][1] * dir[2];
			y += m[0][1] * dir[0];
			y += m[1][1] * dir[1];
			t.y = y;
			z = m[2][2] * dir[2];
			z += m[0][2] * dir[0];
			z += m[1][2] * dir[1];
			t.z = z;
			written = 1;
			outA[0] = t.x + self->positionX.f32;
			outA[1] = t.y + self->positionY.f32;
			outA[2] = t.z + self->positionZ.f32;
		}
		if (valid) {
			d3_ComposeObserverMatrix(self, ((self->flags0.u8 & 0x20) ? 0 : view), 1, p);
			d3_BuildEulerRotationMatrix(pos, r);
			D3DXMatrixMultiply(q, p, r);
			if (!(self->flags0.u8 & 0x20)) {
				D3DXMatrixMultiply(p, q, m[0]);
				d3_MatrixToEulerAngles(p, outB);
			}
			else {
				d3_MatrixToEulerAngles(q, outB);
			}
			flag = 1;
		}
	}
	return (flag << 1) | written;
}

/* --- d3_GetDefaultCameraInputResult.c --- */
/* ADDRESS: GOLDTL 0x00449120 */
char d3_GetDefaultCameraInputResult(void)
{
	return 0;
}

/* --- d3_UpdateFreeCameraInput.c --- */
/* ADDRESS: GOLDTL 0x00449130 */
char d3_UpdateFreeCameraInput(void)
{
	char position_or_input_changed;
	char rotation_changed;
	char alternate_axis_modifier;
	char shift_down;
	int mouse_delta_y;
	int mouse_delta_x;
	float horizontal_drag_delta;
	float vertical_orbit_delta;
	float vertical_drag_delta;
	float horizontal_orbit_delta;
	float horizontal_ratio;
	float vertical_ratio;
	float horizontal_drag_scale;
	float vertical_drag_scale;
	float motion[3];
	char new_rotation[12];
	float rotate[4];
	char new_position[16];

	position_or_input_changed = 0;
	rotation_changed = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	shift_down = (*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a));
	motion[0] = 0.0f;
	motion[1] = 0.0f;
	motion[2] = 0.0f;
	rotate[0] = 0.0f;
	rotate[1] = 0.0f;
	rotate[2] = 0.0f;
	alternate_axis_modifier = (*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d));
	vertical_drag_delta = 0.0f;
	horizontal_drag_delta = 0.0f;
	vertical_orbit_delta = 0.0f;
	horizontal_orbit_delta = 0.0f;
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x18)) != 0) {
		d3_FreeCamLastMouseX = activeCursorX;
		d3_FreeCamLastMouseY = activeCursorY;
	}
	else if (
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0 &&
		*(int*) (d3_DebugSelectedNode + 0x218) != 0 && *(int*) (d3_DebugSelectedNode + 0x218) < 5 &&
		d3_DebugSelectedNode != d3_TopViewCamera && d3_DebugSelectedNode != d3_FrontViewCamera &&
		d3_DebugSelectedNode != d3_SideViewCamera
	) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			rotation_changed = 1;
			mouse_delta_x = (int) ((short*) control_QueueBuffers.io_PolledCursorState)[0] - d3_FreeCamLastMouseX;
		}
		else {
			mouse_delta_x = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			rotation_changed = 1;
			mouse_delta_y = (int) ((short*) control_QueueBuffers.io_PolledCursorState)[1] - d3_FreeCamLastMouseY;
		}
		else {
			mouse_delta_y = 0;
		}
		d3_FreeCamLastMouseX = ((short*) control_QueueBuffers.io_PolledCursorState)[0];
		d3_FreeCamLastMouseY = ((short*) control_QueueBuffers.io_PolledCursorState)[1];
		horizontal_orbit_delta = (float) mouse_delta_x / (unsigned int) D3_SCREEN_WIDTH * 3.1415927f;
		vertical_orbit_delta = (float) mouse_delta_y / (unsigned int) D3_SCREEN_HEIGHT * 3.1415927f;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2c)) != 0) {
		d3_FreeCamLastMouseX = ((short*) control_QueueBuffers.io_PolledCursorState)[0];
		d3_FreeCamLastMouseY = ((short*) control_QueueBuffers.io_PolledCursorState)[1];
	}
	else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x24)) != 0) {
		if (CursorOsBypass != 0) {
			CursorOsBypass = 0;
			d2_ToggleMouseClipBounds(0);
		}
		if (d3_DebugMouseAxisXEnabled != 0) {
			position_or_input_changed = 1;
			mouse_delta_x = (int) ((short*) control_QueueBuffers.io_PolledCursorState)[0] - d3_FreeCamLastMouseX;
		}
		else {
			mouse_delta_x = 0;
		}
		if (d3_DebugMouseAxisYEnabled != 0) {
			position_or_input_changed = 1;
			mouse_delta_y = (int) ((short*) control_QueueBuffers.io_PolledCursorState)[1] - d3_FreeCamLastMouseY;
		}
		else {
			mouse_delta_y = 0;
		}
		d3_FreeCamLastMouseX = ((short*) control_QueueBuffers.io_PolledCursorState)[0];
		d3_FreeCamLastMouseY = ((short*) control_QueueBuffers.io_PolledCursorState)[1];
		horizontal_ratio = (float) mouse_delta_x / (float) (unsigned int) D3_SCREEN_WIDTH;
		vertical_ratio = (float) mouse_delta_y / (float) (unsigned int) D3_SCREEN_HEIGHT;
		horizontal_drag_scale =
			(((FreeCamScaleMax) < ((float) (fabs((double) mouse_delta_x) + 1.0) * FreeCamScaleStep /
								   (float) (unsigned int) D3_SCREEN_WIDTH))
				 ? (FreeCamScaleMax)
				 : ((float) (fabs((double) mouse_delta_x) + 1.0) * FreeCamScaleStep /
					(float) (unsigned int) D3_SCREEN_WIDTH));
		vertical_drag_scale =
			(((FreeCamScaleMax) < ((float) (fabs((double) mouse_delta_y) + 1.0) * FreeCamScaleStep /
								   (float) (unsigned int) D3_SCREEN_HEIGHT))
				 ? (FreeCamScaleMax)
				 : ((float) (fabs((double) mouse_delta_y) + 1.0) * FreeCamScaleStep /
					(float) (unsigned int) D3_SCREEN_HEIGHT));
		horizontal_drag_delta = horizontal_drag_scale * horizontal_ratio * 256.0f;
		vertical_drag_delta = vertical_drag_scale * vertical_ratio * -256.0f;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x24)) == 0 &&
		(*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) == 0 && CursorOsBypass == 0) {
		CursorOsBypass = 1;
		d2_ToggleMouseClipBounds(1);
		io_SetMouseCursorPos(activeCursorX, activeCursorY);
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x44)) != 0) {
		rotate[2] = rotate[2] + 100.0f;
		position_or_input_changed = 1;
	}
	else if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x40)) != 0) {
		rotate[2] = rotate[2] - 100.0f;
		position_or_input_changed = 1;
	}
	if (control_QueueBuffers.io_KeyDownTable[0x0f] != 0) {
		position_or_input_changed = 1;
	}
	else if (position_or_input_changed == 0 && rotation_changed == 0) {
		goto check_lighting_and_hotkeys;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		motion[2] = horizontal_orbit_delta;
	}
	else {
		motion[0] = vertical_orbit_delta;
		motion[1] = horizontal_orbit_delta;
	}
	if (shift_down != 0 || alternate_axis_modifier != 0) {
		rotate[2] = vertical_drag_delta;
	}
	else {
		rotate[0] = horizontal_drag_delta;
		rotate[1] = (float) (control_QueueBuffers.io_KeyDownTable[0x0f] * 0x28) + vertical_drag_delta;
	}
	if (position_or_input_changed != 0 || rotation_changed != 0) {
		char transform_change_flags = d3_StepObjectBasisTransform(
			(void*) d3_DebugSelectedNode,
			rotate,
			motion,
			d3_ActiveCamera,
			(float*) new_position,
			(float*) new_rotation
		);
		rotation_changed = ((unsigned char) transform_change_flags >> 1);
		position_or_input_changed = transform_change_flags & 1;
		if (position_or_input_changed != 0) {
			d3_SetNodePosition((char*) d3_DebugSelectedNode, new_position);
		}
		if (rotation_changed != 0) {
			d3_SetObjectRotation((char*) d3_DebugSelectedNode, new_rotation);
		}
	}
check_lighting_and_hotkeys:
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
		UpdateSceneLighting(0);
		position_or_input_changed = 1;
	}
	return (d3_HandleDebugCameraHotkeys() | position_or_input_changed) || rotation_changed;
}

/* --- d3_debug_object_input.c --- */
/* ADDRESS: GOLDTL 0x00449600 */
int d3_SelectDebugLightAxis(int axis_mode)
{
	switch (axis_mode) {
	case 1:
		return d3_TopViewCamera;
	case 2:
		return d3_FrontViewCamera;
	case 3:
		return d3_SideViewCamera;
	}
	return d3_MegaCamera;
}

/* ADDRESS: GOLDTL 0x00449630 */
char d3_HandleDebugObjectInput(void)
{
	char dirty;
	char changed;
	int handle;
	int dy;
	int dx;
	float r;
	float f10;
	float f04;
	float f14;
	float fx;
	float fy;
	float scale_x;
	float scale_y;
	short mx;
	short my;
	unsigned int w;
	unsigned int ht;
	float p28[3];
	float rotation[3];
	float p34[4];
	float p44[4];

	dirty = 0;
	changed = 0;
	if (d3_DebugSelectedNode == 0) {
		return 0;
	}
	handle = d3_SelectDebugLightAxis(d3_interface_Globals.d3_DebugLightAxisMode);
	mx = io_MouseTable.io_ActiveCursorX;
	my = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
	w = D3_SCREEN_WIDTH;
	ht = D3_SCREEN_HEIGHT;
	p28[0] = 0.0f;
	p28[1] = 0.0f;
	p28[2] = 0.0f;
	p34[0] = 0.0f;
	p34[1] = 0.0f;
	p34[2] = 0.0f;
	f04 = 0.0f;
	r = 0.0f;
	f10 = 0.0f;
	f14 = 0.0f;
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0) {
		if (d3_DebugObjLeftDragActive == 0) {
			d3_DebugObjLeftDragActive = 1;
			d3_DebugObjLastMouseX = io_MouseTable.io_ActiveCursorX;
			d3_DebugObjLastMouseY = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
		}
		else if (
			*(int*) (d3_DebugSelectedNode + 0x218) != 0 && d3_DebugSelectedNode != d3_TopViewCamera &&
			d3_DebugSelectedNode != d3_FrontViewCamera && d3_DebugSelectedNode != d3_SideViewCamera
		) {
			if (d3_DebugMouseAxisXEnabled != 0) {
				changed = 1;
				dx = (int) io_MouseTable.io_ActiveCursorX - d3_DebugObjLastMouseX;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				changed = 1;
				dy = (int) (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) - d3_DebugObjLastMouseY;
			}
			else {
				dy = 0;
			}
			d3_DebugObjLastMouseX = io_MouseTable.io_ActiveCursorX;
			d3_DebugObjLastMouseY = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
			f14 = (float) dx / (unsigned int) D3_SCREEN_WIDTH * 3.1415927f;
			f10 = (float) dy / (unsigned int) D3_SCREEN_HEIGHT * 3.1415927f;
		}
	}
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x24)) != 0) {
		if (d3_DebugObjRightDragActive == 0) {
			d3_DebugObjRightDragActive = 1;
			d3_DebugObjLastMouseX = io_MouseTable.io_ActiveCursorX;
			d3_DebugObjLastMouseY = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
		}
		else {
			if (d3_DebugMouseAxisXEnabled != 0) {
				dx = (int) io_MouseTable.io_ActiveCursorX - d3_DebugObjLastMouseX;
				dirty = 1;
			}
			else {
				dx = 0;
			}
			if (d3_DebugMouseAxisYEnabled != 0) {
				dy = (int) (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) - d3_DebugObjLastMouseY;
				dirty = 1;
			}
			else {
				dy = 0;
			}
			d3_DebugObjLastMouseX = io_MouseTable.io_ActiveCursorX;
			d3_DebugObjLastMouseY = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)); /* R */
			fx = (float) dx / (float) (unsigned int) D3_SCREEN_WIDTH;
			fy = (float) dy / (float) (unsigned int) D3_SCREEN_HEIGHT;
			scale_x =
				(((DebugScaleMax) <
				  (((float) fabs(dx) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) D3_SCREEN_WIDTH))
					 ? (DebugScaleMax)
					 : (((float) fabs(dx) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) D3_SCREEN_WIDTH));
			scale_y =
				(((DebugScaleMax) <
				  (((float) fabs(dy) + DebugScaleBias) * DebugScaleStep / (float) (unsigned int) D3_SCREEN_HEIGHT))
					 ? (DebugScaleMax)
					 : (((float) fabs(dy) + DebugScaleBias) * DebugScaleStep /
						(float) (unsigned int) D3_SCREEN_HEIGHT));
			r = scale_x * fx * 256.0f;
			f04 = scale_y * fy * -256.0f;
		}
	}
	if (dirty != 0 || changed != 0) {
		if (d3_DebugSelectedNode == d3_MegaCamera) {
			if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) == 0 &&
				(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d)) == 0) { /* M1 */
				p28[0] = f10;
				p28[1] = f14;
				goto both;
			}
			p28[2] = f14;
			if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) != 0 ||
				(*(volatile char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d)) != 0) {
				p34[2] = f04;
			}
			else {
			both:
				p34[0] = r;
				p34[1] = f04;
			}
		}
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		else if (d3_QuadViewEnabled != 0) {
			if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) != 0) {
				p28[1] = f14;
			}
			else if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d)) != 0) {
				p28[0] = f14;
			}
			else {
				p28[2] = f14;
			}
			if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) != 0 ||
				(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d)) != 0) { /* Q */
				p34[2] = f04;
			}
			else {
				p34[0] = r;
				p34[1] = f04;
			}
		}
		else {
			if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) != 0) {
				p28[1] = f14;
			}
			else if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d)) != 0) {
				p28[0] = f14;
			}
			else {
				p28[2] = f14;
			}
			if ((*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x2a)) != 0 ||
				(*(char*) ((char*) control_QueueBuffers.io_KeyDownTable + 0x1d)) != 0) { /* N */
				p34[2] = f04;
			}
			else {
				p34[0] = r;
				p34[1] = f04;
			}
		}
		dirty = d3_StepObjectBasisTransform((void*) d3_DebugSelectedNode, p34, p28, (void*) handle, p44, rotation);
		changed = (u8) dirty >> 1;
		dirty &= 1;
		if (dirty != 0) {
			d3_SetNodePosition((char*) d3_DebugSelectedNode, p44);
		}
		if (changed != 0 && d3_DebugSelectedNode != d3_TopViewCamera && d3_DebugSelectedNode != d3_FrontViewCamera &&
			d3_DebugSelectedNode != d3_SideViewCamera) {
			d3_SetObjectRotation((char*) d3_DebugSelectedNode, rotation);
		}
	}
	if (d3_DebugObjLeftDragActive != 0 && (*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0xc)) != 0) {
		d3_DebugObjLeftDragActive = 0;
		UpdateSceneLighting(1);
		dirty = 1;
	}
	if (d3_DebugObjRightDragActive != 0 && (*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0) {
		d3_DebugObjRightDragActive = 0;
		UpdateSceneLighting(1);
		dirty = 1;
	}
	return (u8) (d3_HandleDebugCameraHotkeys() | dirty) || changed;
}
#endif
