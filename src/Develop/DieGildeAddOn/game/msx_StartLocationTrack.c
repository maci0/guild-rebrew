#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/id_group.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"

#include <string.h>

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_player.h"

int gm_GetSeason(int*);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004c2100 */
/* ADDRESS: GOLDDETL 0x004afc20 */
/* ADDRESS: GOLD 0x004c18a0 */
/* ADDRESS: GOLDDE 0x004c18a0 */
void msx_StartLocationTrack(void)
{
	unsigned char* selected_building;
	int building_category;
	int current_season;
	int previous_group_index;
	int group_index;
	int group_id_index;
	int track_variant_count;
	char* selected_track_name;
	char* group_track_name;
	MSX_LOCATION_TRACK_MAP* track_map_entry;
	int map_index;
	Chan_14cc460* track;

	selected_building = (unsigned char*) d2_VisitedBuilding;
	if (selected_building == 0) {
		selected_building = d2_InteriorBuilding;
		if (selected_building == 0) {
			return;
		}
	}
	group_id_index = 0;
	building_category = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*selected_building].category;
	current_season = gm_GetSeason((int*) &gm_GameTime);
	previous_group_index = msx_FindActiveGroup();
	if (previous_group_index >= 0) {
		msx_LocationTrackGroups[previous_group_index].active = group_id_index;
		if (msx_LocationTrackGroups[previous_group_index].ids[0] != 0x2694) {
			for (; msx_LocationTrackGroups[previous_group_index].ids[group_id_index] != 0; group_id_index++) {
				if (gm_StartFilteredEntitySearch(
						2,
						4,
						gm_LocalPlayerSlot,
						5,
						msx_LocationTrackGroups[previous_group_index].ids[group_id_index]
					) != 0) {
					msx_LocationTrackGroups[previous_group_index].score -= 0x1e;
					break;
				}
			}
			if (msx_LocationTrackGroups[previous_group_index].ids[group_id_index] == 0) {
				msx_LocationTrackGroups[previous_group_index].score -= 0x14;
			}
		}
		else {
			msx_LocationTrackGroups[previous_group_index].score -= 0x1e;
		}
	}
	group_index = msx_FindGroupByKey(building_category);
	if (group_index < 0) {
		return;
	}
	group_track_name = msx_LocationTrackGroups[group_index].name;
	if (strlen(group_track_name) != 0) {
		msx_LocationTrackGroups[group_index].active = 1;
		for (group_id_index = 0; msx_LocationTrackGroups[group_index].ids[group_id_index] != 0; group_id_index++) {
			if (gm_StartFilteredEntitySearch(
					2,
					4,
					gm_LocalPlayerSlot,
					5,
					msx_LocationTrackGroups[group_index].ids[group_id_index]
				) != 0) {
				msx_LocationTrackGroups[group_index].score += 0x1e;
				break;
			}
		}
		if (msx_LocationTrackGroups[group_index].ids[group_id_index] == 0) {
			msx_LocationTrackGroups[group_index].score += 0x14;
		}
		track = msx_StartTrack(group_track_name, 0);
		tp_msx_CurrentTrack = tp_msx_BackgroundTrack = track;
		sprintf(msx_LocationTrackLogBuf, "Resuming location-track %s", group_track_name);
		return;
	}
	if (msx_LocationTrackTable[0].kind == 0) {
		return;
	}
	for (map_index = 0; msx_LocationTrackTable[map_index].kind != 0; map_index++) {
		track_map_entry = &msx_LocationTrackTable[map_index];
		if (track_map_entry->kind == building_category &&
			(track_map_entry->owner == 0 || track_map_entry->owner == *(unsigned short*) sv_SelectedBuilding) &&
			(current_season == track_map_entry->season || track_map_entry->season == -1)) {
			for (track_variant_count = 0; track_variant_count < 6; track_variant_count++) {
				if (track_map_entry->names[track_variant_count][0] == 0) {
					break;
				}
			}
			selected_track_name = track_map_entry->names[gm_RandomMod(track_variant_count)];
			if (strlen(selected_track_name) == 0) {
				return;
			}
			strcpy(group_track_name, selected_track_name);
			msx_LocationTrackGroups[group_index].active = 1;
			for (group_id_index = 0; msx_LocationTrackGroups[group_index].ids[group_id_index] != 0; group_id_index++) {
				if (gm_StartFilteredEntitySearch(
						2,
						4,
						gm_LocalPlayerSlot,
						5,
						msx_LocationTrackGroups[group_index].ids[group_id_index]
					) != 0) {
					msx_LocationTrackGroups[group_index].score += 0x1e;
					break;
				}
			}
			if (msx_LocationTrackGroups[group_index].ids[group_id_index] == 0) {
				msx_LocationTrackGroups[group_index].score += 0x14;
			}
			track = msx_StartTrack(group_track_name, 0);
			tp_msx_CurrentTrack = tp_msx_BackgroundTrack = track;
			sprintf(msx_LocationTrackLogBuf, "Starting location-track %s", group_track_name);
			return;
		}
	}
}
