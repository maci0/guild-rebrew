/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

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
} Msg;

/* SIZE 0x14 */
struct page {
	char pad0[8];
	int mode;
	int text;
	int voice;
};

/* SIZE 0x20 */
struct fsm {
	int state;
	int next;
	char pad8[0xc];
	int sound;
	struct page* page;
	char* dlg;
};

extern pos14_7f4c00 gm_GameTime;
extern int* const d2_TutorialState;
extern unsigned char** tp_d2_ActiveHudSlot;
extern char io_LastKeyScancode;
extern char str_empty[];

void cm_EnqueueStagedPacket(Msg*);
void d2_CreateActionPopupSlot(int, int, int, char*, int);
void d2_CenterForm(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int sb_CheckVoicePlaying(int);
void sb_StopVoice(int, int);
int d3snd_PlaySoundEffect(int, int, int, int);
void d2_ShowStatusBanner(char*);
void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDETL 0x00565cc0 */
/* ADDRESS: GOLDDE 0x00577690 */
void d2_SendTutorialTownMsgA0(int a)
{
	Msg msg;
	int i;
	unsigned int n;
	char t;

	if (a == 0 && amt_ProcessOfficeElections() != 0) {
		memset(&msg, 0, sizeof(msg));
		n = 0;
		for (i = 0; i < 768; i++) {
			t = gm_EntitySlotTable[i * 540 + 2];
			if (t == 6) {
				msg.owner = *(int*) (gm_EntitySlotTable + i * 540 + 4);
				msg.ids[n] = *(int*) (gm_EntitySlotTable + i * 540 + 4);
				n++;
			}
			else if (t == 7) {
				msg.ids[n] = *(int*) (gm_EntitySlotTable + i * 540 + 4);
				n++;
			}
		}
		msg.count = n;
		msg.kind = 1;
		msg.flags = 0xa0;
		msg.target = -1;
		msg.timestamp.a = (*(int*) &gm_GameTime);
		msg.timestamp.b = (*(int*) &gm_GameTimeHour);
		msg.timestamp.c = gm_GameTimeSliceDword;
		msg.timestamp.d = gm_GameTimeTailWord;
		cm_EnqueueStagedPacket(&msg);
	}
}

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

	if (((struct fsm*) d2_TutorialState)->page == 0) {
		return -4;
	}
	r = d2_ClearTutorialText();
	if (r == -4) {
		return r;
	}
	if ((((struct fsm*) d2_TutorialState)->page->mode == 1 || ((struct fsm*) d2_TutorialState)->page->mode == 2) &&
		(((struct fsm*) d2_TutorialState)->next == 0xa || ((struct fsm*) d2_TutorialState)->next == 0xb)) {
		d2_SetForm(*(int*) (*(char**) (((struct fsm*) d2_TutorialState)->dlg + 0x74) + 8), 1);
		io_AppendText((char*) (0x3fd3));
		d2_SetForm(*(int*) (*(char**) (((struct fsm*) d2_TutorialState)->dlg + 0x74) + 8), 2);
		io_AppendText((char*) (0x3fd4));
		return 0;
	}
	d2_SetForm(*(int*) (*(char**) (((struct fsm*) d2_TutorialState)->dlg + 0x74) + 8), 1);
	io_AppendText((char*) (((struct fsm*) d2_TutorialState)->page->text));
	d2_SetForm(*(int*) (*(char**) (((struct fsm*) d2_TutorialState)->dlg + 0x74) + 8), 2);
	io_AppendText((char*) (((struct fsm*) d2_TutorialState)->page->text + 1));
	if (((struct fsm*) d2_TutorialState)->page->voice != 0) {
		if (((struct fsm*) d2_TutorialState)->sound != 0) {
			if (sb_CheckVoicePlaying(((struct fsm*) d2_TutorialState)->sound) != 0) {
				sb_StopVoice(((struct fsm*) d2_TutorialState)->sound, 0);
			}
			((struct fsm*) d2_TutorialState)->sound = 0;
		}
		((struct fsm*) d2_TutorialState)->sound =
			d3snd_PlaySoundEffect(-7, 0, ((struct fsm*) d2_TutorialState)->page->voice, -1);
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
	p = *tp_d2_ActiveHudSlot;
	if (p != 0 && *p == 0x87) {
		if (d2_DialogButtonAction != -1) {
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
		else if (io_LastKeyScancode == 0x1c) {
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
		d2_ShowStatusBanner(str_empty);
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
