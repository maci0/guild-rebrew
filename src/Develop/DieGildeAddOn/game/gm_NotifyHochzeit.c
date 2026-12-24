/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
char str_PA_WERBUNG_EVENT_NACHRICHT_HOCHZEIT_M1_00[] = "_PA_WERBUNG_EVENT_NACHRICHT_HOCHZEIT_M1_00";
extern char str_PA_WERBUNG_EVENT_NACHRICHT_HOCHZEIT_M1_00[];
char str_PA_WERBUNG_EVENT_ZUSAGE_M1_00[] = "_PA_WERBUNG_EVENT_ZUSAGE_M1_00";
extern char str_PA_WERBUNG_EVENT_ZUSAGE_M1_00[];
/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_SetActionSubject.c. */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);
void he_SendCmdMessage(void*, void*, char*, char*);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x004ce8b0 */
/* ADDRESS: GOLDDE 0x004e0580 */
int gm_NotifyHochzeit(char* event)
{
	char buf[0x200];
	ENTITY_SLOT* e1;
	ENTITY_SLOT* e2;
	char* p;

	e1 = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	e2 = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (e1 != 0) {
		if (e2 != 0 && e1->gender.c != e2->gender.c) {
			if (e1->entity_state.c == 6 || e1->entity_state.c == 7) {
				io_FormatTextBuffer(buf, 0x11c3, e2->entity_index.u16);
				he_SendCmdMessage(e1, event, buf, str_PA_WERBUNG_EVENT_ZUSAGE_M1_00);
			}
			if (e1->entity_state.c == 6 || e1->entity_state.c == 7 || e1->entity_state.c == 5) {
				io_FormatTextBuffer(buf, 0x11c4, e1->entity_index.u16, e2->entity_index.u16);
				for (p = gm_EntityIdField; (int) p < (int) (gm_EntityIdField + 0x65400); p += 0x21c) {
					if ((*(p - 2) == 6 || *(p - 2) == 7) && *(int*) p != e1->entity_id.s32 &&
						*(int*) p != e2->entity_id.s32) {
						he_PostEntityMessage(
							*(int*) p,
							-1,
							buf,
							0,
							0x5fe,
							str_PA_WERBUNG_EVENT_NACHRICHT_HOCHZEIT_M1_00
						);
					}
				}
			}
			if (e1->entity_state.c == 6 || e1->entity_state.c == 7) {
				return 1;
			}
		}
		cm_RequestChangeBits(e1->entity_id.s32, 0x1c8, 4, 0, 0x40000);
	}
	if (e2 != 0) {
		cm_RequestChangeBits(e2->entity_id.s32, 0x1c8, 4, 0, 0x40000);
	}
	return 0;
}
