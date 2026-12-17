/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */
int gm_LookupEntityRecordById(int id);
int ch_SpawnEntityCharacter(ENTITY_SLOT* slot, int context, int a, int b, int c, char* dummy_name);
int main_RunFrameLoop(void* handler_fn, int flags);
int RegisterStatusText(char* name, int text, int slot);
void d2_StartEntfuehrungDialog(char* building);
void d2_RunLoesegeldDialog(char* building);
void d2_AttemptThiefRescue(char* building);
int ch_DestroyCharacter(char* obj);
extern int sv_ClickedObjekt;
extern int d2_SelectedEntityUiFlags;
extern char str_dummy_EINGANG_ZELLE[];
extern char str_contact_ENTFUEHREN[];
extern char str_contact_LOESEGELD[];
extern char str_contact_AUSBRECHEN[];

/* ADDRESS: GOLDTL 0x005af140 */
void d2_RunKerkerZelleMenu(char* building, char* visitMessage)
{
	ENTITY_SLOT* prisoner;
	int kidnap;
	int ransom;
	int escape;
	int character;
	int id;

	id = *(int*) (building + 0x65);
	kidnap = 0;
	ransom = 0;
	escape = 0;
	prisoner = 0;
	character = 0;
	if (id != -1) {
		prisoner = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
		if (prisoner != 0) {
			if (prisoner->character_instance.vp == 0 && prisoner->entity_state.u8 != 6 &&
				prisoner->entity_state.u8 != 7) {
				character = ch_SpawnEntityCharacter(prisoner, d3_CurrentContextIndex, 0, 0, 0, str_dummy_EINGANG_ZELLE);
			}
			if (prisoner->character_instance.vp != 0 &&
				*(int*) (prisoner->character_instance.p + 0x30) != *(int*) (visitMessage + 2)) {
				cm_RequestChrMoveToUniverse(
					prisoner->entity_id.s32,
					*(int*) (building + 1),
					*(int*) (visitMessage + 2),
					str_dummy_EINGANG_ZELLE
				);
			}
		}
	}
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunKerkerZelleMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			kidnap = RegisterStatusText(str_contact_ENTFUEHREN, (int) txt_TextEntries[6583], 0x16);
			ransom = RegisterStatusText(str_contact_LOESEGELD, (int) txt_TextEntries[6595], 0x16);
		}
		if (prisoner != 0 &&
			((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id.s32 == prisoner->entity_id.s32 &&
			prisoner->f_1b1.u8 > 0) {
			escape = RegisterStatusText(str_contact_AUSBRECHEN, (int) txt_TextEntries[16367], 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == kidnap) {
				d2_StartEntfuehrungDialog(building);
			}
			else if (sv_ClickedObjekt == ransom) {
				d2_RunLoesegeldDialog(building);
			}
			else if (sv_ClickedObjekt == escape) {
				d2_AttemptThiefRescue(building);
			}
		}
	}
	if (character != 0 && prisoner != 0) {
		ch_DestroyCharacter((char*) character);
		prisoner->character_instance.vp = 0;
	}
}
