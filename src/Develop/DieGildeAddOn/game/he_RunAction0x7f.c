#include "Develop/client_types.h"


#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(push, 2)
// SIZE 0xe






#pragma pack(pop)

// SIZE 0xf8
typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 at;
	unsigned char code;
	char pad37[0x21];
	int owner2;
	int other;
	pos14_7f4c00 due;
	char pad6e[0x8a];
} Msg55a5;

#include "Develop/DieGildeAddOn/game/entity_record.h"

extern pos14_7f4c00 gm_GameTime;
extern unsigned char gm_ActiveTownIndex;
extern char str_empty[];

void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
void __cdecl cm_SendCopyEntityData(Msg55a5*);
void __cdecl he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/spiel.h"
float __cdecl gm_GetEntityHealth(char*);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLD 0x5524c0 */
/* ADDRESS: GOLDDE 0x005408a0 */
void __cdecl he_RunAction0x7f(char* u)
{
	float f;
	int a;
	Msg55a5 m;
	char buf[0x800];
	char* h;
	int d;

	if (((HE_ACTION_RECORD*) u)->f_70 >= 0 && ((HE_ACTION_RECORD*) u)->f_70 <= 1) {
		if (((HE_ACTION_RECORD*) u)->f_70 == 0) {
			memset(&m, 0, sizeof(m));
			m.kind = 0x7e;
			m.owner = ((HE_ACTION_RECORD*) u)->f_ac.s32;
			m.target = -1;
			m.at = (*&gm_GameTime);
			m.code = 9;
			m.owner2 = ((HE_ACTION_RECORD*) u)->f_ac.s32;
			m.other = ((HE_ACTION_RECORD*) u)->serial;
			m.due = (*&gm_GameTime);
			gm_AddTime(&m.due, 2, 0, 0);
			cm_SendCopyEntityData(&m);
			((HE_ACTION_RECORD*) u)->f_70 = 1;
			*(pos14_7f4c00*) (u + 0x52) = (*&gm_GameTime);
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 8, 0, 0);
			return;
		}
		if (((HE_ACTION_RECORD*) u)->f_70 != 1) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->f_b0 != 0) {
			h = ((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house]);
			f = gm_GetEntitySkill(h, 3) > 0.1f ? gm_GetEntitySkill(h, 3) : 0.1f;
			a = gm_CalcPersonWealth(((ENTITY_SLOT*) h)->entity_index.u16);
			gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) h)->entity_index.u16, -(int) ((int) gm_GetEntityHealth(h) * ((1.0f - f) * 0.5f)));
			d = (a * f * 0.06f);
			cm_RequestTransferCurrencyNoKill(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, gm_ActiveTownIndex, d);
			io_FormatTextBuffer(buf, 0x10ba, d);
			he_PostEntityMessage(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, buf, 0x20, 0x5fd, str_empty);
			he_FreeAction(u);
			return;
		}
		io_FormatTextBuffer(buf, 0x10bb);
		he_PostEntityMessage(((HE_ACTION_RECORD*) u)->f_ac.s32, -1, buf, 0x20, 0x5fd, str_empty);
	}
	he_FreeAction(u);
}
