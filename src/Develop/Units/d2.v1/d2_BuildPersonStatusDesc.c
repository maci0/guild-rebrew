


#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct
{
	char* e;
	char pad4[0x18];
	int x1c;
	int x20;
	int x24;
	int x28;
} Sel;
// SIZE 0x2c

extern char gm_EntitySlotTable[];
#ifdef REBREW_GOLD
#define SND_TABLE_ADDR 0x770b80
#define SND_INDEX_ADDR 0x6f25b8
#else
extern unsigned short gm_LocalPlayerSlot;
#define SND_TABLE_ADDR gm_EntitySlotTable
#define SND_INDEX_ADDR (&gm_LocalPlayerSlot)
#endif
#define SND_INDEX (*(unsigned short*) SND_INDEX_ADDR)
#define SND_TABLE ((char*) SND_TABLE_ADDR)
extern float flt_100_0;
extern float g_664e88;
extern float g_6660d4;

HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl CountMatchingStraftatEntries(int, unsigned short);
float __cdecl gm_GetEntityHealth(char*);

/* ADDRESS: GOLDDE 0x005abff0 */
int __cdecl d2_BuildPersonStatusDesc(Sel* s)
{
	char* e;
	HE_ACTION_RECORD* p;
	float v;

	e = s->e;
	if (e == 0) {
		return 0;
	}
	s->x1c = e[0xc] != 0 ? 0x6c9 : 0x6ca;
	s->x20 = 0;
	if (SND_TABLE[SND_INDEX * 540 + 9] != e[9] && (*(int*) (e + 0x1c8) & 0x800000)) {
		for (p = he_StartHandlungSearch(1, 0, 0x6f); p != 0; p = he_fn_Handlung()) {
			if (p->f_ac.s32 == *(int*) (SND_TABLE + SND_INDEX * 540 + 4)
			    && *(int*) (s->e + 4) == p->f_b0) {
				s->x20 = 0x6cc;
				break;
			}
		}
	}
	s->x24 = 0;
	if (CountMatchingStraftatEntries(*(int*) (s->e + 4), SND_INDEX) > 0) {
		s->x24 = 0x6cd;
	} else {
		for (p = he_StartHandlungSearch(1, 0, 0x18); p != 0; p = he_fn_Handlung()) {
			if (p->house == SND_INDEX && *(int*) (s->e + 4) == p->f_c4.s32) {
				s->x24 = 0x6ce;
				break;
			}
		}
	}
	s->x28 = 0;
	for (p = he_StartHandlungSearch(1, 0, 0x45); p != 0; p = he_fn_Handlung()) {
		if (p->f_ac.s32 == *(int*) (SND_TABLE + SND_INDEX * 540 + 4)
		    && *(int*) (s->e + 4) == p->f_b0) {
			s->x28 = 0x6cb;
			break;
		}
	}
	if (s->x28 == 0) {
		v = gm_GetEntityHealth(s->e);
		if (v < flt_100_0) {
			s->x28 = 0x6d2;
			return 1;
		}
		if (v < g_664e88) {
			s->x28 = 0x6d1;
			return 1;
		}
		if (v < g_6660d4) {
			s->x28 = 0x6d0;
			return 1;
		}
		s->x28 = 0x6cf;
	}
	return 1;
}
