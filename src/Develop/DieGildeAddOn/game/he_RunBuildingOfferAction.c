#include "Develop/client_types.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#pragma pack(push, 1)
// SIZE 0x24d
typedef struct {
	char type;
	char pad1[0x24c];
} Kind_5635b0;
#pragma pack(pop)

#pragma pack(push, 2)
// SIZE 0xe


#pragma pack(pop)

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


// SIZE 0xbc
typedef struct {
	char pad0[8];
	unsigned short ent;
	char pada[0x48];
	pos14_7f4c00 stamp;
	char pad60[0x10];
	int state;
	char pad74[4];
	unsigned char flags;
	char pad79[0xb];
	int event;
	char pad88[0x24];
	int who;
	int value;
	char padb4[4];
	int tries;
} Order_5635b0;


extern pos14_7f4c00 gm_GameTime;


unsigned short __cdecl gm_RandomMod(int);
int __cdecl cm_GetCommandStatus(int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl gm_CalculateGebaeudeValue(char*, int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl cm_SendCopyEntityData(void*);
int __cdecl cm_SendSetHE(int, Order_5635b0*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
void __cdecl he_FreeAction(Order_5635b0*);


/* Order step: from the third try on, sends message 0x6e with a chance
 * scaled by the order's value, then re-arms the order. */
/* ADDRESS: GOLD 0x0055b390 */
/* ADDRESS: GOLDTL 0x005635b0 */
/* ADDRESS: GOLDDE 0x00549780 */
void __cdecl he_RunBuildingOfferAction(Order_5635b0* o)
{
	char m[0xf8];
	float f;
	float d;
	int v;
	BUILDING_RECORD* p;
	BUILDING_PROTOTYPE* k;

	if ((o->flags & 2) && o->event != -1) {
		if (cm_GetCommandStatus(o->event) == 0) {
			return;
		}
		o->event = -1;
	}
	switch (o->state) {
	case 0:
		if (o->tries >= 2) {
			p = gm_StartFilteredEntitySearch(1, 1, o->who);
			if (p == 0) {
				he_FreeAction(o);
				return;
			}
			k = &((BUILDING_PROTOTYPE*)lpGebaeudePROT)[p->type.u8];
			if (((char)k->category) == 0xd || ((char)k->category) == 0xc || ((char)k->category) == 0xb) {
				he_FreeAction(o);
				return;
			}
			if (o->flags & 2) {
				if (p->type.c == 0x27) {
					if (p->slot_index.u16 == 0xffff) {
						goto next;
					}
					if (((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[p->slot_index.u16].entity_type != 6 && ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[p->slot_index.u16].entity_type != 7) {
						goto next;
					}
				}
				v = gm_CalculateGebaeudeValue((char *) p, p->f_5c.c);
				d = v + 256.0f;
				f = o->value / d;
				if (gm_RandomMod(100) > f * 50.0f) {
					memset(m, 0, sizeof(m));
					m[4] = 0x6e;
					((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
					m[0x36] = 1;
					((HE_MESSAGE_HEADER*) m)->f_8.s32 = ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[o->ent].entity_id;
					*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
					*(int*) (m + 0x60) = o->who;
					*(int*) (m + 0x68) = o->value;
					cm_SendCopyEntityData(m);
					o->event = cm_SendSetHE(-1, o);
					cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
				}
			}
		}
next:
		o->tries = o->tries + 1;
		o->stamp = (*&gm_GameTime);
		gm_AddTime(&o->stamp, gm_RandomMod(3) + 4, 0, 0);
		return;
	case -2:
	case -1:
		p = gm_StartFilteredEntitySearch(1, 1, o->who);
		if (p == 0) {
			he_FreeAction(o);
			return;
		}
		cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0, 2);
		he_FreeAction(o);
		return;
	}
}
