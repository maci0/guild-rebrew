/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include <math.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
/* SIZE 0x58 */
typedef struct {
	char pad0[0x4c];
	float x;
	float y;
	float z;
} Pos57aa;

#pragma pack(push, 1)
/* SIZE 0xa9 */
typedef struct {
	unsigned char office;
	char pad1[0x26];
	unsigned short owner;
	char pad29[0x38];
	Pos57aa* pos;
	char pad65[0x44];
} Bld57aa;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} Office57aa;
#pragma pack(pop)

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x164];
	Bld57aa* home;
	Bld57aa* work;
	char pad174[0xa8];
} Unit57aa;

extern unsigned char* lpGebaeudeINST;
extern unsigned char* lpGebaeudePROT;
extern char* gm_CityEntity;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
extern char str_empty[];

int he_InflictAffliction(ENTITY_SLOT* off, float chance, int kind, float* out);
void he_ResolveAccidentOutcome(int, Unit57aa*, Unit57aa*, Bld57aa*, int, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec57aa;

__inline static void v3set(Vec57aa* d, float x, float y, float z)
{
	d->x = x;
	d->y = y;
	d->z = z;
}

__inline static float v3len(Vec57aa* v)
{
	float l;

	l = sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
	return l;
}

/* ADDRESS: GOLDTL 0x0057aab0 */
/* ADDRESS: GOLDDETL 0x00560910 */
/* ADDRESS: GOLDDE 0x00572310 */
void he_ApplyBuildingAura(Bld57aa* self, int mode, int who, int side)
{
	float range;
	float d;
	Unit57aa* house;
	int i;
	int tmp;
	Vec57aa p;
	Vec57aa q;
	Vec57aa dv;
	char buf[0x800];
	Bld57aa* b;
	Pos57aa* bp;
	unsigned int lo;
	unsigned int hi;
	BUILDING_PROTOTYPE* o;
	int role;
	int v;
	int j;
	Unit57aa* u;

	if (self->pos == 0) {
		return;
	}
	if (mode == 2) {
		range = 1500.0f;
	}
	else if (mode == 1) {
		range = 800.0f;
	}
	else {
		range = 400.0f;
	}
	v3set(&p, self->pos->x, self->pos->y, self->pos->z);
	for (i = 0; i < 0x100; i++) {
		lo = 0;
		b = &((Bld57aa*) lpGebaeudeINST)[i];
		o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[b->office];
		hi = 0;
		if (o->category > 0x1f) {
			hi = 1 << (o->category - 0x20);
		}
		else {
			lo = 1 << o->category;
		}
		if (b->owner == 0xffff || b->owner == *((unsigned short*) gm_CityEntity)) {
			continue;
		}
		bp = b->pos;
		if (bp == 0) {
			continue;
		}
		if (!(lo & 0x807c4116) && !(hi & 1)) {
			continue;
		}
		v3set(&q, bp->x, bp->y, bp->z);
		dv.x = p.x - q.x;
		dv.y = p.y - q.y;
		dv.z = p.z - q.z;
		house = ((Unit57aa*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[b->owner]);
		if ((d = v3len(&dv)) > range) {
			continue;
		}
		for (j = 0; j < 768; j++) {
			u = ((Unit57aa*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[j]);
			if (u->id == 0xffff || u->type >= 10 || (u->owner & 3) != side) {
				continue;
			}
			if (u->home != 0 && u->home == b) {
				role = 3;
			}
			else if (u->work != 0 && u->work == b) {
				role = 2;
			}
			else if (house == u) {
				role = 1;
			}
			else {
				continue;
			}
			v = he_InflictAffliction((ENTITY_SLOT*) u, (1.0f - d / range) * 0.5f + 0.25f, who, (float*) &tmp);
			if (v == 0) {
				continue;
			}
			if (role == 3) {
				he_ResolveAccidentOutcome(0, u, house, b, v, tmp);
			}
			else if (role == 1 && (u->type == 6 || u->type == 7)) {
				io_FormatTextBuffer(buf, 0x163c, v + 0x1632);
				he_PostEntityMessage(u->owner, -1, buf, 0, 0x5f7, str_empty);
			}
		}
	}
}
