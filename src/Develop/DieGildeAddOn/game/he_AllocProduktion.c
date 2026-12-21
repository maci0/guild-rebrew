#include "Develop/DieGildeAddOn/game/object_prototype.h"

#pragma pack(2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

#pragma pack(1)
/* SIZE 0x41 */
struct rec {
	char pad0[0x22];
	unsigned int base;
	char pad26[0x1b];
};
#pragma pack()

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x174];
	char* who;
	char pad180[0x9c];
};

#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char* lpObjektePROT;

char* gm_SearchTable67(int);
void io_FormatTextBuffer(char*, char*, ...);
void gm_AddTime(struct pos14*, int, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
float gm_CalcAvgEntityFavor(int, int, char*);

/* ADDRESS: GOLDDETL 0x005576d0 */
/* ADDRESS: GOLDDE 0x005690c0 */
void he_AllocProduktion(char* e)
{
	char buf[0x200];
	char* g;
	char* r;
	float v;
	int i;

	if (*(unsigned short*) (e + 8) == 0xffff) {
		g = gm_SearchTable67(*(int*) (e + 0xbc));
		if (g != 0) {
			io_FormatTextBuffer(buf, "he_AllocProduktion(): geb:%G", g);
		}
	}
	r = gm_SearchTable67(*(int*) (e + 0xbc));
	v = ((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) (e + 0xac)].value_022;
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	*(struct pos14*) (e + 0x60) = *(struct pos14*) (e + 0x44);
	*(float*) (e + 0xb4) = v;
	*(float*) (e + 0xb8) = v;
	gm_AddTime((struct pos14*) (e + 0x52), 0, 0, 1);
	*(int*) (e + 0xc4) = -1;
	*(int*) (e + 0xc8) = 0;
	for (i = 0; i < 768; i++) {
		if ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action) == e) {
			((void (*)(char*, int, int, char*))
				 he_AssignActionSlot)(r, 0, (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index), e);
		}
	}
	*(float*) (e + 0xcc) = (gm_CalcAvgEntityFavor(*(unsigned short*) (e + 8), 8, e + 0x8c) - 0.5) * 0.25;
	*(float*) (e + 0xd4) = 1.0f;
}
