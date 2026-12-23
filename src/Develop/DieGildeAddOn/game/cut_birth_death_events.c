#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
#include "Develop/Units/vfs/txt_text_ids.h"
extern char str_empty[];

char* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(char*, int, ...);
void he_SendCmdMessage(char*, char*, char*, char*);

extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int sb_LoadLocalizedSampleBankIfAllowed(char*, int);
void msx_StartMusicIfAllowed(char*);
int cut_PlayEventScript(char*);
int cut_WaitForTimeoutOrInput(int, int, int);
int cut_RandMod(int);
void d3snd_QueueSoundIfAllowed(int, int, char*, int, int);
unsigned short gm_RandomMod(int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, char*);
char* d2_GetControlValue(int);
int main_RunFrameLoop(int, int);
void d2_DestroyForm(int);
void evt_StopScriptIfActive(int);
void cut_WaitForScript(int);
void cut_UnloadSampleBank(int);

float gm_GetEntityHealth(char*);

/* ADDRESS: GOLD 0x004e0e90 */
/* ADDRESS: GOLDTL 0x004e27b0 */
/* ADDRESS: GOLDDETL 0x004cf1c0 */
/* ADDRESS: GOLDDE 0x004e0e90 */
int gm_NotifyGeburt(char* event)
{
	char buf[0x200];
	char* parent;
	char* child;
	char* spouse;

	parent = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	child = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (parent == 0 || child == 0) {
		return 0;
	}
	spouse = gm_LookupEntityRecordById(((ENTITY_SLOT*) parent)->spouse_entity_id);
	if (spouse == 0 || spouse[2] == 0xf) {
		cm_RequestKillSpieler(((ENTITY_SLOT*) child)->entity_id.s32, 1);
		return 0;
	}
	if (parent[2] == 6 || parent[2] == 7) {
		io_FormatTextBuffer(buf, 0x11c1);
		strcat(buf, txt_TextEntries[4546]);
		he_SendCmdMessage(parent, event, buf, str_empty);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004e2890 */
/* ADDRESS: GOLDDETL 0x004cf2a0 */
/* ADDRESS: GOLDDE 0x004e0f70 */
void cut_PlayBirthCutscene(char* event)
{
	char buf[0x10];
	char* parent;
	char* child;
	int snd;
	int esc;
	int n;
	int sc;
	int w;

	parent = gm_LookupEntityRecordById(*(int*) (event + 0x34));
	child = gm_LookupEntityRecordById(*(int*) (event + 0x38));
	if (parent == 0 || child == 0) {
		return;
	}
	{
		int v;

		v = 8;
		cm_BeginPacketFieldDelta(child, ((ENTITY_SLOT*) child)->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 2, &v);
		cm_RequestChangeAttribute();
	}
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	snd = sb_LoadLocalizedSampleBankIfAllowed("GEBURT.sbf", 0);
	msx_StartMusicIfAllowed("cd2\\Geburt.mp3");
	cut_StartSceneCutscene("Geburt.ed3");
	esc = cut_PlayEventScript("cutscenes\\geburt\\enter_Geburt.esc");
	if (cut_WaitForTimeoutOrInput(0x1964, 0, 0) == 0) {
		if (parent[9] == 0) {
			if (child[9] == 0) {
				d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2), 0);
			}
			else {
				d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2) + 2, 0);
			}
		}
		else if (child[9] == 0) {
			d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2) + 4, 0);
		}
		else {
			d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT", cut_RandMod(2) + 6, 0);
		}
		if (cut_WaitForTimeoutOrInput(1000, 0, 0) == 0) {
			for (n = cut_RandMod(4) + 2; n > 0; n--) {
				d3snd_QueueSoundIfAllowed(-8, snd, "_GEBURT_GESCHREI", cut_RandMod(5), gm_RandomMod(0x800) + 1000);
			}
			cut_WaitForTimeoutOrInput(7000, 0, 0);
		}
	}
	sc = d2_LoadForm(0, 0, "cutscenes\\geburt");
	d2_CenterDialogWindows(sc);
	d2_SetForm(sc, 1);
	if (child[9] == 0) {
		io_AppendText((char*) (0x1aae));
	}
	else {
		io_AppendText((char*) (0x1aaf));
	}
	d2_SetForm(sc, 2);
	w = d2_GetWindowListItem(sc, 2, io_AppendText((char*) ((int) "$L%t"), child + 0x30));
	d2_SetBildArgument(w, 0xf);
	d2_SelectControl(w);
	for (;;) {
		if (io_LastKeyScancode == 0x1c || tp_d2_SelectedControl == 0) {
			strcpy(buf, d2_GetControlValue(w));
			if (buf[0] != 0) {
				break;
			}
			d2_SelectControl(w);
		}
		if (main_RunFrameLoop(0, cut_EventLoopFlags) == 0 || he_Event0x85Enabled != 0) {
			break;
		}
	}
	cm_BeginPacketFieldDelta(child, ((ENTITY_SLOT*) child)->entity_id.s32);
	cm_AppendPacketFieldDelta(1, 0x10, 0x30, buf);
	cm_RequestChangeAttribute();
	d2_DestroyForm(sc);
	cut_FadeToBlack();
	evt_StopScriptIfActive(esc);
	cut_WaitForScript(esc);
	d3snd_StopTrackedVoices();
	cut_UnloadSampleBank(snd);
	cut_StartTick = 0;
	cut_CleanupCutscene();
	msx_RestoreMusicIfAllowed();
	d2_SuppressOverlay = 0;
}

/* ADDRESS: GOLD 0x004e1220 */
/* ADDRESS: GOLDTL 0x004e2b40 */
/* ADDRESS: GOLDDETL 0x004cf550 */
/* ADDRESS: GOLDDE 0x004e1220 */
int cut_CheckDeathCutscene(char* event)
{
	if (gm_GetEntityHealth(gm_LookupEntityRecordById(*(int*) (event + 0x34))) > 0.0f) {
		return 0;
	}
	return 1;
}
