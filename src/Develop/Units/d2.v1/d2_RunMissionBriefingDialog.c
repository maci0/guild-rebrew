#include <stdio.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
extern volatile int gm_GameTicks;

extern void __cdecl d3snd_StopTrackedVoices(void);
extern void *__cdecl d2_LoadForm(int a, int b, const char *name);
extern void __cdecl d2_CenterDialogWindows(void *obj);
extern void __cdecl d2_SetForm(void *obj, int a);
int __cdecl io_AppendText(char*, ...);
extern int __cdecl d2_GetWindowListItem(void *obj, int a, int b);
extern int __cdecl sbs_IsReady(void);
extern void *__cdecl d3snd_PlaySoundEffect(int a, int b, const char *name, int c);
extern int __cdecl sb_CheckVoicePlaying(void *node);
extern void __cdecl sb_StopVoice(void *node, int a);
extern void __cdecl main_RunFrameLoop(int a, int b);
extern void __cdecl d2_DestroyForm(void *obj);

#if defined(REBREW_GOLD)
#define ADDR_681130 0x6024c8
#define ADDR_6811B0 0x602548
#define ADDR_681180 0x602518
#define MISSION_VOICE 0x602534
#else
#define MISSION_VOICE 0x68119c
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4a38c0: addresses read from its body (D18) */
#define ADDR_681130 0x62b780
#define ADDR_6811B0 0x62b800
#define ADDR_681180 0x62b800
#else
#define ADDR_681130 0x681130
#define ADDR_6811B0 0x6811b0
#define ADDR_681180 0x681180
#endif
#endif
/* ADDRESS: GOLDTL 0x004b5630 */
/* ADDRESS: GOLDDE 0x004a38c0 */
void __cdecl d2_RunMissionBriefingDialog(int mission, unsigned loopFlags)
{
	char buf[256];
	void *obj;
	int tab;
	void *node;
	unsigned i;
	unsigned tickStart;

	d3snd_StopTrackedVoices();
	obj = d2_LoadForm(0, 0, (const char *) ADDR_681130);
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 1);
	io_AppendText((char*) (0x1b9b));
	d2_SetForm(obj, 2);
	io_AppendText((char*) (ADDR_6811B0));
	tab = d2_GetWindowListItem(obj, 2, io_AppendText((char*) (0x7d)));
	if (sbs_IsReady()) {
		node = d3snd_PlaySoundEffect(-8, 0, (const char *) MISSION_VOICE, 0);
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
	} else {
		tickStart = (unsigned) gm_GameTicks;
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
		node = d3snd_PlaySoundEffect(-8, 0, (const char *) MISSION_VOICE, 1);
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
	} else {
		tickStart = (unsigned) gm_GameTicks;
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
		node = d3snd_PlaySoundEffect(-8, 0, (const char *) MISSION_VOICE, 2);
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
	} else {
		tickStart = (unsigned) gm_GameTicks;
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
	io_AppendText((char*) (ADDR_6811B0));
	io_AppendText((char*) (0x1b9e));
	io_AppendText((char*) (*(int *) (mission + 8) + 2));
	if (sbs_IsReady()) {
		sprintf(buf, (const char *) ADDR_681180, *(unsigned *) (mission + 0x10));
		node = d3snd_PlaySoundEffect(-7, 0, buf, -1);
		if (sb_CheckVoicePlaying(node)) {
			while (main_RunFrameLoop(0, loopFlags | 0x80), d2_DialogButtonAction == -1 || d2_CurrentElementId != tab) {
				if (!sb_CheckVoicePlaying(node)) {
					d2_DestroyForm(obj);
					return;
				}
			}
			if (sb_CheckVoicePlaying(node)) {
				sb_StopVoice(node, 1);
			}
		}
	} else {
		tickStart = (unsigned) gm_GameTicks;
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
