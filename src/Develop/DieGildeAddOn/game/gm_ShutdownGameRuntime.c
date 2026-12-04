#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/net/net.h"
extern char ch_CharacterSlots[];
/* Global shutdown of the game runtime. */

extern int str_empty;
extern int g_538060;
extern int cut_SkipMode;
extern int gm_BookSceneModelId;
extern int d3snd_SoundEnabled;
extern int d3snd_RainSampleBank;
extern int d3snd_ThunderSampleBank;
extern int d3snd_BookSampleBank;
extern int d3snd_DoorRoomSampleBank;
extern int d3snd_CartSampleBank;
extern int d3snd_FootstepSampleBank;
extern int d3_SnowEffect;
extern int d3_RainEffect;
extern int d3_ActiveSky;
extern char d3_FloorFogClampEnabled;
extern int SonnenstrahlenObjekt;
extern int gm_GameSessionRunning;
extern int d2_SelectedBuilding;
extern int sv_SelectedBuilding;
extern int d2_VisitedBuilding;
extern int d2_InteriorBuilding;

void __cdecl d3_ClearSceneObjectCache(void);
void __cdecl d2_SetMouseTooltip(void* p);
void __cdecl d2_ShowStatusBanner(void* p);
void __cdecl tb_CloseFunction(void* p);
void __cdecl evt_CloseAllScripts(void);
void __cdecl gv_SpawnIfPending(int p);
void __cdecl d3snd_StopTrackedVoices(void);
void __cdecl d3snd_StopAllObjectSounds(void);
void __cdecl sb_ReleaseSampleBank(int p);
void __cdecl hst_ResetHistoryState(void);
void __cdecl gm_ClearMissionJobs(void);
void __cdecl he_FreeAllActions(void);
void __cdecl he_ShutdownEventSystem(void);
void __cdecl d2_DestroyAllHudPanels(void);
void __cdecl gm_KillAllSpieler(void);
void __cdecl gm_ResetAllEntities(void);
void __cdecl gm_CleanupObjectEntities(void);
void __cdecl ch_DestroyCharacter(int p);
void __cdecl d3_DestroySnowEffect(int p);
void __cdecl d3_DestroyRain(int p);
void __cdecl d3_RemoveSkyLayer(int a, int b);
void __cdecl d3_FreeSkyDome(int a);
void __cdecl d3_DestroySunRayObject(int p);
void __cdecl d3_ClearAllSceneContexts(void);
void __cdecl gm_FreeAmbientAnimalSlots(void);
void __cdecl d2_SetOverlayAnimation(int a, int b);

/* ADDRESS: GOLDTL 0x0053fa80 */
/* ADDRESS: GOLDDE 0x00526590 */
void __cdecl gm_ShutdownGameRuntime(void)
{
    register int _dummy_reg_88 = 0;
    register int _dummy_reg_63 = 0;
    register int _dummy_reg_14 = 0;
	int* entry;

	d3_ClearSceneObjectCache();
	d2_SetMouseTooltip(&str_empty);
	d2_ShowStatusBanner(&str_empty);
	d2_SuppressOverlay = 1;
	tb_CloseFunction(&g_538060);
	cut_SkipMode = 0;
	evt_CloseAllScripts();
	if (gm_BookSceneModelId != 0) {
		gv_SpawnIfPending(gm_BookSceneModelId);
	}
	if (d3snd_SoundEnabled != 0) {
		d3snd_StopTrackedVoices();
		d3snd_StopAllObjectSounds();
		if (d3snd_RainSampleBank != 0) {
			sb_ReleaseSampleBank(d3snd_RainSampleBank);
			d3snd_RainSampleBank = 0;
			sb_ReleaseSampleBank(d3snd_ThunderSampleBank);
			d3snd_ThunderSampleBank = 0;
			sb_ReleaseSampleBank(d3snd_BookSampleBank);
			d3snd_BookSampleBank = 0;
			sb_ReleaseSampleBank(d3snd_DoorRoomSampleBank);
			d3snd_DoorRoomSampleBank = 0;
			sb_ReleaseSampleBank(d3snd_CartSampleBank);
			d3snd_CartSampleBank = 0;
			sb_ReleaseSampleBank(d3snd_FootstepSampleBank);
			d3snd_FootstepSampleBank = 0;
		}
	}
	hst_ResetHistoryState();
	gm_ClearMissionJobs();
	he_FreeAllActions();
	d2_ClearActionPopupSlots();
	he_ShutdownEventSystem();
	d2_DestroyAllHudPanels();
	gm_KillAllSpieler();
	gm_ResetAllEntities();
	gm_CleanupObjectEntities();
	for (entry = (int*) &ch_CharacterSlots; (int) entry < ((int) &ch_CharacterSlots + 0xc00); entry++) {
		if (*entry != 0) {
			ch_DestroyCharacter(*entry);
		}
	}
	if (d3_SnowEffect != 0) {
		((int (*)(char)) d3_DestroySnowEffect)(d3_SnowEffect);
		d3_SnowEffect = 0;
	}
	if (d3_RainEffect != 0) {
		d3_DestroyRain(d3_RainEffect);
		d3_RainEffect = 0;
	}
	if (d3_ActiveSky != 0) {
		int ctx = d3_ActiveSky;
		for (entry = (int*) ((int) &d3_SnowEffect + 0x4); (int) entry < ((int) &d3_SnowEffect + 0x1c); entry++) {
			if (*entry != 0) {
				d3_RemoveSkyLayer(ctx, *entry);
				ctx = d3_ActiveSky;
				*entry = 0;
			}
		}
		d3_FreeSkyDome(ctx);
		d3_ActiveSky = 0;
	}
	d3_FloorFogClampEnabled = 0;
	if (SonnenstrahlenObjekt != 0) {
		d3_DestroySunRayObject(SonnenstrahlenObjekt);
		SonnenstrahlenObjekt = 0;
	}
	d3_ActiveCameraAnimation = 0;
	d3_ClearAllSceneContexts();
	d2_ClearPreviewTexture();
	gm_FreeAmbientAnimalSlots();
	cm_InitCommandQueue();
	nt_CloseBroadcastSocket();
	nt_CloseClientConnection();
	gm_GameSessionRunning = 0;
	d2_SetOverlayAnimation(0, 0);
	d2_SelectedBuilding = 0;
	sv_SelectedBuilding = 0;
	d2_VisitedBuilding = 0;
	d2_InteriorBuilding = 0;
}
