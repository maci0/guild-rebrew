#include <string.h>
extern unsigned char g_entity_base[];

/* One 0x21c-byte record of the 0x7f4ca0 entity table. Only the fields this
 * body reads are named; the rest stays padding. */
typedef struct Ent {
	unsigned short id;        /* 0x00 */
	unsigned char kind;       /* 0x02 */
	char pad3;                /* 0x03 */
	int key;                  /* 0x04 */
	char pad8;                /* 0x08 */
	unsigned char b9;         /* 0x09 */
	char padA[0x50 - 0xa];
	unsigned short w50;       /* 0x50 */
	char pad52[0x58 - 0x52];
	unsigned char b58;        /* 0x58 */
	char pad59[0x5c - 0x59];
	int sel[8];               /* 0x5c */
	char pad7c[0x21c - 0x7c];
} Ent;
/* SIZE 0x21c */

/* One 0x38-byte result row. */
typedef struct Row {
	Ent* ent;                 /* 0x00 */
	char pad4[0x2c - 4];
	int cls;                  /* 0x2c */
	int val;                  /* 0x30 */
	char pad34[4];            /* 0x34 */
} Row;
/* SIZE 0x38 */

/* Iterator node returned by he_StartHandlungSearch / he_fn_Handlung. */
typedef struct Node {
	char pad0[0xac];
	int keyac;                /* 0xac */
	int b0;                   /* 0xb0 */
} Node;
/* SIZE 0xb4 */

int gm_LookupEntityRecordById(int);
void d2_BuildPersonStatusDesc(Row*);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
Node* he_fn_Handlung(void);
Node* he_StartHandlungSearch(int, int, int);

extern unsigned char g_slot_table[];


#if defined(REBREW_GOLD)
#define DYNASTY_TABLE 0x770b80
#define DYNASTY_TABLE_END 0x7d5f80
#else
#define DYNASTY_TABLE g_slot_table
#define DYNASTY_TABLE_END g_entity_base
#endif

/* ADDRESS: GOLDTL 0x005cb440 */
/* ADDRESS: GOLDDE 0x005aced0 */
int d2_CollectDynastyCandidates(Ent* subject, int capacity, Row* rows, int filterKind)
{
	register int n;
	int i;
	int key;
	unsigned short w50;
	Ent* e;
	Node* p;
	Row* o;

	n = 0;
	if (capacity == 0) {
		e = (Ent*) DYNASTY_TABLE;
		do {
			if (e == (Ent*) DYNASTY_TABLE_END) {
				goto next1;
			}
			if (e == subject) {
				goto next1;
			}
			if (e->id == 0xffff) {
				goto next1;
			}
			if (e->kind >= 0xa) {
				goto next1;
			}
			key = e->key;
			for (i = 0; i < 8; i++) {
				if ((subject->sel[i] - key) == 0) {
					goto matched1;
				}
			}
			w50 = e->w50;
			if (w50 != subject->w50) {
				goto next1;
			}
			if (e->b58 != subject->b58) {
				goto next1;
			}
		matched1:
			n++;
		next1:
			e++;
		} while ((int) e < (int) DYNASTY_TABLE_END);
		p = he_StartHandlungSearch(1, 0, 0x41);
		while (p != 0) {
			if (p->keyac == subject->key) {
				n++;
				return n;
			}
			p = he_fn_Handlung();
		}
		return n;
	}
	memset(rows, 0, capacity * 0x38);
	n = 0;
	o = rows;
	e = (Ent*) DYNASTY_TABLE;
	goto check2;
next:
	e++;
	if ((int) e < (int) DYNASTY_TABLE_END) {
	check2:
		if ((unsigned int) n >= (unsigned int) capacity) {
			goto done2;
		}
		if (e == subject) {
			goto next;
		}
		if (e->id == 0xffff) {
			goto next;
		}
		if (e->kind >= 0xa) {
			goto next;
		}
		key = e->key;
		for (i = 0; i < 8; i++) {
			if (subject->sel[i] == key) {
				goto matched2;
			}
		}
		w50 = e->w50;
		if (w50 != subject->w50) {
			goto next;
		}
		if (e->b58 != subject->b58) {
			goto next;
		}
		o->ent = e;
		o->cls = 2 + (e->b9 != 0);
		goto accept2;
	matched2:
		switch (i) {
		case 0:
			o->ent = e;
			o->cls = 4 + (e->b9 != 0);
			break;
		case 1:
			o->ent = e;
			o->cls = 0;
			break;
		case 2:
			o->ent = e;
			o->cls = 1;
			break;
		default:
			o->ent = e;
			o->cls = 6 + (e->b9 != 0);
			break;
		}
	accept2:
		n++;
		o++;
		goto next;
	}
done2:
	if ((unsigned int) n < (unsigned int) capacity) {
		p = he_StartHandlungSearch(1, 0, 0x41);
		while (p != 0) {
			if (p->keyac == subject->key) {
				break;
			}
			p = he_fn_Handlung();
		}
		if (p != 0) {
			e = (Ent*) gm_LookupEntityRecordById(p->b0);
			if (e != 0 && e->key != subject->sel[0]) {
				rows[n].ent = e;
				rows[n].cls = 8 + (e->b9 != 0);
				n++;
			}
		}
	}
	if (n > 0) {
		i = n;
		o = rows;
		do {
			d2_BuildPersonStatusDesc(o);
			o->val = gm_MatchesTargetFilter(subject->id, o->ent->id, filterKind, 0);
			o++;
		} while (--i != 0);
	}
	return n;
}
