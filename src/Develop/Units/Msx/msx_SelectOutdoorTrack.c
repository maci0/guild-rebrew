#include "Develop/Units/Msx/id_group.h"
extern char gm_GameTime[];
extern char msx_OutdoorTrackLogBuf[];
#include "Develop/Units/Msx/client_sound.h"

#include <stdio.h>
#include <string.h>

int gm_GetSeason(char*);
int msx_FindActiveGroup(void);
int msx_FindGroupByKey(int);
extern char msx_LastOutdoorTrackName[];
void* msx_StartTrack(char*, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004c2430 */
/* ADDRESS: GOLDDETL 0x004aff50 */
/* ADDRESS: GOLD 0x004c1bd0 */
/* ADDRESS: GOLDDE 0x004c1bd0 */
void msx_SelectOutdoorTrack(void)
{
	char* dst;
	int season;
	int slot;
	int roll;

	season = gm_GetSeason((char*) &gm_GameTime);
	slot = msx_FindActiveGroup();
	if (slot >= 0) {
		msx_LocationTrackGroups[slot].score -= 0x1e;
		msx_LocationTrackGroups[slot].active = 0;
	}
	slot = msx_FindGroupByKey(0x2694);
	if (slot < 0) {
		return;
	}
	dst = msx_LocationTrackGroups[slot].name;
	if (strlen(dst) != 0) {
		sprintf((char*) &msx_OutdoorTrackLogBuf, "Resuming Outdoor-Track %s !", dst);
		msx_LocationTrackGroups[slot].score += 0x1e;
		msx_LocationTrackGroups[slot].active = 1;
		tp_msx_CurrentTrack = tp_msx_BackgroundTrack = msx_StartTrack(dst, 0);
		return;
	}
	do {
		roll = gm_RandomMod(0x75) % 4;
		switch (season) {
		case 0:
			if (gm_RandomMod(0xb) < 4) {
				strcpy(dst, "CD2\\KraeuterUndPhiolen.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\Burgfraeulein.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\ImFruehling.mp3");
				}
				else {
					memcpy(dst, "CD3\\Crescendo.mp3", 18);
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_SPRING selected: %s.", dst);
			break;
		case 1:
			if (gm_RandomMod(0xb) < 3) {
				strcpy(dst, "CD3\\Heldenglanz.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\Burgfraeulein.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\ZurSommerzeit.mp3");
				}
				else {
					strcpy(dst, "CD3\\MitFlinkemStich.mp3");
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_SUMMER selected: %s.", dst);
			break;
		case 2:
			if (gm_RandomMod(0xb) < 3) {
				strcpy(dst, "CD3\\DerStolzenTraum.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\AufDenStrassen.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\ImHerbst.mp3");
				}
				else {
					strcpy(dst, "CD3\\BurgUndFeste.mp3");
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_AUTUMN selected: %s.", dst);
			break;
		case 3:
			if (gm_RandomMod(0xb) < 4) {
				strcpy(dst, "CD3\\SchmerzlichErinnerung.mp3");
			}
			else {
				if (roll == 0) {
					strcpy(dst, "cd1\\AufDenStrassen.mp3");
				}
				else if (roll == 1) {
					strcpy(dst, "cd1\\InkalterNovembernacht.mp3");
				}
				else {
					strcpy(dst, "cd1\\ImmerKalt.mp3");
				}
			}
			sprintf((char*) &msx_OutdoorTrackLogBuf, "Outdoor-Track for GM_WINTER selected: %s.", dst);
			break;
		default:
			break;
		}
		if (strlen(msx_LastOutdoorTrackName) == 0) {
			break;
		}
	} while (strcmp(msx_LastOutdoorTrackName, dst) == 0);
	msx_LocationTrackGroups[slot].score += 0x1e;
	msx_LastOutdoorTrackName[0] = 0;
	msx_LocationTrackGroups[slot].active = 1;
	tp_msx_CurrentTrack = tp_msx_BackgroundTrack = msx_StartTrack(dst, 0);
	return;
}
