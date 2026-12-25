/* clang-format off */
#define ai_FilterCandidateLimit ai_FilterCandidateLimit_in_header
#include "Develop/DieGildeAddOn/game/gm_mission_spec.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/gm_slot_table_kind.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
#include "Develop/Units/net/nt_connection.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include <string.h>
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/mission_ids.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#undef ai_FilterCandidateLimit
/* clang-format on */

#if defined(REBREW_GOLD)
/* Value of d2_DialogButtonAction for the confirming button. */
#define DIALOG_ACTION_CONFIRM 0
#endif

#if !defined(REBREW_GOLD)
/* Value of d2_DialogButtonAction for the confirming button. */
#define DIALOG_ACTION_CONFIRM 2
#endif
#define MISSION_FORM "special\\CHOOSE_MISSION"
#define MISSION_TEXT "%ia[%s]$N"

#if defined(REBREW_GOLD)
#define MISSION_OBJECT(k) (*(int**) (*(char**) &d2_Controls + (k) * 0x2ec + 0x2e8))
#endif

#if !defined(REBREW_GOLD)
#define MISSION_OBJECT(k) (*(int**) &((D2_CONTROL_TL*) d2_Controls)[k].associated_object)
#endif
#define VA_4B60C0 ((int) d2_DispatchMissionDialog)
#define VA_4B62C0 ((int) d2_DispatchMissionBriefing)

/* SIZE 0xe */
typedef struct {
	char pad0[0x8];
	pos14_7f4c00 when;
	char pad16[0x2];
	int f18;
	int f1c;
	char f20;
} MISSION_RECORD;

typedef struct {
	int f0;
	int f4;
	int f8;
	char pad[0x14];
	char f20;
	char pad2[3];
} rec24;

struct list_4b3fe0 {
	int sel;
	int items[34];
};

typedef struct {
	int f0;
	char pad4[0x18];
	int f1c;
} GM_ACTION_REC;

typedef struct {
	int a;
	int n;
	float f;
} stat12;

struct BUILDING_OWNERSHIP_SUMMARY {
	int value;
	int count;
	float ratio;
};

struct BUILDING_OWNERSHIP_STATS {
	int value;
	int count;
	float ratio;
};

typedef struct Cmd {
	int op;
	int id;
	char pad8[0x14];
	int level;
} Cmd;

/* SIZE 0x20 */
typedef struct Spec {
	char pad0[0x14];
	int need;
} Spec;

/* SIZE 0xe */
typedef struct {
	int f0;
	int f4;
	GAME_TIMESTAMP st;
} holder;

typedef struct {
	int handle;
	int key;
	char pad[0x1c];
} Entry24;

/* The dialog message the three choice handlers send. Only three fields are
 * touched here; the native object is 0x7c bytes. */
typedef struct DLG_MSG {
	int id;
	char pad0[0xc];
	int vend;
	char pad1[0xc];
	int vunk;
	char pad2[0x58];
} DLG_MSG;

typedef struct Job {
	int op;
	int id;
	char pad8[0x1c];
} Job;

/* SIZE 0x24 */
typedef struct Spec_d2_RunMissionDialog {
	int op;
	int level;
} Spec_d2_RunMissionDialog;

typedef struct Req {
	int id;
	int x4;
	int x8;
	int xc;
	int x10;
	char pad14[0x68];
} Req;

/* SIZE 0x24 */
typedef struct Spec_d2_FinishHistoryMissionDialog {
	int op;
	int level;
} Spec_d2_FinishHistoryMissionDialog;

typedef struct {
	int f0;
	int f4;
	char st[0xe];
	char pad16[2];
	int f18;
	int f1c;
	char f20;
	char pad21[3];
} rec24_ls_SaveMissionJobs;

typedef struct {
	int mission_id;
	int entity_id;
	char st[0xe];
	char pad16[2];
	int f18;
	int f1c;
	char condition_satisfied;
	char pad21[3];
} rec24_ls_LoadMissionJobs;

extern int g_10069a4;
extern int g_10069a8;
extern char g_10069c0;
int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d3snd_PlaySoundEffect(int, int, char*, int);
int main_RunFrameLoop(void*, int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);
extern char io_LastKeyScancode;
extern List8c_102cbc8 d2_RadioGroupItems[];
int d2_CreateRadioGroup(int n, ...);
int d2_GetWindowListItem(int, int, int);
void d2_UpdateRadioGroup(int);

#if defined(REBREW_GOLD)
extern unsigned char gm_PlayerCount;
int d2_RunChooseMissionDialogGold(void);
#endif
extern int d2_RunChooseMissionDialogGold(void);
int gm_AmountToUnits(int, char);
int gm_GetSeasonTreasury(int, char);
unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_FindNextFilteredEntity(void);
int gm_GetElapsedMinutes(void*, void*);
void* gm_QueryEntities(int, int, int, int, int);
char* gm_AddObjekt(void);
double gm_GetCityStatsSummary(float*);
extern GM_SLOT_TABLE_KIND gm_SlotTableKindView[768];
char* gm_LookupEntityRecordById(int id);
void main_ExitToFrameHandler(void* handler_fn);
void main_RunGameLoop(int skipBuildingInit);
extern int d2_HistoryMissionVoiceBank;
int cm_RequestSysMessage(int a, void* b);
void cm_StepCommandQueue(void);
extern int d2_DispatchMissionBriefing(void);
extern int d2_DispatchMissionDialog(void);
void d2_WaitHistoryMissionDialog(int);
void main_PlayOutroMovie(void);
/* SIZE 0x24 */
unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);
rec24* gm_AllocMissionJob(int entityId, int missionId);
int ai_FilterCandidateLimit(holder* p, int flag, int limit);
void gm_SummarizeEntityOwnership(unsigned short* key, int kind, stat12* out);
void gm_SummarizeBuildingOwnership(int kind, stat12* out);

#if !defined(REBREW_GOLD)
void d2_RunMissionDialog(int flags);
#endif

#if defined(REBREW_GOLD)
signed char gm_SelectedMissionIndex = -2;
#endif

#if !defined(REBREW_GOLD)
signed char gm_SelectedMissionIndex = 254;
#endif

/* ADDRESS: GOLDTL 0x00680bd0 */
/* ADDRESS: GOLD 0x00601f68 */
/* ADDRESS: GOLDDETL 0x0062b220 */
GM_MISSION_SPEC gm_MissionSpecs[48] = {
	{0, -1, {-1, -1, -1, -1, -1}},       {1, 0, {6913, 3, 3, 10000, -1}},     {2, 0, {6916, 4, 4, 4, -1}},
	{3, 0, {6919, 17, 2, 3, 2880}},      {4, 0, {6922, 1, 1, 3, 4}},          {5, 1, {6925, 0, 14, 40000, -1}},
	{6, 1, {6928, 3, 18, 30000, -1}},    {7, 1, {6931, 19, 19, 6, -1}},       {8, 1, {6934, 9, 9, 5, 7200}},
	{9, 1, {6937, 16, 16, 2, 6}},        {10, 1, {6940, 2, 17, 4, 2880}},     {11, 1, {6943, 12, 12, 3, -1}},
	{12, 1, {6946, 10, 10, 3, -1}},      {13, 2, {6949, 14, 14, 75000, -1}},  {14, 2, {6952, 18, 18, 60000, -1}},
	{15, 2, {6955, 5, 5, 13, 5760}},     {16, 2, {6958, 6, 6, 14, 5760}},     {17, 2, {6961, 7, 7, 19, 5760}},
	{18, 2, {6964, 8, 8, 20, 5760}},     {19, 2, {6967, 23, 23, 3, 4}},       {20, 2, {6970, 11, 21, 40000, -1}},
	{21, 3, {6973, 14, 14, 150000, -1}}, {22, 3, {6976, 18, 18, 125000, -1}}, {24, 3, {6982, 17, 17, 5, 14400}},
	{25, 3, {6985, 21, 33, 90000, -1}},  {26, 3, {6988, 22, 34, 70000, -1}},  {27, 3, {6991, 35, 35, 80000, -1}},
	{28, 3, {6994, 25, 37, 4, -1}},      {29, 3, {6997, 29, 29, 4, 6}},       {30, 4, {7000, 27, 27, 250000, -1}},
	{31, 4, {7003, 28, 28, 200000, -1}}, {32, 4, {7006, 18, 18, 175000, -1}}, {33, 4, {7009, 30, 30, 6, 6}},
	{34, 4, {7012, 31, 31, 25, 4320}},   {35, 4, {7015, 32, 32, 26, 4320}},   {36, 4, {7018, 33, 33, 150000, -1}},
	{37, 4, {7021, 34, 34, 125000, -1}}, {38, 4, {7024, 36, 36, -1, -1}},     {39, 4, {7027, 37, 25, 0, -1}},
	{40, 4, {7030, 38, 38, 5, -1}},      {41, 4, {7033, 39, 39, 90, -1}},     {43, 5, {7039, 41, 41, 18, -1}},
	{44, 5, {7042, 42, 42, 3, 8640}},    {45, 5, {7045, 43, 43, 0, -1}},      {46, 5, {7048, 44, 44, 500, 1440}},
	{47, 5, {7051, 45, 45, 60, 0}},      {48, 5, {7054, 47, 46, 0, -1}},      {49, 5, {7057, 46, 47, 0, -1}},
};
int gm_MissionCheckTriggerFlag = 0;
int d2_HistoryMissionVoiceBank = 0;
char gm_MissionJobs[4];
int g_10069a4;
int g_10069a8;
char g_10069c0;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004b3b30 */
void gm_SetMissionOverrideFlag(void)
{
	gm_MissionCheckTriggerFlag = 1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x004a1e50 */
int gm_ClearMissionTable(void)
{
	memset(gm_MissionJobs, 0, 0x1200);
	return 1;
}

#endif

#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDDE 0x004b39f0 */
int gm_ClearMissionJobs(void)
{
	memset(gm_MissionJobs, 0, 0x1200);
	return 1;
}

#endif
/* ADDRESS: GOLDTL 0x004b3b80 */
/* ADDRESS: GOLDDETL 0x004a1e70 */
/* ADDRESS: GOLDDE 0x004b3a10 */
unsigned int gm_MissionRandomMod(unsigned int n)
{
	gm_RandomSeed = gm_RandomSeed * 0x41c64e6d + 0x3039;
	return *((unsigned short*) &gm_RandomSeed + 1) % 0x7fffu % n;
}

/* ADDRESS: GOLDDETL 0x004a1eb0 */
/* ADDRESS: GOLDDE 0x004b3a50 */
char* gm_FindMissionByEntityId(int* query)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (*(int*) ((int) gm_MissionJobs + i * 0x24) != 0 &&
			*(int*) ((int) gm_MissionJobs + 4 + i * 0x24) == query[1]) {
			return (char*) ((int) gm_MissionJobs + i * 0x24);
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b3a90 */
/* ADDRESS: GOLDTL 0x004b3c00 */
/* ADDRESS: GOLDDETL 0x004a1ef0 */
/* ADDRESS: GOLDDE 0x004b3a90 */
MISSION_RECORD* gm_ResetMissionEntry(int a)
{
	MISSION_RECORD* p;

	p = gm_FindMissionByEntityId(a);
	if (p != 0) {
		p->when = (*&gm_GameTime);
		p->f18 = 0;
		p->f1c = 0;
		p->f20 = 0;
	}
	return p;
}

/* ADDRESS: GOLD 0x004b3ae0 */
/* ADDRESS: GOLDTL 0x004b3c50 */
/* ADDRESS: GOLDDETL 0x004a1f40 */
/* ADDRESS: GOLDDE 0x004b3ae0 */
char* gm_LookupMissionSpec(int key)
{
	int i;
	int entry;

	for (i = 0, entry = (int) gm_MissionSpecs; entry < (int) gm_MissionSpecs + 0x540; entry += 0x1c, i++) {
		if (*(int*) entry == key) {
			return (char*) ((int) gm_MissionSpecs + i * 0x1c);
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a1f70 */
/* ADDRESS: GOLDDE 0x004b3b10 */
int gm_HasActiveMission(int key)
{
	int p;

	for (p = (int) gm_MissionJobs + 4; p < (int) gm_MissionJobs + 0x1204; p += 0x24) {
		if (*(int*) (p - 4) != 0) {
			if (*(int*) p == key) {
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b3b40 */
/* ADDRESS: GOLDTL 0x004b3cb0 */
/* ADDRESS: GOLDDETL 0x004a1fa0 */
/* ADDRESS: GOLDDE 0x004b3b40 */
int gm_CountMissionEntriesByKey(int key)
{
	int count;
	int p;

	if (key < 0 || key > 5) {
		return -1;
	}
	count = 0;
	for (p = (int) &gm_MissionSpecs[0].key; p < (int) &gm_MissionSpecs[0].key + 0x540; p += 0x1c) {
		if (*(int*) p == key) {
			count++;
		}
	}
	return count;
}

static const int gm_MissionSpecCount = 48;

/* ADDRESS: GOLDTL 0x004b3ce0 */
/* ADDRESS: GOLD 0x004b3b70 */
/* ADDRESS: GOLDDETL 0x004a1fd0 */
/* ADDRESS: GOLDDE 0x004b3b70 */
int* gm_FindNextMissionSpec(int key, int* previous)
{
	int i;
	GM_MISSION_SPEC* spec;

	if (previous == 0) {
		for (i = 0; i < gm_MissionSpecCount; i++) {
			if (gm_MissionSpecs[i].key == key) {
				return (int*) &gm_MissionSpecs[i];
			}
		}
		return 0;
	}
	spec = (GM_MISSION_SPEC*) previous;
	if (spec >= &gm_MissionSpecs[gm_MissionSpecCount - 1]) {
		return 0;
	}
	for (spec++; spec <= &gm_MissionSpecs[gm_MissionSpecCount - 1]; spec++) {
		if (spec->key == key) {
			return (int*) spec;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a2030 */
/* ADDRESS: GOLD 0x004b3bd0 */
/* ADDRESS: GOLDDE 0x004b3bd0 */
void gm_SetFirstMissionJob(int entityId, int missionOp)
{
	(*(int*) gm_MissionJobs) = missionOp;
	g_10069a4 = entityId;
	g_10069a8 = 0;
	((void (*)(void*, int, int, int)) sim_SetSyncParams)(&g_10069a8, 0, 0, 0);
	g_10069c0 = 0;
}

/* ADDRESS: GOLD 0x004b3c10 */
/* ADDRESS: GOLDTL 0x004b3d80 */
/* ADDRESS: GOLDDETL 0x004a2070 */
/* ADDRESS: GOLDDE 0x004b3c10 */
int gm_AllocRandomMissionJob(int a, int b, int c)
{
	return ((void* (*)(int, int) ) gm_AllocMissionJob)(a, gm_PickRandomMissionEntry(b), c);
}

/* ADDRESS: GOLDTL 0x004b3db0 */
/* ADDRESS: GOLDDETL 0x004a20a0 */
/* ADDRESS: GOLDDE 0x004b3c40 */
int gm_PickRandomMissionEntry(int key)
{
	int n;
	int pick;
	int i;
	int seen;

	n = gm_CountMissionEntriesByKey(key);
	if (n > 0) {
		pick = gm_MissionRandomMod(n);
		for (i = 0, seen = 0; i < 48; i++) {
			if (gm_MissionSpecs[i].key == key) {
				seen++;
			}
			if (seen > pick) {
				return gm_MissionSpecs[i].f0;
			}
		}
	}
	return 0xff;
}

/* ADDRESS: GOLDDETL 0x004a2100 */
/* ADDRESS: GOLD 0x004b3ca0 */
/* ADDRESS: GOLDDE 0x004b3ca0 */
rec24* gm_AllocMissionJob(int entityId, int missionId)
{
	int i;

	if ((*(char*) &gm_SelectedMissionIndex) == 5) {
		((rec24*) gm_MissionJobs)[0].f0 = missionId;
		((rec24*) gm_MissionJobs)[0].f4 = entityId;
		((rec24*) gm_MissionJobs)[0].f8 = 0;
		((void (*)(int*, int, int, int)) sim_SetSyncParams)(&((rec24*) gm_MissionJobs)[0].f8, 0, 0, 0);
		((rec24*) gm_MissionJobs)[0].f20 = 0;
		return &((rec24*) gm_MissionJobs)[0];
	}
	for (i = 0; i < 128; i++) {
		if (((rec24*) gm_MissionJobs)[i].f0 == 0) {
			((rec24*) gm_MissionJobs)[i].f0 = missionId;
			((rec24*) gm_MissionJobs)[i].f4 = entityId;
			((rec24*) gm_MissionJobs)[i].f8 = 0;
			((void (*)(int*, int, int, int)) sim_SetSyncParams)(&((rec24*) gm_MissionJobs)[i].f8, 0, 0, 0);
			((rec24*) gm_MissionJobs)[i].f20 = 0;
			return &((rec24*) gm_MissionJobs)[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b3d50 */
/* ADDRESS: GOLDTL 0x004b3ec0 */
/* ADDRESS: GOLDDETL 0x004a21b0 */
/* ADDRESS: GOLDDE 0x004b3d50 */
int d2_ShowMissionBriefingDialog(int mission, int flags)
{
	char text[0x100];
	char* spec;
	int form;
	int voice;
	int result;

	result = 0;
	spec = gm_LookupMissionSpec(mission);
	form = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);
	io_AppendText((char*) (*(int*) (spec + 8) + 1));
	io_AppendText("$N");
	io_AppendText((char*) (0x7d));
	io_AppendText("$N");
	io_AppendText((char*) (0x7e));
	sprintf(text, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (spec + 0xc));
	voice = d3snd_PlaySoundEffect(-7, 0, text, -1);
	while (main_RunFrameLoop(d2_ShowMissionBriefingDialog, flags) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == DIALOG_ACTION_CONFIRM) {
			result = 1;
			d2_DialogCloseRequested = 1;
		}
	}
	if (form != -1) {
		d2_DestroyForm(form);
	}
	if (sb_CheckVoicePlaying(voice) != 0) {
		sb_StopVoice(voice, 0x19);
	}
	return result;
}

/* ADDRESS: GOLDTL 0x004b3fe0 */
/* ADDRESS: GOLDDETL 0x004a22d0 */
/* ADDRESS: GOLDDE 0x004b3e70 */
int d2_ChooseMission(int missionKey)
{
	int result;
	int h;
	int lst;
	int prev;
	int k;
	int* it;
	int* e;

	result = 0xff;
	h = d2_LoadForm(0, 0, MISSION_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1ace));
	d2_SetForm(h, 2);
	prev = d2_CurrentWindowId;
	d2_SetForm(h, 0);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, prev, 0x767);
	d2_SetForm(h, 2);
	lst = d2_CreateRadioGroup(0);
	for (it = gm_FindNextMissionSpec(missionKey, 0); it != 0; it = gm_FindNextMissionSpec(missionKey, it)) {
		k = d2_GetWindowListItem(h, 2, io_AppendText((char*) ((int) MISSION_TEXT), it[2]));
		MISSION_OBJECT(k) = it;
		d2_AddToRadioGroup(lst, k);
	}
	while (main_RunFrameLoop(d2_ChooseMission, 0x1c6) != 0) {
		d2_UpdateRadioGroup(lst);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && ((struct list_4b3fe0*) d2_RadioGroupItems)[lst].sel != -1 &&
			d2_CurrentElementId == ((struct list_4b3fe0*) d2_RadioGroupItems)[lst]
									   .items[((struct list_4b3fe0*) d2_RadioGroupItems)[lst].sel]) {
			e = MISSION_OBJECT(((struct list_4b3fe0*) d2_RadioGroupItems)[lst]
								   .items[((struct list_4b3fe0*) d2_RadioGroupItems)[lst].sel]);
			if (d2_ShowMissionBriefingDialog(*e, main_LoopFlags) != 0) {
				result = *e;
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_ClearRadioGroup(lst);
	d2_DestroyForm(h);
	return result;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004b4040 */
/* ADDRESS: GOLDDE 0x004b4040 */
int d2_RunChooseMissionDialogGold(void)
{
	int dialog;
	int list_base_or_mission_four_control;
	int default_mission_control;
	int mission_zero_control;
	int mission_one_control;
	int mission_two_control;
	int mission_three_control;
	int label_index_or_radio_group;
	int back_control_or_frame_result;
	int selection_result;
	int multiplayer_mission_control;

	selection_result = 0;
	multiplayer_mission_control = -1;
	dialog = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	list_base_or_mission_four_control = io_AppendText(0x1ac5, 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
	default_mission_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control);
	mission_zero_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 1);
	mission_one_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 2);
	mission_two_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 3);
	mission_three_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 4);
	list_base_or_mission_four_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 5);
	if (1 < gm_PlayerCount) {
		label_index_or_radio_group = io_AppendText("%it[%s]", 0, 0x1acd);
		multiplayer_mission_control = d2_GetWindowListItem(dialog, 0, label_index_or_radio_group);
	}
	label_index_or_radio_group = d2_CreateRadioGroup(
		6,
		default_mission_control,
		mission_zero_control,
		mission_one_control,
		mission_two_control,
		mission_three_control,
		list_base_or_mission_four_control
	);
	d2_SelectRadioGroup(label_index_or_radio_group, 0);
	back_control_or_frame_result = io_AppendText(0x7e);
	back_control_or_frame_result = d2_GetWindowListItem(dialog, 0, back_control_or_frame_result);
	d2_AddToRadioGroup(label_index_or_radio_group, back_control_or_frame_result);
	back_control_or_frame_result = main_RunFrameLoop(d2_RunChooseMissionDialogGold, main_LoopFlags);
	while (back_control_or_frame_result != 0) {
		d2_UpdateRadioGroup(label_index_or_radio_group);
		if (((io_RightButtonReleased != 0) || (io_LastKeyScancode == 1)) || (d2_DialogButtonAction == 1)) {
			selection_result = 0xff;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0) {
			if (d2_CurrentElementId == default_mission_control) {
				gm_SelectedMissionIndex = -1;
				selection_result = 0;
			}
			else {
				if (d2_CurrentElementId == mission_zero_control) {
					gm_SelectedMissionIndex = 0;
				}
				else if (d2_CurrentElementId == mission_one_control) {
					gm_SelectedMissionIndex = 1;
				}
				else if (d2_CurrentElementId == mission_two_control) {
					gm_SelectedMissionIndex = 2;
				}
				else if (d2_CurrentElementId == mission_three_control) {
					gm_SelectedMissionIndex = 3;
				}
				else if (d2_CurrentElementId == list_base_or_mission_four_control) {
					gm_SelectedMissionIndex = 4;
				}
				else if (d2_CurrentElementId == multiplayer_mission_control) {
					gm_SelectedMissionIndex = 5;
				}
				d2_SelectRadioGroup(label_index_or_radio_group, 0);
				selection_result = d2_ChooseMission((int) gm_SelectedMissionIndex);
				if (selection_result == 0xff) {
					goto next_frame;
				}
			}
			d2_DialogCloseRequested = 1;
		}
	next_frame:
		back_control_or_frame_result = main_RunFrameLoop(d2_RunChooseMissionDialogGold, main_LoopFlags);
	}
	d2_ClearRadioGroup(label_index_or_radio_group);
	d2_DestroyForm(dialog);
	return selection_result;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004b41b0 */
/* ADDRESS: GOLDDETL 0x004a24a0 */
int d2_RunChooseMissionDialog(void)
{
	int b1;
	int b2;
	int b3;
	int b4;
	int b6;
	int b5;
	int result;
	int h;
	int t;
	int b0;
	int lst;
	int x;

	result = 0;
	b6 = -1;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	t = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
	b0 = d2_GetWindowListItem(h, 0, t);
	b1 = d2_GetWindowListItem(h, 0, t + 1);
	b2 = d2_GetWindowListItem(h, 0, t + 2);
	b3 = d2_GetWindowListItem(h, 0, t + 3);
	b4 = d2_GetWindowListItem(h, 0, t + 4);
	b5 = d2_GetWindowListItem(h, 0, t + 5);
	if (gm_PlayerCount > 1) {
		b6 = d2_GetWindowListItem(h, 0, io_AppendText("%it[%s]", 2, 0x1acd));
	}
	lst = d2_CreateRadioGroup(6, b0, b1, b2, b3, b4, b5);
	d2_SelectRadioGroup(lst, 0);
	d2_AddToRadioGroup(lst, d2_GetWindowListItem(h, 0, io_AppendText((char*) (0x7e))));
	while (main_RunFrameLoop(d2_RunChooseMissionDialog, main_LoopFlags) != 0) {
		d2_UpdateRadioGroup(lst);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1 || d2_DialogButtonAction == 1) {
			result = 0xff;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			x = d2_CurrentElementId;
			if (x == b0) {
				gm_SelectedMissionIndex = -1;
				result = 0;
			}
			else {
				if (x == b1) {
					gm_SelectedMissionIndex = 0;
				}
				else if (x == b2) {
					gm_SelectedMissionIndex = 1;
				}
				else if (x == b3) {
					gm_SelectedMissionIndex = 2;
				}
				else if (x == b4) {
					gm_SelectedMissionIndex = 3;
				}
				else if (x == b5) {
					gm_SelectedMissionIndex = 4;
				}
				else if (x == b6) {
					gm_SelectedMissionIndex = 5;
				}
				d2_SelectRadioGroup(lst, 0);
				result = d2_ChooseMission(gm_SelectedMissionIndex);
			}
			if (result != 0xff) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_ClearRadioGroup(lst);
	d2_DestroyForm(h);
	return result;
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateRadioGroup ((int (*)(int, int, int, int, int, int, int, int)) d2_CreateRadioGroup)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
/* ADDRESS: GOLD 0x004b4280 */
/* ADDRESS: GOLDDE 0x004b4280 */
int d2_RunChooseHistoryLevelDialog(int n)
{
	int b0;
	int b1;
	int b2;
	int b3;
	int b4;
	int b5;
	int b6;
	int list;
	int dlg;
	int base;
	int sel;
	int r;

	r = 0;
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	base = io_AppendText((char*) (0x1b9f));
	b0 = d2_GetWindowListItem(dlg, 0, base);
	b1 = d2_GetWindowListItem(dlg, 0, base + 1);
	b2 = d2_GetWindowListItem(dlg, 0, base + 2);
	b3 = d2_GetWindowListItem(dlg, 0, base + 3);
	b4 = d2_GetWindowListItem(dlg, 0, base + 4);
	b5 = d2_GetWindowListItem(dlg, 0, base + 5);
	b6 = d2_GetWindowListItem(dlg, 0, base + 6);
	list = d2_CreateRadioGroup(7, b0, b1, b2, b3, b4, b5, b6);
	sel = 1;
	if (n > 0) {
		d2_SetElementEnabled(b1, 0);
		sel = 2;
	}
	if (n > 1) {
		d2_SetElementEnabled(b2, 0);
		sel++;
	}
	if (n > 2) {
		d2_SetElementEnabled(b3, 0);
		sel++;
	}
	if (n > 3) {
		d2_SetElementEnabled(b4, 0);
		sel++;
	}
	if (n > 4) {
		d2_SetElementEnabled(b5, 0);
		sel = 0;
	}
	d2_SelectRadioGroup(list, sel);
	if (main_RunFrameLoop(((int) d2_RunChooseMissionDialogGold), main_LoopFlags) != 0) {
		do {
			d2_UpdateRadioGroup(list);
			if (d2_DialogButtonAction == 0) {
				if (d2_CurrentElementId == b6) {
					gm_SelectedMissionIndex = -1;
					r = 0xff;
					d2_DialogCloseRequested = 1;
				}
				else if (d2_CurrentElementId == b0) {
					gm_SelectedMissionIndex = -1;
					r = 0;
					d2_DialogCloseRequested = 1;
				}
				else {
					if (d2_CurrentElementId == b1) {
						gm_SelectedMissionIndex = 0;
					}
					else if (d2_CurrentElementId == b2) {
						gm_SelectedMissionIndex = 1;
					}
					else if (d2_CurrentElementId == b3) {
						gm_SelectedMissionIndex = 2;
					}
					else if (d2_CurrentElementId == b4) {
						gm_SelectedMissionIndex = 3;
					}
					else if (d2_CurrentElementId == b5) {
						gm_SelectedMissionIndex = 4;
					}
					d2_SelectRadioGroup(list, 0);
					r = d2_ChooseMission(gm_SelectedMissionIndex);
					if (r != 0 && r != 0xff) {
						d2_DialogCloseRequested = 1;
					}
				}
			}
		} while (main_RunFrameLoop(((int) d2_RunChooseMissionDialogGold), main_LoopFlags) != 0);
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return r;
}
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateRadioGroup
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateRadioGroup ((int (*)(int, int, int, int, int, int, int, int)) d2_CreateRadioGroup)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
/* ADDRESS: GOLDTL 0x004b43f0 */
/* ADDRESS: GOLDDETL 0x004a26e0 */
int d2_RunChooseHistoryLevelDialog(int n)
{
	int b0;
	int b1;
	int b2;
	int b3;
	int b4;
	int b5;
	int b6;
	int list;
	int dlg;
	int base;
	int sel;
	int r;

	r = 0;
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	base = io_AppendText((char*) (0x1b9f));
	b0 = d2_GetWindowListItem(dlg, 0, base);
	b1 = d2_GetWindowListItem(dlg, 0, base + 1);
	b2 = d2_GetWindowListItem(dlg, 0, base + 2);
	b3 = d2_GetWindowListItem(dlg, 0, base + 3);
	b4 = d2_GetWindowListItem(dlg, 0, base + 4);
	b5 = d2_GetWindowListItem(dlg, 0, base + 5);
	b6 = d2_GetWindowListItem(dlg, 0, base + 6);
	list = d2_CreateRadioGroup(7, b0, b1, b2, b3, b4, b5, b6);
	sel = 1;
	if (n > 0) {
		d2_SetElementEnabled(b1, 0);
		sel = 2;
	}
	if (n > 1) {
		d2_SetElementEnabled(b2, 0);
		sel++;
	}
	if (n > 2) {
		d2_SetElementEnabled(b3, 0);
		sel++;
	}
	if (n > 3) {
		d2_SetElementEnabled(b4, 0);
		sel++;
	}
	if (n > 4) {
		d2_SetElementEnabled(b5, 0);
		sel = 0;
	}
	d2_SelectRadioGroup(list, sel);
	if (main_RunFrameLoop(d2_RunChooseMissionDialog, main_LoopFlags) != 0) {
		do {
			d2_UpdateRadioGroup(list);
			if (d2_DialogButtonAction == 2) {
				if (d2_CurrentElementId == b6) {
					gm_SelectedMissionIndex = -1;
					r = 0xff;
					d2_DialogCloseRequested = 1;
				}
				else if (d2_CurrentElementId == b0) {
					gm_SelectedMissionIndex = -1;
					r = 0;
					d2_DialogCloseRequested = 1;
				}
				else {
					if (d2_CurrentElementId == b1) {
						gm_SelectedMissionIndex = 0;
					}
					else if (d2_CurrentElementId == b2) {
						gm_SelectedMissionIndex = 1;
					}
					else if (d2_CurrentElementId == b3) {
						gm_SelectedMissionIndex = 2;
					}
					else if (d2_CurrentElementId == b4) {
						gm_SelectedMissionIndex = 3;
					}
					else if (d2_CurrentElementId == b5) {
						gm_SelectedMissionIndex = 4;
					}
					d2_SelectRadioGroup(list, 0);
					r = d2_ChooseMission(gm_SelectedMissionIndex);
					if (r != 0 && r != 0xff) {
						d2_DialogCloseRequested = 1;
					}
				}
			}
		} while (main_RunFrameLoop(d2_RunChooseMissionDialog, main_LoopFlags) != 0);
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(dlg);
	return r;
}
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateRadioGroup
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif
/* SIZE 0x20 */
/* ADDRESS: GOLDDETL 0x004a2940 */
/* ADDRESS: GOLDDE 0x004b44e0 */
int gm_IncrementMissionActionCount(int entity_id, int kind)
{
	GM_ACTION_REC* p;

	p = gm_FindMissionByEntityId(entity_id);
	if (p == 0) {
		return 0;
	}
	switch (kind) {
	case 0xb:
	case 0x13:
	case 0x17:
	case 0x1c:
	case 0x28:
		if (p->f0 == kind) {
			p->f1c++;
		}
		return 1;
	case gm_MISSION_HAS_THREE_FULLY_EQUIPPED_BUILDINGS:
	case 0xd:
	case 0xe:
	case 0xf:
	case 0x10:
	case 0x11:
	case 0x12:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x18:
	case 0x19:
	case 0x1a:
	case gm_MISSION_CHECK_SECONDARY_AMOUNT_THRESHOLD:
	case 0x1d:
	case 0x1e:
	case gm_MISSION_HAS_MIN_ENTITY_GOLD:
	case 0x20:
	case gm_MISSION_HAS_THREE_TYPE7_ENTITIES:
	case 0x22:
	case 0x23:
	case 0x24:
	case 0x25:
	case gm_MISSION_HAS_THREE_ENTITY_HOLDINGS:
	case gm_MISSION_HAS_ENTITY_TYPES13_AND_OPTIONAL_OWNERSHIP:
		return 0;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004b46c0 */
/* ADDRESS: GOLDDETL 0x004a29b0 */
/* ADDRESS: GOLDDE 0x004b4550 */
int ai_ExceedsEntityGoldThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_38, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}

/* ADDRESS: GOLDDETL 0x004a29f0 */
/* ADDRESS: GOLDDE 0x004b4590 */
int gm_CheckStatRankThreshold(char* a, char* b, int u)
{
	(void) u;
	return gm_GetOppositeStatIndex((unsigned char) a[0x164]) >= *(int*) (b + 0x14);
}

/* ADDRESS: GOLDDETL 0x004a2a20 */
/* ADDRESS: GOLDDE 0x004b45c0 */
void ai_FilterRankCandidateLimit(char* entity, int holder, int* spec)
{
	ai_FilterCandidateLimit(holder, (unsigned char) entity[0xd] >= spec[5], spec[6]);
}

/* ADDRESS: GOLDTL 0x004b4760 */
/* ADDRESS: GOLDDETL 0x004a2a50 */
/* ADDRESS: GOLDDE 0x004b45f0 */
int gm_HasMinDynastyWealth(short* e, char* thr)
{
	return gm_AmountToUnits(gm_CalcPersonWealth(*e), (*(char*) &gm_ActiveTownIndex)) >= *(int*) (thr + 0x14);
}

/* ADDRESS: GOLDTL 0x004b47a0 */
/* ADDRESS: GOLDDETL 0x004a2a90 */
/* ADDRESS: GOLDDE 0x004b4630 */
int gm_HasMinEntityGold(int entity, char* spec)
{
	return gm_AmountToUnits(
			   gm_GetSeasonTreasury(entity, (*(char*) &gm_ActiveTownIndex)),
			   (*(char*) &gm_ActiveTownIndex)
		   ) >= *(int*) (spec + 0x14);
}

/* ADDRESS: GOLDTL 0x004b47e0 */
/* ADDRESS: GOLDDETL 0x004a2ad0 */
/* ADDRESS: GOLDDE 0x004b4670 */
int gm_HasSkillThreshold(unsigned char* stats, char* thr)
{
	int i;
	int n;

	for (i = 0, n = 0; i < 5; i++) {
		if (stats[i + 0x80] * 0.023809524f >= *(int*) (thr + 0x18)) {
			n++;
		}
	}
	return n >= *(int*) (thr + 0x14);
}

/* ADDRESS: GOLDDETL 0x004a2b20 */
/* ADDRESS: GOLDDE 0x004b46c0 */
void gm_HasMissionOfficeWithinLimit(char* entity, int holder, int* spec)
{
	ai_FilterCandidateLimit(holder, (unsigned char) entity[0x166] == spec[5], spec[6]);
}

/* ADDRESS: GOLD 0x004b46f0 */
/* ADDRESS: GOLDTL 0x004b4860 */
/* ADDRESS: GOLDDETL 0x004a2b50 */
/* ADDRESS: GOLDDE 0x004b46f0 */
int gm_HasMatureCategory2Building(ENTITY_SLOT* key, char* x)
{
	unsigned char* e;

	e = gm_StartFilteredEntitySearch(2, 4, key->entity_index.u16, 5, 2);
	while (e != 0) {
		if (*e >= 5 && ((BUILDING_RECORD*) e)->f_65.s32 == key->entity_id.s32 &&
			gm_GetElapsedMinutes(e + 0x69, ((char*) &gm_GameTime)) > *(int*) (x + 0x18)) {
			return 1;
		}
		e = gm_FindNextFilteredEntity();
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b4760 */
/* ADDRESS: GOLDTL 0x004b48d0 */
/* ADDRESS: GOLDDETL 0x004a2bc0 */
/* ADDRESS: GOLDDE 0x004b4760 */
int gm_HasThreeFullyEquippedBuildings(unsigned short* a1)
{
	unsigned char* e;
	int x;
	int cnt;
	int ok;
	int j;
	char* row;
	unsigned short v;

	x = gm_JobToBuildingCategory(*((unsigned char*) a1 + 0x164));
	if (x == 0) {
		return 0;
	}
	cnt = 0;
	e = gm_StartFilteredEntitySearch(2, 4, a1[0], 5, x);
	while (cnt < 3 && e != 0) {
		ok = 1;
		row = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
		for (j = 0; j < 0x40; j++) {
			v = ((BUILDING_PROTOTYPE*) row)->components[j];
			if (v == 0) {
				break;
			}
			if (gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, v & 0x7fff) == 0) {
				ok = 0;
				break;
			}
		}
		cnt += ok;
		e = gm_FindNextFilteredEntity();
	}
	if (cnt >= 3) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b4830 */
/* ADDRESS: GOLDTL 0x004b49a0 */
/* ADDRESS: GOLDDETL 0x004a2c90 */
/* ADDRESS: GOLDDE 0x004b4830 */
int gm_CheckCombinedAmountThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_34 + p->f_2c, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}

/* ADDRESS: GOLD 0x004b4870 */
/* ADDRESS: GOLDTL 0x004b49e0 */
/* ADDRESS: GOLDDETL 0x004a2cd0 */
/* ADDRESS: GOLDDE 0x004b4870 */
int gm_CheckPrimaryAmountThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_30, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}

/* ADDRESS: GOLD 0x004b48b0 */
/* ADDRESS: GOLDTL 0x004b4a20 */
/* ADDRESS: GOLDDETL 0x004a2d10 */
/* ADDRESS: GOLDDE 0x004b48b0 */
int gm_CheckSecondaryAmountThreshold(int id, char* thr)
{
	ENTITY_TABLE_ENTRY* p;

	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (id));
	if (p == 0) {
		return 0;
	}
	return gm_AmountToUnits(p->f_3c, (*(char*) &gm_ActiveTownIndex)) > *(int*) (thr + 0x14);
}

/* ADDRESS: GOLDDETL 0x004a2d50 */
/* ADDRESS: GOLDDE 0x004b48f0 */
int gm_HasMinOwnedEntityPercent(char* entity, char* spec)
{
	int total;
	int match;
	int i;

	total = 0;
	match = 0;
	for (i = 0; i < 0x300; i++) {
		if ((unsigned char) gm_EntityIdField[i * 0x21c - 2] < 10) {
			total++;
			if (gm_EntityIdField[i * 0x21c + 8] == entity[0xc]) {
				match++;
			}
		}
	}
	if ((float) match / total * 100.0f >= *(int*) (spec + 0x14)) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a2dc0 */
/* ADDRESS: GOLDDE 0x004b4960 */
int gm_HasEntityTypes13AndOptionalOwnership(int key)
{
	stat12 s;

	gm_SummarizeEntityOwnership(key, 0x13, &s);
	if (s.f < 1.0f) {
		return 0;
	}
	gm_SummarizeEntityOwnership(key, 4, &s);
	if (s.n > 0 && s.f < 1.0f) {
		return 0;
	}
	gm_SummarizeEntityOwnership(key, 0x10, &s);
	if (s.n > 0 && s.f < 1.0f) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004a2e60 */
/* ADDRESS: GOLDDE 0x004b4a00 */
int gm_HasThreeEntityHoldings(int ownerRef)
{
	stat12 stats;

	gm_SummarizeEntityOwnership(ownerRef, 0x15, &stats);
	if (stats.n < 3 || stats.f < 1.0f) {
		return 0;
	}
	gm_SummarizeEntityOwnership(ownerRef, 0x14, &stats);
	if (stats.n < 3 || stats.f < 1.0f) {
		return 0;
	}
	gm_SummarizeEntityOwnership(ownerRef, 0x12, &stats);
	if (stats.n < 3 || stats.f < 1.0f) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b4c10 */
/* ADDRESS: GOLDDETL 0x004a2f00 */
/* ADDRESS: GOLDDE 0x004b4aa0 */
int gm_HasThreeType7Entities(unsigned short* owner_id, int arg_b, int arg_c)
{
	int count;
	char* entity;

	if (((int (*)(unsigned short*, int, int)) ai_FilterRankCandidateLimit)(owner_id, arg_b, arg_c) == 0) {
		return 0;
	}
	count = 0;
	for (entity = gm_StartFilteredEntitySearch(2, 4, *owner_id, count, 7); entity != 0;
		 entity = gm_FindNextFilteredEntity()) {
		count++;
	}
	return count >= 3;
}

/* SIZE 0xc */
/* ADDRESS: GOLDTL 0x004b4c60 */
/* ADDRESS: GOLDDETL 0x004a2f50 */
/* ADDRESS: GOLDDE 0x004b4af0 */
int gm_HasBuildingGroupMonopoly(int unused_id, char* thr)
{
	struct BUILDING_OWNERSHIP_SUMMARY s;
	int sum;

	gm_SummarizeBuildingOwnership(0x15, &s);
	if (s.count > 0 && s.ratio < 1.0f) {
		return 0;
	}
	sum = s.value;
	gm_SummarizeBuildingOwnership(0x14, &s);
	if (s.count > 0 && s.ratio < 1.0f) {
		return 0;
	}
	sum += s.value;
	gm_SummarizeBuildingOwnership(0x12, &s);
	if (s.count > 0 && s.ratio < 1.0f) {
		return 0;
	}
	sum += s.value;
	gm_SummarizeBuildingOwnership(0x16, &s);
	if (s.count > 0 && s.ratio < 1.0f) {
		return 0;
	}
	sum += s.value;
	gm_SummarizeBuildingOwnership(8, &s);
	if (s.count > 0 && s.ratio < 1.0f) {
		return 0;
	}
	sum += s.value;
	gm_SummarizeBuildingOwnership(9, &s);
	if (s.count > 0 && s.ratio < 1.0f) {
		return 0;
	}
	sum += s.value;
	return sum >= *(int*) (thr + 0x14);
}

/* SIZE 0xc */
/* ADDRESS: GOLDTL 0x004b4dc0 */
/* ADDRESS: GOLDDETL 0x004a30b0 */
/* ADDRESS: GOLDDE 0x004b4c50 */
int gm_HasAllCategoryBuildings(int entity, int holder, char* spec)
{
	struct BUILDING_OWNERSHIP_STATS stats;

	gm_SummarizeBuildingOwnership(0xb, &stats);
	if (stats.count > 0 && stats.ratio < 1.0f) {
		return ai_FilterCandidateLimit(holder, 0, *(int*) (spec + 0x18));
	}
	gm_SummarizeBuildingOwnership(0xc, &stats);
	if (stats.count > 0 && stats.ratio < 1.0f) {
		return ai_FilterCandidateLimit(holder, 0, *(int*) (spec + 0x18));
	}
	gm_SummarizeBuildingOwnership(0xd, &stats);
	if (stats.count > 0 && stats.ratio < 1.0f) {
		return ai_FilterCandidateLimit(holder, 0, *(int*) (spec + 0x18));
	}
	return ai_FilterCandidateLimit(holder, *(int*) (spec + 0x14) <= 3, *(int*) (spec + 0x18));
}

/* ADDRESS: GOLDTL 0x004b4ec0 */
/* ADDRESS: GOLDDETL 0x004a31b0 */
/* ADDRESS: GOLDDE 0x004b4d50 */
int gm_HasMinBuildingOwnershipShare(int unused, char* spec)
{
	float v[3];

	gm_SummarizeBuildingOwnership(0, v);
	if (*(int*) (spec + 0x14) * 0.01f <= v[2]) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a31f0 */
/* ADDRESS: GOLDDE 0x004b4d90 */
int gm_HasZeroWeightedLawFactor(const void* entity, const void* mission_spec)
{
	int law_values[12];

	(void) entity;
	(void) mission_spec;

	if (gm_CalcWeightedLawFactor(law_values) == 0.0f) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a3220 */
/* ADDRESS: GOLDDE 0x004b4dc0 */
int gm_CheckEconomyCandidateLimit(int entity, int cmd, char* spec)
{
	float buf[10];

	if ((*(int*) &gm_GameTime) < 10) {
		return 0;
	}
	gm_GetCityStatsSummary(buf);
	if (*(int*) (spec + 0x14) < buf[6]) {
		return ai_FilterCandidateLimit(cmd, 0, *(int*) (spec + 0x18));
	}
	return ai_FilterCandidateLimit(cmd, 1, *(int*) (spec + 0x18));
}

/* ADDRESS: GOLDDETL 0x004a3290 */
/* ADDRESS: GOLDDE 0x004b4e30 */
int gm_CheckCityStatThresholds(void)
{
	float buf[10];

	if (gm_GetCityStatsSummary(buf) > 0.1) {
		return 0;
	}
	if (buf[3] < 0.3f) {
		return 0;
	}
	if (buf[1] < 0.3f) {
		return 0;
	}
	if (buf[2] < 0.3f) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b5020 */
/* ADDRESS: GOLDDETL 0x004a3310 */
/* ADDRESS: GOLDDE 0x004b4eb0 */
int gm_HasNoType5Owner(void)
{
	BUILDING_RECORD* entity;
	unsigned short owner_slot;

	for (entity = gm_StartFilteredEntitySearch(1, 6); entity != 0; entity = gm_FindNextFilteredEntity()) {
		owner_slot = entity->slot_index.u16;
		if (owner_slot != 0xffff && gm_SlotTableKindView[owner_slot].kind == 5) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004b4f00 */
/* ADDRESS: GOLDTL 0x004b5070 */
/* ADDRESS: GOLDDETL 0x004a3360 */
/* ADDRESS: GOLDDE 0x004b4f00 */
int gm_CheckMissionCondition(Cmd* c)
{
	Spec* s;
	char* t;

	s = gm_LookupMissionSpec(c->op);
	if (gm_InWorldHud == 0 || s == 0) {
		return 0;
	}
	if (gm_MissionCheckTriggerFlag == 1 && gm_SelectedMissionIndex >= 0 && gm_SelectedMissionIndex <= 5) {
		gm_MissionCheckTriggerFlag = 0;
		return 1;
	}
	t = gm_LookupEntityRecordById(c->id);
	if (t == 0) {
		return 0;
	}
	switch (c->op) {
	case 1:
	case 6:
	case 14:
	case 22:
	case 32:
		return ai_ExceedsEntityGoldThreshold(t, s);
	case 2:
	case 7:
		return ((int (*)(char*, Spec*)) gm_CheckStatRankThreshold)(t, s);
	case 3:
	case 10:
	case 24:
		return ((int (*)(char*, Cmd*, Spec*)) ai_FilterRankCandidateLimit)(t, c, s);
	case 5:
	case 13:
	case 21:
	case 30:
		return gm_HasMinDynastyWealth(t, s);
	case gm_MISSION_HAS_MIN_ENTITY_GOLD:
		return gm_HasMinEntityGold(t, s);
	case 4:
	case 9:
	case 29:
		return gm_HasSkillThreshold(t, s);
	case 15:
	case 16:
	case 17:
	case 18:
	case 34:
	case 35:
		return ((int (*)(char*, Cmd*, Spec*)) gm_HasMissionOfficeWithinLimit)(t, c, s);
	case 11:
	case 19:
	case 23:
	case 28:
	case 40:
		return c->level >= s->need;
	case gm_MISSION_HAS_MATURE_CATEGORY2_BUILDING:
		return gm_HasMatureCategory2Building(t, s);
	case gm_MISSION_HAS_THREE_FULLY_EQUIPPED_BUILDINGS:
		return ((int (*)(char*, Spec*)) gm_HasThreeFullyEquippedBuildings)(t, s);
	case 20:
	case 25:
	case 36:
		return gm_CheckCombinedAmountThreshold(t, s);
	case 26:
	case 37:
		return gm_CheckPrimaryAmountThreshold(t, s);
	case gm_MISSION_CHECK_SECONDARY_AMOUNT_THRESHOLD:
		return gm_CheckSecondaryAmountThreshold(t, s);
	case gm_MISSION_HAS_MIN_OWNED_ENTITY_PERCENT:
		return gm_HasMinOwnedEntityPercent(t, s);
	case gm_MISSION_HAS_ENTITY_TYPES13_AND_OPTIONAL_OWNERSHIP:
		return gm_HasEntityTypes13AndOptionalOwnership(t, s);
	case gm_MISSION_HAS_THREE_ENTITY_HOLDINGS:
		return gm_HasThreeEntityHoldings(t, s);
	case gm_MISSION_HAS_THREE_TYPE7_ENTITIES:
		return gm_HasThreeType7Entities(t, c, s);
	case gm_MISSION_HAS_BUILDING_GROUP_MONOPOLY:
		return gm_HasBuildingGroupMonopoly(t, s);
	case gm_MISSION_HAS_ALL_CATEGORY_BUILDINGS:
		return gm_HasAllCategoryBuildings(t, c, s);
	case gm_MISSION_CHECK_CITY_STAT_THRESHOLDS:
		return ((int (*)(char*, Spec*)) gm_CheckCityStatThresholds)(t, s);
	case gm_MISSION_CHECK_ECONOMY_CANDIDATE_LIMIT:
		return gm_CheckEconomyCandidateLimit(t, c, s);
	case gm_MISSION_HAS_MIN_BUILDING_OWNERSHIP_SHARE:
		return gm_HasMinBuildingOwnershipShare(t, s);
	case gm_MISSION_HAS_ZERO_LAW0X11_TO1C_SUM:
		return gm_HasZeroWeightedLawFactor(t, s);
	case gm_MISSION_HAS_NO_TYPE5_OWNER:
		return gm_HasNoType5Owner(t, s);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a35c0 */
/* ADDRESS: GOLDDE 0x004b5160 */
int ai_FilterCandidateLimit(holder* p, int flag, int limit)
{
	if (flag != 0) {
		if (p->st.unit_0 == 0 && p->st.hour == 0 && p->st.minute == 0 && p->st.second == 0) {
			p->st.unit_0 = (*(GAME_TIMESTAMP*) &gm_GameTime).unit_0;
			((void (*)(GAME_TIMESTAMP*, unsigned char, unsigned char, unsigned char)) sim_SetSyncParams)(
				&p->st,
				(*(GAME_TIMESTAMP*) &gm_GameTime).hour,
				(*(GAME_TIMESTAMP*) &gm_GameTime).minute,
				(*(GAME_TIMESTAMP*) &gm_GameTime).second
			);
		}
		return gm_GetElapsedMinutes(&p->st, &(*(GAME_TIMESTAMP*) &gm_GameTime)) >= limit;
	}
	p->st.unit_0 = 0;
	((void (*)(GAME_TIMESTAMP*, unsigned char, unsigned char, unsigned char)) sim_SetSyncParams)(&p->st, 0, 0, 0);
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004b5360 */
int gm_CountPlayerBuildingsByCategory(int category)
{
	int count;
	BUILDING_RECORD* building;
	unsigned short ownerSlot;
	unsigned char kind;

	count = 0;
	for (building = gm_StartFilteredEntitySearch(1, 5, category); building != 0;
		 building = gm_FindNextFilteredEntity()) {
		ownerSlot = building->slot_index.u16;
		if (ownerSlot == 0xffff) {
			return -1;
		}
		kind = gm_SlotTableKindView[ownerSlot].kind;
		if (kind != 6 && kind != 7) {
			return -1;
		}
		count++;
	}
	return count;
}

#endif
/* ADDRESS: GOLDDETL 0x004a3650 */
/* ADDRESS: GOLDDE 0x004b51f0 */
void gm_SummarizeEntityOwnership(unsigned short* key, int kind, stat12* out)
{
	BUILDING_RECORD* e;
	int match;
	int total;

	match = 0;
	if (kind != 0) {
		e = gm_StartFilteredEntitySearch(1, 5, kind);
	}
	else {
		e = gm_StartFilteredEntitySearch(1, 6);
	}
	total = 0;
	while (e != 0) {
		if (e->slot_index.u16 == *key) {
			match++;
		}
		e = gm_FindNextFilteredEntity();
		total++;
	}
	out->a = match;
	out->n = total;
	if (total > 0) {
		out->f = (float) match / total;
	}
	else {
		out->f = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004a36d0 */
/* ADDRESS: GOLDDE 0x004b5270 */
void gm_SummarizeBuildingOwnership(int kind, stat12* out)
{
	BUILDING_RECORD* e;
	int match;
	int total;
	unsigned short k;
	char t;

	match = 0;
	if (kind != 0) {
		e = gm_StartFilteredEntitySearch(1, 5, kind);
	}
	else {
		e = gm_StartFilteredEntitySearch(1, 6);
	}
	total = 0;
	while (e != 0) {
		k = e->slot_index.u16;
		if (k != 0xffff) {
			t = gm_EntityIdField[k * 0x21c - 2];
			if (t == 6 || t == 7) {
				match++;
			}
		}
		e = gm_FindNextFilteredEntity();
		total++;
	}
	out->a = match;
	out->n = total;
	if (total > 0) {
		out->f = (float) match / total;
	}
	else {
		out->f = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004a3770 */
/* ADDRESS: GOLDDE 0x004b5310 */
void d2_ShowMissionForEntity(int key)
{
	int i;
	int flags;

	flags = main_LoopFlags | 0x80;
	for (i = 0; i < 128; i++) {
		if (((Entry24*) gm_MissionJobs)[i].handle != 0 && ((Entry24*) gm_MissionJobs)[i].key == key) {
			d2_ShowMissionSpecDialog(((Entry24*) gm_MissionJobs)[i].handle, flags | 0x80);
		}
	}
}

/* ADDRESS: GOLD 0x004b5360 */
/* ADDRESS: GOLDDETL 0x004a37c0 */
/* ADDRESS: GOLDDE 0x004b5360 */
void d2_ShowMissionSpecDialog(int mission, int flags)
{
	char text[0x100];
	char* spec;
	int form;
	int voice;

	spec = gm_LookupMissionSpec(mission);
	form = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);
	io_AppendText((char*) (*(int*) (spec + 8) + 1));
	io_AppendText("$N");
	io_AppendText((char*) (0x7d));
	sprintf(text, "_AUFTRAEGE_VERGABE_HS_%.2d", *(int*) (spec + 0xc));
	voice = d3snd_PlaySoundEffect(-7, 0, text, -1);
	while (main_RunFrameLoop(d2_ShowMissionSpecDialog, flags) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == DIALOG_ACTION_CONFIRM) {
			d2_DialogCloseRequested = 1;
		}
	}
	if (form != -1) {
		d2_DestroyForm(form);
	}
	if (sb_CheckVoicePlaying(voice) != 0) {
		sb_StopVoice(voice, 0x19);
	}
}

/* ADDRESS: GOLDTL 0x004b5630 */
/* ADDRESS: GOLDDETL 0x004a38c0 */
/* ADDRESS: GOLDDE 0x004b5460 */
void d2_RunMissionBriefingDialog(int mission, unsigned loopFlags)
{
	char buf[256];
	void* obj;
	int tab;
	void* node;
	unsigned i;
	unsigned tickStart;

	d3snd_StopTrackedVoices();
	obj = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0x1b9b));
	d2_SetForm(obj, 2);
	io_AppendText((char*) ((int) str_dollar_C));
	tab = d2_GetWindowListItem(obj, 2, io_AppendText((char*) (0x7d)));
	if (sbs_IsReady()) {
		node = d3snd_PlaySoundEffect(-8, 0, "AUFTRAEGE_ALLGEMEIN", 0);
		if (sb_CheckVoicePlaying(node)) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					if (sb_CheckVoicePlaying(node)) {
						sb_StopVoice(node, 1);
					}
					break;
				}
			} while (sb_CheckVoicePlaying(node));
		}
	}
	else {
		tickStart = gm_GameTicks;
		i = tickStart + 0xfaU;
		if (i > gm_GameTicks) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					break;
				}
			} while (i > gm_GameTicks);
		}
	}
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0x1b9c));
	if (sbs_IsReady()) {
		node = d3snd_PlaySoundEffect(-8, 0, "AUFTRAEGE_ALLGEMEIN", 1);
		if (sb_CheckVoicePlaying(node)) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					if (sb_CheckVoicePlaying(node)) {
						sb_StopVoice(node, 1);
					}
					break;
				}
			} while (sb_CheckVoicePlaying(node));
		}
	}
	else {
		tickStart = gm_GameTicks;
		i = tickStart + 0xfaU;
		if (i > gm_GameTicks) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					break;
				}
			} while (i > gm_GameTicks);
		}
	}
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0x1b9d));
	if (sbs_IsReady()) {
		node = d3snd_PlaySoundEffect(-8, 0, "AUFTRAEGE_ALLGEMEIN", 2);
		if (sb_CheckVoicePlaying(node)) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					if (sb_CheckVoicePlaying(node)) {
						sb_StopVoice(node, 1);
					}
					break;
				}
			} while (sb_CheckVoicePlaying(node));
		}
	}
	else {
		tickStart = gm_GameTicks;
		i = tickStart + 0xfaU;
		if (i > gm_GameTicks) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					break;
				}
			} while (i > gm_GameTicks);
		}
	}
	d2_SetForm(obj, 1);
	io_AppendText((char*) ((int) str_dollar_C));
	io_AppendText((char*) (0x1b9e));
	io_AppendText((char*) (*(int*) (mission + 8) + 2));
	if (sbs_IsReady()) {
		sprintf(buf, "_AUFTRAEGE_ERFOLG_HS_%.2d", *(unsigned*) (mission + 0x10));
		node = d3snd_PlaySoundEffect(-7, 0, buf, -1);
		if (sb_CheckVoicePlaying(node)) {
			while (((void (*)(int, int)) main_RunFrameLoop)(0, loopFlags | 0x80),
				   d2_DialogButtonAction == -1 || d2_CurrentElementId != tab) {
				if (!sb_CheckVoicePlaying(node)) {
					d2_DestroyForm(obj);
					return;
				}
			}
			if (sb_CheckVoicePlaying(node)) {
				sb_StopVoice(node, 1);
			}
		}
	}
	else {
		tickStart = gm_GameTicks;
		i = tickStart + 0xfaU;
		if (i > gm_GameTicks) {
			do {
				main_RunFrameLoop(0, loopFlags | 0x80);
				if (d2_DialogButtonAction != -1 && d2_CurrentElementId == tab) {
					break;
				}
			} while (i > gm_GameTicks);
		}
	}
	d2_DestroyForm(obj);
}

/* ADDRESS: GOLDDETL 0x004a3d10 */
/* ADDRESS: GOLDDE 0x004b58b0 */
void d2_RunSpecialMissionDialog(int flags)
{
	int form;

	form = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 1);
	io_AppendText((char*) (0x1b99));
	io_AppendText("$N");
	d2_SetForm(form, 2);
	io_AppendText((char*) (0x7d));
	flags |= 0x80;
	while (main_RunFrameLoop(d2_RunSpecialMissionDialog, flags) != 0) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == DIALOG_ACTION_CONFIRM) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(form);
}

/* ADDRESS: GOLDTL 0x004b5b20 */
/* ADDRESS: GOLD 0x004b5950 */
/* ADDRESS: GOLDDETL 0x004a3db0 */
/* ADDRESS: GOLDDE 0x004b5950 */
void main_ExitToGameLoop(void* unused)
{
	main_ExitGameLoopFlag = 1;
	main_ExitToFrameHandler(main_RunGameLoop);
}

/* Mission announcement dialog for the special\mission sequence: opens the
 * dialog, resolves three choice strings, waits for the selection, then tears
 * the dialog and the arena down. Native body: 684 bytes, frame 0x190. */
/* ADDRESS: GOLDTL 0x004b5b40 */
/* ADDRESS: GOLD 0x004b5970 */
/* ADDRESS: GOLDDETL 0x004a3dd0 */
/* ADDRESS: GOLDDE 0x004b5970 */
void d2_RunActiveHistoryMissionDialog(int mode)
{
	DLG_MSG m1;
	DLG_MSG m2;
	DLG_MSG m3;
	int* obj;
	int changed;
	int arena_done;
	int flags;
	int r1;
	int r2;
	int r3;
	int q;
	int i;
	int h;
	ENTITY_SLOT* slot;
	int dlg;

	changed = 0;
	arena_done = 0;
	obj = 0;
	slot = ((ENTITY_SLOT*) (gm_EntitySlotTable + (int) gm_LocalPlayerSlot * 0x21c));
	h = gm_LookupMissionSpec(((int*) gm_MissionJobs)[0]);
	for (i = 0; i < 9; i++) {
		((int*) gm_MissionJobs)[i] = 0;
	}
	flags = (mode & ~9) | 0x100;
	d2_RunMissionBriefingDialog(h, flags);
	dlg = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1b95), slot->entity_index.u16);
	r1 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b98));
	r2 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b99));
	r3 = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b9a));

	d2_DialogButtonAction = -1;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == r1) {
				obj = (int*) gm_AllocRandomMissionJob(slot->entity_id.s32, gm_SelectedMissionIndex, 1);
				m1.id = slot->entity_id.s32;
				m1.vend = 0;
				changed = 1;
				m1.vunk = *obj;
				q = cm_RequestSysMessage(10, &m1);
				while (cm_GetCommandStatus(q) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == r2) {
				gm_SelectedMissionIndex = -1;
				m2.id = slot->entity_id.s32;
				m2.vend = 0;
				m2.vunk = 0;
				q = cm_RequestSysMessage(10, &m2);
				while (cm_GetCommandStatus(q) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == r3) {
				gm_SelectedMissionIndex = -1;
				m3.id = slot->entity_id.s32;
				arena_done = 1;
				m3.vend = 1;
				m3.vunk = 0;
				q = cm_RequestSysMessage(10, &m3);
				while (cm_GetCommandStatus(q) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunActiveHistoryMissionDialog, flags | 0x80) != 0);
	d2_DestroyForm(dlg);
	if (changed) {
		d2_ShowMissionSpecDialog(*obj, flags);
	}
	else if (arena_done) {
		main_ExitToGameLoop((void*) flags);
	}
	if (d2_HistoryMissionVoiceBank != 0) {
		sb_ReleaseSampleBank(d2_HistoryMissionVoiceBank);
	}
	d2_HistoryMissionVoiceBank = 0;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_LookupMissionSpec ((Spec_d2_RunMissionDialog * (*)(int) ) gm_LookupMissionSpec)
#endif
#if defined(REBREW_GOLD)
#define d2_RunMissionBriefingDialog ((void (*)(Spec_d2_RunMissionDialog*, int)) d2_RunMissionBriefingDialog)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestSysMessage ((int (*)(int, Req*)) cm_RequestSysMessage)
#endif
#if defined(REBREW_GOLD)
#define gm_AllocRandomMissionJob ((int* (*)(int, int, int) ) gm_AllocRandomMissionJob)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupMissionSpec ((Spec_d2_RunMissionDialog * (*)(int) ) gm_LookupMissionSpec)
#endif
#if !defined(REBREW_GOLD)
#define d2_RunMissionBriefingDialog ((void (*)(Spec_d2_RunMissionDialog*, int)) d2_RunMissionBriefingDialog)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestSysMessage ((int (*)(int, Req*)) cm_RequestSysMessage)
#endif
#if !defined(REBREW_GOLD)
#define gm_AllocRandomMissionJob ((int* (*)(int, int, int) ) gm_AllocRandomMissionJob)
#endif
/* ADDRESS: GOLD 0x004b5c20 */
/* ADDRESS: GOLDDE 0x004b5c20 */
void d2_RunMissionDialog(int flags)
{
	int level;
	int b_ok;
	int done;
	int cancel;
	int b_back;
	int mode;
	int b_quit;
	Req m2;
	Req m1;
	ENTITY_RECORD* ent;
	Spec_d2_RunMissionDialog* s;
	int dlg;
	int h;
	int* p;
	int i;

	b_ok = -1;
	level = -1;
	s = 0;
	done = 0;
	cancel = 0;
	ent = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	for (i = 0; i < 128; i++) {
		if (((Job*) gm_MissionJobs)[i].op != 0 && ((Job*) gm_MissionJobs)[i].id == ent->entity_id) {
			s = gm_LookupMissionSpec(((Job*) gm_MissionJobs)[i].op);
			level = s->level + 1;
			memset(&((Job*) gm_MissionJobs)[i], 0, sizeof(Job));
			break;
		}
	}
	flags = (flags & ~9) | 0x100;
	d2_RunMissionBriefingDialog(s, flags);
	dlg = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1b94), ent->entity_index);
	if (level > -1 && level < 4) {
		b_ok = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b98));
	}
	b_back = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b99));
	b_quit = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b9a));
	d2_DialogButtonAction = -1;
	mode = flags | 0x80;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b_ok) {
				done = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_back) {
				gm_SelectedMissionIndex = -1;
				m1.id = ent->entity_id;
				m1.x10 = 0;
				h = cm_RequestSysMessage(10, &m1);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_quit) {
				gm_SelectedMissionIndex = -1;
				m2.id = ent->entity_id;
				cancel = 1;
				m2.x10 = 1;
				h = cm_RequestSysMessage(10, &m2);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunMissionDialog, mode) != 0);
	d2_DestroyForm(dlg);
	if (done) {
		p = gm_AllocRandomMissionJob(ent->entity_id, level, 1);
		m2.id = ent->entity_id;
		m2.x10 = 0;
		h = cm_RequestSysMessage(10, &m2);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		d2_ShowMissionSpecDialog(*p, flags);
		return;
	}
	if (cancel) {
		main_ExitToGameLoop((void*) flags);
	}
}
#if !defined(REBREW_GOLD)
#undef gm_AllocRandomMissionJob
#endif
#if !defined(REBREW_GOLD)
#undef cm_RequestSysMessage
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_RunMissionBriefingDialog
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupMissionSpec
#endif
#if defined(REBREW_GOLD)
#undef gm_AllocRandomMissionJob
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestSysMessage
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_RunMissionBriefingDialog
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupMissionSpec
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_LookupMissionSpec ((Spec_d2_RunMissionDialog * (*)(int) ) gm_LookupMissionSpec)
#endif
#if defined(REBREW_GOLD)
#define d2_RunMissionBriefingDialog ((void (*)(Spec_d2_RunMissionDialog*, int)) d2_RunMissionBriefingDialog)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestSysMessage ((int (*)(int, Req*)) cm_RequestSysMessage)
#endif
#if defined(REBREW_GOLD)
#define gm_AllocRandomMissionJob ((int* (*)(int, int, int) ) gm_AllocRandomMissionJob)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupMissionSpec ((Spec_d2_RunMissionDialog * (*)(int) ) gm_LookupMissionSpec)
#endif
#if !defined(REBREW_GOLD)
#define d2_RunMissionBriefingDialog ((void (*)(Spec_d2_RunMissionDialog*, int)) d2_RunMissionBriefingDialog)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestSysMessage ((int (*)(int, Req*)) cm_RequestSysMessage)
#endif
#if !defined(REBREW_GOLD)
#define gm_AllocRandomMissionJob ((int* (*)(int, int, int) ) gm_AllocRandomMissionJob)
#endif
/* ADDRESS: GOLDTL 0x004b5df0 */
/* ADDRESS: GOLDDETL 0x004a4080 */
void d2_RunMissionDialog(int flags)
{
	int level;
	int b_ok;
	int done;
	int cancel;
	int b_back;
	int mode;
	int b_quit;
	Req m2;
	Req m1;
	ENTITY_RECORD* ent;
	Spec_d2_RunMissionDialog* s;
	int dlg;
	int h;
	int* p;
	int i;

	b_ok = -1;
	level = -1;
	s = 0;
	done = 0;
	cancel = 0;
	ent = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	for (i = 0; i < 128; i++) {
		if (((Job*) gm_MissionJobs)[i].op != 0 && ((Job*) gm_MissionJobs)[i].id == ent->entity_id) {
			s = gm_LookupMissionSpec(((Job*) gm_MissionJobs)[i].op);
			level = s->level + 1;
			memset(&((Job*) gm_MissionJobs)[i], 0, sizeof(Job));
			break;
		}
	}
	flags = (flags & ~9) | 0x100;
	d2_RunMissionBriefingDialog(s, flags);
	dlg = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1b94), ent->entity_index);
	if (level > -1 && level < 4) {
		b_ok = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b98));
	}
	b_back = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b99));
	b_quit = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1b96), 0x1b9a));
	d2_DialogButtonAction = -1;
	mode = flags | 0x80;
	do {
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b_ok) {
				done = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_back) {
				gm_SelectedMissionIndex = -1;
				m1.id = ent->entity_id;
				m1.x10 = 0;
				h = cm_RequestSysMessage(10, &m1);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b_quit) {
				gm_SelectedMissionIndex = -1;
				m2.id = ent->entity_id;
				cancel = 1;
				m2.x10 = 1;
				h = cm_RequestSysMessage(10, &m2);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunMissionDialog, mode) != 0);
	d2_DestroyForm(dlg);
	if (done) {
		p = gm_AllocRandomMissionJob(ent->entity_id, level, 1);
		m2.id = ent->entity_id;
		m2.x10 = 0;
		h = cm_RequestSysMessage(10, &m2);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		d2_ShowMissionSpecDialog(*p, flags);
		return;
	}
	if (cancel) {
		main_ExitToGameLoop((void*) flags);
	}
}
#if !defined(REBREW_GOLD)
#undef gm_AllocRandomMissionJob
#endif
#if !defined(REBREW_GOLD)
#undef cm_RequestSysMessage
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_RunMissionBriefingDialog
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupMissionSpec
#endif
#if defined(REBREW_GOLD)
#undef gm_AllocRandomMissionJob
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestSysMessage
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_RunMissionBriefingDialog
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupMissionSpec
#endif

#endif
/* ADDRESS: GOLD 0x004b5ef0 */
/* ADDRESS: GOLDTL 0x004b60c0 */
/* ADDRESS: GOLDDETL 0x004a4350 */
/* ADDRESS: GOLDDE 0x004b5ef0 */
int d2_DispatchMissionDialog(void)
{
	if (gm_SelectedMissionIndex == 5) {
		return ((int (*)(void)) d2_RunActiveHistoryMissionDialog)();
	}
	return ((int (*)()) d2_RunMissionDialog)();
}

/* ADDRESS: GOLDTL 0x004b60e0 */
/* ADDRESS: GOLDDETL 0x004a4370 */
/* ADDRESS: GOLDDE 0x004b5f10 */
/* ADDRESS: GOLD 0x004b5f10 */
void d2_WaitHistoryMissionDialog(int flags)
{
	unsigned short* tab;
	char* obj;
	int tag;
	int v;
	int r;

	r = 0;
	tab = (unsigned short*) ((int) &gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
	tag = gm_LookupMissionSpec((*(int*) gm_MissionJobs));
	obj = d2_LoadForm(0, 0, "special\\mission");
	d2_CenterDialogWindows((int) obj);
	d2_SetForm(obj, 0);
	v = (flags & 0xfffffff6) | 0x100;
	d2_RunMissionBriefingDialog(tag, v);
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0x1b95), *tab);
	d2_DialogButtonAction = -1;
	for (;;) {
		if (gm_ActiveMissionEntityId == -1) {
			if (main_ExitGameLoopFlag != 0) {
				r = 3;
			}
			else {
				r = (gm_SelectedMissionIndex != 5) + 1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (!main_RunFrameLoop((int) d2_WaitHistoryMissionDialog, v | 0x80)) {
			break;
		}
	}
	d2_DestroyForm((int) obj);
	if (r == 1) {
		d2_ShowMissionSpecDialog((*(int*) gm_MissionJobs), v);
		return;
	}
	if (r == 2) {
		d2_RunSpecialMissionDialog(v);
		return;
	}
	if (r == 3) {
		main_ExitToGameLoop((void*) v);
		return;
	}
}

/* ADDRESS: GOLDDETL 0x004a44a0 */
/* ADDRESS: GOLDDE 0x004b6040 */
void d2_ShowMissionDialog(int arg)
{
	int mode;
	unsigned short* p;
	int h;

	mode = 0;
	p = gm_LookupEntityRecordById(gm_ActiveMissionEntityId);
	h = d2_LoadForm(mode, mode, &(*(int*) "special\\mission"));
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1b97), *p, *p);
	d2_DialogButtonAction = -1;
	do {
		if (gm_ActiveMissionEntityId == -1) {
			mode = (main_ExitGameLoopFlag != 0) + 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowMissionDialog, arg | 0x80) != 0);
	d2_DestroyForm(h);
	if (mode == 2) {
		main_ExitToGameLoop((void*) arg);
	}
}

/* ADDRESS: GOLD 0x004b60f0 */
/* ADDRESS: GOLDTL 0x004b62c0 */
/* ADDRESS: GOLDDETL 0x004a4550 */
/* ADDRESS: GOLDDE 0x004b60f0 */
int d2_DispatchMissionBriefing(void)
{
	if (gm_SelectedMissionIndex == 5) {
		return ((int (*)(void)) d2_WaitHistoryMissionDialog)();
	}
	return ((int (*)(void)) d2_ShowMissionDialog)();
}

/* ADDRESS: GOLDTL 0x004b62e0 */
/* ADDRESS: GOLD 0x004b6110 */
/* ADDRESS: GOLDDE 0x004b6110 */
/* ADDRESS: GOLDDETL 0x004a4570 */
int d2_FinishHistoryMissionDialog(int flags)
{
	int level;
	Req m;
	ENTITY_RECORD* ent;
	Spec_d2_FinishHistoryMissionDialog* s;
	int h;
	int i;
	int r;

	s = 0;
	level = -1;
	ent = &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot];
	for (i = 0; i < 128; i++) {
		if (((Job*) gm_MissionJobs)[i].op != 0 && ((Job*) gm_MissionJobs)[i].id == ent->entity_id) {
			s = gm_LookupMissionSpec(((Job*) gm_MissionJobs)[i].op);
			level = s->level + 1;
			memset(&((Job*) gm_MissionJobs)[i], 0, sizeof(Job));
			break;
		}
	}
	flags = (flags & ~9) | 0x100;
	d2_RunMissionBriefingDialog(s, flags);
	main_PlayOutroMovie();
	r = d2_RunChooseHistoryLevelDialog(level);
	if (r == 0) {
		gm_SelectedMissionIndex = -1;
		m.id = ent->entity_id;
		m.x10 = 0;
		h = cm_RequestSysMessage(10, &m);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
	}
	else if (r == 0xff) {
		gm_SelectedMissionIndex = -1;
		m.id = ent->entity_id;
		m.x10 = 1;
		h = cm_RequestSysMessage(10, &m);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
	}
	else {
		((int (*)(int, int, int)) gm_AllocMissionJob)(ent->entity_id, r, 1);
		m.id = ent->entity_id;
		m.x10 = 0;
		h = cm_RequestSysMessage(10, &m);
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
	}
	if (r == 0xff) {
		main_ExitToGameLoop((void*) flags);
	}
}

/* ADDRESS: GOLD 0x004b62a0 */
/* ADDRESS: GOLDTL 0x004b6470 */
/* ADDRESS: GOLDDETL 0x004a4700 */
/* ADDRESS: GOLDDE 0x004b62a0 */
int d2_HandleMissionTurnEnd(void)
{
	if (nt_ClientSocket != -1) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id == gm_ActiveMissionEntityId) {
			return d2_DispatchMissionDialog();
		}
		return d2_DispatchMissionBriefing();
	}
	return ((int (*)(void)) d2_FinishHistoryMissionDialog)();
}

/* ADDRESS: GOLDTL 0x004b64b0 */
/* ADDRESS: GOLDDETL 0x004a4740 */
/* ADDRESS: GOLDDE 0x004b62e0 */
/* ADDRESS: GOLD 0x004b62e0 */
int ls_SaveMissionJobs(char* file)
{
	int i;

	if (!file) {
		return 0;
	}
	if (vfs_fwrite(&gm_SelectedMissionIndex, 1, 1, file) == -1) {
		return 0;
	}
	for (i = 0; i < 128; i++) {
		if (vfs_fwrite(&((rec24_ls_SaveMissionJobs*) gm_MissionJobs)[i].f0, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24_ls_SaveMissionJobs*) gm_MissionJobs)[i].f4, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(((rec24_ls_SaveMissionJobs*) gm_MissionJobs)[i].st, 0xe, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24_ls_SaveMissionJobs*) gm_MissionJobs)[i].f18, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24_ls_SaveMissionJobs*) gm_MissionJobs)[i].f1c, 4, 1, file) == -1) {
			return 0;
		}
		if (vfs_fwrite(&((rec24_ls_SaveMissionJobs*) gm_MissionJobs)[i].f20, 1, 1, file) == -1) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004b63b0 */
/* ADDRESS: GOLDTL 0x004b6580 */
/* ADDRESS: GOLDDETL 0x004a4810 */
/* ADDRESS: GOLDDE 0x004b63b0 */
int ls_LoadMissionJobs(void* stream)
{
	int jobIndex;

	if (stream == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&(*(char*) &gm_SelectedMissionIndex), 1, 1, stream)) {
		return 0;
	}
	for (jobIndex = 0; jobIndex < 128; jobIndex++) {
		if (!ls_ReadVfsDataChecked(&((rec24_ls_LoadMissionJobs*) gm_MissionJobs)[jobIndex].mission_id, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24_ls_LoadMissionJobs*) gm_MissionJobs)[jobIndex].entity_id, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(((rec24_ls_LoadMissionJobs*) gm_MissionJobs)[jobIndex].st, 0xe, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24_ls_LoadMissionJobs*) gm_MissionJobs)[jobIndex].f18, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&((rec24_ls_LoadMissionJobs*) gm_MissionJobs)[jobIndex].f1c, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				&((rec24_ls_LoadMissionJobs*) gm_MissionJobs)[jobIndex].condition_satisfied,
				1,
				1,
				stream
			)) {
			return 0;
		}
	}
	return 1;
}
