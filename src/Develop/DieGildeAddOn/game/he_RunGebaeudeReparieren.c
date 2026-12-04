#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern int gm_GameTime;
extern char gm_EntitySlotTable[];

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl gm_GetElapsedMinutes(void*, void*);
void __cdecl gm_AdjustGebaeudeCondition(void*, int);
char* __cdecl gm_FindBuildingOwner(void*);
void __cdecl gm_AddTime(void*, int, int, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, void*);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl he_FreeAction(void*);

/* ADDRESS: GOLDTL 0x005639a0 */
/* ADDRESS: GOLDDE 0x00549b70 */
void __cdecl he_RunGebaeudeReparieren(int a)
{
	char buf[0x100];
	BUILDING_RECORD* r;
	char* q;
	int t;
	int id;
	int ofs;

	if (*(int*) (a + 0x70) < -2) {
		return;
	}
	if (*(int*) (a + 0x70) >= 0) {
		if (*(int*) (a + 0x70) != 0) {
			return;
		}
		r = gm_StartFilteredEntitySearch(1, 1, *(int*) (a + 0xac));
		if (r == 0) {
			he_FreeAction((void*) a);
			return;
		}
		t = gm_GetElapsedMinutes((void*) (a + 0x60), (void*) &gm_GameTime);
		t = (int) ((double) t * 0.1 + 0.5);
		*(int*) (a + 0xb0) -= t;
		gm_AdjustGebaeudeCondition(r, t);
		if (*(int*) (a + 0xb0) > 0) {
			*(pos14_7f4c00*) (a + 0x60) = *(pos14_7f4c00*) &gm_GameTime;
			*(pos14_7f4c00*) (a + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
			gm_AddTime((void*) (a + 0x52), 0, 0xa, 0);
			return;
		}
		id = 0x5f6;
		q = gm_FindBuildingOwner(r);
		if (q != 0 && *(char*) (q + 2) == 1 && (*(unsigned char*) (q + 0x1b4) & 1)) {
			id = 0x60b;
		}
		io_FormatTextBuffer(buf, 0x17cb, (int) (unsigned char) r->type.c * 0xe + 0x48e);
		if (*(unsigned short*) (a + 8) != 0xffff) {
			ofs = *(unsigned short*) (a + 8) * 0x21c;
			if (*(char*) (gm_EntitySlotTable + ofs + 2) == 6 || *(char*) (gm_EntitySlotTable + ofs + 2) == 7) {
				he_MessageBoxQuickjump(*(int*) (gm_EntitySlotTable + ofs + 4), -1, buf, 0, id, r->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_68");
			}
		}
		*(int*) (a + 0x70) = -1;
		return;
	}
	r = gm_StartFilteredEntitySearch(1, 1, *(int*) (a + 0xac));
	if (r != 0) {
		cm_RequestChangeBits(r->entity_id.s32, 0x5a, 2, 0, 4);
	}
	he_FreeAction((void*) a);
}
