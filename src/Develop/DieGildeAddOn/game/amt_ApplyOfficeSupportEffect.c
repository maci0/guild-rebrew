/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005bc0d0 */
/* ADDRESS: GOLDDE 0x005ce4b0 */
void amt_ApplyOfficeSupportEffect(unsigned short* who, char* e)
{
	int n;
	OFFICE_SLOT list[6];
	char a[0x200];
	char b[0x200];
	int i;
	ENTITY_SLOT* o;

	n = amt_GetOfficeGroup(*(unsigned char*) (e + 0x166));
	n = amt_FindOfficeSlotsByKind(n, 6, list);
	for (i = 0; i < n; i++) {
		if (list[i].mplayerid == -1) {
			continue;
		}
		if (*(int*) (e + 4) == list[i].mplayerid) {
			cm_RequestCopyEntityData(*(int*) (who + 2), list[i].mplayerid, 100, 1);
			if (e[2] == 6 || e[2] == 7) {
				io_FormatTextBuffer(a, 0x1e0a, *who);
				he_PostEntityMessage(*(int*) (e + 4), -1, a, 0, 0x5fb, "_NACHRICHTEN_NEU_05");
			}
		}
		else {
			o = gm_LookupEntityRecordById(list[i].mplayerid);
			if (o != 0) {
				cm_RequestCopyEntityData(*(int*) (who + 2), list[i].mplayerid, -20, 1);
				if (o->entity_state.c == 6 || o->entity_state.c == 7) {
					io_FormatTextBuffer(b, 0x1e0b, *who, *(unsigned short*) e, *who);
					he_PostEntityMessage(o->entity_id.s32, -1, b, 0, 0x5fb, "_NACHRICHTEN_NEU_06");
				}
			}
		}
	}
	cm_RequestChangeBits(*(int*) (who + 2), 0x1cc, 4, 0x80000, 0);
}
