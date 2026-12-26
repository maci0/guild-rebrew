typedef char* (*pagefn)(void);

#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

extern char str_empty[];
extern int d2_TutorialStateData[32];
int* const d2_TutorialState = d2_TutorialStateData;
extern char* d2_TutorialNodeList;

int* d2_CreateTutorialChapter1(void);
int* d2_CreateTutorialChapter2(void);
void* d2_CreateTutorialChapter3(void);
int* d2_CreateTutorialChapter4(void);
int* d2_CreateTutorialChapter5(void);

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

void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_SetFormVisibility(int, int);
void d2_DestroyForm(int);
void d2_ShowStatusBanner(char*);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);
int d3snd_PlaySoundEffect(int, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_GetWindowListItem(int, int, int);
char* d2_InitTutorialMainIntro(void);
char* d2_InitTutorialMainOutro(void);
int d2_StartTutorial(void);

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

/* --- d2_ShowTutorialStepMessage.c --- */

/* ADDRESS: GOLD 0x00577e50 */
/* ADDRESS: GOLDTL 0x00580420 */
/* ADDRESS: GOLDDETL 0x005661c0 */
/* ADDRESS: GOLDDE 0x00577b90 */
void d2_ShowTutorialStepMessage(void)
{
	if (d2_TutorialState[6] != 0 && *(int*) (d2_TutorialState[6] + 0x1c) != 0) {
		d2_ShowStatusBanner(str_empty);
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

/* --- d2_HideTutorialPrompt.c --- */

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

/* --- d2_OpenTutorialProgress.c --- */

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
		(*(short*) (((int) d2_Windows + 0x8) + d2_CurrentWindowId * 964)) / 2 - 200,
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
		(((int*) d2_WindowMetricsView)[d2_CurrentWindowId * 243]) / 2 - 200,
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

/* --- d2_UpdateTutorialProgress.c --- */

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

/* --- d2_ShowTutorialStep.c --- */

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

/* --- d2_CheckTutorialCueClicked.c --- */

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
	if (*(int*) ((char*) &d2_DialogButtonAction) != -1 && d2_CurrentElementId == d2_TutorialState[19]) {
		cue_clicked = 1;
	}
	else {
		cue_clicked = 0;
	}
	return cue_clicked;
}

/* --- d2_BindTutorialAction.c --- */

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

/* --- d2_StartTutorial.c --- */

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
