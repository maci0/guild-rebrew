/* clang-format off */
#include <ctype.h>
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

char d3_DebugMouseAxisXEnabled = 1;
char d3_DebugMouseAxisYEnabled = 1;

void vfs_WriteByte(void* stream, unsigned char val);
void vfs_WriteCString(void* stream, const char* str);
void vfs_WriteInt32(void* stream, int val);
void vfs_WriteInt(void* stream, int val);
void vfs_WriteVec3(void* stream, void* vec);
void vfs_WriteVec4(void* stream, int* vec);
void d3_WriteEventTable(void* stream, void* ev);
void ReportMessage(const char* msg);
char* rd_object(void* stream, char* parent, unsigned int version, unsigned char resources);

#if defined(REBREW_GOLD)
/* --- wr_object.c --- */

/* SIZE 0xc */
typedef struct Vec3 {
	float x;
	float y;
	float z;
} Vec3;

/* SIZE 0x18 */
typedef struct Pair {
	Vec3 a;
	Vec3 b;
} Pair;

/* SIZE 0x38 */
typedef struct ModelItem {
	Vec3 a;
	Vec3 b;
	Vec3 c;
	int i24;
	int i28;
	int i2c;
	int i30;
	int i34;
} ModelItem;

/* SIZE 0x1a4 */
typedef struct ModelData {
	ModelItem items[7];
	char pad188[0x14];
	int i19c;
	int i1a0;
} ModelData;

/* SIZE 0x970 */
typedef struct Model {
	char pad0[0x104];
	char* name;
	char pad108[0x96c - 0x108];
	unsigned char count;
} Model;

typedef struct Node Node;

struct Node {
	char name[0x4c];
	Vec3 pos;
	char pad58[4];
	Vec3 v5c;
	int i68;
	char pad6c[0x18];
	Vec3 v84;
	Vec3 v90;
	Pair pairs[10];
	char pad18c[0x48];
	void* event;
	char pad1d8[0x10];
	ModelData* data;
	Model* model;
	Node* next;
	char pad1f4[8];
	Node* child;
	int i200;
	char pad204[0xc];
	unsigned char flags;
	unsigned char b211;
	unsigned char b212;
	char pad213;
	int i214;
	int type;
	int kind;
	int i220;
};

/* ADDRESS: GOLD 0x0044a2c0 */
/* ADDRESS: GOLDDE 0x0044a2c0 */
void wr_object(int stream_arg, Node* n)
{
	void* stream;
	char buf[0x100];
	char* p;
	int kind;
	int i;
	Node* p2;

	stream = (void*) stream_arg;

	vfs_WriteByte(stream, (n->b211 >> 1) & 1);
	if ((n->b211 & 2) == 0) {
		goto tail;
	}
	kind = n->type;
	if (kind == 1) {
		kind = n->kind;
		if (n->name[0] == '!') {
			vfs_WriteCString(stream, n->name + 1);
		}
		else {
			vfs_WriteCString(stream, n->name);
		}
	}
	else {
		vfs_WriteCString(stream, n->name);
	}
	vfs_WriteInt(stream, n->i200);
	vfs_WriteInt(stream, n->i220);
	vfs_WriteInt(stream, kind);
	vfs_WriteByte(stream, n->type == 1);
	switch (kind) {
	case d3_OBJECT_HIDDEN:
	case d3_OBJECT_MODEL:
		vfs_WriteByte(stream, n->flags >> 7);
		vfs_WriteByte(stream, (n->flags >> 5) & 1);
		vfs_WriteByte(stream, (n->b211 >> 2) & 1);
		vfs_WriteByte(stream, (n->b212 >> 2) & 3);
		vfs_WriteByte(stream, (n->b212 >> 4) & 1);
		vfs_WriteByte(stream, (n->b212 >> 5) & 1);
		vfs_WriteByte(stream, (n->b212 >> 6) & 1);
		vfs_WriteInt(stream, n->i214);
		if (n->model != 0) {
			vfs_WriteInt(stream, n->model->count);
			if (n->model->count > 0) {
				strcpy(buf, n->model->name);
				p = strrchr(buf, '_');
				if (p != 0 && strlen(p) == 2 && isdigit(p[1])) {
					p[0] = 0;
				}
				vfs_WriteCString(stream, buf);
			}
		}
		else {
			vfs_WriteInt(stream, 0);
		}
	case 2:
	case d3_OBJECT_CAMERA:
		vfs_WriteVec3(stream, &n->pos.x);
		vfs_WriteVec3(stream, &n->v84.x);
		vfs_WriteByte(stream, n->b211 & 1);
		if (n->b211 & 1) {
			vfs_WriteVec3(stream, &n->v5c.x);
			vfs_WriteVec3(stream, &n->v90.x);
		}
		for (i = 0; i < 10; i++) {
			vfs_WriteVec3(stream, &n->pairs[i].a.x);
			vfs_WriteVec3(stream, &n->pairs[i].b.x);
		}
		break;
	case 0:
		vfs_WriteByte(stream, n->b211 & 1);
		vfs_WriteInt(stream, n->i68);
		vfs_WriteVec3(stream, &n->pos.x);
		vfs_WriteVec3(stream, &n->v5c.x);
		vfs_WriteVec3(stream, &n->v90.x);
		break;
	case 5:
	case 6:
	case 7:
	case 8:
		vfs_WriteByte(stream, (n->flags >> 5) & 1);
		vfs_WriteByte(stream, (n->b211 >> 4) & 1);
		vfs_WriteInt(stream, *(int*) &n->v90.x);
		vfs_WriteInt(stream, *(int*) &n->v90.y);
		vfs_WriteInt(stream, *(int*) &n->v90.z);
		vfs_WriteVec3(stream, &n->v5c.x);
		vfs_WriteVec3(stream, &n->pos.x);
		vfs_WriteVec3(stream, &n->v84.x);
		vfs_WriteInt(stream, n->data->i19c);
		vfs_WriteInt(stream, n->data->i1a0);
		for (i = 0; i < 7; i++) {
			vfs_WriteInt(stream, n->data->items[i].i28);
			vfs_WriteInt(stream, n->data->items[i].i24);
			vfs_WriteInt(stream, n->data->items[i].i2c);
			vfs_WriteVec3(stream, &n->data->items[i].c.x);
			vfs_WriteVec3(stream, &n->data->items[i].a.x);
			vfs_WriteVec3(stream, &n->data->items[i].b.x);
			vfs_WriteInt(stream, n->data->items[i].i30);
			vfs_WriteInt(stream, n->data->items[i].i34);
		}
		break;
	default:
		ReportMessage("Unknown Object-Type in wr_object()!");
		break;
	}
tail:
	for (p2 = n->child; p2 != 0 && (p2->b211 & 2) == 0; p2 = p2->next)
		;
	vfs_WriteByte(stream, p2 != 0);
	if (p2 != 0) {
		wr_object((int) stream, p2);
	}
	for (p2 = n->next; p2 != 0; p2 = p2->next) {
		if ((p2->flags & 1) == 1) {
			continue;
		}
		if ((p2->b211 & 2) != 0) {
			break;
		}
	}
	vfs_WriteByte(stream, p2 != 0);
	if (p2 != 0) {
		wr_object((int) stream, p2);
	}
	d3_WriteEventTable(stream, n->event);
}

#endif
/* --- d3_WriteSceneNodeTree.c --- */
#if !defined(REBREW_GOLD)

/* SIZE 0xc */
typedef struct WntVec3 {
	float x;
	float y;
	float z;
} WntVec3;

/* SIZE 0x18; two corner vectors per pair record. */
typedef struct WntPair {
	WntVec3 a;
	WntVec3 b;
} WntPair;

/* SIZE 0x38; per-item record inside the model data block. */
typedef struct WntModelItem {
	float a[3];
	float b[3];
	float c[3];
	int i24;
	int i28;
	int i2c;
	int i30;
	int i34;
} WntModelItem;

/* SIZE 0x1a4; model data block. */
typedef struct WntModelData {
	WntModelItem items[7];
	char pad188[0x10];
	int i198;
	int i19c;
} WntModelData;

/* SIZE 0x410; draw model name and count. */
typedef struct WntModel {
	char pad0[0x40c];
	char* name;
	char pad410[0x163c - 0x410];
	unsigned char count;
} WntModel;

typedef struct WntNode WntNode;

struct WntNode {
	char name[0x4c];
	WntVec3 pos;
	char pad58[4];
	WntVec3 v5c;
	int i68;
	char pad6c[0x18];
	WntVec3 v84;
	WntVec3 v90;
	WntPair pairs[10];
	char pad18c[0x48];
	void* event;
	char pad1d8[0x10];
	WntModelData* data;
	WntModel* model;
	char pad1f0[4];
	WntNode* next;
	char pad1f8[8];
	WntNode* child;
	int i204;
	char pad208[0xc];
	unsigned char flags;
	unsigned char b215;
	unsigned char b216;
	char pad217;
	int type;
	int kind;
	int i220;
};

/* ADDRESS: GOLDTL 0x00446540 */
/* ADDRESS: GOLDDETL 0x0043dfa0 */
void d3_WriteSceneNodeTree(int stream_arg, struct Node* n_arg)
{
	void* stream;
	WntNode* n;
	char buf[0x100];
	char* p;
	int kind;
	int i;
	WntNode* p2;

	stream = (void*) stream_arg;
	n = (WntNode*) n_arg;

	vfs_WriteByte(stream, n->flags >> 7);
	if ((n->flags & 0x80) == 0) {
		goto tail;
	}
	kind = n->type;
	if (kind == 1) {
		kind = n->kind;
		if (n->name[0] == '!') {
			vfs_WriteCString(stream, n->name + 1);
		}
		else {
			vfs_WriteCString(stream, n->name);
		}
	}
	else {
		vfs_WriteCString(stream, n->name);
	}
	vfs_WriteInt(stream, n->i204);
	vfs_WriteInt(stream, n->i220);
	vfs_WriteInt(stream, kind);
	vfs_WriteByte(stream, n->type == d3_OBJECT_HIDDEN);
	switch (kind) {
	case d3_OBJECT_HIDDEN:
	case d3_OBJECT_MODEL:
		vfs_WriteByte(stream, (n->flags >> 5) & 1);
		vfs_WriteByte(stream, 1);
		vfs_WriteByte(stream, n->b215 & 1);
		vfs_WriteByte(stream, n->b216 & 3);
		vfs_WriteByte(stream, (n->b216 >> 2) & 1);
		vfs_WriteByte(stream, (n->b216 >> 3) & 1);
		vfs_WriteByte(stream, (n->b216 >> 4) & 1);
		vfs_WriteInt(stream, 0);
		if (n->model != 0) {
			vfs_WriteInt(stream, n->model->count);
			if (n->model->count > 0) {
				strcpy(buf, n->model->name);
				p = strrchr(buf, '_');
				if (p != 0 && strlen(p) == 2 && isdigit(p[1])) {
					p[0] = 0;
				}
				vfs_WriteCString(stream, buf);
			}
		}
		else {
			vfs_WriteInt(stream, 0);
		}
		/* Native flow continues into the 2/3 body: no break in the original. */
	case 2:
	case d3_OBJECT_CAMERA:
		vfs_WriteVec3(stream, &n->pos.x);
		vfs_WriteVec3(stream, &n->v84.x);
		vfs_WriteByte(stream, (n->flags >> 6) & 1);
		if (n->flags & 0x40) {
			vfs_WriteVec3(stream, &n->v5c.x);
			vfs_WriteVec3(stream, &n->v90.x);
		}
		for (i = 0; i < 10; i++) {
			vfs_WriteVec3(stream, &n->pairs[i].a.x);
			vfs_WriteVec3(stream, &n->pairs[i].b.x);
		}
		break;
	case 0:
		vfs_WriteByte(stream, (n->flags >> 6) & 1);
		vfs_WriteInt32(stream, n->i68);
		vfs_WriteVec3(stream, &n->pos.x);
		vfs_WriteVec3(stream, &n->v5c.x);
		vfs_WriteVec3(stream, &n->v90.x);
		break;
	case 5:
	case 6:
	case 7:
	case 8:
		vfs_WriteByte(stream, 1);
		vfs_WriteByte(stream, (n->b215 >> 2) & 1);
		vfs_WriteInt32(stream, *(int*) &n->v90.x);
		vfs_WriteInt32(stream, *(int*) &n->v90.y);
		vfs_WriteInt32(stream, *(int*) &n->v90.z);
		vfs_WriteVec3(stream, &n->v5c.x);
		vfs_WriteVec3(stream, &n->pos.x);
		vfs_WriteVec3(stream, &n->v84.x);
		vfs_WriteInt32(stream, n->data->i198);
		vfs_WriteInt(stream, n->data->i19c);
		for (i = 0; i < 7; i++) {
			vfs_WriteInt32(stream, n->data->items[i].i28);
			vfs_WriteInt32(stream, n->data->items[i].i24);
			vfs_WriteInt32(stream, n->data->items[i].i2c);
			vfs_WriteVec3(stream, n->data->items[i].c);
			vfs_WriteVec3(stream, n->data->items[i].a);
			vfs_WriteVec3(stream, n->data->items[i].b);
			vfs_WriteInt32(stream, n->data->items[i].i30);
			vfs_WriteInt(stream, n->data->items[i].i34);
		}
		break;
	default:
		ReportMessage("Unknown Object-Type in wr_object()!");
		break;
	}
tail:
	for (p2 = n->child; p2 != 0 && (p2->flags & 0x80) == 0; p2 = p2->next)
		;
	vfs_WriteByte(stream, p2 != 0);
	if (p2 != 0) {
		d3_WriteSceneNodeTree((int) stream, (struct Node*) p2);
	}
	for (p2 = n->next; p2 != 0; p2 = p2->next) {
		if ((p2->flags & 1) == 1) {
			continue;
		}
		if ((p2->flags & 0x80) != 0) {
			break;
		}
	}
	vfs_WriteByte(stream, p2 != 0);
	if (p2 != 0) {
		d3_WriteSceneNodeTree((int) stream, (struct Node*) p2);
	}
	d3_WriteEventTable(stream, n->event);
}
#endif

/* --- d3_SaveFloor.c --- */
/* SIZE 0x60 */
typedef struct {
	char pad0[0x54];
	unsigned char f54;
	char pad55[9];
	unsigned char f5e;
	char pad5f[1];
} FLOOR_MODEL_HDR;

/* SIZE 0x158 */
typedef struct {
	FLOOR_MODEL_HDR* model;
	int pad4;
	char b8;
	char b9;
	unsigned char flags;
	char padb;
	int c;
	int d;
	int e;
	int v18[4];
	int v28[4];
	char pad38[0x154 - 0x38];
	int f154;
} FLOOR_PART_REC;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044a770 */
/* ADDRESS: GOLDDE 0x0044a770 */
void d3_SaveFloor(void* stream, char* model)
{
	char* name;
	char* row;
	char* object;
	int index;
	int offset;
	int count;

	name = model + 0x19e4;
	vfs_WriteCString(stream, name);
	if (*name) {
		count = ((D3_FLOOR_GOLD*) model)->heightGridSide.s32;
		vfs_WriteInt(stream, count);
		count = ((D3_FLOOR_GOLD*) model)->heightGridSide.s32;
		vfs_WriteArray((int) stream, count, count, ((D3_FLOOR_GOLD*) model)->heightMap.s32);
		count = ((D3_FLOOR_GOLD*) model)->heightGridSide.s32;
		vfs_WriteArray((int) stream, count * 4, count, ((D3_FLOOR_GOLD*) model)->lightOffsets.s32);
		vfs_WriteByte(stream, ((D3_FLOOR_GOLD*) model)->waterHeightMap.s32 != 0);
		if (((D3_FLOOR_GOLD*) model)->waterHeightMap.s32) {
			vfs_WriteInt(stream, ((D3_FLOOR_GOLD*) model)->waterRegionCount);
			if (0 < ((D3_FLOOR_GOLD*) model)->waterRegionCount) {
				count = ((D3_FLOOR_GOLD*) model)->heightGridSide.s32;
				vfs_WriteArray((int) stream, count, count, ((D3_FLOOR_GOLD*) model)->waterHeightMap.s32);
			}
			index = 0;
			while (index < ((D3_FLOOR_GOLD*) model)->waterRegionCount) {
				offset = index * 0x158;
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				object = *(char**) row;
				if (object) {
					vfs_WriteCString(stream, object);
					vfs_WriteByte(stream, 0);
					row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
					object = *(char**) row;
					vfs_WriteByte(stream, object[0x72] & 0xf);
					row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
					object = *(char**) row;
					vfs_WriteByte(stream, object[0x68] & 1);
				}
				else {
					vfs_WriteCString(stream, "");
					vfs_WriteByte(stream, 0);
					vfs_WriteByte(stream, 0);
					vfs_WriteByte(stream, 0);
				}
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteByte(stream, row[8]);
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteByte(stream, row[9]);
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteByte(stream, row[0xa] & 1);
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteByte(stream, ((unsigned char) row[0xa] >> 1) & 1);
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteInt(stream, *(unsigned int*) (row + 0x14));
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteInt(stream, *(unsigned int*) (row + 0xc));
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteInt(stream, *(unsigned int*) (row + 0x10));
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteVec4(stream, (int*) (row + 0x18));
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteVec4(stream, (int*) (row + 0x28));
				row = ((D3_FLOOR_GOLD*) model)->waterRegions.p + offset;
				vfs_WriteInt(stream, *(unsigned int*) (row + 0x154));
				index++;
			}
		}
	}
	else {
		vfs_WriteByte(stream, 0);
	}
	vfs_WriteCString(stream, model + 0x1a24);
	if (model[0x1a24]) {
		count = ((D3_FLOOR_GOLD*) model)->heightGridSide.s32;
		vfs_WriteArray((int) stream, count, count, (int) ((D3_FLOOR_GOLD*) model)->textureMap);
	}
	name = ((D3_FLOOR_GOLD*) model)->textureNames;
	count = 8;
	do {
		vfs_WriteCString(stream, name);
		name += 0x40;
	} while (--count);
	vfs_WriteInt(stream, ((D3_FLOOR_GOLD*) model)->horizontalCellSize.u32);
	vfs_WriteInt(stream, ((D3_FLOOR_GOLD*) model)->heightUnitScale.u32);
	vfs_WriteVec3(stream, (int*) (model + 0x90));
}
#else
/* ADDRESS: GOLDTL 0x004469e0 */
/* ADDRESS: GOLDDETL 0x0043e440 */
void d3_SaveFloor(void* s, char* o)
{
	void* buf;
	int i;

	vfs_WriteCString(s, o + 0x7da4);
	if (o[0x7da4] != 0) {
		vfs_WriteInt(s, ((D3_FLOOR_TL*) o)->heightGridSide);
		vfs_WriteArray(
			(int) s,
			((D3_FLOOR_TL*) o)->heightGridSide,
			((D3_FLOOR_TL*) o)->heightGridSide,
			(int) ((D3_FLOOR_TL*) o)->heightMap.vp
		);
		buf = m_alloc(((D3_FLOOR_TL*) o)->heightGridSide * ((D3_FLOOR_TL*) o)->heightGridSide * 4, "!d3:LOfs");
		vfs_WriteArray((int) s, ((D3_FLOOR_TL*) o)->heightGridSide * 4, ((D3_FLOOR_TL*) o)->heightGridSide, (int) buf);
		m_FreeTracked(buf);
		vfs_WriteByte(s, ((D3_FLOOR_TL*) o)->waterHeightMap.s32 != 0);
		if (((D3_FLOOR_TL*) o)->waterHeightMap.s32 != 0) {
			vfs_WriteInt(s, ((D3_FLOOR_TL*) o)->waterRegionCount);
			if (((D3_FLOOR_TL*) o)->waterRegionCount > 0) {
				vfs_WriteArray(
					(int) s,
					((D3_FLOOR_TL*) o)->heightGridSide,
					((D3_FLOOR_TL*) o)->heightGridSide,
					(int) ((D3_FLOOR_TL*) o)->waterHeightMap.vp
				);
			}
			for (i = 0; i < ((D3_FLOOR_TL*) o)->waterRegionCount; i++) {
				if ((*(FLOOR_PART_REC**) (o + 0x7da0))[i].model != 0) {
					vfs_WriteCString(s, (const char*) (*(FLOOR_PART_REC**) (o + 0x7da0))[i].model);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].model->f5e & 0xf);
					vfs_WriteByte(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].model->f54 & 1);
				}
				else {
					vfs_WriteCString(s, "");
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, 0);
				}
				vfs_WriteByte(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].b8);
				vfs_WriteByte(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].b9);
				vfs_WriteByte(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].flags & 1);
				vfs_WriteByte(s, ((*(FLOOR_PART_REC**) (o + 0x7da0))[i].flags >> 1) & 1);
				vfs_WriteInt32(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].e);
				vfs_WriteInt32(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].c);
				vfs_WriteInt32(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].d);
				vfs_WriteVec4(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].v18);
				vfs_WriteVec4(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].v28);
				vfs_WriteInt(s, (*(FLOOR_PART_REC**) (o + 0x7da0))[i].f154);
			}
		}
	}
	else {
		vfs_WriteByte(s, 0);
	}
	vfs_WriteCString(s, o + 0x7de4);
	if (o[0x7de4] != 0) {
		vfs_WriteArray(
			(int) s,
			((D3_FLOOR_TL*) o)->heightGridSide,
			((D3_FLOOR_TL*) o)->heightGridSide,
			(int) ((D3_FLOOR_TL*) o)->textureMap.vp
		);
	}
	for (i = 0; i < 8; i++) {
		vfs_WriteCString(s, ((D3_FLOOR_TL*) o)->textureNames + i * 0x40);
	}
	vfs_WriteInt32(s, ((D3_FLOOR_TL*) o)->cellXAxisX.s32);
	vfs_WriteInt32(s, ((D3_FLOOR_TL*) o)->cellZAxisY.s32);
	vfs_WriteVec3(s, o + 0x50);
}
#endif

#if defined(REBREW_GOLD)
/* --- d3_GetScenePresetCount.c --- */
/* ADDRESS: GOLD 0x0044a9e0 */
/* ADDRESS: GOLDDE 0x0044a9e0 */
int d3_GetScenePresetCount(unsigned int a)
{
	if (a >= 0x3a6c00ba) {
		return 7;
	}
	if (a >= 0x3a6c00a5) {
		return 6;
	}
	return (a < 0x3a6c00a1 ? -4 : 0) + 4;
}
#else
/* --- d3_WriteSceneObjectCallback.c --- */
char d3_WriteSceneObjectCallback(void* node, void* stream)
{
	int saved;

	vfs_WriteByte(stream, 1);
	saved = *(int*) ((char*) node + 0x1f4);
	*(int*) ((char*) node + 0x1f4) = 0;
	d3_WriteSceneNodeTree((int) stream, (struct Node*) node);
	*(int*) ((char*) node + 0x1f4) = saved;
	return 1;
}

/* --- d3_GetSceneVersionSlotCount.c --- */
/* ADDRESS: GOLDTL 0x00446ca0 */
/* ADDRESS: GOLDDETL 0x0043e6c0 */
int d3_GetSceneVersionSlotCount(unsigned version)
{
	if (version >= 0x3a6c00ba) {
		return 7;
	}
	if (version >= 0x3a6c00a5) {
		return 6;
	}
	if (version >= 0x3a6c00a1) {
		return 4;
	}
	return 0;
}

/* --- d3_SaveSceneFile.c --- */
typedef struct {
	int k;
	int a;
	int b;
} D3_CAM_KEY;
/* SIZE 0xc */
typedef struct {
	int pos[3];
	int dir[3];
	D3_CAM_KEY keys[6];
} D3_CAM;
/* SIZE 0x60 */

extern VECTOR3 d3_SceneLightingVec;

void d3_VisitSceneObjects(int scene, int node, int kind, void* callback, void* ctx);

/* ADDRESS: GOLDTL 0x00446cd0 */
void d3_SaveSceneFile(char* name, void* stream)
{
	void* s;
	int i;
	int j;

	s = stream;
	if (s == 0) {
		s = vfs_Tfopen(name, "wb", vfs_RootDir);
		if (s == 0) {
			return;
		}
	}
	d3_SceneRenderLock++;
	vfs_WriteInt(s, 0x3a6c00bb);
	vfs_WriteInt32(s, 0);
	vfs_WriteVec3(s, ((int*) &d3_SceneAmbientColor));
	vfs_WriteVec3(s, ((int*) &d3_SceneLightingVec));
	vfs_WriteInt(s, d3_FogColor);
	vfs_WriteInt32(s, (*(int*) &d3_ScanHeadStorage.d3_SceneFogStart));
	vfs_WriteInt32(s, (*(int*) &d3_FrameDepthBuffers.d3_SceneFogEnd));
	for (i = 0; i < 7; i++) {
		vfs_WriteVec3(s, (int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a);
		vfs_WriteVec3(s, (int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b);
		for (j = 0; j < 6; j++) {
			vfs_WriteInt(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[j].color);
			vfs_WriteInt32(s, *(int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[j].f4);
			vfs_WriteInt32(s, *(int*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[j].f8);
		}
	}
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x18, (void*) d3_WriteSceneObjectCallback, s);
	vfs_WriteByte(s, 0);
	if (stream == 0) {
		CloseVfsStream(s);
	}
	d3_SceneRenderLock--;
}

/* --- d3_LoadSceneHeaderAndObjects.c --- */
/* SIZE 0xc */
typedef VECTOR3 LshVec3;
/* SIZE 0xc */
typedef struct {
	int color;
	float f4;
	float f8;
} Pal;

/* SIZE 0x60 */
typedef struct {
	LshVec3 a;
	LshVec3 b;
	Pal pal[6];
} Slot;

int vfs_ReadDwordTL(void* stream, void* dst);
int vfs_ReadDword(void* stream, void* dst);
void vfs_ReadVec3(void* stream, void* dst);
int vfs_ReadByte(void* stream, void* dst);
int d3_GetSceneVersionSlotCount(unsigned version);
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
#endif

/* --- d3_SaveScene.c --- */

/* SIZE 0x3cc */
typedef struct {
	char p0[0xb4];
	int xb4;
	char pb8[0x310];
	int x3c8;
} SCENE_CONFIG;

extern int d3_MegaCamera;
#ifdef REBREW_GOLD
extern VECTOR3 d3_SceneLightingVec;
void wr_object(int, Node*);
#endif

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
	vfs_WriteCString(s, (const char*) d3_MegaCamera);
#ifdef REBREW_GOLD
	((void (*)(void*, float)) vfs_WriteInt)(s, d3_SceneFogDistance);
	vfs_WriteVec3(s, &d3_SceneAmbientColor);
	vfs_WriteVec3(s, &d3_SceneLightingVec);
	vfs_WriteInt(s, ((SCENE_CONFIG*) d3_ActiveScene)->xb4);
	vfs_WriteInt(s, d3_FogColor);
	((void (*)(void*, float)) vfs_WriteInt)(s, d3_ScanHeadStorage.d3_SceneFogStart);
	((void (*)(void*, float)) vfs_WriteInt)(s, d3_FrameDepthBuffers.d3_SceneFogEnd);
	for (i = 0; i < 7; i++) {
		vfs_WriteVec3(s, (VECTOR3*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a);
		vfs_WriteVec3(s, (VECTOR3*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b);
		for (k = 0; k < 6; k++) {
			vfs_WriteInt(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].color);
			((void (*)(void*, float)) vfs_WriteInt)(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f4);
			((void (*)(void*, float)) vfs_WriteInt)(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f8);
		}
	}
	n = 0;
	for (p = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
		 p != d3_RootData.d3_SceneRootSentinel;
		 p = d3_GetNextSceneNode(p)) {
		n++;
	}
	vfs_WriteInt(s, n);
	for (p = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
		 p != d3_RootData.d3_SceneRootSentinel;
		 p = d3_GetNextSceneNode(p)) {
		wr_object((int) s, (Node*) p);
	}
#else
	((void (*)(void*, float)) vfs_WriteInt32)(s, 0.0f);
	vfs_WriteVec3(s, &d3_SceneAmbientColor);
	vfs_WriteVec3(s, &d3_SceneLightingVec);
	vfs_WriteInt(s, ((SCENE_CONFIG*) d3_ActiveScene)->xb4);
	vfs_WriteInt(s, d3_FogColor);
	((void (*)(void*, float)) vfs_WriteInt32)(s, d3_ScanHeadStorage.d3_SceneFogStart);
	((void (*)(void*, float)) vfs_WriteInt32)(s, d3_FrameDepthBuffers.d3_SceneFogEnd);
	for (i = 0; i < 7; i++) {
		vfs_WriteVec3(s, (VECTOR3*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].a);
		vfs_WriteVec3(s, (VECTOR3*) &((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].b);
		for (k = 0; k < 6; k++) {
			vfs_WriteInt(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].color);
			((void (*)(void*, float)) vfs_WriteInt32)(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f4);
			((void (*)(void*, float)) vfs_WriteInt32)(s, ((D3_SCENE_SLOT*) d3_CurrentLightingPreset)[i].pal[k].f8);
		}
	}
	n = 0;
	for (p = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
		 p != d3_RootData.d3_SceneRootSentinel;
		 p = d3_GetNextSceneNode(p)) {
		n++;
	}
	vfs_WriteInt(s, n);
	for (p = (*(char**) ((char*) d3_FrameDepthBuffers.d3_SceneObjectHeadSentinel + 0x1f4));
		 p != d3_RootData.d3_SceneRootSentinel;
		 p = d3_GetNextSceneNode(p)) {
		d3_WriteSceneNodeTree((int) s, (struct Node*) p);
	}
#endif
	vfs_WriteByte(s, d3_CurrentFloor != 0);
	if (d3_CurrentFloor != 0) {
		d3_SaveFloor(s, (char*) d3_CurrentFloor);
	}
	d3_WriteEventTable(s, (void*) ((SCENE_CONFIG*) d3_ActiveScene)->x3c8);
	if (stream == 0) {
		CloseVfsStream(s);
	}
}
