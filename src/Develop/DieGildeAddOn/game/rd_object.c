#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
int vfs_ReadByte(void* stream, void* dst);
char* vfs_ReadCString(void* stream, char* dst);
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
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
int vfs_ReadByte(void* stream, void* dst);
char* vfs_ReadCString(void* stream, char* dst);
int vfs_ReadDword(void* stream, void* dst);
int vfs_ReadDwordTL(void* stream, void* dst);
void vfs_ReadVec3(void* stream, void* dst);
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
void d3_LoadTextureSurfaceTl(void* resource);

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
					kind = d3_OBJECT_MODEL;
					break;
				case 4:
					kind = 5;
					break;
				case 5:
					kind = 6;
					break;
				case 6:
					kind = 7;
					break;
				case 7:
					kind = 8;
					break;
				case 8: /* NOLINT(bugprone-branch-clone): preserve the native switch layout. */
					kind = 2;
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
						vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x28);
						vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x24);
						vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x2c);
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38 + 0x18);
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38);
						vfs_ReadVec3(stream, RD_LIGHTS(object) + off * 0x38 + 0x0c);
						if (version >= 0x3a6c00acu) {
							vfs_ReadDword(stream, RD_LIGHTS(object) + off * 0x38 + 0x30);
							vfs_ReadDwordTL(stream, RD_LIGHTS(object) + off * 0x38 + 0x34);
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
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x28) =
								((D3_OBJECT_VIEW_TL*) object)->lightRange.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x24) =
								((D3_OBJECT_VIEW_TL*) object)->lightIntensity.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x2c) =
								((D3_OBJECT_VIEW_TL*) object)->lightAttenuationScale.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x00) =
								((D3_OBJECT_VIEW_TL*) object)->positionX.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x04) =
								((D3_OBJECT_VIEW_TL*) object)->positionY.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x08) =
								((D3_OBJECT_VIEW_TL*) object)->positionZ.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x18) =
								((D3_OBJECT_VIEW_TL*) object)->lightColorRed.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x1c) =
								((D3_OBJECT_VIEW_TL*) object)->lightColorGreen.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x20) =
								((D3_OBJECT_VIEW_TL*) object)->lightColorBlue.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x0c) =
								((D3_OBJECT_VIEW_TL*) object)->lightRange.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x10) =
								((D3_OBJECT_VIEW_TL*) object)->lightIntensity.s32;
							*(int*) (RD_LIGHTS(object) + i * 0x38 + 0x14) =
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
									d3_LoadTextureSurfaceTl(*(char**) (entries + type * 4));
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
