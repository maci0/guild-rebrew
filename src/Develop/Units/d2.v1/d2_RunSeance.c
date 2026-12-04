/* Entity row walked by d2_RunSeance. */
// SIZE 0x21c
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct
{
	char pad0[9];
	unsigned char b9;
	char pada[0x164 - 0xa];
	unsigned char b164;
	char pad165[0x21c - 0x165];
} fcn_0058e220_Ent;

extern fcn_0058e220_Ent gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern volatile unsigned int gm_GameTicks;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char str_Locations_Friedhof_Seance2[];
extern char str_LOCATIONS_KRYPTA_SEANCE_KRYPTA_esc[];
extern char str_s_s[];
extern char str_SEANCE_FORMEL_PART_i_0_i[];

int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int a1, int idx);
void __cdecl d2_SetForm(int, int);
int __cdecl evt_LoadGfxScript(char* name);
char* __cdecl gm_FindOrAllocHeadSet(int, int);
int __cdecl sprintf(char*, char*, ...);
void __cdecl evt_RunScriptLine(int, char*);
int __cdecl d3snd_QueueSound(int, int, char*, int, int);
int __cdecl sb_CheckVoicePlaying(int);
int __cdecl main_RunFrameLoop(void*, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_DestroyForm(int);

typedef struct { char pad[0x48]; int x48; int x4c; } S58;

/* ADDRESS: GOLDTL 0x0058e220 */
/* ADDRESS: GOLDDE 0x00573ee0 */
char* __cdecl d2_RunSeance(char* a1, char* scriptSubjectArg)
{
	int h;
	unsigned int wait[9];
	int snd[8];
	int ids[8];
	char name[0x100];
	char text[0x400];
	int w;
	char* p;
	char* q;
	unsigned int t0;
	int i;
	int j;
	int k;
	int* subjectFields;

	d2_RollSeanceAudioPairs(8, snd, ids, 0x40d7);
	w = d2_LoadForm(0, 0, str_Locations_Friedhof_Seance2);
	d2_SetOverlayAnimation(0, 0);
	d2_PositionFormWindows(w, 1);
	d2_SetForm(w, 0);
	h = evt_LoadGfxScript(str_LOCATIONS_KRYPTA_SEANCE_KRYPTA_esc);
	if (h != 0) {
		subjectFields = &((S58*) scriptSubjectArg)->x48;
		p = gm_FindOrAllocHeadSet(gm_EntitySlotTable[gm_LocalPlayerSlot].b9, gm_EntitySlotTable[gm_LocalPlayerSlot].b164);
		if (p == 0)
			gm_FindOrAllocHeadSet(gm_EntitySlotTable[gm_LocalPlayerSlot].b9, 0);
		q = gm_FindOrAllocHeadSet(subjectFields[1], subjectFields[0]);
		if (q == 0)
			q = gm_FindOrAllocHeadSet(subjectFields[1], 0);
		sprintf(text, str_s_s, p + 4, q + 4);
		evt_RunScriptLine(h, text);
	}
	k = sbs_IsReady();
	i = 0;
	if (k != 0) {
		for (; i < 8; i++) {
			k = snd[i] - 0x40d7;
			sprintf(name, str_SEANCE_FORMEL_PART_i_0_i, k / 6 + 1, k % 6);
			wait[i] = d3snd_QueueSound(-7, 0, name, -1, 0x64);
		}
		for (j = 0; j < 8; j++) {
			while (sb_CheckVoicePlaying(wait[j]) == 0)
				main_RunFrameLoop(0, 0x743c7);
			d2_SetForm(w, 0);
			io_AppendText((char*) (snd[j]));
			while (sb_CheckVoicePlaying(wait[j]) != 0)
				main_RunFrameLoop(0, 0x743c7);
		}
	} else {
		t0 = gm_GameTicks;
		wait[0] = 0x47;
		wait[1] = 0xf8;
		wait[2] = 0xf8;
		wait[3] = 0xf8;
		wait[4] = 0xf8;
		wait[5] = 0xf8;
		wait[6] = 0xf8;
		wait[7] = 0xf8;
		wait[8] = 0xf8;
		do {
			if (wait[i] + t0 < gm_GameTicks) {
				t0 = gm_GameTicks;
				d2_SetForm(w, 0);
				if (i >= 8) {
					d2_DialogCloseRequested = 1;
				} else {
					d2_SetForm(w, 0);
					io_AppendText((char*) (snd[i]));
					i++;
				}
			}
		} while (main_RunFrameLoop(d2_RunSeance, 0x743c7) != 0);
	}
	d2_DestroyForm(w);
	return (char*) h;
}
