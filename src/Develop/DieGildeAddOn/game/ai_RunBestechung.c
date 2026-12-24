/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
char str_NACHRICHTEN_HS_22[] = "_NACHRICHTEN_HS_22";
/* Owned (both targets) by src/Develop/DieGildeAddOn/game/he_NotifyFeudEnded.c. */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLD 0x004972c0 */
/* ADDRESS: GOLDTL 0x00496ca0 */
/* ADDRESS: GOLDDETL 0x00485740 */
/* ADDRESS: GOLDDE 0x004972d0 */
int ai_RunBestechung(int obj, char* target_desc, int bribe_data)
{
	char buf[0x400];
	int v;
	int r;
	float f;
	ENTITY_SLOT* e;

	if (*target_desc != 7) {
		return 0;
	}
	if (*(char*) bribe_data != 0x12) {
		return 0;
	}
	e = gm_LookupEntityRecordById(*(int*) (target_desc + 4));
	if (e == 0) {
		return 0;
	}
	cm_RequestMoveCredits(
		e->entity_id.s32,
		*(int*) ((char*) obj + 4),
		gm_ActiveTownIndex,
		*(int*) ((char*) bribe_data + 8)
	);
	if (*(int*) ((char*) obj + 0x1cc) & 0x800) {
		f = 6.0f;
	}
	else {
		f = 4.0f;
	}
	v = *(int*) ((char*) bribe_data + 0x10) + 1;
	r = (v * f);
	cm_RequestCopyEntityData(*(int*) ((char*) obj + 4), e->entity_id.s32, r, 1);
	cm_RequestChangeBits(*(int*) ((char*) obj + 4), 0x1e8, 4, 0x400, 0);
	if (e->entity_state.c == 6 || e->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1751, *(unsigned short*) obj, *(int*) ((char*) bribe_data + 8));
		he_PostEntityMessage(e->entity_id.s32, -1, buf, 0, 0x5fb, str_NACHRICHTEN_HS_22);
	}
	return 9;
}
