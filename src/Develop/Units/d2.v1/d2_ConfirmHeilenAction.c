/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

typedef struct {
	char pad_00[4];
	unsigned char v04;
	char pad_05[3];
	int v08;
	int v0c;
	char pad_10[0x18];
	pos14_7f4c00 v28;
	unsigned char v36;
	char pad_37[0x21];
	int v58;
	char pad_5c[0x14];
	int v70;
	char pad_74[0x84];
} D2_HEILEN_MSG;

extern char* ch_ContextCharacters[32];
extern int gm_EntityIdField[];
extern pos14_7f4c00 gm_GameTime;

int d2_CheckOwnerBlocked(void*);
void d2_InitPlayerBar(void*, int);
int d2_ShowModalMessageBox(void*, int);
void cm_SendCopyEntityData(void*);
void sv_ClearObjectSelection(void);

extern char sv_SelectedBuilding[];
extern char* txt_TextEntries[];
/* ADDRESS: GOLDTL 0x0059dcf0 */
void d2_ConfirmHeilenAction(void* entity)
{
	D2_HEILEN_MSG message;
	void* entry;
	void* selection;
	int i;
	int idx;

	entry = 0;
	if (d2_CheckOwnerBlocked(entity) != 0) {
		return;
	}
	d2_InitPlayerBar(entity, 0);
	if (d2_ShowModalMessageBox((void*) (int) txt_TextEntries[6679], 1) != 0) {
		for (i = 0; i < 0x20; i++) {
			if (ch_ContextCharacters[i] != 0 && *(unsigned char*) ((char*) ch_ContextCharacters[i] + 0x188) != 0) {
				entry = ch_ContextCharacters[i];
				break;
			}
		}
		message.v04 = 0x6c;
		idx = *(unsigned short*) ((char*) entity + 0x27);
		message.v36 = 1;
		message.v08 = gm_EntityIdField[idx * 0x87];
		message.v0c = *(int*) ((char*) entity + 1);
		message.v28 = gm_GameTime;
		selection = *(void**) sv_SelectedBuilding;
		message.v58 = *(int*) ((char*) entry + 4);
		message.v70 = (selection != 0 && *(unsigned short*) selection != 0xfd) ? *(int*) ((char*) selection + 2) : -1;
		cm_SendCopyEntityData(&message);
		d3snd_PlayWorkerOrderVoice();
		sv_ClearObjectSelection();
	}
	d2_RestoreHudAfterDialog();
}
