#include <string.h>

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;

extern int __cdecl gm_EstimateEntityDeathAge(char* p);
extern int __cdecl amt_SelectOfficeCandidates(void* p, int n, void* out);
extern int __cdecl ai_SelectPrivilegeAction(int a1, char* e, int a3, Msg* in, Msg* out);
extern int __cdecl ai_SelectBestMethod(int kind, int id, int a3, Msg* b, Msg* a);
extern unsigned short __cdecl gm_RandomMod(unsigned short n);

#if defined(REBREW_GOLDDE)
#define AMTSBEWERBUNG_DAY_VA 0x79cca4
#else
#define AMTSBEWERBUNG_DAY_VA 0x7f4c04
#endif

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00496e60 */
/* ADDRESS: GOLDDE 0x00485900 */
int __cdecl ai_StartAmtsbewerbung(int actorKind, char* actor, int busy, Msg* out1, Msg* out2)
{
	char items[0x18];
	Msg b;
	Msg a;
	int r;
	int v;

	if (busy) {
		return 0;
	}
	if (*(unsigned char*) (actor + 0xd) < 2) {
		char* entity = actor;
		b.type = 0xd;
		b.a = 2;
		b.b = 1;
		b.f = 0.44f;
		busy = sizeof(a);
		actor = (char*) &a;
		/* Native fill core at 0x496ea7-0x496ec7. */
		__asm {
			mov edi, actor
			mov ebx, busy
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
		r = ai_SelectBestMethod(10, *(unsigned short*) entity, 1, &b, &a);
		if (r) {
			*out1 = b;
			*out2 = a;
		}
		return r;
	}
	if (*(unsigned short*) AMTSBEWERBUNG_DAY_VA < 0xd) {
		return 0;
	}
	if (*(unsigned char*) (actor + 0x168)) {
		return 0;
	}
	if (gm_EstimateEntityDeathAge(actor) - *(unsigned short*) (actor + 0xa) < 3) {
		return 0;
	}
	r = amt_SelectOfficeCandidates(actor, 2, items);
	if (r == 0) {
		if (gm_RandomMod(4) != 0) return 0;
		a.type = 0x10;
		a.a = 0x12;
		a.b = 0;
		if (ai_SelectPrivilegeAction(actorKind, actor, 0, &a, &b)) {
			*out1 = a;
			*out2 = b;
			return 0x27;
		}
	} else {
		v = *(int*) (items + gm_RandomMod(r) * 0xc);
		if (v != 0 && v <= 0x1b) {
			out1->a = v;
			out1->type = 10;
			return 10;
		}
	}
	return 0;
}
