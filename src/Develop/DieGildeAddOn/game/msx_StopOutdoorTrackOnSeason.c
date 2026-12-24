#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/id_group.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
#ifdef REBREW_GOLD
#endif

int gm_GetSeason(int*);
unsigned short gm_RandomMod(int);

typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} BUILDING_ROW;
/* Season/outdoor-track pump: retires the playing track when the season or the
 * running channel changed, otherwise decides at random whether to interrupt
 * the current track and pick a new one. */
/* Format strings are verified data rows on all three client targets. */
/* ADDRESS: GOLDTL 0x004c2860 */
/* ADDRESS: GOLDDETL 0x004b0380 */
/* ADDRESS: GOLD 0x004c2000 */
/* ADDRESS: GOLDDE 0x004c2000 */
void msx_StopOutdoorTrackOnSeason(void)
{
	int now_ms;
	unsigned short interrupt_roll;
	int group_index;
	int id_index;
	int location_id;
	int interrupt_threshold;
	char* selected_building;
	char* visited_building;
	char* interior_building;
	Chan_14cc460* current_track;
	BUILDING_PROTOTYPE* building_prototype;

	now_ms = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
	if (gm_InWorldHud == 0) {
		return;
	}
	if (!(msx_MusicFrequency > flt_0_0)) {
		return;
	}
	if (msx_LastMusicSeason != gm_GetSeason((int*) &gm_GameTime)) {
		if (msx_LastMusicSeason != 0) {
			group_index = msx_FindGroupByKey(0x2694);
			msx_LastMusicSeason = gm_GetSeason((int*) &gm_GameTime);
			if (group_index < 0) {
				return;
			}
			if (msx_LocationTrackGroups[group_index].active != 0) {
				sprintf(
					msx_SeasonTrackLogBuf,
					"Outdoortrack %s stopped because of seasonchange !",
					msx_LocationTrackGroups[group_index].name
				);
				current_track = tp_msx_CurrentTrack;
				msx_LocationTrackGroups[group_index].score -= 0x1e;
				msx_LocationTrackGroups[group_index].active = 0;
				if (current_track != 0) {
					msx_StopTrack((Chan_14cc460*) current_track, 1);
					strcpy(msx_LastOutdoorTrackName, (char*) tp_msx_CurrentTrack);
					current_track = 0;
					msx_PauseStartTime = 1;
					tp_msx_CurrentTrack = current_track;
				}
			}
			else {
				current_track = tp_msx_CurrentTrack;
			}
			msx_LocationTrackGroups[group_index].name[0] = 0;
			if (current_track != 0) {
				sprintf(msx_SeasonTrackLogBuf, "Track still running after seasonchange is %s", (char*) current_track);
			}
			return;
		}
		msx_LastMusicSeason = gm_GetSeason((int*) &gm_GameTime);
		return;
	}
	current_track = tp_msx_CurrentTrack;
	if (current_track != 0) {
		if (current_track->active != 0 || current_track->queued != 0) {
			goto check;
		}
		group_index = msx_FindActiveGroup();
		if (group_index >= 0) {
			msx_LocationTrackGroups[group_index].active = 0;
			if (current_track->length_ms - current_track->position_ms < 0x4e20) {
				msx_LocationTrackGroups[group_index].name[0] = 0;
			}
			sprintf(msx_SeasonTrackLogBuf, "track %s has reached its end!", msx_LocationTrackGroups[group_index].name);
			current_track = tp_msx_CurrentTrack;
		}
		strcpy(msx_LastOutdoorTrackName, (char*) current_track);
		tp_msx_CurrentTrack = 0;
		msx_PauseStartTime = now_ms;
		msx_PauseLengthMs = (int) ((1.0f - msx_MusicFrequency) * 240000.0f);
		sprintf(msx_SeasonTrackLogBuf, "Pause starting at %d, pauseLength is %d ", now_ms, msx_PauseLengthMs);
		return;
	}
	goto noptr;
check:
	interior_building = d2_InteriorBuilding;
	selected_building = sv_SelectedBuilding;
	if ((unsigned int) (now_ms - msx_LastLocationCheckTick) > 0x9c40 && tp_msx_CurrentTrack != tp_msx_MusicTrack) {
		visited_building = d2_VisitedBuilding;
		if (visited_building != 0 && msx_LastVisitedBuilding != visited_building) {
			goto restart;
		}
		if (interior_building != 0 && msx_LastVisitedBuilding != interior_building) {
			goto restart;
		}
		if (visited_building == 0 && interior_building == 0 && msx_LastVisitedBuilding != 0) {
			goto restart;
		}
	}
	visited_building = d2_VisitedBuilding;
	if (msx_LastSelectedBuilding == selected_building) {
		return;
	}
	if (msx_LastVisitedBuilding == 0) {
		return;
	}
	building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *msx_LastVisitedBuilding];
	if (building_prototype->category != 2) {
		return;
	}
restart:
	group_index = msx_FindActiveGroup();
	msx_LastVisitedBuilding = visited_building;
	if (visited_building == 0) {
		msx_LastVisitedBuilding = interior_building;
	}
	msx_LastSelectedBuilding = selected_building;
	interrupt_threshold = msx_LocationTrackGroups[group_index].score;
	interrupt_roll = gm_RandomMod(0x80);
	if ((int) interrupt_roll < interrupt_threshold) {
		id_index = 0;
		location_id = msx_LastVisitedBuilding != 0
						  ? ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *msx_LastVisitedBuilding].category
						  : 0x2694;
		for (; msx_LocationTrackGroups[group_index].ids[id_index] != 0; id_index++) {
			if (msx_LocationTrackGroups[group_index].ids[id_index] == location_id) {
				break;
			}
		}
		if (msx_LocationTrackGroups[group_index].ids[id_index] == 0) {
			sprintf(
				msx_SeasonTrackLogBuf,
				"Random decision: interrupt running track %s, propability was %d.",
				msx_LocationTrackGroups[group_index].name,
				interrupt_threshold
			);
			msx_LastLocationCheckTick = now_ms;
			visited_building = msx_LastVisitedBuilding;
			goto play;
		}
		return;
	}
	msx_LastLocationCheckTick = now_ms - 0x3a98;
	return;
noptr:
	if (msx_PauseStartTime != 0 && (unsigned int) (msx_PauseLengthMs + msx_PauseStartTime) >= (unsigned int) now_ms) {
		return;
	}
	visited_building = d2_VisitedBuilding;
	msx_PauseStartTime = 0;
	if (visited_building == 0) {
		visited_building = d2_InteriorBuilding;
	}
	msx_LastVisitedBuilding = visited_building;
	msx_LastLocationCheckTick = now_ms;
play:
	if (visited_building != 0) {
		msx_StartLocationTrack();
	}
	else {
		msx_SelectOutdoorTrack();
	}
}
