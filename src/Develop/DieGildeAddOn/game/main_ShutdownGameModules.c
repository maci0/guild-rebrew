#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"

void d3snd_Shutdown(void);
void d3snd_FreeSoundSources(void);
void d3sndw_Shutdown(void);
void txt_ReleaseTextBanks(void);
void ahm_FreeAlchemyPrototypes(void);
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define cm_InitCommandQueuePool cm_InitCommandQueue
#endif
void cm_InitCommandQueuePool(void);

/* The inventory entry also holds two more functions:
 * 0x538220 (47 bytes) and the window procedure at 0x538250. */
/* ADDRESS: GOLDTL 0x005381a0 */
/* ADDRESS: GOLDDETL 0x0051fa70 */
/* ADDRESS: GOLDDE 0x005316d0 */
void main_ShutdownGameModules(void)
{
	io_SaveIniSettings();
	gm_FreeHeadIconTable();
	main_ReleasePreloadedSampleBanks();
	evt_ShutdownScripts();
	main_CloseFrameRateTimer();
	if (d3snd_SoundEnabled != 0) {
		d3snd_Shutdown();
		d3snd_FreeSoundSources();
	}
	if (msx_MusicEnabled != 0) {
		msx_ShutdownDrivers();
	}
	if (d3snd_SoundEnabled != 0) {
		msx_ShutdownAIL();
		d3sndw_Shutdown();
	}
	io_SaveMessageFilterMask();
	txt_ReleaseTextBanks();
	gm_CleanupAllEntities();
	ls_FreeProdSettings();
	ahm_FreeAlchemyPrototypes();
	gm_FreeHistoricalTable();
	d3_DestroySceneSlotObjects();
	ch_ShutdownCharacters();
	cm_InitCommandQueuePool();
}
