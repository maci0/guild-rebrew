/* clang-format off */
#include <string.h>
/* clang-format on */

/* One 0x21c-byte record of the 0x7f4ca0 entity table. Only the fields this
 * body reads are named; the rest stays padding. */
typedef struct Ent {
	unsigned short id;  /* 0x00 */
	unsigned char kind; /* 0x02 */
	char pad3;          /* 0x03 */
	int key;            /* 0x04 */
	char pad8;          /* 0x08 */
	unsigned char b9;   /* 0x09 */
	char padA[0x50 - 0xa];
	unsigned short w50; /* 0x50 */
	char pad52[0x58 - 0x52];
	unsigned char b58; /* 0x58 */
	char pad59[0x5c - 0x59];
	int sel[8]; /* 0x5c */
	char pad7c[0x21c - 0x7c];
} Ent;
/* SIZE 0x21c */

/* One 0x38-byte result row. */
typedef struct Row {
	Ent* ent; /* 0x00 */
	char pad4[0x2c - 4];
	int cls;       /* 0x2c */
	int val;       /* 0x30 */
	char pad34[4]; /* 0x34 */
} Row;
/* SIZE 0x38 */

/* Iterator node returned by he_StartHandlungSearch / he_fn_Handlung. */
typedef struct Node {
	char pad0[0xac];
	int keyac; /* 0xac */
	int b0;    /* 0xb0 */
} Node;
/* SIZE 0xb4 */

int gm_LookupEntityRecordById(int);
void d2_BuildPersonStatusDesc(Row*);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
Node* he_fn_Handlung(void);
Node* he_StartHandlungSearch(int, int, int);

extern char gm_EntitySlotTable[];

/* ADDRESS: GOLDTL 0x005cb440 */
/* ADDRESS: GOLDDETL 0x005aced0 */
/* ADDRESS: GOLDDE 0x005bf0d0 */
int d2_CollectDynastyCandidates(Ent* subject, unsigned int capacity, Row* rows, int filterKind)
{
	int n;
	int i;
	int j;
	Ent* e;
	Node* p;
	Row* o;

	n = 0;
	if (capacity == 0) {
		for (i = 0; i < 768; i++) {
			e = &((Ent*) gm_EntitySlotTable)[i];
			if (e == subject || e->id == 0xffff || e->kind >= 10) {
				continue;
			}
			for (j = 0; j < 8; j++) {
				if (subject->sel[j] == e->key) {
					goto found;
				}
			}
			if (e->w50 != subject->w50 || e->b58 != subject->b58) {
				continue;
			}
		found:
			n++;
		}
		for (p = he_StartHandlungSearch(1, 0, 0x41); p != 0; p = he_fn_Handlung()) {
			if (p->keyac == subject->key) {
				n++;
				break;
			}
		}
		return n;
	}
	o = rows;
	memset(rows, 0, capacity * sizeof(Row));
	n = 0;
	for (i = 0; i < 768; i++) {
		if (n < capacity) {
			e = &((Ent*) gm_EntitySlotTable)[i];
			if (e == subject || e->id == 0xffff || e->kind >= 10) {
				goto next_entity;
			}
			for (j = 0; j < 8; j++) {
				if (subject->sel[j] == e->key) {
					switch (j) {
					default:
						o->ent = e;
						o->cls = (e->b9 != 0) + 6;
						break;
					case 2:
						o->ent = e;
						o->cls = 1;
						break;
					case 1:
						o->ent = e;
						o->cls = 0;
						break;
					case 0:
						o->ent = e;
						o->cls = (e->b9 != 0) + 4;
						break;
					}
					n++;
					o++;
					goto next_entity;
				}
			}
			if (e->w50 == subject->w50 && e->b58 == subject->b58) {
				o->ent = e;
				o->cls = (e->b9 != 0) + 2;
				n++;
				o++;
			}
		}
		else {
			break;
		}
	next_entity:;
	}
	if (n < capacity) {
		for (p = he_StartHandlungSearch(1, 0, 0x41); p != 0; p = he_fn_Handlung()) {
			if (p->keyac == subject->key) {
				e = (Ent*) gm_LookupEntityRecordById(p->b0);
				if (e != 0 && e->key != subject->sel[0]) {
					rows[n].ent = e;
					rows[n].cls = (e->b9 != 0) + 8;
					n++;
				}
				break;
			}
		}
	}
	for (i = 0; i < n; i++) {
		d2_BuildPersonStatusDesc(&rows[i]);
		rows[i].val = gm_MatchesTargetFilter(subject->id, rows[i].ent->id, filterKind, 0);
	}
	return n;
}
