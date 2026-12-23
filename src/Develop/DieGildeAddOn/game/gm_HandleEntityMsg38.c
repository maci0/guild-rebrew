/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char* lpObjektePROT;
#pragma pack(push, 1)
typedef struct Rec {
	char type;
	char pad1[0x40];
} Rec;
/* SIZE 0x41 */
#pragma pack(pop)

unsigned short gm_RandomMod(int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
unsigned short* gm_QueryEntities(int, int, int);
unsigned short* gm_NextEntityQueryMatch(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, int);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004bb0b0 */
/* ADDRESS: GOLDDETL 0x004a9120 */
/* ADDRESS: GOLD 0x004bacc0 */
/* ADDRESS: GOLDDE 0x004bacc0 */
int gm_HandleEntityMsg38(int* request)
{
	unsigned short* found[6];
	char buf[0x100];
	ENTITY_SLOT* p;
	unsigned short* e;
	int n;

	n = 0;
	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	if (gm_RandomMod(0x100) < p->slot_name.u8[2]) {
		return 0x400;
	}
	if (gm_HasActiveSpecialObject(p, 0x290) != 0) {
		return 0x400;
	}
	e = gm_QueryEntities(p->linked_list_head, 1, 5);
	while (e != 0 && n < 6) {
		if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*e].kind) != 9) {
			found[n] = e;
			n++;
		}
		e = gm_NextEntityQueryMatch();
	}
	if (n == 0) {
		return 0x400;
	}
	e = found[gm_RandomMod(n)];
	cm_SendSellObjekt(-1, p->entity_id.s32, *e, 1, gm_ActiveTownIndex, 0);
	io_FormatTextBuffer(buf, *(unsigned short*) ((char*) request + 4) + 0x12e7, *e * 2 + 0x9a8);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, 0x100 < strlen(buf), 0x603, 0);
	return 0;
}
