/* clang-format off */
#include <ctype.h>
#include <string.h>
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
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

extern char str_empty[];

#define PART(i) ((*(FLOOR_PART_REC**) (o + 0x7da0))[i])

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
					vfs_WriteCString(stream, str_empty);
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
				if (PART(i).model != 0) {
					vfs_WriteCString(s, (const char*) PART(i).model);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, PART(i).model->f5e & 0xf);
					vfs_WriteByte(s, PART(i).model->f54 & 1);
				}
				else {
					vfs_WriteCString(s, str_empty);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, 0);
					vfs_WriteByte(s, 0);
				}
				vfs_WriteByte(s, PART(i).b8);
				vfs_WriteByte(s, PART(i).b9);
				vfs_WriteByte(s, PART(i).flags & 1);
				vfs_WriteByte(s, (PART(i).flags >> 1) & 1);
				vfs_WriteInt32(s, PART(i).e);
				vfs_WriteInt32(s, PART(i).c);
				vfs_WriteInt32(s, PART(i).d);
				vfs_WriteVec4(s, PART(i).v18);
				vfs_WriteVec4(s, PART(i).v28);
				vfs_WriteInt(s, PART(i).f154);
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

#endif
/* --- d3_WriteSceneObjectCallback.c --- */
#if !defined(REBREW_GOLD)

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
#endif

/* --- d3_GetSceneVersionSlotCount.c --- */
#if !defined(REBREW_GOLD)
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
#endif

/* --- d3_SaveSceneFile.c --- */
#if !defined(REBREW_GOLD)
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
	vfs_WriteInt32(s, (*(int*) &d3_SceneFogStart));
	vfs_WriteInt32(s, (*(int*) &d3_SceneFogEnd));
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
#endif

/* --- d3_LoadSceneHeaderAndObjects.c --- */
#if !defined(REBREW_GOLD)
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

extern VECTOR3 d3_SceneLightingVec;
#ifdef REBREW_GOLD
extern float d3_SceneFogDistance;
extern int d3_SceneBackgroundColor;
void wr_object(int, Node*);
/* Gold writes integers and floats with one function. */
#define WRITE_FLOAT ((void (*)(void*, float)) vfs_WriteInt)
#define FOG_DISTANCE d3_SceneFogDistance
#define FOG_COLOR d3_SceneBackgroundColor
#define WRITE_NODE(s, n) wr_object((int) (s), (Node*) (n))
#else
#define WRITE_FLOAT ((void (*)(void*, float)) vfs_WriteInt32)
#define FOG_DISTANCE 0.0f
#define FOG_COLOR d3_FogColor
#define WRITE_NODE(s, n) d3_WriteSceneNodeTree((int) (s), (struct Node*) (n))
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
	vfs_WriteCString(s, (const char*) d3_MegaCamera);
	WRITE_FLOAT(s, FOG_DISTANCE);
	vfs_WriteVec3(s, &d3_SceneAmbientColor);
	vfs_WriteVec3(s, &d3_SceneLightingVec);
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
	for (p = d3_ObjectListHead; p != d3_SceneRootSentinel; p = d3_GetNextSceneNode(p)) {
		n++;
	}
	vfs_WriteInt(s, n);
	for (p = d3_ObjectListHead; p != d3_SceneRootSentinel; p = d3_GetNextSceneNode(p)) {
		WRITE_NODE(s, p);
	}
	vfs_WriteByte(s, d3_CurrentFloor != 0);
	if (d3_CurrentFloor != 0) {
		d3_SaveFloor(s, (char*) d3_CurrentFloor);
	}
	d3_WriteEventTable(s, (void*) ((SCENE_CONFIG*) d3_ActiveScene)->x3c8);
	if (stream == 0) {
		CloseVfsStream(s);
	}
}

/* --- rd_object.c --- */
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/object_kinds.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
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
void d3_LoadTextureSurface(void* resource);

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

#ifdef REBREW_GOLD
#define vfs_ReadDwordTL vfs_ReadDword
#endif
int ReadVfsFourDwords(char*, void*);
int d3_LoadOrReuseTexture(char* name, FLOOR_COLOR_BITS style, unsigned char flags, unsigned int control);
#ifdef REBREW_GOLD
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

int vfs_ReadByte(void* stream, void* dst);
int vfs_ReadDword(void* stream, void* dst);
char* d3_GetNextSceneNode(char* object);
void d3_DisposeObject(char* object);
void d3_RegisterSceneObject(char* object);
char* d3_CloneObject(char* object);
int d3_GetSceneVersionSlotCount(unsigned version);
void d3sm_Rebuild(char* resource, int mode);
void d3sm_Destroy(char* object);
int strcmpi(const char* a, const char* b);

#ifdef REBREW_GOLD
#define d3_GetSceneVersionSlotCount d3_GetScenePresetCount
#undef vfs_ReadDwordTL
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
		obj = d3_ObjectListHead;
		while (obj != d3_SceneRootSentinel) {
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

/* --- d3_LoadObjectFile.c --- */
extern unsigned char d3_MissingLodFlag;

int vfs_ReadDwordTL(void* stream, void* dst);
void d3_AppendObjectSibling(char* object, char* sibling);
void d3_AttachSceneNode(char* object, char* child);

/* Reads one object, or a list of objects, and attaches them under the parent. */
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#define vfs_ReadDwordTL vfs_ReadDword
#endif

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
