#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char gm_EntitySlotTable[];
extern int g_14b5280;
extern int cm_PacketDeltaBase;
extern float flt_665ecc;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl io_FormatTextBuffer(char*, char*, ...);
int __cdecl he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int __cdecl ch_StartMovement(int, int, int, int, int, int);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
int __cdecl cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl he_FreeAction(char*);
char* __cdecl gm_FindBuildingOwner(int);
char* __cdecl he_RegisterApEvent(int, char*, int, int);
int __cdecl gm_CalcPersonWealth(unsigned short);
void __cdecl cm_SendCopyEntityData(int);

/* Entity event handler: state 0 builds and posts the event message, state -1
 * clears the entity's event flag and frees its track. */
/* Entity event handler: state 0 builds and posts the event message, state -1
 * clears the entity's event flag and frees its track. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x54f7a0: addresses read from its body (D18) */
#define ADDR_6A69C8 0x650c38
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x561480: 0x00561583 push 0x627978 */
#define ADDR_6A69C8 0x627978
#else
#define ADDR_6A69C8 0x6a69c8
#endif
/* ADDRESS: GOLDTL 0x00569760 */
/* ADDRESS: GOLDDE 0x0054f7a0 */
void __cdecl he_RunEntfuehrungHostage(char* eventTrack)
{
	float f;
	ENTITY_SLOT* p;
	int n;
	ENTITY_SLOT* e;
	BUILDING_RECORD* rec;
	char* pl;
	int eid;
	int award;
	struct {
		char msg[0xf8];
		char text[0x200];
	} b;

	if (*(int*) (eventTrack + 0x70) < -2) {
		return;
	}
	if (*(int*) (eventTrack + 0x70) >= 0) {
		if (*(int*) (eventTrack + 0x70) != 0) {
			return;
		}

		e = gm_LookupEntityRecordById(*(int*) (eventTrack + 0xac));
		rec = gm_StartFilteredEntitySearch(1, 1, *(int*) (eventTrack + 0xb0));
		if (rec == 0 || e == 0) {
			*(int*) (eventTrack + 0x70) = -1;
			return;
		}
		p = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[rec->slot_index.u16];
		if (rec->f_65.s32 == -1) {
			rec->f_65.s32 = e->entity_id.s32;
		}
		if (e->f_1b1.u8 <= 0) {
			int idx;
			idx = -1;
			if ((*(unsigned char*) (eventTrack + 0x78) & 2) != 0) {
				io_FormatTextBuffer(b.text, (char*) 0x19da);
				he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, b.text, 0, 0x5fb, 0);
				if (e->f_184.s32 != 0) {
					int x;
					int y;
					if (he_GetEntityHomeTarget((char *) e, &x, &y, 0) != 0) {
						ch_StartMovement(e->entity_id.s32, x, y, 0, 0, (int) ADDR_6A69C8);
					}
				}
				cm_BeginPacketFieldDelta((char *) rec, rec->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, ((int) rec - cm_PacketDeltaBase + 0x65),
				             (char*) &idx);
				cm_RequestChangeAttribute();
			}
			he_FreeAction(eventTrack);
			return;
		}

		pl = gm_FindBuildingOwner((int) rec);
		if ((*(unsigned char*) (eventTrack + 0x78) & 2) == 0) {
			return;
		}
		he_RegisterApEvent(p->entity_index.u16, (char*) g_14b5280, -2, 0);
		io_FormatTextBuffer(b.text, (char*) 0x19c2, eventTrack + 0xb4);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, b.text, 0, 0x5f0, 0);
		if (pl == 0) {
			return;
		}
		if ((pl[0x1b4] & 1) == 0) {
			return;
		}
		if (e->f_1b1.u8 >= 4) {
			f = 0.1f;
		} else if (e->f_1b1.u8 == 3) {
			f = 0.06f;
		} else if (e->f_1b1.u8 == 2) {
			f = 0.04f;
		} else if (e->f_1b1.u8 == 1) {
			f = 0.02f;
		}
		n = gm_CalcPersonWealth(e->entity_index.u16);
		award = ((flt_665ecc < (float) n ? flt_665ecc : (float) n) * f);
		eid = e->entity_id.s32;
		*(int*) (b.msg + 0xc) = rec->entity_id.s32;
		*(unsigned char*) (b.msg + 4) = 0x3e;
		*(int*) (b.msg + 8) = eid;
		*(unsigned char*) (b.msg + 0x36) = 9;
		*(int*) (b.msg + 0x58) = eid;
		*(int*) (b.msg + 0x60) = award;
		*(int*) (b.msg + 0x5c) = ((ENTITY_RECORD*) gm_EntitySlotTable)[
		                                  *(unsigned short*) (eventTrack + 8)].entity_id;
		cm_SendCopyEntityData((int) b.msg);
	} else {
		e = gm_LookupEntityRecordById(*(int*) (eventTrack + 0xac));
		if (e != 0) {
			e->f_1b1.c = 0;
		}
		he_FreeAction(eventTrack);
	}
}
