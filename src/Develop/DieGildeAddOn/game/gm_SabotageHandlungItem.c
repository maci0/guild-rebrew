/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"


#include <string.h>
/* clang-format on */

/* SIZE 0x2f4 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
typedef struct {
	char name[0x2f4];
} Dyn;

char* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(char*, int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);
char* gm_FindRecordById(int);

int gm_CheckEntityType(char*);
unsigned short gm_RandomMod(int);
int __ftol(void);
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
void cm_AppendPacketFieldDelta(int, int, int, char*);
void cm_RequestChangeAttribute(void);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDDETL 0x004a6e70 */
/* ADDRESS: GOLD 0x004b8a10 */
/* ADDRESS: GOLDDE 0x004b8a10 */
int gm_SabotageHandlungItem(int* msg)
{
	char val;
	char* b;
	char* a;
	char* recs[8];
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* p;
	char* e;
	char* r;
	int n;
	int k;

	n = 0;
	p = (ENTITY_SLOT*) gm_LookupEntityRecordById(*msg);
	if (p == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char*) p, 0x290) != 0) {
		return 0x400;
	}
	for (e = he_StartHandlungSearch(1, 0, 0xf); e != 0 && n < 8; e = he_fn_Handlung()) {
		r = gm_FindRecordById(*(int*) (e + 0xac));
		if (r != 0 && *(int*) (r + 0xa) == p->entity_index.u16) {
			gm_ResolveEntityById((void**) (&a), 0, 0, *(int*) (e + 0xb4));
			gm_ResolveEntityById((void**) (&b), 0, 0, *(int*) (e + 0xb0));
			if ((a != 0 && gm_CheckEntityType(a) != 0) || (b != 0 && gm_CheckEntityType(b) != 0)) {
				if ((b != 0 && a != 0 && *b == 0x47) || *a == 0x47) {
					ents[n] = e;
					recs[n] = r;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	k = gm_RandomMod(n);
	e = ents[k];
	r = recs[k];
	gm_ResolveEntityById((void**) (&b), 0, 0, *(int*) (e + 0xb0));
	gm_ResolveEntityById((void**) (&a), 0, 0, *(int*) (e + 0xb4));
	val = (*(unsigned char*) (r + 0x12) * ((gm_RandomMod(0x23) + 0x3c) * 0.01f));
	cm_BeginPacketFieldDelta(r, *(int*) (r + 2));
	cm_AppendPacketFieldDelta(1, 1, 0x12, &val);
	cm_RequestChangeAttribute();
	if (*b == 0x47) {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) ((char*) msg + 4) + 0x12e7,
			((Dyn*) gm_TownTable)[((BUILDING_RECORD*) b)->f_65.s32].name,
			((Dyn*) gm_TownTable)[0].name
		);
	}
	else {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) ((char*) msg + 4) + 0x12e7,
			((Dyn*) gm_TownTable)[0].name,
			((Dyn*) gm_TownTable)[((BUILDING_RECORD*) a)->f_65.s32].name
		);
	}
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
