#include <string.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned char* lpGebaeudePROT;

void __cdecl cm_SendCopyEntityData(int a1);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);

#if defined(REBREW_GOLD)
#define ADDR_85A20C 0x7d60ec
#define ADDR_7F4CA4 0x770b84
#define ADDR_85A21C 0x7d60fc
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x477ce0: addresses read from its body (D18) */
#define ADDR_85A20C 0x8022ac
#define ADDR_7F4CA4 0x79cd44
#define ADDR_85A21C 0x8022bc
#else
#define ADDR_85A20C 0x85a20c
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_85A21C 0x85a21c
#endif
/* ADDRESS: GOLDTL 0x00488e10 */
/* ADDRESS: GOLDDE 0x00477ce0 */
void __cdecl ai_SendAction0x8f(char* e)
{
	char s[0xf8];
	char* p;
	char* q;
	OBJECT_INSTANCE* r;
	char* o; ENTITY_RECORD* rec;
	unsigned int f;
	int cnt;

	cnt = 1;
	rec = (ENTITY_RECORD*) gm_EntitySlotTable;
	do {
		if (rec->entity_index != 0xffff
		    && *(int*) &rec->unk_16c == *(int*) (e + 0x16c)
		    && rec->unk_165[0] != 0
		    && (q = *(char**) rec->unk_17c) != 0
		    && *(unsigned char*) q == 0x8f) {
			cnt--;
		}
		rec++;
	} while ((int) &rec->unk_16c < ADDR_85A20C);
	if (cnt <= 0) {
		return;
	}
	q = *(char**) (e + 0x16c);
	if (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*(unsigned char*) q].category != 0x1d) {
		return;
	}
	r = gm_QueryEntities(*(int*) (q + 0x5d), 2, 6, 0, 0x211);
	if (r == 0) {
		return;
	}
	memset(s, 0, 0xf8);
	q = *(char**) (e + 0x16c); *(char*) (s + 4) = 0x8f;
	*(int*) (s + 8) = *(int*) (*(unsigned short*) (q + 0x27) * 0x21c + ADDR_7F4CA4);
	*(int*) (s + 0xc) = *(int*) (q + 1);
	*(pos14_7f4c00*) (s + 0x28) = gm_GameTime;



	*(char*) (s + 0x36) = 1;
	*(int*) (s + 0x60) = r->entity_id.s32;
	#if defined(REBREW_GOLD)
	p = (char*) 0x770b80;
	#else
	p = (char*) 0x7f4ca0;
	#endif
	do {
		if ((int) (p + 0x17c) >= ADDR_85A21C) {
			break;
		}
		if (*(unsigned short*) p == 0xffff) {
			goto next;
		}
		if (*(int*) (p + 0x16c) != *(int*) (e + 0x16c)) {
			goto next;
		}
		if (*(char*) (p + 0x165) == 0) {
			goto next;
		}
		f = *(unsigned int*) (p + 0x1b4);
		if ((f & 0x10) == 0) {
			goto next;
		}
		o = *(char**) (p + 0x17c);
		if (o != 0) {
			if (*(unsigned char*) o != 0x8f) {
				goto next;
			}
			*(unsigned int*) (p + 0x1b4) = f & ~0x10;
			goto next;
		}
		o = *(char**) (p + 0x184);
		if (o == 0) {
			goto next;
		}
		if (*(int*) (o + 0x2c) != *(int*) (*(char**) (p + 0x16c) + 1)) {
			goto next;
		}
		*(unsigned int*) (p + 0x1b4) = f & ~0x10;
		if (*(unsigned char*) (p + 0x81) < *(unsigned char*) (p + 0x82)) {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 1;
		} else {
			*(int*) (s + 0x58) = *(int*) (p + 4);
			*(int*) (s + 0x5c) = 2;
			if (*(unsigned char*) (p + 0x82) >= *(unsigned char*) (p + 0x84)) {
				*(int*) (s + 0x5c) = 4;
			}
		}
		cm_SendCopyEntityData((int) s);
		cnt--;
		*(int*) (p + 0x1c8) |= 4;
next:
		p += 0x21c;
	} while (cnt > 0);
}
