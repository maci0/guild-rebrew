#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/bard_event.h"
#define MAXV(a, b) ((a) < (b) ? (b) : (a))
#define MINV(a, b) ((b) < (a) ? (b) : (a))

int __cdecl gm_AccumulateTyped2(unsigned short* e);
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
BARD_EVENT* __cdecl gm_GetBardEventEntry(int);
unsigned short __cdecl gm_RandomMod(unsigned short);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
void __cdecl cm_AppendPacketFieldValue(int, int, short, char*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLD 0x004ac200 */
/* ADDRESS: GOLDTL 0x004ac320 */
/* ADDRESS: GOLDDE 0x0049a660 */
int __cdecl gm_CalcBardPoemCost(unsigned short* e)
{
	short s;
	int n;
	int r;
	int x;

	gm_FindRichestEntity(&s, &n);
	r = gm_AccumulateTyped2(e);
	x = (int) MINV(MAXV(gm_CalcPersonWealth(*e) * 500.0f / n, 1600.0f), 16000.0f);
	return r > x ? x : 0;
}

/* ADDRESS: GOLDTL 0x004ac410 */
/* ADDRESS: GOLDDE 0x0049a750 */
void __cdecl gm_ApplyBardPoemEffect(unsigned char* entity, int a2, int a3)
{
	BARD_EVENT* p;
	char c;
	int i;
	ENTITY_SLOT* rec;

	cm_RequestMoveCredits(-1, ((ENTITY_SLOT*) entity)->entity_id.s32, gm_ActiveTownIndex, a2);
	cm_RequestChangeBits(((ENTITY_SLOT*) entity)->entity_id.s32, 0x1c8, 4, 0x20000, 0);
	p = gm_GetBardEventEntry(a3);
	if (p == 0)
		return;
	if (p->f_0 == 0 && p->f_4 <= 4) {
		c = gm_RandomMod(8) + 8;
		c = (c < 252.0f - entity[p->f_4 + 0x80] ? c : 252.0f - entity[p->f_4 + 0x80]);
		cm_BeginPacketFieldDelta((char*) entity, ((ENTITY_SLOT*) entity)->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, p->f_4 + 0x80, &c);
		cm_RequestChangeAttribute();
		return;
	}
	if (p->f_0 == 1) {
		for (i = 0; i < 768; i++) {
			rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[i]);
			if (rec->entity_id.s32 != ((ENTITY_SLOT*) entity)->entity_id.s32
			    && gm_MapEntityStatRange(rec->age.u8) == p->f_4)
				cm_RequestCopyEntityData(((ENTITY_SLOT*) entity)->entity_id.s32, rec->entity_id.s32, gm_RandomMod(4) + 3, 0);
		}
	}
}
