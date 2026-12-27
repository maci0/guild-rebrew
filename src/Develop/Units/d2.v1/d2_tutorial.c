/* clang-format off */
#include "Develop/client_types.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

typedef char* (*pagefn)(void);
int* d2_CreateTutorialChapter1(void);
int* d2_CreateTutorialChapter2(void);
void* d2_CreateTutorialChapter3(void);
int* d2_CreateTutorialChapter4(void);
int* d2_CreateTutorialChapter5(void);

extern int tp_d2_ActiveHudSlot;

int* const d2_TutorialState = message_filter_Storage.d2_TutorialStateData;
const int d2_TutorialChapterCount = 5;
int d2_TutorialSampleBanks[6] = {0};
char* d2_TutorialNodeList = 0;
int d2_TutorialActive = 0;
int d2_TutorialPaused = 0;

int d2_CompletedTutorialFlags[5] = {1, 1, 1, 1, 1};

/* ADDRESS: GOLDTL 0x006a81f0 */
/* ADDRESS: GOLDDETL 0x00652460 */
/* ADDRESS: GOLD 0x006291a0 */
/* ADDRESS: GOLDDE 0x006291a0 */
pagefn d2_TutorialChapterInitFns[5] = {
	(pagefn) d2_CreateTutorialChapter1,
	(pagefn) d2_CreateTutorialChapter2,
	(pagefn) d2_CreateTutorialChapter3,
	(pagefn) d2_CreateTutorialChapter4,
	(pagefn) d2_CreateTutorialChapter5,
};

char* d2_TutorialExecStateNames[13] = {
	"FTDisabled",
	"FTStart",
	"FTViewing",
	"FTReviewing",
	"FTIdle",
	"FTBeginScript",
	"FTIdleScript",
	"FTEndScript",
	"FTRemind",
	"FTPartialSuccsess",
	"FTBeginSuccsess",
	"FTSuccsess",
	"FTEndSuccsess"
};

char* d2_TutorialAnimStateNames[5] =
	{"FTNoBezierAnim", "FTBezierAnimOff", "FTBezierStartDelay", "FTBezierAnimating", "FTBezierEndDelay"};

/* SIZE 0x10 */
struct tutorial_step {
	unsigned int time;
	int kind;
	int text;
	int sound;
};

/* SIZE 0x10 */
typedef struct {
	int a;
	int b;
	int c;
	int d;
} Msg;

typedef void (*MsgFn)(Msg*);

/* SIZE 0x50 */
typedef struct {
	char pad0[8];
	int kind;
	char padc[0x38 - 0xc];
	MsgFn cb;
	char pad3c[4];
	int key;
	int wait;
	int next;
	int alt_key;
} Cfg;

/* SIZE 0x54 */
typedef struct {
	int state;
	int want;
	char pad8[4];
	unsigned int since;
	int ticks;
	char pad14[4];
	Cfg* cfg;
	char pad1c[0x2c - 0x1c];
	int done;
	int busy;
	char pad34[0x3c - 0x34];
	int mode;
	char pad40[0x50 - 0x40];
	int arg;
} Seq;

/* SIZE 0x40 */
struct cb_57eba0 {
	char pad[0x3c];
	int (*fn)(int*);
};

/* SIZE 0x1c */
struct host_57eba0 {
	char pad[0x18];
	struct cb_57eba0* cb;
};

/* SIZE 0x3c */
struct fsm {
	int state;
	int next;
	int pad8;
	int since;
	char pad10[0x28];
	int flag;
};

#pragma pack(1)
/* SIZE 0x29 */
struct item {
	unsigned char good;
	char pad1[0x26];
	unsigned short owner;
};
#pragma pack()

/* SIZE 0x114 */
typedef struct {
	int h0;
	int h4;
	unsigned char kind;
	char p9[3];
	int owner;
	int h10;
	int target;
	pos14_7f4c00 timestamp;

	unsigned char flags;
	char p27[9];
	unsigned char count;
	char p31[3];
	int ids[56];
} TutTownMsg;

/* SIZE 0x14 */
struct page {
	char pad0[8];
	int mode;
	int text;
	int voice;
};

/* SIZE 0x20 */
struct page_fsm {
	int state;
	int next;
	char pad8[0xc];
	int sound;
	struct page* page;
	char* dlg;
};

/* SIZE 0x10 */
struct step {
	int f0;
	int kind;
	int text;
	int sound;
};

/* SIZE 0x5c */
struct lesson {
	char pad0[0x50];
	unsigned int count;
	void (*done)(void);
	struct step* steps;
};

/* SIZE 0x50 */
struct tutor {
	char pad0[0x14];
	int sound;
	struct lesson* lesson;
	char pad1c[0x24];
	unsigned int index;
	int state;
	int dlg;
	int button;
};

int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);
void d2_SetOverlayAnimation(int, int);
int d3snd_PlaySoundEffect(int, int, int, int);
void d2_ShowStatusBanner(char*);
void d2_HighlightSelectedControl(int);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_ShowTutorialStep(void);
void* gm_StartFilteredEntitySearch(int arg_count, ...);
char* gm_QueryEntities(int, int, int, int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);
char* gm_FindCityItemHolder(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void d2_TurnBookPagesForward(int);
void d2_TurnBookPagesBack(int);
void cm_RequestChangeBits(int, int, int, int, int);
int amt_SelectOfficeCandidates(EntityStruct* slot, int mode, int* out);
void d2_CreateActionPopupSlot(int, int, int, char*, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetFormVisibility(int, int);
int d2_LoadForm(int, int, char*);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
char* d2_InitTutorialMainIntro(void);
char* d2_InitTutorialMainOutro(void);
int d2_StartTutorial(void);

/* ADDRESS: GOLDTL 0x0057e0a0 */
/* ADDRESS: GOLD 0x00575b20 */
/* ADDRESS: GOLDDE 0x00575860 */
/* ADDRESS: GOLDDETL 0x00563e90 */
int d2_StepTutorialStateMachine(void)
{
	void (*cb)(int);

	if (d2_TutorialActive == 0) {
		return -4;
	}
	if (d2_TutorialState[6] == 0) {
		return -4;
	}
	if (*(int*) (d2_TutorialState[7] + 0x74) == 0) {
		return -4;
	}
	if (tp_d2_ActiveHudSlot == *(int*) (d2_TutorialState[7] + 0x74) && d2_TutorialState[0] != 2) {
		if (d3_CameraAnimating != 0 || d2_InsideBuildingActive.active != 0) {
			goto ret0;
		}
		d2_SetOverlayAnimation(0, 0);
		d2_TutorialState[0] = 3;
	}
	if (tp_d2_ActiveHudSlot != *(int*) (d2_TutorialState[7] + 0x74)) {
		d2_TutorialState[0] = d2_TutorialState[1];
	}
	if (d2_TutorialState[0xc] == 1 && d2_TutorialState[0] != 9) {
		d2_TutorialState[0xc] = 0;
		d2_HideTutorialPrompt();
		d2_UpdateTutorialArrow(2);
	}
	if (d2_TutorialPaused == 0) {
		return 0;
	}
	d2_UpdateTutorialProgress();
	if (d3_CameraAnimating != 0) {
		return 0;
	}
	if (d2_InsideBuildingActive.active != 0) {
		return 0;
	}
	switch (d2_TutorialState[0]) {
	case 1:
		if (d3_ActiveCameraAnimation != 0) {
			break;
		}
		if (d2_ShowTutorialPage() != 0) {
			return -4;
		}
		d2_TutorialState[0xe] = 0;
		d2_TutorialState[0xf] = 0;
		d2_TutorialState[0] = 2;
		if (*(int*) (d2_TutorialState[6] + 8) == 1 || *(int*) (d2_TutorialState[6] + 8) == 2) {
			d2_TutorialState[1] = 4;
			d2_TutorialState[0xb] = 0;
		}
		else {
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[0xb] = 1;
		}
		if (*(int*) (d2_TutorialState[6] + 8) == 2) {
			d2_TutorialState[0xf] = 1;
		}
		if (*(int*) (d2_TutorialState[6] + 0x38) != 0) {
			d2_DispatchTutorialInput(2, 0, 0, 0);
		}
		d2_TutorialState[0x14] = 0;
		if (*(int*) (d2_TutorialState[6] + 0x64) == 0) {
			d2_TutorialState[0x16] = 0;
		}
		else {
			d2_TutorialState[0x16] = 1;
		}
		d2_TutorialState[0x15] = 0;
		d2_TutorialState[0x17] = 0;
		d2_TutorialState[0x18] = -1;
		cb = *(void (**)(int))(d2_TutorialState[6] + 0x34);
		if (cb != 0) {
			cb(0);
		}
		d2_HighlightSelectedControl(*(int*) (d2_TutorialState[7] + 0x74));
		d2_SetOverlayAnimation(0, 0);
		return 0;
	case 2:
		if (d2_PollTutorialVoiceDone() != 1) {
			break;
		}
		d2_TutorialState[0] = d2_TutorialState[1];
		d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
		d2_TutorialState[3] = ((unsigned int) gm_GameTicks);
		d2_TutorialState[4] = 0;
		d2_HighlightSelectedControl(0);
		return 0;
	case 3:
		if (d2_PollTutorialVoiceDone() != 1) {
			break;
		}
		d2_TutorialState[0] = d2_TutorialState[1];
		goto ret0;
	ret0:
		d2_HighlightSelectedControl(0);
		return 0;
	case 4:
		if (*(int*) (d2_TutorialState[6] + 0x40) == 3) {
			d2_DispatchTutorialInput(0, 0, 0, 0);
			return 0;
		}
		if (((unsigned int) gm_GameTicks) > *(int*) (d2_TutorialState[6] + 0x2c) + d2_TutorialState[2]) {
			d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
			if (d2_TutorialState[10] == 0 && *(int*) (d2_TutorialState[6] + 0x14) != 0) {
				d2_TutorialState[10] = 1;
				d2_ShowTutorialInlineForm();
			}
		}
		else {
			if (((unsigned int) gm_GameTicks) > d2_TutorialState[2] + 0x238) {
				if (d2_TutorialState[10] != 1) {
					return 0;
				}
				d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
				d2_TutorialState[10] = 0;
				d2_HideTutorialHint();
			}
		}
		if (d2_TutorialState[10] == 1) {
			d2_BringFormToFront(d2_TutorialState[9]);
			return 0;
		}
		break;
	case 5:
		d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
		d2_TutorialState[10] = 0;
		d2_HideTutorialHint();
		d2_TutorialState[0xf] = 2;
		if (*(unsigned int*) (d2_TutorialState[6] + 0x50) > 0) {
			d2_TutorialState[0x10] = 0;
			d2_TutorialState[0] = 6;
			d2_TutorialState[1] = 6;
			d2_ShowTutorialStep();
			return 0;
		}
		d2_TutorialState[0] = 7;
		d2_TutorialState[1] = 7;
		return 0;
	case 6:
		*(int*) &tb_TimerPaused =
			(unsigned int) gm_GameTicks >=
			(*(struct tutorial_step**) (d2_TutorialState[6] + 0x58))[d2_TutorialState[0x10]].time + d2_TutorialState[3];
		d2_SetElementEnabled(d2_TutorialState[0x13], *(int*) &tb_TimerPaused);
		if (d2_CheckTutorialCueClicked() != 1) {
			break;
		}
		d2_TutorialState[0x10] = d2_TutorialState[0x10] + 1;
		d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
		if ((unsigned int) d2_TutorialState[0x10] < *(unsigned int*) (d2_TutorialState[6] + 0x50)) {
			d2_TutorialState[3] = ((unsigned int) gm_GameTicks);
			d2_ShowTutorialStep();
			return 0;
		}
		d2_TutorialState[0] = 7;
		d2_TutorialState[1] = 7;
		return 0;
	case 7:
		d2_TutorialState[0xf] = 3;
		d2_TutorialState[3] = ((unsigned int) gm_GameTicks);
		d2_TutorialState[0x14] = 0;
		d2_ShowTutorialStep();
		tb_TimerPaused = 0;
		if (*(int*) (d2_TutorialState[6] + 0x4c) != 0) {
			d2_TutorialState[0] = 9;
			d2_TutorialState[1] = 9;
		}
		else {
			d2_TutorialState[0] = 0xa;
			d2_TutorialState[1] = 0xa;
			d2_TutorialState[0xb] = (*(int*) (d2_TutorialState[6] + 0x24) == 0);
		}
		return 0;
	case 9:
		if (d2_TutorialState[10] == 1) {
			d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
			d2_TutorialState[10] = 0;
			d2_HideTutorialHint();
		}
		if (d2_TutorialState[0xc] == 0 && *(int*) (d2_TutorialState[6] + 0x1c) != 0) {
			d2_TutorialState[0xc] = 1;
			d2_ShowTutorialStepMessage();
			d2_UpdateTutorialArrow(0);
		}
		if (d2_TutorialState[0xc] == 1) {
			d2_BringFormToFront(d2_TutorialState[0xd]);
		}
		d2_UpdateTutorialArrow(1);
		return 0;
	case 10:
		if (d2_TutorialState[10] == 1) {
			d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
			d2_TutorialState[10] = 0;
			d2_HideTutorialHint();
		}
		if (((unsigned int) gm_GameTicks) > *(int*) (d2_TutorialState[6] + 0x44) + d2_TutorialState[3]) {
			d3_EndCameraAndUiMode();
			d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
			d2_TutorialState[0] = 0xb;
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[3] = ((unsigned int) gm_GameTicks);
		}
		if (d2_TutorialState[0xb] != 0) {
			break;
		}
		if (*(int*) (d2_TutorialState[6] + 0x24) == 0) {
			break;
		}
		d2_ShowStatusBanner(*(char**) (*(int*) (d2_TutorialState[6] + 0x24) * 4 + (int) txt_TextTable.txt_TextEntries));
		if (*(int*) (d2_TutorialState[6] + 0x28) != 0) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			d2_TutorialState[5] = d3snd_PlaySoundEffect(-7, 0, *(int*) (d2_TutorialState[6] + 0x28), -1);
		}
		d2_TutorialState[0xb] = 1;
		d2_ShowTutorialPage();
		return 0;
	case 11:
		if (d2_TutorialState[10] == 1) {
			d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
			d2_TutorialState[10] = 0;
			d2_HideTutorialHint();
		}
		if (((unsigned int) gm_GameTicks) > *(int*) (d2_TutorialState[6] + 0x30) + d2_TutorialState[3]) {
			d3_EndCameraAndUiMode();
			d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
			d2_TutorialState[0] = 0xc;
			d2_TutorialState[1] = 0xc;
			d2_TutorialState[3] = ((unsigned int) gm_GameTicks);
		}
		if (d2_TutorialState[0xb] != 0) {
			break;
		}
		if (*(int*) (d2_TutorialState[6] + 0x24) == 0) {
			break;
		}
		d2_ShowStatusBanner(*(char**) (*(int*) (d2_TutorialState[6] + 0x24) * 4 + (int) txt_TextTable.txt_TextEntries));
		if (*(int*) (d2_TutorialState[6] + 0x28) != 0) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			d2_TutorialState[5] = d3snd_PlaySoundEffect(-7, 0, *(int*) (d2_TutorialState[6] + 0x28), -1);
		}
		d2_TutorialState[0xb] = 1;
		d2_ShowTutorialPage();
		return 0;
	case 12:
		if (d2_TutorialState[10] == 1) {
			d2_TutorialState[2] = ((unsigned int) gm_GameTicks);
			d2_TutorialState[10] = 0;
			d2_HideTutorialHint();
		}
		cb = *(void (**)(int))(d2_TutorialState[6] + 0x34);
		if (cb != 0) {
			cb(1);
		}
		d2_TutorialState[6] = *(int*) (d2_TutorialState[6] + 0x70);
		d2_TutorialState[0] = 1;
		d2_TutorialState[1] = 1;
		d2_ShowStatusBanner("");
		break;
	default:
		break;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0057e860 */
/* ADDRESS: GOLDDETL 0x00564650 */
/* ADDRESS: GOLDDE 0x00576020 */
void d2_PauseTutorialUpdates(void)
{
	d2_TutorialPaused = 0;
}

/* ADDRESS: GOLDTL 0x0057e870 */
/* ADDRESS: GOLDDETL 0x00564660 */
/* ADDRESS: GOLDDE 0x00576030 */
void d2_ResumeTutorialUpdates(void)
{
	d2_TutorialPaused = 1;
}

/* ADDRESS: GOLDDETL 0x00564670 */
/* ADDRESS: GOLDDE 0x00576040 */
void d2_DispatchTutorialInput(int a, int b, int c, int d)
{
	Msg m;

	if (d2_TutorialActive == 0 || ((Seq*) d2_TutorialState)->cfg == 0) {
		return;
	}
	m.a = a;
	m.b = b;
	m.c = c;
	m.d = d;
	if (((Seq*) d2_TutorialState)->cfg->kind != 2) {
		if (((Seq*) d2_TutorialState)->want != 4 && ((Seq*) d2_TutorialState)->want != 0xa) {
			return;
		}
		if (((Seq*) d2_TutorialState)->cfg->cb != 0) {
			((Seq*) d2_TutorialState)->cfg->cb(&m);
			((Seq*) d2_TutorialState)->ticks++;
			return;
		}
		if (((Seq*) d2_TutorialState)->cfg->key == 3) {
			if (gm_GameTicks > ((Seq*) d2_TutorialState)->cfg->wait + ((Seq*) d2_TutorialState)->since) {
				((Seq*) d2_TutorialState)->state = ((Seq*) d2_TutorialState)->cfg->next;
				((Seq*) d2_TutorialState)->want = ((Seq*) d2_TutorialState)->cfg->next;
				((Seq*) d2_TutorialState)->since = gm_GameTicks;
				((Seq*) d2_TutorialState)->done = 1;
			}
			return;
		}
		if (((Seq*) d2_TutorialState)->cfg->key != a) {
			goto tick;
		}
		if (c == 0) {
			((Seq*) d2_TutorialState)->state = ((Seq*) d2_TutorialState)->cfg->next;
		}
		else {
			((Seq*) d2_TutorialState)->state = 0xb;
		}
		((Seq*) d2_TutorialState)->want = ((Seq*) d2_TutorialState)->state;
		((Seq*) d2_TutorialState)->since = gm_GameTicks;
		goto tick;
	}
	if (((Seq*) d2_TutorialState)->want != 4 && ((Seq*) d2_TutorialState)->want != 9 &&
		((Seq*) d2_TutorialState)->want != 0xa) {
		return;
	}
	if (((Seq*) d2_TutorialState)->cfg->cb != 0) {
		((Seq*) d2_TutorialState)->cfg->cb(&m);
		return;
	}
	if (((Seq*) d2_TutorialState)->mode == 1) {
		if (c == 0) {
			if (((Seq*) d2_TutorialState)->cfg->key == a) {
				((Seq*) d2_TutorialState)->want = 5;
				((Seq*) d2_TutorialState)->since = gm_GameTicks;
				if (b != 0) {
					((Seq*) d2_TutorialState)->arg = b;
				}
			}
		}
		else if (c == 1 && ((Seq*) d2_TutorialState)->cfg->key == a) {
			((Seq*) d2_TutorialState)->want = 4;
			((Seq*) d2_TutorialState)->since = gm_GameTicks;
			((Seq*) d2_TutorialState)->busy = 0;
			d2_HideTutorialPrompt();
			d2_UpdateTutorialArrow(2);
		}
		((Seq*) d2_TutorialState)->state = ((Seq*) d2_TutorialState)->want;
		((Seq*) d2_TutorialState)->ticks++;
		return;
	}
	if (((Seq*) d2_TutorialState)->mode != 3) {
		goto tick;
	}
	if (((Seq*) d2_TutorialState)->want == 9) {
		if (((Seq*) d2_TutorialState)->cfg->alt_key != 0 && ((Seq*) d2_TutorialState)->cfg->alt_key == a) {
			((Seq*) d2_TutorialState)->state = 0xa;
			((Seq*) d2_TutorialState)->want = 0xa;
			((Seq*) d2_TutorialState)->since = gm_GameTicks;
			((Seq*) d2_TutorialState)->ticks++;
			return;
		}
		if (((Seq*) d2_TutorialState)->cfg->key != a || c != 1) {
			goto tick;
		}
		((Seq*) d2_TutorialState)->state = 4;
		((Seq*) d2_TutorialState)->want = 4;
		((Seq*) d2_TutorialState)->since = gm_GameTicks;
		((Seq*) d2_TutorialState)->busy = 0;
		d2_HideTutorialPrompt();
		d2_UpdateTutorialArrow(2);
		((Seq*) d2_TutorialState)->ticks++;
		return;
	}
	if (((Seq*) d2_TutorialState)->want == 0xa) {
		if (((Seq*) d2_TutorialState)->cfg->key != a || c != 1) {
			goto tick;
		}
		((Seq*) d2_TutorialState)->state = 0xb;
		((Seq*) d2_TutorialState)->want = 0xb;
		((Seq*) d2_TutorialState)->since = gm_GameTicks;
	}
	else {
		if (((Seq*) d2_TutorialState)->want != 4 || ((Seq*) d2_TutorialState)->cfg->key != a || c != 0) {
			goto tick;
		}
		((Seq*) d2_TutorialState)->state = 9;
		((Seq*) d2_TutorialState)->want = 9;
		((Seq*) d2_TutorialState)->since = gm_GameTicks;
	}
tick:
	((Seq*) d2_TutorialState)->ticks++;
}

int d2_IsTutorialCuePhase(void)
{
	if (d2_TutorialActive == 0) {
		return 0;
	}
	return *(int*) (((char*) d2_TutorialState) + 0x3c) == 2;
}

/* ADDRESS: GOLDTL 0x0057eba0 */
/* ADDRESS: GOLDDETL 0x00564970 */
/* ADDRESS: GOLDDE 0x00576340 */
int d2_DispatchTutorialEvent(int a, int b, int c, int d)
{
	int buf[4];

	if (d2_TutorialActive == 0) {
		return 1;
	}
	if (((struct host_57eba0*) d2_TutorialState)->cb == 0) {
		return 1;
	}
	if (tb_TimerPaused != 0) {
		return 0;
	}
	if (((struct host_57eba0*) d2_TutorialState)->cb->fn == 0) {
		return 1;
	}
	buf[0] = a;
	buf[1] = b;
	buf[2] = c;
	buf[3] = d;
	return ((struct host_57eba0*) d2_TutorialState)->cb->fn(buf);
}

/* ADDRESS: GOLD 0x00576680 */
/* ADDRESS: GOLDTL 0x0057ec20 */
/* ADDRESS: GOLDDETL 0x005649f0 */
/* ADDRESS: GOLDDE 0x005763c0 */
int d2_TutorialAllowsFlag(int mask)
{
	int* p;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return 1;
	}
	p = d2_TutorialState;
	if (*(int*) ((char*) p + 0x3c) == 2 || *p == 5) {
		return 0;
	}
	p = (int*) p[6];
	if (p == 0) {
		return 1;
	}
	if (*(int*) ((char*) &tb_TimerPaused) != 0) {
		return 0;
	}
	return (*(int*) ((char*) p + 0x68) & mask) != 0;
}

/* ADDRESS: GOLDDETL 0x00564a40 */
/* ADDRESS: GOLDDE 0x00576410 */
int d2_IsTutorialActionAllowed(int mask)
{
	char* p;

	if (d2_TutorialActive == 0) {
		return 1;
	}
	p = ((char*) d2_TutorialState);
	if (*(int*) (p + 0x3c) == 2 || *(int*) p == 5) {
		return 0;
	}
	p = *(char**) (p + 0x18);
	if (p == 0) {
		return 1;
	}
	if (tb_TimerPaused != 0) {
		return 0;
	}
	return (*(int*) (p + 0x6c) & mask) != 0;
}

/* ADDRESS: GOLDDETL 0x00564a90 */
/* ADDRESS: GOLDDE 0x00576460 */
int d2_CanCloseWindowDuringTutorial(void)
{
	int* p;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return 1;
	}
	p = d2_TutorialState;
	if (*(int*) ((char*) p + 0x3c) == 2 || *p == 5) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00576750 */
/* ADDRESS: GOLDTL 0x0057ecf0 */
/* ADDRESS: GOLDDETL 0x00564ac0 */
/* ADDRESS: GOLDDE 0x00576490 */
int d2_IsTutorialStepAllowed(int* step)
{
	if (*step == 0x19 || *step == 0x1b || *step == 0x29) {
		return 0;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00564ae0 */
/* ADDRESS: GOLDDE 0x005764b0 */
int d2_CheckTutMsg1aNotCat12Node74(int* msg)
{
	unsigned char* e;

	if (*msg == 0x1a) {
		e = (unsigned char*) msg[1];
		if (e != 0) {
			if (((char) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e].category) == 0x12 &&
				*((short*) sv_SelectedBuilding) == 0x74) {
				return 0;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00564b30 */
/* ADDRESS: GOLDDE 0x00576500 */
int d2_CheckTutCh2RathausGate(int* msg)
{
	if (msg[0] == 0x19 && msg[1] != 0) {
		if (((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) msg[1]].category)) ==
				0xf &&
			msg[3] == 0x10e) {
			return 1;
		}
		return 0;
	}
	if (msg[0] == 0x1a && msg[1] != 0) {
		if (((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) msg[1]].category)) ==
				0xf &&
			*((short*) sv_SelectedBuilding) == 0x10e) {
			return 0;
		}
		return 1;
	}
	return msg[0] != 0x1b;
}

/* ADDRESS: GOLDDETL 0x00564bc0 */
/* ADDRESS: GOLDDE 0x00576590 */
int d2_CheckTutCh2RathausAction110(int* msg)
{
	unsigned char* e;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0 && ((char) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e].category) == 0xf &&
			msg[3] == 0x110) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x0057ee40 */
/* ADDRESS: GOLDDETL 0x00564c10 */
/* ADDRESS: GOLDDE 0x005765e0 */
int d2_CheckTutorialStep0x1a(int* step)
{
	if (*step == 0x1a && *(step + 1) != 0) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00564c30 */
/* ADDRESS: GOLDDE 0x00576600 */
int d2_AllowTutCh2RathausMsg19(int* msg)
{
	unsigned char* e;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0 && ((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e].category)) != 0xf) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00564c70 */
/* ADDRESS: GOLDDE 0x00576640 */
int d2_AllowTutCh2Cat0fOr02Msg19(int* msg)
{
	unsigned char* e;
	char* t;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0) {
			t = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e];
			if ((char) ((BUILDING_PROTOTYPE*) t)->category != 0xf && (char) ((BUILDING_PROTOTYPE*) t)->category != 2) {
				return 0;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00564cb0 */
/* ADDRESS: GOLDDE 0x00576680 */
int d2_AllowTutCh2Cat0fOr02Or12Msg19(int* msg)
{
	unsigned char* e;
	char* t;

	if (*msg == 0x19) {
		e = (unsigned char*) msg[1];
		if (e != 0) {
			t = (char*) &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*e];
			if (((char) (((BUILDING_PROTOTYPE*) t)->category)) != 0xf &&
				((char) (((BUILDING_PROTOTYPE*) t)->category)) != 2 &&
				((char) (((BUILDING_PROTOTYPE*) t)->category)) != 0x12) {
				return 0;
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00564d00 */
/* ADDRESS: GOLDDE 0x005766d0 */
int d2_UpdateTutCh1FocusStep(int* ev)
{
	char* p;

	if (ev[0] == 10) {
		if (ev[2] == 0 && (*(struct fsm**) &d2_TutorialState)->next == 4) {
			(*(struct fsm**) &d2_TutorialState)->state = 9;
			(*(struct fsm**) &d2_TutorialState)->next = 9;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
			return 1;
		}
		if (ev[2] == 1) {
			if ((*(struct fsm**) &d2_TutorialState)->next == 9) {
				(*(struct fsm**) &d2_TutorialState)->state = 4;
				(*(struct fsm**) &d2_TutorialState)->next = 4;
				(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
				return 1;
			}
			if ((*(struct fsm**) &d2_TutorialState)->next == 10) {
				(*(struct fsm**) &d2_TutorialState)->state = 0xb;
				(*(struct fsm**) &d2_TutorialState)->next = 0xb;
				(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
				return 1;
			}
		}
	}
	else if (ev[0] == 7) {
		p = (char*) ev[1];
		if (p != 0 && (*(struct fsm**) &d2_TutorialState)->next == 9 && p[2] == 5) {
			(*(struct fsm**) &d2_TutorialState)->state = 10;
			(*(struct fsm**) &d2_TutorialState)->next = 10;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x00564e00 */
/* ADDRESS: GOLDDE 0x005767d0 */
int d2_UpdateTutCh1Cat0aStep(int* ev)
{
	if (ev[0] == 0xd && ev[1] != 0 &&
		((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) ev[1]].category == 0xa) {
		((struct fsm*) d2_TutorialState)->state = 0xb;
		((struct fsm*) d2_TutorialState)->next = 0xb;
		((struct fsm*) d2_TutorialState)->since = gm_GameTicks;
		return 1;
	}
	return 3;
}

#pragma auto_inline(off)
#pragma check_stack(off)

/* ADDRESS: GOLDTL 0x0057f090 */
/* ADDRESS: GOLDDETL 0x00564e60 */
/* ADDRESS: GOLDDE 0x00576830 */
/* ADDRESS: GOLD 0x00576af0 */
int d2_CheckTutCh2Step2Done(register int* p)
{
	if (*p == 0x17) {
		d2_TutorialState[0] = 10;
		d2_TutorialState[1] = 10;
		d2_TutorialState[3] = gm_GameTicks;
		return 1;
	}
	else if (*p == 0x18) {
		d2_TutorialState[0] = 11;
		d2_TutorialState[1] = 11;
		d2_TutorialState[3] = gm_GameTicks;
		return 1;
	}
	return 3;
}

#pragma check_stack()
#pragma auto_inline(on)

/* ADDRESS: GOLD 0x00576b60 */
/* ADDRESS: GOLDTL 0x0057f100 */
/* ADDRESS: GOLDDETL 0x00564ed0 */
/* ADDRESS: GOLDDE 0x005768a0 */
void d2_InitTutCh2RathausStep(void* mode)
{
	BUILDING_RECORD* r;

	if (mode == 0) {
		r = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 5, 0xf);
		if (r != 0) {
			r->interior_object_id = 0x10e;
		}
	}
}

/* ADDRESS: GOLD 0x00576b90 */
/* ADDRESS: GOLDTL 0x0057f130 */
/* ADDRESS: GOLDDETL 0x00564f00 */
/* ADDRESS: GOLDDE 0x005768d0 */
int d2_CheckTutCh2Step3Done(int* msg)
{
	short* e;

	if (*msg == 0x19) {
		e = (short*) msg[1];
		if (e != 0 && *e == 0x10e) {
			d2_TutorialState[0] = 0xb;
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLD 0x00576be0 */
/* ADDRESS: GOLDTL 0x0057f180 */
/* ADDRESS: GOLDDETL 0x00564f50 */
/* ADDRESS: GOLDDE 0x00576920 */
int d2_CheckTutCh2RathausStepDone(int* msg)
{
	short* e;

	if (*msg == 0x19) {
		e = (short*) msg[1];
		if (e != 0 && *e == 0x110) {
			d2_TutorialState[0] = 0xb;
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x00564fa0 */
/* ADDRESS: GOLDDE 0x00576970 */
int d2_UpdateTutCh2Action110Step(int* msg)
{
	short* e;

	if (*msg == 0x1a) {
		e = (short*) msg[1];
		if (e != 0 && *e == 0x110) {
			d2_TutorialState[0] = 0xb;
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x00564ff0 */
/* ADDRESS: GOLDDE 0x005769c0 */
int d2_UpdateTutCh2Cat0dStep(int* m)
{
	if (m[0] == 0x1b && m[1] != 0 && d2_TutorialState[1] == 4) {
		if (((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category)) ==
			0xd) {
			d2_TutorialState[0] = 0xa;
			d2_TutorialState[1] = 0xa;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	else if (
		m[0] == 0x1c && m[1] != 0 &&
		((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category)) == 0xd
	) {
		d2_TutorialState[0] = 0xb;
		d2_TutorialState[1] = 0xb;
		d2_TutorialState[3] = gm_GameTicks;
		return 1;
	}
	return 3;
}

/* ADDRESS: GOLDTL 0x0057f2e0 */
void d2_InitTutCh2GildeStep(int mode)
{
	void* obj;

	if (mode != 1) {
		return;
	}
	obj = gm_StartFilteredEntitySearch(1, 5, 10);
	if (obj != 0) {
		d2_EnterBuildingObjekt((char*) obj, -1, "");
	}
}

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
/* ADDRESS: GOLDDETL 0x005650b0 */
/* ADDRESS: GOLDDE 0x00576a80 */
void d2_FocusTutorialBuilding0x0a(int step)
{
	void* entry;

	if (step == 1) {
		entry = gm_StartFilteredEntitySearch(1, 5, 0xa);
		if (entry != 0) {
			d2_EnterBuildingObjekt((char*) entry, -1, "");
		}
	}
}
#endif

/* ADDRESS: GOLDDETL 0x005650e0 */
/* ADDRESS: GOLDDE 0x00576ab0 */
int d2_UpdateTutCh2Node13Step(int* m)
{
	if (m[0] == 0x19 && m[1] != 0 && d2_TutorialState[1] == 4) {
		if (*(short*) m[1] == 0x13) {
			d2_TutorialState[0] = 0xa;
			d2_TutorialState[1] = 0xa;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	else if (m[0] == 0x1a && m[1] != 0 && *(short*) m[1] == 0x13) {
		d2_TutorialState[0] = 0xb;
		d2_TutorialState[1] = 0xb;
		d2_TutorialState[3] = gm_GameTicks;
		return 1;
	}
	return 3;
}

#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
/* ADDRESS: GOLDTL 0x0057f3b0 */
/* ADDRESS: GOLD 0x00576d40 */
void d2_FocusTutorialBuilding0x0a(int step)
{
	void* entry;

	if (step == 1) {
		entry = gm_StartFilteredEntitySearch(1, 5, 0xa);
		if (entry != 0) {
			d2_EnterBuildingObjekt((char*) entry, -1, "");
		}
	}
}
#endif

/* ADDRESS: GOLDDETL 0x00565180 */
/* ADDRESS: GOLDDE 0x00576b50 */
int d2_UpdateTutCh2Node74Step(int* msg)
{
	short* e;

	if (*msg == 0x19) {
		e = (short*) msg[1];
		if (e != 0 && *e == 0x74) {
			d2_TutorialState[0] = 0xb;
			d2_TutorialState[1] = 0xb;
			d2_TutorialState[3] = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x005651d0 */
/* ADDRESS: GOLDDE 0x00576ba0 */
int d2_UpdateTutCh4Cat12Msg10Step(int* ev)
{
	struct item* p;

	if (ev[0] == 0x2b && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->good].category == 0x12 &&
			p->owner == gm_LocalPlayerSlot && (*(struct fsm**) &d2_TutorialState)->flag == 0 &&
			(ev[3] == 0xc || ev[3] == 0x1df)) {
			(*(struct fsm**) &d2_TutorialState)->flag = 1;
			(*(struct fsm**) &d2_TutorialState)->next = 0xa;
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
		}
	}
	else if (ev[0] == 0x10 && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->good].category == 0x12 &&
			p->owner == gm_LocalPlayerSlot) {
			if (ev[2] == 0 && (*(struct fsm**) &d2_TutorialState)->flag == 0) {
				(*(struct fsm**) &d2_TutorialState)->next = 9;
			}
			if (ev[2] == 1) {
				if ((*(struct fsm**) &d2_TutorialState)->flag == 1) {
					(*(struct fsm**) &d2_TutorialState)->next = 0xb;
				}
				else {
					(*(struct fsm**) &d2_TutorialState)->next = 4;
				}
			}
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x00565300 */
/* ADDRESS: GOLDDE 0x00576cd0 */
int d2_CheckTutCh4Cat12Action0cGate(int* m)
{
	if (m[0] == 0x2b && m[1] != 0 &&
		((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category)) ==
			0x12 &&
		*(short*) (m[1] + 0x27) == (*(short*) &gm_LocalPlayerSlot) && (m[3] == 0xc || m[3] == 0x1df)) {
		return 1;
	}
	if (m[0] == 0x1a || m[0] == 0x19 || m[0] == 0x1c) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00565370 */
/* ADDRESS: GOLDDE 0x00576d40 */
int d2_UpdateTutCh4Cat12Msg11Step(int* ev)
{
	struct item* p;

	if (ev[0] == 0x2b && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->good].category == 0x12 &&
			p->owner == gm_LocalPlayerSlot && (*(struct fsm**) &d2_TutorialState)->flag == 0 &&
			(ev[3] == 0x79 || ev[3] == 0x7a || ev[3] == 0x78)) {
			(*(struct fsm**) &d2_TutorialState)->flag = 1;
			(*(struct fsm**) &d2_TutorialState)->next = 0xa;
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
		}
	}
	else if (ev[0] == 0x11 && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->good].category == 0x12 &&
			p->owner == gm_LocalPlayerSlot) {
			if (ev[2] == 0 && (*(struct fsm**) &d2_TutorialState)->flag == 0) {
				(*(struct fsm**) &d2_TutorialState)->next = 9;
			}
			if (ev[2] == 1) {
				if ((*(struct fsm**) &d2_TutorialState)->flag == 1) {
					(*(struct fsm**) &d2_TutorialState)->next = 0xb;
				}
				else {
					(*(struct fsm**) &d2_TutorialState)->next = 4;
				}
			}
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x005654a0 */
/* ADDRESS: GOLDDE 0x00576e70 */
int d2_CheckTutCh4Cat12Action78Gate(int* m)
{
	if (m[0] == 0x2b && m[1] != 0 &&
		((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category)) ==
			0x12 &&
		*(short*) (m[1] + 0x27) == (*(short*) &gm_LocalPlayerSlot) && (m[3] == 0x79 || m[3] == 0x7a || m[3] == 0x78)) {
		return 1;
	}
	return d2_CheckTutMsg1aNotCat12Node74(m);
}

/* ADDRESS: GOLDDETL 0x00565510 */
/* ADDRESS: GOLDDE 0x00576ee0 */
int d2_UpdateTutCh4Cat02Msg10Step(int* ev)
{
	struct item* p;

	if (ev[0] == 0x2b && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->good].category == 2 &&
			p->owner == gm_LocalPlayerSlot && (*(struct fsm**) &d2_TutorialState)->flag == 0 &&
			(ev[3] == 5 || ev[3] == 2 || ev[3] == 0xd || ev[3] == 8)) {
			(*(struct fsm**) &d2_TutorialState)->flag = 1;
			(*(struct fsm**) &d2_TutorialState)->next = 0xa;
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
		}
	}
	else if (ev[0] == 0x10 && (p = (struct item*) ev[1]) != 0) {
		if (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[p->good].category == 2 &&
			p->owner == gm_LocalPlayerSlot) {
			if (ev[2] == 0 && (*(struct fsm**) &d2_TutorialState)->flag == 0) {
				(*(struct fsm**) &d2_TutorialState)->next = 9;
			}
			if (ev[2] == 1) {
				if ((*(struct fsm**) &d2_TutorialState)->flag == 1) {
					(*(struct fsm**) &d2_TutorialState)->next = 0xb;
				}
				else {
					(*(struct fsm**) &d2_TutorialState)->next = 4;
				}
			}
			(*(struct fsm**) &d2_TutorialState)->state = (*(struct fsm**) &d2_TutorialState)->next;
			(*(struct fsm**) &d2_TutorialState)->since = gm_GameTicks;
			return 1;
		}
	}
	return 3;
}

/* ADDRESS: GOLDDETL 0x00565650 */
/* ADDRESS: GOLDDE 0x00577020 */
int d2_CheckTutCh4Cat02ActionGate(int* m)
{
	if (m[0] == 0x2b && m[1] != 0 &&
		((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category)) == 2 &&
		*(short*) (m[1] + 0x27) == (*(short*) &gm_LocalPlayerSlot) &&
		(m[3] == 5 || m[3] == 2 || m[3] == 0xd || m[3] == 8)) {
		return 1;
	}
	if (m[0] == 0x1a || m[0] == 0x19 || m[0] == 0x1c) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x005656d0 */
/* ADDRESS: GOLDDE 0x005770a0 */
void d2_GrantTutorialGold(int a)
{
	if (a == 0) {
		cm_RequestTransferCurrencyNoKill(
			*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].entity_id,
			-1,
			0,
			0x2bc0
		);
	}
}

/* ADDRESS: GOLDDETL 0x00565710 */
/* ADDRESS: GOLDDE 0x005770e0 */
int d2_CheckTutCh3Action155Gate(int* m)
{
	if (m[0] == 0x20) {
		if (m[3] == 0x155 && d2_TutorialState[15] == 3) {
			return 1;
		}
		return 0;
	}
	return d2_CheckTutMsg1aNotCat12Node74(m);
}

/* ADDRESS: GOLDTL 0x0057f9a0 */
/* ADDRESS: GOLDDETL 0x00565740 */
/* ADDRESS: GOLDDE 0x00577110 */
/* ADDRESS: GOLD 0x005773d0 */
void cm_SendPlayerReturnToBuilding(int unused)
{
	char* cursor;
	char* rec;
	int idx;
	ENTITY_SLOT* slot;
	int posX;
	int posY;

	if (unused != 0) {
		return;
	}
	idx = 0;
	cursor = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c;
	for (;;) {
		rec = *(char**) cursor;
		if (rec != 0 && *(unsigned short*) (rec + 0x27) == gm_LocalPlayerSlot) {
			break;
		}
		cursor += sizeof(ENTITY_RECORD);
		idx++;
		if ((int) cursor >= (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x6556c)) {
			return;
		}
	}
	slot = (ENTITY_SLOT*) &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx];
	if (slot == 0) {
		return;
	}
	if (he_GetEntityReturnTarget((char*) slot, &posX, &posY)) {
		cm_RequestChrMoveToUniverse(slot->entity_id.s32, posX, posY, "dummy_EINGANG");
		cm_RequestChrWalkToDummy(slot->entity_id.s32, posX, posY, "");
	}
}

/* ADDRESS: GOLDDETL 0x005657e0 */
/* ADDRESS: GOLDDE 0x005771b0 */
int d2_CheckTutCh3Cat0aBuildGate(int* m)
{
	if (d2_TutorialState[14] >= 0 && m[0] == 0x25 && m[3] == 0x155) {
		d2_TutorialState[14] = 1;
		return 1;
	}
	if (d2_TutorialState[14] >= 1 && m[1] != 0 && m[0] == 0x24) {
		if (((char) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category) ==
			0xa) {
			d2_TutorialState[14] = 2;
			return 1;
		}
		return 0;
	}
	return d2_CheckTutMsg1aNotCat12Node74(m);
}

/* ADDRESS: GOLDDETL 0x00565860 */
/* ADDRESS: GOLDDE 0x00577230 */
void d2_GrantTutorialLumber(int a)
{
	char* e;

	if (a == 0) {
		e = gm_FindCityItemHolder(0x155);
		cm_RequestTransferCurrencyNoKill(
			*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
					 *(unsigned short*) ((char*) &gm_LocalPlayerSlot) * 0x21c),
			-1,
			0,
			0x2bc0
		);
		cm_SendSellObjekt(((OBJECT_INSTANCE*) e)->entity_id.s32, -1, 0x155, 3, gm_ActiveTownIndex, 0);
	}
}

/* ADDRESS: GOLDDETL 0x005658c0 */
/* ADDRESS: GOLDDE 0x00577290 */
int d2_CheckTutCh5Msg29Node155Gate(int* msg)
{
	int* g;
	int r;

	g = d2_TutorialState;
	if (g[14] > 0) {
		if (*msg == 0x29 && msg[3] == 0x155) {
			r = 1;
			g[14] = r;
		}
		else {
			r = 0;
		}
		return r;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x00565900 */
/* ADDRESS: GOLDDE 0x005772d0 */
int d2_GetTutCh5SubStep(void)
{
	unsigned short* p;
	unsigned short k;
	int v;

	p = ((unsigned short*) sv_SelectedBuilding);
	if (p != 0) {
		k = *p;
		v = k;
		if (v >= 0x92 && (v <= 0x97 || v == 0x2db) && *(int*) ((int) d2_TutorialState + 0x38) == 0) {
			return k != 0x92;
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x0057fbb0 */
/* ADDRESS: GOLDDETL 0x00565950 */
/* ADDRESS: GOLDDE 0x00577320 */
int d2_GetTutSubStepIndex(void)
{
	return *(int*) ((char*) d2_TutorialState + 0x38);
}

/* ADDRESS: GOLDDETL 0x00565960 */
/* ADDRESS: GOLDDE 0x00577330 */
int d2_CheckTutCh3Cat12BuyGate(int* m)
{
	if (d2_TutorialState[14] >= 0 && m[0] == 0x28 && m[3] == 0x155) {
		d2_TutorialState[14] = 1;
		return 1;
	}
	if (d2_TutorialState[14] >= 1 && m[0] == 0x27 && m[3] == 0x1d0) {
		d2_TutorialState[14] = 2;
		return 1;
	}
	if (d2_TutorialState[14] >= 2 && m[1] != 0 && m[0] == 0x24 &&
		((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) m[1]].category)) ==
			0x12 &&
		*(short*) (m[1] + 0x27) == (*(short*) &gm_LocalPlayerSlot)) {
		d2_TutorialState[14] = 3;
		return 1;
	}
	if (m[0] == 0x1a || m[0] == 0x1c) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00565a20 */
/* ADDRESS: GOLDDE 0x005773f0 */
int d2_GetTutCh3SubStep(void)
{
	unsigned short* p;
	unsigned short k;
	int v;
	int m;

	p = ((unsigned short*) sv_SelectedBuilding);
	if (p != 0) {
		k = *p;
		v = k;
		if (v >= 0x92 && v <= 0x97) {
			m = *(int*) (((char*) d2_TutorialState) + 0x38);
			if (m == 0) {
				return k == 0x92 ? 0 : 3;
			}
			if (m == 1) {
				return k == 0x95 ? 1 : 4;
			}
			if (m == 2) {
				return m;
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLDDETL 0x00565a80 */
/* ADDRESS: GOLDDE 0x00577450 */
int d2_CheckTutCh3Msg26Node1d0Gate(int* msg)
{
	int* g;
	int r;

	g = d2_TutorialState;
	if (g[14] >= 0 && *msg == 0x26 && msg[3] == 0x1d0) {
		r = 1;
		g[14] = r;
	}
	else if (*msg == 0x1a || *msg == 0x1c) {
		r = 1;
	}
	else {
		r = 0;
	}
	return r;
}

/* ADDRESS: GOLDDETL 0x00565ac0 */
/* ADDRESS: GOLDDE 0x00577490 */
int d2_AdvanceTutCh3BookCue(void)
{
	int* g;

	g = d2_TutorialState;
	if (g[16] == 2 && g[20] != 0) {
		d2_TurnBookPagesForward(g[20]);
		return 0;
	}
	if (g[16] == 3 && g[20] != 0) {
		d2_TurnBookPagesBack(g[20]);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00565b00 */
/* ADDRESS: GOLDDE 0x005774d0 */
void d2_FocusTutorialBuilding0x12(int a)
{
	char* e;
	char* r;

	if (a == 0) {
		if (((unsigned char*) d2_VisitedBuilding) == 0 ||
			((char) (((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*((unsigned char*) d2_VisitedBuilding)]
						 .category)) != 0x12) {
			e = (char*) gm_StartFilteredEntitySearch(1, 5, 0x12);
			if (e != 0) {
				r = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0x74);
				if (r != 0) {
					d2_EnterBuildingObjekt(e, ((OBJECT_INSTANCE*) r)->entity_id.s32, "");
				}
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00565b70 */
/* ADDRESS: GOLDDE 0x00577540 */
void d2_FocusTutorialBuilding0x02(int a)
{
	char* e;
	char* r;

	if (a == 0) {
		if (((unsigned char*) d2_VisitedBuilding) == 0 ||
			((char) ((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*((unsigned char*) d2_VisitedBuilding)]
				 .category) != 2) {
			e = (char*) gm_StartFilteredEntitySearch(2, 5, 2, 4, gm_LocalPlayerSlot);
			if (e != 0) {
				r = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0x13);
				if (r != 0) {
					d2_EnterBuildingObjekt(e, ((OBJECT_INSTANCE*) r)->entity_id.s32, "");
				}
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00565bf0 */
/* ADDRESS: GOLDDE 0x005775c0 */
void d2_GrantTutorialCh5Reward(int a)
{
	char* p;

	p = ((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot]);
	if (a == 0) {
		cm_RequestChangeBits(*&((ENTITY_RECORD_VIEW*) p)->entity_id, 0x1c8, 4, 0x4000, 0);
		cm_RequestTransferCurrencyNoKill(*&((ENTITY_RECORD_VIEW*) p)->entity_id, -1, 0, 0x3e80);
	}
}

/* ADDRESS: GOLDTL 0x0057fea0 */
/* ADDRESS: GOLDDETL 0x00565c40 */
/* ADDRESS: GOLDDE 0x00577610 */
/* ADDRESS: GOLD 0x005778d0 */
void d2_RunTutorialOfficeStep(int action)
{
	unsigned char* p;
	EntityStruct* slot;
	int index;
	int value[3];

	if (action == 0) {
		amt_TriggerOfficeActionByType(1);
		return;
	}
	if (action != 1) {
		return;
	}
	for (index = 0, p = (unsigned char*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x2);
		 (int) p < ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x65402);
		 p += 0x21c, index++) {
		if (*p == 5) {
			slot = (EntityStruct*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + index * 0x21c);
			if (amt_SelectOfficeCandidates(slot, 1, value) > 0) {
				amt_ApplyForOffice((char*) slot, value[0]);
			}
			break;
		}
	}
}

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* ADDRESS: GOLDDETL 0x00565cc0 */
/* ADDRESS: GOLDDE 0x00577690 */
void d2_SendTutorialTownMsgA0(int a)
{
	TutTownMsg msg;
	int i;
	unsigned int n;
	char t;

	if (a == 0 && amt_ProcessOfficeElections() != 0) {
		memset(&msg, 0, sizeof(msg));
		n = 0;
		for (i = 0; i < 768; i++) {
			t = ((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 540 + 2];
			if (t == 6) {
				msg.owner = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 540 + 4);
				msg.ids[n] = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 540 + 4);
				n++;
			}
			else if (t == 7) {
				msg.ids[n] = *(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 540 + 4);
				n++;
			}
		}
		msg.count = n;
		msg.kind = 1;
		msg.flags = 0xa0;
		msg.target = -1;
		msg.timestamp.a = (*(int*) &gm_ClockTimestampNow);
		msg.timestamp.b = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
		msg.timestamp.c = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		msg.timestamp.d = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		cm_EnqueueStagedPacket(&msg);
	}
}

#pragma function(memset)

/* ADDRESS: GOLDDETL 0x00565d70 */
/* ADDRESS: GOLDDE 0x00577740 */
int d2_OpenTutorialMainDialog(void)
{
	int o;
	int v;

	o = d2_TutorialState[7];
	if (o == 0) {
		return -4;
	}
	if (*(int*) (o + 0x74) != 0) {
		return -4;
	}
	d2_CreateActionPopupSlot(o, 0, 0, "tutorial\\main", 0x5ec);
	v = *(int*) (d2_TutorialState[7] + 0x74);
	if (v == 0) {
		return -1;
	}
	d2_CenterForm(*(int*) (v + 8), 3);
	d2_CenterDialogWindows(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8));
	d2_SetForm(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8), 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8), 3);
	d2_TutorialState[8] =
		d2_GetWindowListItem(*(int*) (*(int*) (d2_TutorialState[7] + 0x74) + 8), 3, io_AppendText("$Z%s", 0x7d));
	return 0;
}

/* ADDRESS: GOLDDETL 0x00565e50 */
/* ADDRESS: GOLDDE 0x00577820 */
int d2_CleanupTutorialAction(void)
{
	char* p;

	p = *(char**) ((int) d2_TutorialState + 0x1c);
	if (p == 0) {
		return -4;
	}
	if (*(int*) (p + 0x74) == 0) {
		return -4;
	}
	d2_CloseActionPopup(p);
	return 0;
}

/* ADDRESS: GOLDDETL 0x00565e80 */
/* ADDRESS: GOLDDE 0x00577850 */
int d2_ClearTutorialText(void)
{
	char* p;

	p = *(char**) ((int) d2_TutorialState + 0x1c);
	if (p == 0) {
		return -4;
	}
	p = *(char**) (p + 0x74);
	if (p == 0) {
		return -4;
	}
	d2_SetForm(*(int*) (p + 8), 1);
	io_AppendText((void*) str_dollar_C);
	d2_SetForm(*(int*) (*(int*) (*(int*) ((int) d2_TutorialState + 0x1c) + 0x74) + 8), 2);
	io_AppendText((void*) str_dollar_C);
	return 0;
}

/* ADDRESS: GOLDDETL 0x00565ee0 */
/* ADDRESS: GOLDDE 0x005778b0 */
int d2_ShowTutorialPage(void)
{
	int r;

	if (((struct page_fsm*) d2_TutorialState)->page == 0) {
		return -4;
	}
	r = d2_ClearTutorialText();
	if (r == -4) {
		return r;
	}
	if ((((struct page_fsm*) d2_TutorialState)->page->mode == 1 ||
		 ((struct page_fsm*) d2_TutorialState)->page->mode == 2) &&
		(((struct page_fsm*) d2_TutorialState)->next == 0xa || ((struct page_fsm*) d2_TutorialState)->next == 0xb)) {
		d2_SetForm(*(int*) (*(char**) (((struct page_fsm*) d2_TutorialState)->dlg + 0x74) + 8), 1);
		io_AppendText((char*) (0x3fd3));
		d2_SetForm(*(int*) (*(char**) (((struct page_fsm*) d2_TutorialState)->dlg + 0x74) + 8), 2);
		io_AppendText((char*) (0x3fd4));
		return 0;
	}
	d2_SetForm(*(int*) (*(char**) (((struct page_fsm*) d2_TutorialState)->dlg + 0x74) + 8), 1);
	io_AppendText((char*) (((struct page_fsm*) d2_TutorialState)->page->text));
	d2_SetForm(*(int*) (*(char**) (((struct page_fsm*) d2_TutorialState)->dlg + 0x74) + 8), 2);
	io_AppendText((char*) (((struct page_fsm*) d2_TutorialState)->page->text + 1));
	if (((struct page_fsm*) d2_TutorialState)->page->voice != 0) {
		if (((struct page_fsm*) d2_TutorialState)->sound != 0) {
			if (sb_CheckVoicePlaying(((struct page_fsm*) d2_TutorialState)->sound) != 0) {
				sb_StopVoice(((struct page_fsm*) d2_TutorialState)->sound, 0);
			}
			((struct page_fsm*) d2_TutorialState)->sound = 0;
		}
		((struct page_fsm*) d2_TutorialState)->sound =
			d3snd_PlaySoundEffect(-7, 0, ((struct page_fsm*) d2_TutorialState)->page->voice, -1);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00566030 */
/* ADDRESS: GOLDDE 0x00577a00 */
int d2_PollTutorialVoiceDone(void)
{
	int o;
	unsigned char* p;

	o = d2_TutorialState[7];
	if (o == 0) {
		return -4;
	}
	if (*(int*) (o + 0x74) == 0) {
		return -4;
	}
	p = *(unsigned char**) tp_d2_ActiveHudSlot;
	if (p != 0 && *p == 0x87) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == d2_TutorialState[8]) {
				if (d2_TutorialState[5] != 0) {
					if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
						sb_StopVoice(d2_TutorialState[5], 0);
					}
					d2_TutorialState[5] = 0;
				}
				return 1;
			}
		}
		else if (io_LastKeyCode == 0x1c) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x005660c0 */
/* ADDRESS: GOLDDE 0x00577a90 */
void d2_ShowTutorialInlineForm(void)
{
	if (d2_TutorialState[6] != 0 && *(int*) (d2_TutorialState[6] + 0x14) != 0) {
		d2_ShowStatusBanner("");
		d2_SetForm(d2_TutorialState[9], 0);
		io_AppendText(str_dollar_C);
		io_AppendText(*(char**) (d2_TutorialState[6] + 0x14));
		d2_SetFormVisibility(d2_TutorialState[9], 1);
		if (*(int*) (d2_TutorialState[6] + 0x18) != 0) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			d2_TutorialState[5] = d3snd_PlaySoundEffect(-7, 0, *(int*) (d2_TutorialState[6] + 0x18), -1);
		}
	}
}

/* ADDRESS: GOLD 0x00577e20 */
/* ADDRESS: GOLDTL 0x005803f0 */
/* ADDRESS: GOLDDETL 0x00566190 */
/* ADDRESS: GOLDDE 0x00577b60 */
void d2_HideTutorialHint(void)
{
	d2_SetForm(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
	io_AppendText((char*) ((int) &str_dollar_C));
	d2_SetFormVisibility(*(int*) (*(int*) &d2_TutorialState + 0x24), 0);
}

/* ADDRESS: GOLD 0x00577e50 */
/* ADDRESS: GOLDTL 0x00580420 */
/* ADDRESS: GOLDDETL 0x005661c0 */
/* ADDRESS: GOLDDE 0x00577b90 */
void d2_ShowTutorialStepMessage(void)
{
	if (d2_TutorialState[6] != 0 && *(int*) (d2_TutorialState[6] + 0x1c) != 0) {
		d2_ShowStatusBanner("");
		d2_SetForm(d2_TutorialState[13], 0);
		io_AppendText(str_dollar_C);
		io_AppendText(*(char**) (d2_TutorialState[6] + 0x1c));
		d2_SetFormVisibility(d2_TutorialState[13], 1);
		if (*(int*) (d2_TutorialState[6] + 0x20) != 0) {
			if (d2_TutorialState[5] != 0) {
				if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
					sb_StopVoice(d2_TutorialState[5], 0);
				}
				d2_TutorialState[5] = 0;
			}
			d2_TutorialState[5] = d3snd_PlaySoundEffect(-7, 0, *(int*) (d2_TutorialState[6] + 0x20), -1);
		}
	}
}

/* ADDRESS: GOLD 0x00577f20 */
/* ADDRESS: GOLDTL 0x005804f0 */
/* ADDRESS: GOLDDETL 0x00566290 */
/* ADDRESS: GOLDDE 0x00577c60 */
void d2_HideTutorialPrompt(void)
{
	d2_SetForm(d2_TutorialState[13], 0);
	io_AppendText(str_dollar_C);
	d2_SetFormVisibility(d2_TutorialState[13], 0);
	if (d2_TutorialState[5] != 0) {
		if (sb_CheckVoicePlaying(d2_TutorialState[5]) != 0) {
			sb_StopVoice(d2_TutorialState[5], 0);
		}
		d2_TutorialState[5] = 0;
	}
}

/* ADDRESS: GOLD 0x00577f90 */
/* ADDRESS: GOLDTL 0x00580560 */
/* ADDRESS: GOLDDETL 0x00566300 */
/* ADDRESS: GOLDDE 0x00577cd0 */
void d2_OpenTutorialProgress(void)
{
	d2_TutorialState[26] = d2_LoadForm(0, 0, "tutorial\\progress");
	d2_CenterForm(d2_TutorialState[26], 3);
	d2_SetForm(d2_TutorialState[26], 0);
#if defined(REBREW_GOLD)
	d2_TutorialState[27] = d2_AddWindowValueGauge(
		(*(short*) (((int) ((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows) + 0x8) + d2_CurrentWindowId * 964)) / 2 - 200,
		5,
		0x190,
		0,
		0x190,
		0x75,
		0x42,
		d2_CurrentWindowId
	);
#else
	d2_TutorialState[27] = d2_AddWindowValueGauge(
		(((int*) ((s_1015f4c*) ((char*) d2_FramePool.d2_Windows + 0xc)))[d2_CurrentWindowId * 243]) / 2 - 200,
		5,
		0x190,
		0,
		0x190,
		0x75,
		0x42,
		d2_CurrentWindowId
	);
#endif
}

/* ADDRESS: GOLD 0x00578020 */
/* ADDRESS: GOLDTL 0x005805e0 */
/* ADDRESS: GOLDDETL 0x00566380 */
/* ADDRESS: GOLDDE 0x00577d60 */
void d2_CloseTutorialProgress(void)
{
	int dialog;

	dialog = *(int*) (((char*) d2_TutorialState) + 0x68);
	if (dialog != -1) {
		d2_DestroyForm(dialog);
		*(int*) (((char*) d2_TutorialState) + 0x68) = -1;
	}
}

/* ADDRESS: GOLD 0x00578050 */
/* ADDRESS: GOLDTL 0x00580610 */
/* ADDRESS: GOLDDETL 0x005663b0 */
/* ADDRESS: GOLDDE 0x00577d90 */
void d2_UpdateTutorialProgress(void)
{
	unsigned int dur;
	unsigned int el;

	if (d2_TutorialState[6] != 0 && d2_TutorialState[0] == 0xa) {
		if (d2_TutorialState[26] == -1) {
			d2_OpenTutorialProgress();
		}
		el =
			((((unsigned int) gm_GameTicks) - (d2_TutorialState[3])
				  ? ((unsigned int) gm_GameTicks) - (d2_TutorialState[3])
				  : 0) < (*(unsigned int*) (d2_TutorialState[6] + 0x44))
				 ? (((unsigned int) gm_GameTicks) - (d2_TutorialState[3])
						? ((unsigned int) gm_GameTicks) - (d2_TutorialState[3])
						: 0)
				 : (*(unsigned int*) (d2_TutorialState[6] + 0x44)));
		dur = *(unsigned int*) (d2_TutorialState[6] + 0x44);
		d2_SetElementValue(d2_TutorialState[27], 0, 0x190, (int) ((float) (int) (dur - el) / dur * 400.0f), 1);
	}
	else {
		d2_CloseTutorialProgress();
	}
}

/* ADDRESS: GOLD 0x00578110 */
/* ADDRESS: GOLDTL 0x005806d0 */
/* ADDRESS: GOLDDETL 0x00566470 */
/* ADDRESS: GOLDDE 0x00577e50 */
int d2_ShowTutorialStep(void)
{
	int k;

	if (((struct tutor*) d2_TutorialState)->lesson == 0) {
		return -4;
	}
	if (((struct tutor*) d2_TutorialState)->lesson->count != 0) {
		if (((struct tutor*) d2_TutorialState)->index >= ((struct tutor*) d2_TutorialState)->lesson->count) {
			if (((struct tutor*) d2_TutorialState)->lesson->done != 0) {
				((struct tutor*) d2_TutorialState)->lesson->done();
			}
			if (((struct tutor*) d2_TutorialState)->dlg != -1) {
				d2_DestroyForm(((struct tutor*) d2_TutorialState)->dlg);
				((struct tutor*) d2_TutorialState)->dlg = -1;
				((struct tutor*) d2_TutorialState)->button = -1;
				((struct tutor*) d2_TutorialState)->state = 4;
				return 0;
			}
		}
		if (((struct tutor*) d2_TutorialState)->state ==
			((struct tutor*) d2_TutorialState)->lesson->steps[((struct tutor*) d2_TutorialState)->index].kind) {
			d2_SetForm(((struct tutor*) d2_TutorialState)->dlg, 1);
			io_AppendText("$C");
			d2_SetForm(((struct tutor*) d2_TutorialState)->dlg, 2);
			io_AppendText("$C");
		}
		else {
			if (((struct tutor*) d2_TutorialState)->dlg != -1) {
				d2_DestroyForm(((struct tutor*) d2_TutorialState)->dlg);
				((struct tutor*) d2_TutorialState)->dlg = -1;
				((struct tutor*) d2_TutorialState)->button = -1;
				((struct tutor*) d2_TutorialState)->state = 4;
			}
			k = ((struct tutor*) d2_TutorialState)->lesson->steps[((struct tutor*) d2_TutorialState)->index].kind;
			if (k >= 4) {
				return -4;
			}
			switch (k) {
			case 0:
				((struct tutor*) d2_TutorialState)->dlg = d2_LoadForm(0, 0, "tutorial\\left_form");
				break;
			case 1:
				((struct tutor*) d2_TutorialState)->dlg = d2_LoadForm(0, 0, "tutorial\\right_form");
				break;
			case 2:
				((struct tutor*) d2_TutorialState)->dlg = d2_LoadForm(0, 0, "tutorial\\top_form");
				break;
			case 3:
				((struct tutor*) d2_TutorialState)->dlg = d2_LoadForm(0, 0, "tutorial\\bottom_form");
				break;
			}
			d2_CenterForm(((struct tutor*) d2_TutorialState)->dlg, 3);
			((struct tutor*) d2_TutorialState)->state =
				((struct tutor*) d2_TutorialState)->lesson->steps[((struct tutor*) d2_TutorialState)->index].kind;
		}
		d2_SetForm(((struct tutor*) d2_TutorialState)->dlg, 1);
		io_AppendText(
			(char*) (((struct tutor*) d2_TutorialState)->lesson->steps[((struct tutor*) d2_TutorialState)->index].text)
		);
		d2_SetForm(((struct tutor*) d2_TutorialState)->dlg, 2);
		((struct tutor*) d2_TutorialState)->button =
			d2_GetWindowListItem(((struct tutor*) d2_TutorialState)->dlg, 2, io_AppendText("$Z%s", 0x7d));
		if (((struct tutor*) d2_TutorialState)->lesson->steps[((struct tutor*) d2_TutorialState)->index].sound != 0) {
			if (((struct tutor*) d2_TutorialState)->sound != 0) {
				if (sb_CheckVoicePlaying(((struct tutor*) d2_TutorialState)->sound) != 0) {
					sb_StopVoice(((struct tutor*) d2_TutorialState)->sound, 0);
				}
				((struct tutor*) d2_TutorialState)->sound = 0;
			}
			((struct tutor*) d2_TutorialState)->sound = d3snd_PlaySoundEffect(
				-7,
				0,
				((struct tutor*) d2_TutorialState)->lesson->steps[((struct tutor*) d2_TutorialState)->index].sound,
				-1
			);
		}
		if (((struct tutor*) d2_TutorialState)->lesson->done != 0) {
			((struct tutor*) d2_TutorialState)->lesson->done();
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x005783a0 */
/* ADDRESS: GOLDTL 0x00580960 */
/* ADDRESS: GOLDDETL 0x00566700 */
/* ADDRESS: GOLDDE 0x005780e0 */
int d2_CheckTutorialCueClicked(void)
{
	int cue_clicked;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return -4;
	}
	if (*(int*) ((char*) &d2_MouseInputTables.d2_DialogButtonAction) != -1 &&
		d2_CurrentElementId == d2_TutorialState[19]) {
		cue_clicked = 1;
	}
	else {
		cue_clicked = 0;
	}
	return cue_clicked;
}

/* ADDRESS: GOLD 0x005783e0 */
/* ADDRESS: GOLDTL 0x005809a0 */
/* ADDRESS: GOLDDETL 0x00566740 */
/* ADDRESS: GOLDDE 0x00578120 */
int d2_BindTutorialAction(int action)
{
	int* p;

	if (*(int*) ((char*) &d2_TutorialActive) == 0) {
		return -4;
	}
	p = d2_TutorialState;
	*(int*) ((char*) p + 0x1c) = action;
	*(int*) ((char*) d2_TutorialState + 0x20) = -1;
	return 0;
}

/* ADDRESS: GOLD 0x00578410 */
/* ADDRESS: GOLDTL 0x005809d0 */
/* ADDRESS: GOLDDETL 0x00566770 */
/* ADDRESS: GOLDDE 0x00578150 */
void d2_ResetTutorialStep(void)
{
	*(int*) (*(int*) ((int) &d2_TutorialState) + 0x1c) = 0;
	*(int*) (*(int*) ((int) &d2_TutorialState) + 0x20) = -1;
}

/* ADDRESS: GOLD 0x00578430 */
/* ADDRESS: GOLDTL 0x005809f0 */
/* ADDRESS: GOLDDETL 0x00566790 */
/* ADDRESS: GOLDDE 0x00578170 */
int d2_IsTutorialInactive(void)
{
	return *(int*) &d2_TutorialActive == 0;
}

/* ADDRESS: GOLDTL 0x00580a00 */
int d2_StartTutorialWithPages(int count, int flags)
{
	if (count != 5) {
		return -2;
	}
	*(int*) d2_CompletedTutorialFlags = *(int*) flags;
	*(char*) ((char*) d2_CompletedTutorialFlags + 0x4) = *(char*) (flags + 4);
	return d2_StartTutorial();
}

/* ADDRESS: GOLD 0x00578440 */
/* ADDRESS: GOLDTL 0x00580a30 */
/* ADDRESS: GOLDDETL 0x005667a0 */
/* ADDRESS: GOLDDE 0x00578180 */
int d2_StartTutorial(void)
{
	char* last_tutorial_node;
	int n;
	int i;

	if (d2_TutorialActive != 0) {
		return -3;
	}
	n = 0;
	for (i = 0; i < 5; i++) {
		if (d2_CompletedTutorialFlags[i] == 1) {
			n++;
		}
	}
	if (n == 0) {
		return -2;
	}
	d2_TutorialNodeList = d2_InitTutorialMainIntro();
	if (d2_TutorialNodeList == 0) {
		goto fail;
	}
	last_tutorial_node = d2_TutorialNodeList;
	while (*(char**) (last_tutorial_node + 0x70) != 0) {
		last_tutorial_node = *(char**) (last_tutorial_node + 0x70);
	}
	for (i = 0; i < 5; i++) {
		if (d2_CompletedTutorialFlags[i] == 1) {
			*(char**) (last_tutorial_node + 0x70) = ((pagefn*) d2_TutorialChapterInitFns)[i]();
			if (*(char**) (last_tutorial_node + 0x70) == 0) {
				goto fail;
			}
			while (*(char**) (last_tutorial_node + 0x70) != 0) {
				last_tutorial_node = *(char**) (last_tutorial_node + 0x70);
			}
		}
	}
	*(char**) (last_tutorial_node + 0x70) = d2_InitTutorialMainOutro();
	if (*(char**) (last_tutorial_node + 0x70) == 0) {
	fail:
		d2_ShutdownTutorial();
		return -1;
	}
	d2_TutorialState[0] = 1;
	d2_TutorialState[1] = 1;
	d2_TutorialState[2] = gm_GameTicks;
	d2_TutorialState[3] = gm_GameTicks;
	d2_TutorialState[4] = 0;
	d2_TutorialState[5] = 0;
	d2_TutorialState[6] = (int) d2_TutorialNodeList;
	d2_TutorialState[5] = 0;
	d2_TutorialState[7] = 0;
	d2_TutorialState[8] = -1;
	d2_TutorialState[9] = d2_LoadForm(0, 0, "tutorial\\inline_form");
	d2_SetFormVisibility(d2_TutorialState[9], 0);
	d2_CenterForm(d2_TutorialState[9], 3);
	d2_TutorialState[10] = 0;
	d2_TutorialState[11] = 0;
	d2_TutorialState[12] = 0;
	d2_TutorialState[13] = d2_LoadForm(0, 0, "tutorial\\aux_form");
	d2_SetFormVisibility(d2_TutorialState[13], 0);
	d2_CenterForm(d2_TutorialState[13], 3);
	d2_TutorialState[15] = 0;
	d2_TutorialState[16] = 0;
	d2_TutorialState[22] = 0;
	d2_TutorialState[21] = 0;
	d2_TutorialState[23] = 0;
	d2_TutorialState[24] = -1;
	d2_TutorialState[26] = -1;
	d2_TutorialState[27] = -1;
	d2_TutorialActive = 1;
	d2_TutorialPaused = 1;
	return 0;
}
