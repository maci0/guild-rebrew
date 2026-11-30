

/* Client counterpart of srv_RecvGame: waits until the downloaded savegame
 * (g_fb5740, g_aed328 bytes) is complete, then loads it from memory. */

#include "Develop/client_types.h"

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"





extern char* cm_LoadBuf;
extern unsigned int g_aed328;
extern unsigned int cm_LoadBufOffset;
extern int ls_SaveVersion;
extern int gm_NextEntityId;
extern int cut_NextCutsceneId;
extern int g_7749d0;
extern pos14_7f4c00 gm_GameTime;
extern pos14_7f4c00 gm_SyncGameTime;
extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
extern int g_773d68;
extern int g_773d6c;
extern int gm_EntityCount;
extern int g_773d7c;
extern int cm_LastCrimeId;
extern int g_100dc00;


void __cdecl main_PumpWindowMessages(void);
void __cdecl cm_StepCommandQueue(void);
#include "Develop/Units/vfs/vfs.h"
void __cdecl m_FreeTracked(char*);

#include "Develop/DieGildeAddOn/loadsave/loadsave.h"


int __cdecl ls_LoadClientBuildingEntityState(void* stream);


int __cdecl ls_LoadTownData(void* stream);
int __cdecl amt_fio_LoadAemter(void* stream, int version);
#include "Develop/Units/d3/client_scene_loader.h"
int __cdecl gm_RebuildLoadedReferences(void);

/* ADDRESS: GOLDDE 0x0050ee10 */
int __cdecl ls_WaitAndLoadNetSave(void)
{
	int hdr[0x3f];

	void* f;
	int i;

	while (cm_LoadBuf == 0 || cm_LoadBufOffset < g_aed328) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	f = vfs_OpenStream((unsigned char*) cm_LoadBuf, g_aed328, "rb");
	if (f == 0) {
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	gm_CityEntity = 0;
	ls_LoadSavegameHeader(f, (char*) hdr);
	if (!(hdr[1] & 2) || hdr[0] > 0x1005a) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_NextEntityId, 4, 1, f) == 0
	    || ls_ReadVfsDataChecked(&g_7749d0, 4, 1, f) == 0
	    || ls_ReadVfsDataChecked(&gm_GameTime, 0xe, 1, f) == 0
	    || ls_ReadVfsDataChecked(&gm_ActiveTownIndex, 1, 1, f) == 0
	    || ls_ReadVfsDataChecked(&gm_CityEntity, 4, 1, f) == 0
	    || ls_ReadVfsDataChecked(&g_773d68, 4, 1, f) == 0
	    || ls_ReadVfsDataChecked(&g_773d6c, 4, 1, f) == 0
	    || ls_ReadVfsDataChecked(&gm_EntityCount, 4, 1, f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	gm_SyncGameTime = gm_GameTime;
	ls_ReadVfsDataChecked(&g_773d7c, 4, 1, f);
	ls_ReadVfsDataChecked(&g_100dc00, 0x18, 1, f);
	if (ls_SaveVersion >= 0x10030) {
		ls_ReadVfsDataChecked(&cut_NextCutsceneId, 4, 1, f);
	}
	if (ls_SaveVersion >= 0x1003d) {
		ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, f);
	} else {
		cm_LastCrimeId = 1000000;
	}
	if (ls_LoadExistingEntities(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_LoadClientBuildingEntityState(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_LoadDynamicEntities(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_LoadEntities(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*)gm_EntitySlotTable)[i].entity_index != 0xffff && ((ENTITY_RECORD*)gm_EntitySlotTable)[i].entity_state == 6) {
			((ENTITY_RECORD*)gm_EntitySlotTable)[i].entity_state = 5;
		}
	}
	if (ls_LoadTownData(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10045 && amt_fio_LoadAemter(f, ls_SaveVersion) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (!(hdr[1] & 4) && d3_LoadSceneAndTerrain(f) == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (gm_RebuildLoadedReferences() == 0) {
		CloseVfsStream(f);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	CloseVfsStream(f);
	m_FreeTracked(cm_LoadBuf);
	cm_LoadBuf = 0;
	return 1;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_fa6038[63240];
unsigned char _dpad_aed32c[5014548];
#else
/* Reference gaps only; 0xaed32c..0xb0d740 is covered by emitted objects. */
unsigned char _dpad_aed334[12];
unsigned char _dpad_aed341[247];
unsigned char _dpad_aed43b[773];
unsigned char _dpad_b0d740[4882432];
#endif
unsigned char _dpad_fb5740[32];
