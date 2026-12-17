#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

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

typedef struct {
	int type;
	float score;
	unsigned char rank;
	char pad9[3];
} OFFICE_PICK;

extern int amt_SelectOfficeCandidates(char* who, int n, OFFICE_PICK* picks);
extern int ai_SelectPrivilegeAction(int a1, char* e, int a3, Msg* in, Msg* out);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
extern unsigned short gm_RandomMod(unsigned short n);

#pragma optimize("y", off)

/* ADDRESS: GOLDTL 0x00496e60 */
/* ADDRESS: GOLD 0x00497480 */
/* ADDRESS: GOLDDETL 0x00485900 */
int ai_StartAmtsbewerbung(int actorKind, char* actor, int busy, Msg* out1, Msg* out2)
{
	struct {
		OFFICE_PICK office_candidates[2];
		Msg privilege_request;
		Msg method_request;
	} selection;
	int selection_result;
	int office_type;

	if (busy) {
		return 0;
	}
	if (*(unsigned char*) (actor + 0xd) < 2) {
		char* entity = actor;
		selection.method_request.type = 0xd;
		selection.method_request.a = 2;
		selection.method_request.b = 1;
		selection.method_request.f = 0.44f;
		busy = sizeof(selection.privilege_request);
		actor = (char*) &selection.privilege_request;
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
		selection_result = ai_SelectBestMethod(
			10,
			*(unsigned short*) entity,
			1,
			&selection.method_request,
			&selection.privilege_request
		);
		if (selection_result) {
			*out1 = selection.method_request;
			*out2 = selection.privilege_request;
		}
		return selection_result;
	}
	if (gm_GameTimeHour < 0xd) {
		return 0;
	}
	if (*(unsigned char*) (actor + 0x168)) {
		return 0;
	}
	if (gm_EstimateEntityDeathAge(actor) - *(unsigned short*) (actor + 0xa) < 3) {
		return 0;
	}
	selection_result = amt_SelectOfficeCandidates(actor, 2, selection.office_candidates);
	if (selection_result == 0) {
		if (gm_RandomMod(4) != 0) {
			return 0;
		}
		selection.privilege_request.type = 0x10;
		selection.privilege_request.a = 0x12;
		selection.privilege_request.b = 0;
		if (ai_SelectPrivilegeAction(actorKind, actor, 0, &selection.privilege_request, &selection.method_request)) {
			*out1 = selection.privilege_request;
			*out2 = selection.method_request;
			return 0x27;
		}
	}
	else {
		office_type = selection.office_candidates[gm_RandomMod(selection_result)].type;
		if (office_type != 0 && office_type <= 0x1b) {
			out1->a = office_type;
			out1->type = 10;
			return 10;
		}
	}
	return 0;
}
