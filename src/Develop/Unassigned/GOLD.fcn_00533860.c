int __cdecl fcn_0046bf00(int, int, int, int, int);
void __cdecl fcn_0046c250(int, int);

/* ADDRESS: GOLD 0x00533860 */
int __cdecl d2_AddStatusTextButton(int a, int b, int c)
{
	int r;
	int off;

	r = fcn_0046bf00(0x20, a * 43 + 10, 0xbf, b, c);
	off = r * 187 * 4;
	*(int *)((char *)*(int *)0xf8f080 + off + 0x5c) = 1;
	fcn_0046c250(r, 0x12c);
	return r;
}

#if defined(REBREW_GOLD)
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d2.v1/client_sprites.h"
#include "Develop/Units/Msx/msx.h"

typedef struct Sprite Sprite;
Sprite* __cdecl d2_CreateOverlaySprite(int, int, int, int, int, int, int);
void __cdecl main_DrainWindowMessages(void);
void __cdecl io_PopQueuedInputState(void);
void __cdecl evt_ResetCurrentContextId(void);
int __cdecl main_RunFrameLoop(int, unsigned int);
char __cdecl d3_SelectSceneContext(int, char);
void __cdecl d3_ClearScene(void);
void __cdecl ReportClientMessage(const char*);
int __cdecl d2_ResetDisplaySurface(void);
void __cdecl d2_DrawSpritesWithSurfaceRestore(int);
int __cdecl d2_LoadForm(short, short, char*);
int __cdecl d2_SetForm(int, int);
void __cdecl msx_SetAudioFadeDuration(int);
void __cdecl d2_UpdateRadioGroup(int);
void __cdecl d2_ApplyElementEnabled(int, int);
void __cdecl gm_ResetHistoricalCursors(void);
int __cdecl d2_StartSinglePlayerChooseCity(void);
void __cdecl d2_InitDefaultMenueProfile(void);
int __cdecl d2_OpenFileSelector(int, int, int, int, int, char*);
void __cdecl main_LoadCitySelectionScene(char*, int);
int __cdecl d2_ShowLoadGameMenu(void);
int __cdecl d2_ShowChooseNetworkDialog(void);
void __cdecl d2_ShowGraphicsOptions(void);
void __cdecl d2_ShowSoundOptions(void);
void __cdecl d2_ShowAmountDialog(void);
void __cdecl d2_ShowCreditsScreen(void);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_FreeWindowSlot(int);

/* ADDRESS: GOLD 0x005338c0 */
void __cdecl main_Menue(void)
{
	char v7[260];
	char v8[260];
	char profileValueB[96];
	char v10[260];
	char v11[260];
	char profileValueA[96];
	DWORD (WINAPI *read_profile)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
	char *v4;
	int v5;
	int b[12];
	int v28;
	int v15;
	unsigned char v29;

	b[9] = -1;
	b[1] = -1;
	b[2] = -1;
	b[5] = -1;
	b[0] = -1;
	main_DrainWindowMessages();
	io_PopQueuedInputState();
	*(unsigned char*) &(*(unsigned char*)0x1468410) = 0;
	evt_ResetCurrentContextId();
	v4 = (char*)d2_CreateOverlaySprite(0, 0, (*(short*)0xfb9072), (*(short*)0xfb9070), 0x5fea18, 0, 1);
	while ((*(unsigned char *)v4 & 4) == 0) {
		main_RunFrameLoop(0, 0x24087);
	}
	(*(int*)0x6ed9d4) = 1;
	d3_SelectSceneContext(0, 0);
	d3_ClearScene();
	if (((int (__cdecl*)(void))0x5190d0)() == 0) {
		d3_LoadSceneStream((char*)0x624af4, 0, 0);
	} else {
		d3_LoadSceneStream((char*)0x624ad4, 0, 0);
	}
	main_DrainWindowMessages();
	d3_SelectSceneContext(1, 0);
	d3_ClearScene();
	if (!d3_LoadSceneStream((char *)0x624cc0, 0, 0)) {
		ReportClientMessage((char *)0x624c98);
	}
	((void (__cdecl*)(float, float, int, int, int, int, int, int, int))0x43b950)(
		(float)(*(short*)0xfb9072), (float)(*(short*)0xfb9070), 0, 0,
		(*(int*)0xfe73b4), (*(int*)0xfc2564), (*(int*)0xfc5348),
		(*(short*)0xfb9072), (*(short*)0xfb9070));
	(*(int*)0x6f22a4) = (*(int*)0x6f229c) + 1;
	*(int*) &(*(unsigned char*)0x6f23f8) = 0;
	v28 = 0x8c;
	memset((void*)0x75e5a0, 0, v28);
	(*(int*)0xfb9060) = (*(short*)0xfb9072);
	(*(int*)0x6ed9d4) = 0;
	(*(int*)0xfb9068) = 0;
	(*(int*)0xfb9064) = 0;
	(*(int*)0xfb906c) = (*(short*)0xfb9070);
	d2_ResetDisplaySurface();
	d2_DrawSpritesWithSurfaceRestore(0x797);
	v29 = 0;
	v15 = d2_LoadForm(0, 0, (char *)0x624c88);
	((void (__cdecl*)(int, int))0x475840)(v15, 3);
	d2_SetForm(v15, 0);
	v5 = (*(int*)0x6ed938);
	b[4] = d2_AddStatusTextButton(0, *(int *)0x144134c, v5);
	b[7] = d2_AddStatusTextButton(1, *(int *)0x1441330, v5);
	b[10] = d2_AddStatusTextButton(2, *(int *)0x1449e24, v5);
	b[3] = d2_AddStatusTextButton(3, *(int *)0x1441350, v5);
	b[8] = d2_AddStatusTextButton(4, (*(int*)0x1441338), v5);
	b[11] = d2_AddStatusTextButton(7, *(int *)0x1441354, v5);
	b[6] = d2_AddStatusTextButton(8, *(int *)0x1441358, v5);
	if (*(int *)0x6f245c == 0) {
		b[9] = d2_AddStatusTextButton(5, (*(int*)0x144133c), v5);
		b[1] = d2_AddStatusTextButton(6, (*(int*)0x1441340), v5);
		v28 = ((int (__cdecl*)(int, ...))0x46c480)(9, b[4], b[7], b[10], b[3], b[8], b[9], b[1], b[11], b[6]);
	} else {
		b[2] = d2_AddStatusTextButton(4, (int)(char *)0x624c70, v5);
		b[5] = d2_AddStatusTextButton(5, (int)(char *)0x624c58, v5);
		b[0] = d2_AddStatusTextButton(6, (int)(char *)0x624c48, v5);
		v28 = ((int (__cdecl*)(int, ...))0x46c480)(9, b[4], b[7], b[10], b[3], b[8], b[2], b[5], b[11], b[6]);
	}
	if ((*(int*)0x6f2578) != 0) {
		switch (rand() % 3) {
		case 0:
			*(int *)0x6f2418 = (int)msx_StartTrack((char *)0x624c04, 1);
			break;
		case 1:
			*(int *)0x6f2418 = (int)msx_StartTrack((char *)0x624c18, 1);
			break;
		case 2:
			*(int *)0x6f2418 = (int)msx_StartTrack((char *)0x624c2c, 1);
			break;
		}
	}
	d2_FreeOverlaySprite(v4);
	d2_CreateOverlaySprite(0, 0, (*(short*)0xfb9072), (*(short*)0xfb9070), 0x5fea18, 0x5a, 10);
	*(unsigned char*) &(*(unsigned char*)0x1468410) = 0;
	msx_SetAudioFadeDuration(2000);
	read_profile = GetPrivateProfileStringA;
	do {
		d2_UpdateRadioGroup(v28);
		if (v29) {
			d2_DrawSpritesWithSurfaceRestore(0x797);
			v29 = 0;
		}
		if ((*(int*)0x1467398) != 0 && (*(int*)0x5fe710) != -1) {
			if ((*(int*)0x5fe710) == b[4]) {
				d2_ApplyElementEnabled(v5, 0);
				((void (__cdecl*)(void))0x541cb0)();
				gm_ResetHistoricalCursors();
				if (d2_StartSinglePlayerChooseCity()) {
					*(int*) &(*(unsigned char*)0x6f23f8) |= 1;
					(*(int*)0x6f22a0) = 1;
				} else {
					goto label_53a8e3;
				}
			} else if ((*(int*)0x5fe710) == b[10]) {
				d2_ApplyElementEnabled(v5, 0);
				if (((int (__cdecl*)(void))0x57bfa0)()) {
					d2_InitDefaultMenueProfile();
					*(unsigned char*) &(*(unsigned char*)0x6248a4) = 1;
					strcpy(((char*)0x75dec0), (char*)0x624bf8);
					*(int*) &(*(unsigned char*)0x6f23f8) = 0x89;
					(*(int*)0x6f22a0) = 1;
				} else {
label_53a8e3:
					d2_ApplyElementEnabled(v5, 1);
				}
			} else if ((*(int*)0x5fe710) == b[2]) {
				d2_ApplyElementEnabled(v5, 0);
				if (d2_OpenFileSelector(0x24087, 1, 0x624be0, 0x6248c0, 0x624bf0, v7)) {
					sprintf(v8, (char *)0x5f320c, (char *)0x624590, v7);
					read_profile((char *)0x62353c, (char *)0x62354c, (char *)0x623558, profileValueA, 0x60, v8);
					main_LoadCitySelectionScene(profileValueA, 0);
				}
				goto label_53a8e3;
			} else if ((*(int*)0x5fe710) == b[5]) {
				d2_ApplyElementEnabled(v5, 0);
				if (d2_OpenFileSelector(0x24087, 1, 0x624be0, 0x6248c0, 0x624bf0, v10)) {
					sprintf(v11, (char *)0x5f320c, (char *)0x624590, v10);
					read_profile((char *)0x62353c, (char *)0x62354c, (char *)0x623558, profileValueB, 0x60, v11);
					main_LoadCitySelectionScene(profileValueB, 1);
				}
				d2_ApplyElementEnabled(v5, 1);
			} else if ((*(int*)0x5fe710) == b[7]) {
				d2_ApplyElementEnabled(v5, 0);
				if (d2_ShowLoadGameMenu()) {
					(*(int*)0x6f22a0) = 1;
				}
				d2_ApplyElementEnabled(v5, 1);
			} else if ((*(int*)0x5fe710) == b[3]) {
				d2_ApplyElementEnabled(v5, 0);
				if (d2_ShowChooseNetworkDialog()) {
					(*(int*)0x6f22a0) = 1;
				} else {
					d2_ApplyElementEnabled(v5, 1);
					*(int*) &(*(unsigned char*)0x6f23f8) = 0;
				}
			} else if ((*(int*)0x5fe710) == b[9]) {
				d2_ApplyElementEnabled(v5, 0);
				d2_ShowGraphicsOptions();
				d2_ApplyElementEnabled(v5, 1);
				v29 = 1;
				if (*(int *)0x6f25a4 != 0) {
					(*(int*)0x6f22a0) = 1;
				}
			} else if ((*(int*)0x5fe710) == b[1]) {
				d2_ApplyElementEnabled(v5, 0);
				d2_ShowSoundOptions();
				d2_ApplyElementEnabled(v5, 1);
			} else if ((*(int*)0x5fe710) == b[8]) {
				d2_ApplyElementEnabled(v5, 0);
				((void (__cdecl*)(void))0x5d6aa0)();
				d2_ApplyElementEnabled(v5, 1);
			} else if ((*(int*)0x5fe710) == b[6]) {
				(*(int*)0x6f259c) = 1;
				(*(int*)0x6f25b4) = 1;
				(*(int*)0x6f22a0) = 1;
			} else if ((*(int*)0x5fe710) == b[0]) {
				d2_ShowAmountDialog();
			} else if ((*(int*)0x5fe710) == b[11]) {
				d2_ApplyElementEnabled(v5, 0);
				if ((*(int*)0x6f2578) != 0) {
					msx_SetAudioFadeDuration(1000);
					msx_StartTrack((char *)0x624bcc, 1);
				}
				d2_ShowCreditsScreen();
				d2_ApplyElementEnabled(v5, 1);
				if ((*(int*)0x6f2578) != 0) {
					msx_SetAudioFadeDuration(1000);
					msx_StartTrackInternal(*(Chan_14cc460**)0x6f2418, 1);
				}
			}
		}
		if (*(unsigned char*) &(*(unsigned char*)0x1468410) == 1) {
			(*(int*)0x6f25b4) = 1;
			(*(int*)0x6f22a0) = 1;
		}
	} while (main_RunFrameLoop((int)(void *)0x5338c0, 0x24087) != 0);
	d2_ClearRadioGroup(v28);
	d2_FreeWindowSlot(v15);
	d2_ResetDisplaySurface();
	d3_SelectSceneContext(0, 0);
	d3_ClearScene();
	d3_SelectSceneContext(1, 0);
	d3_ClearScene();
	msx_SetAudioFadeDuration(1000);
	v15 = *(int *)0x6f2418;
	if (v15 != 0) {
		msx_StopTrack((Chan_14cc460*)v15, 1);
		(*(int*)0x6ed9d4) = 1;
		while (*(char *)(*(int *)0x6f2418 + 0x104)) {
			main_RunFrameLoop(0, (*(int*)0x760638));
		}
		Sleep(1000);
	}
	msx_SetAudioFadeDuration(5000);
}

#endif
