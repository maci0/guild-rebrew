#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

void io_SaveIniSettings(void);
void gm_FreeBuffer773d44(void);
void d3_FreeTable7e1d60(void);
void evt_ShutdownScripts(void);
void main_CloseFrameRateTimer(void);
void d3snd_Shutdown(void);
void d3_FreeBuffer6b5d08(void);
void msx_ShutdownDrivers(void);
void d3sndw_Shutdown(void);
void io_SaveMessageFilterMask(void);
void txt_ReleaseTextBanks(void);
void gm_CleanupAllEntities(void);
void ls_FreeList774a78(void);
void ahm_FreeAlchemyPrototypes(void);
int gm_FreeHistoricalTable(void);
void d3_DestroySceneSlotObjects(void);
void ch_ShutdownCharacters(void);
void cm_InitCommandQueuePool(void);


/* The inventory entry also holds two more functions:
 * 0x538220 (47 bytes) and the window procedure at 0x538250. */
/* ADDRESS: GOLDTL 0x005381a0 */
/* ADDRESS: GOLDDE 0x0051fa70 */
void main_ShutdownGameModules(void)
{
	io_SaveIniSettings();
	gm_FreeBuffer773d44();
	d3_FreeTable7e1d60();
	evt_ShutdownScripts();
	main_CloseFrameRateTimer();
	if (d3snd_SoundEnabled != 0) {
		d3snd_Shutdown();
		d3_FreeBuffer6b5d08();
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
	ls_FreeList774a78();
	ahm_FreeAlchemyPrototypes();
	gm_FreeHistoricalTable();
	d3_DestroySceneSlotObjects();
	ch_ShutdownCharacters();
	cm_InitCommandQueuePool();
}
