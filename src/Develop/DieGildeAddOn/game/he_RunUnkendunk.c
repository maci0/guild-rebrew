#include "Develop/DieGildeAddOn/game/he_action_record.h"
#if defined(REBREW_GOLDDE)
#define UNKENDUNK_ENTITY_IDS ((char*) 0x79cd44)
#else
#define UNKENDUNK_ENTITY_IDS (gm_EntityIdField)
#endif

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
extern char gm_EntityIdField[];
#include "Develop/DieGildeAddOn/game/game_data.h"

void* __cdecl gm_SearchTable67(int id);
double __cdecl gm_RandomFloat01(void);
unsigned short* __cdecl sim_StartEntityQueryByType(unsigned char* arg1);
void __cdecl cm_RequestChangePlayerHe(int a1, int a2, int a3);
void __cdecl cm_RequestCancelEntityEvent(int a1);
int __cdecl ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void __cdecl gm_AddTime(void* clock, int arg2, int arg3, int arg4);
int __cdecl gm_CompareGameTime(void* a, void* b);
void __cdecl he_FreeAction(char* u);

/* ADDRESS: GOLDTL 0x00558220 */
/* ADDRESS: GOLDDE 0x0053e580 */
void __cdecl he_RunUnkendunk(char* obj)
{
	char* rec;
	char* e;
	void* q;
	int v;
	int i;

	v = ((HE_ACTION_RECORD*) obj)->f_70;
	if (v < -2) {
		return;
	}
	if (v < 0) {
		he_FreeAction(obj);
		return;
	}
	if (v != 0) {
		return;
	}
	q = gm_SearchTable67(((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (q == 0) {
		he_FreeAction(obj);
		return;
	}
	for (i = 0; i < 768; i++) {
		rec = UNKENDUNK_ENTITY_IDS + i * 0x21c;
		if (*(unsigned char*) (rec + 4) > 0 && *(int*) (rec + 0x180) != 0 && *(void**) (rec + 0x168) == q && *(int*) (rec + 0x16c) != 0 && gm_RandomFloat01() > 0.5 &&
		    *(int*) (*(int*) (rec + 0x180) + 0x2c) == ((HE_ACTION_RECORD*) obj)->f_ac.s32) {
			e = (char*) sim_StartEntityQueryByType((unsigned char*) *(int*) (rec + 0x16c));
			cm_RequestChangePlayerHe(*(int*) rec, 0, 0);
			cm_RequestCancelEntityEvent(*(int*) rec);
			if (e != 0) {
				ch_StartMovement(*(int*) rec, *(int*) (*(int*) (rec + 0x16c) + 1), *(int*) (e + 2), 0, 0, "Unkendunk");
			}
		}
	}
	*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
	gm_AddTime(obj + 0x52, 0, 0x1e, 0);
	if (gm_CompareGameTime(&gm_GameTime, obj + 0xb0) == 1) {
		he_FreeAction(obj);
	}
}
