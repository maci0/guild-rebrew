#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "client_game_tables.h"
extern char str_NACHTWAECHTER_NACHTS_ENDE[];
#include "Develop/DieGildeAddOn/game/client_data.h"
extern int gm_GetSeason(char*);
extern void d3snd_QueueSound(int, int, char*, int, int);
extern void he_FreeAction(char*);
extern void gm_AddTime(char*, int, int, int);
extern unsigned short gm_RandomMod(int);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
extern char gm_InWorldHud;
#endif
#if defined(REBREW_GOLD)
#endif

/* Night-watchman action 0x73 START: due and start are now, picks a random id offset and
 * the announce hour from the table. */
/* ADDRESS: GOLDTL 0x0056e8e0 */
/* ADDRESS: GOLDDETL 0x005548e0 */
/* ADDRESS: GOLD 0x00566570 */
/* ADDRESS: GOLDDE 0x005662d0 */
void he_StartNightWatchmanAnnouncements(char* a0)
{
	*(pos14_7f4c00*) (a0 + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (a0 + 0x44) = gm_GameTime;
	*(int*) (a0 + 0xac) = (int) gm_RandomMod(5) - 5;
	*(unsigned short*) (a0 + 0x56) =
		(int) *(float*) (gm_GetSeason((char*) &gm_GameTime) * 4 + (int) &gm_BuildingOpenHours);
	*(int*) (a0 + 0x58) = 0;
}

/* Night-watchman clock action: starts the evening/morning announce sequence
 * when the game time enters the action's window. */
/* ADDRESS: GOLD 0x00566610 */
/* ADDRESS: GOLDTL 0x0056e980 */
/* ADDRESS: GOLDDETL 0x00554980 */
/* ADDRESS: GOLDDE 0x00566370 */
void he_RunNightWatchmanAnnouncements(char* action)
{
	int idx;
	int w;

	if (*(int*) &gm_GameTime != ((HE_ACTION_RECORD*) action)->f_44) {
		he_FreeAction(action);
		return;
	}
	idx = gm_GetSeason((char*) &gm_GameTime);
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		w = *(int*) &gm_GameTimeHour & 0xffff;

		if (!((float) w >= *(float*) (idx * 4 + (int) &gm_BuildingOpenHours)) ||
			!((float) w < *(float*) (idx * 4 + (int) &gm_BuildingOpenHours) + 1.0f)) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			goto sync_time;
		}
		if (*&gm_InWorldHud) {
			d3snd_QueueSound(-7, 0, (char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x184), -1, 0xfa);
		}
		if (*(char*) &io_OptNightWatchman != 0 && *&gm_InWorldHud != 0 && (gm_RandomMod(10) & 0xffff) > 7 &&
			*&gm_InWorldHud != 0) {
			d3snd_QueueSound(
				((HE_ACTION_RECORD*) action)->f_ac.s32,
				0,
				(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x164),
				-1,
				0xfa
			);
			if (*(float*) (idx * 4 + (int) &gm_BuildingOpenHours) == 7.0f) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x144),
					-1,
					0xfa
				);
			}
			else if (*(float*) (idx * 4 + (int) &gm_BuildingOpenHours) == 8.0f) {
				if (idx == 2) {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x120),
						-1,
						0xfa
					);
				}
				else {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x100),
						-1,
						0xfa
					);
				}
			}
			else if (*(float*) (idx * 4 + (int) &gm_BuildingOpenHours) == 9.0f) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0xe0),
					-1,
					0x3e8
				);
			}
			if ((gm_RandomMod(10) & 0xffff) > 7) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0xc0),
					-1,
					0x3e8
				);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_56.u16 = (int) *(float*) (idx * 4 + (int) gm_BuildingCloseHours);
		((HE_ACTION_RECORD*) action)->f_58 = 0;
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 1:
		w = *(int*) &gm_GameTimeHour & 0xffff;

		if (!((float) w >= *(float*) (idx * 4 + (int) gm_BuildingCloseHours)) ||
			!((float) w < *(float*) (idx * 4 + (int) gm_BuildingCloseHours) + 1.0f)) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			goto sync_time;
		}
		if (*&gm_InWorldHud) {
			d3snd_QueueSound(-7, 0, (char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x184), -1, 0xfa);
		}
		if (*(char*) &io_OptNightWatchman != 0 && *&gm_InWorldHud != 0 && (gm_RandomMod(10) & 0xffff) > 7 &&
			*&gm_InWorldHud != 0) {
			d3snd_QueueSound(
				((HE_ACTION_RECORD*) action)->f_ac.s32,
				0,
				(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x164),
				-1,
				0xfa
			);
			if (*(float*) (idx * 4 + (int) gm_BuildingCloseHours) == 19.0f) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0xa0),
					-1,
					0xfa
				);
			}
			else if (*(float*) (idx * 4 + (int) gm_BuildingCloseHours) == 20.0f) {
				if (idx == 2) {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x7c),
						-1,
						0xfa
					);
				}
				else {
					d3snd_QueueSound(
						((HE_ACTION_RECORD*) action)->f_ac.s32,
						0,
						(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x5c),
						-1,
						0xfa
					);
				}
			}
			else if (*(float*) (idx * 4 + (int) gm_BuildingCloseHours) == 21.0f) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x3c),
					-1,
					0xfa
				);
			}
			if ((gm_RandomMod(10) & 0xffff) > 7) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x1c),
					-1,
					0x3e8
				);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_56.u16 = 0x16;
		((HE_ACTION_RECORD*) action)->f_58 = 0x1e;
		((HE_ACTION_RECORD*) action)->action_state += 1;
		return;
	case 2:
		if (*(unsigned short*) &gm_GameTimeHour < 0x16 || *&gm_GameTimeMinute < 0x1e || *&gm_GameTimeMinute >= 0x32) {
			*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
			goto sync_time;
		}
		if (*&gm_InWorldHud) {
			d3snd_QueueSound(-7, 0, (char*) ((int) &str_NACHTWAECHTER_NACHTS_ENDE + 0x184), -1, 0xfa);
			if (*(char*) &io_OptNightWatchman != 0 && (gm_RandomMod(10) & 0xffff) > 7) {
				d3snd_QueueSound(
					((HE_ACTION_RECORD*) action)->f_ac.s32,
					0,
					(char*) &str_NACHTWAECHTER_NACHTS_ENDE,
					-1,
					0xfa
				);
			}
		}
		he_FreeAction(action);
		return;
	case -2:
	case -1:
		he_FreeAction(action);
		return;
	default:
		return;
	}
sync_time:
	gm_AddTime((char*) &gm_GameTime, 0, 0, 1);
}
