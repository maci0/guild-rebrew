/* Weather rain-sound tier handler: reads the rain counter at g_7e4538, picks
 * one of four intensity tiers, starts/stops the per-tier loop sounds and
 * returns the volume through the shared voice bank. */

#include "Develop/Units/d3/d3_object.h"
extern int d3_CurrentFloor;
extern char d3snd_AmbientEnabled;
extern int d3snd_RainLastSeason;
extern int d3snd_WindGustLastTick;
extern volatile int gm_GameTicks;
extern char* d3_ActiveCamera;
extern int d3_RainEffect;
extern int d3snd_RainSampleBank;
extern int* d3snd_RainDripVoice;
extern int* d3snd_RainLightNearVoice;
extern int* d3snd_RainMediumNearVoice;
extern int* d3snd_RainHeavyNearVoice;
extern int* d3snd_RainLightFarVoice;
extern int* d3snd_RainMediumFarVoice;
extern int* d3snd_RainHeavyFarVoice;
extern int d3snd_RainLastUpdateTime;
extern int d3snd_RainLastUpdateHour;
extern int d3snd_RainLastUpdateSlice;
extern short d3snd_RainLastUpdateTail;
extern short gm_GameTimeTailWord;
extern int gm_GameTime, gm_GameTimeHour, gm_GameTimeSliceDword;
int gm_GetSeason(int* p);
int* sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol, int a, int b);
int sb_SetVoiceVolume(int* voice, int vol);
void sb_StopVoice(int* voice, int fade);
int _ftol(void);
int rand(void);

#define dbl_2600 2600.0f
#define flt_889 88.9f
#define flt_inv2600 (1.0f / 2600.0f)
#define flt_inv1300k (1.0f / 1300000.0f)
#define flt_inv910k (1.0f / 910000.0f)
#define flt_inv387k (1.0f / 387400.0f)
#define flt_500 500.0f
#define flt_350 350.0f
#define flt_127 127.0f
#define flt_1 1.0f
#define flt_inv32768 (1.0f / 32767.0f)

/* Wind gust sample names: three 50-byte slots directly before the wind
 * probability/volume/interval rows (GoldTL 0x681758, GOLDDETL 0x62bda8, Gold 0x602af0). */
char d3snd_WindNames[3][50] = {"Boehe_Leicht_s", "Boehe_Mittel_s", "Boehe_Stark_s"};

/* The native probability and interval slots straddle the bound volume symbol. */
#define d3snd_WIND_PROB ((float*) ((unsigned int) &d3snd_WindSoundVol - 4))
#define d3snd_WIND_VOL (&d3snd_WindSoundVol)
#define d3snd_WIND_INT ((int*) ((unsigned int) &d3snd_WindSoundVol + 4))

/* ADDRESS: GOLDDETL 0x004ae7f0 */
/* ADDRESS: GOLDTL 0x004c0cd0 */
void d3snd_UpdateRainSoundTier(void)
{
	float camera_height_above_terrain;
	float tier_rain_intensity;
	int rain_effect_count;
	float next_lower_tier_intensity;
	int scaled_rain_effect_count;
	int rain_voice_volume;
	int wind_name_index;

	if (d3_CurrentFloor != 0 && d3snd_AmbientEnabled != 0 && d3snd_RainLastSeason == gm_GetSeason(&gm_GameTime)) {
		scaled_rain_effect_count = 0;
		camera_height_above_terrain =
			*(float*) (d3_ActiveCamera + 0x50) - d3_SampleAverageTerrainHeight((float*) (d3_ActiveCamera + 0x4c));
		d3snd_RainLastUpdateTime = gm_GameTime;
		d3snd_RainLastUpdateHour = gm_GameTimeHour;
		d3snd_RainLastUpdateSlice = gm_GameTimeSliceDword;
		d3snd_RainLastUpdateTail = gm_GameTimeTailWord;
		if (d3_RainEffect != 0 && (rain_effect_count = *(int*) d3_RainEffect) != 0) {
			scaled_rain_effect_count = rain_effect_count * 8;
			if (rain_effect_count >= 999) {
				if (d3snd_RainHeavyNearVoice == 0) {
					rain_voice_volume = (int) (((dbl_2600 - camera_height_above_terrain) * flt_889) / 2600.0f);
					d3snd_RainHeavyNearVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "StarkNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume = (int) (((dbl_2600 - camera_height_above_terrain) * flt_889) / 2600.0f);
					sb_SetVoiceVolume(d3snd_RainHeavyNearVoice, rain_voice_volume);
				}
				if (d3snd_RainHeavyFarVoice == 0) {
					d3snd_RainHeavyFarVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"StarkFern_l_01",
						0,
						0x3f,
						(int) ((camera_height_above_terrain * flt_889) / 2600.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainHeavyFarVoice,
						(int) ((camera_height_above_terrain * flt_889) / 2600.0f)
					);
				}
				if (d3snd_RainDripVoice == 0) {
					d3snd_RainDripVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "Tropfen_s", 0, 0x3f, rain_voice_volume, 0, 0x3e8);
				}
				else {
					sb_SetVoiceVolume(d3snd_RainDripVoice, rain_voice_volume);
				}
				if (d3snd_RainMediumNearVoice != 0) {
					sb_StopVoice(d3snd_RainMediumNearVoice, 0);
					d3snd_RainMediumNearVoice = 0;
				}
				if (d3snd_RainLightNearVoice != 0) {
					sb_StopVoice(d3snd_RainLightNearVoice, 0);
					d3snd_RainLightNearVoice = 0;
				}
				if (d3snd_RainMediumFarVoice != 0) {
					sb_StopVoice(d3snd_RainMediumFarVoice, 0);
					d3snd_RainMediumFarVoice = 0;
				}
				if (d3snd_RainLightFarVoice != 0) {
					sb_StopVoice(d3snd_RainLightFarVoice, 0);
					d3snd_RainLightFarVoice = 0;
				}
			}
			else if (rain_effect_count >= 499) {
				tier_rain_intensity = (float) (rain_effect_count - 0x1f3);
				if (d3snd_RainHeavyNearVoice == 0) {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   1300000.0f);
					d3snd_RainHeavyNearVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "StarkNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   1300000.0f);
					sb_SetVoiceVolume(d3snd_RainHeavyNearVoice, rain_voice_volume);
				}
				if (d3snd_RainHeavyFarVoice == 0) {
					d3snd_RainHeavyFarVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"StarkFern_l_01",
						0,
						0x3f,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) * flt_inv1300k),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainHeavyFarVoice,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) * flt_inv1300k)
					);
				}
				next_lower_tier_intensity = flt_500 - tier_rain_intensity;
				if (d3snd_RainMediumNearVoice == 0) {
					d3snd_RainMediumNearVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"MittelNah_l_01",
						0,
						0x3f,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   1300000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainMediumNearVoice,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   1300000.0f)
					);
				}
				if (d3snd_RainMediumFarVoice == 0) {
					d3snd_RainMediumFarVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"MittelFern_l_01",
						0,
						0x3f,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 1300000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainMediumFarVoice,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 1300000.0f)
					);
				}
				if (d3snd_RainDripVoice == 0) {
					d3snd_RainDripVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "Tropfen_s", 0, 0x3f, rain_voice_volume, 0, 0xa28);
				}
				else {
					*(int*) ((char*) d3snd_RainDripVoice + 0x18) = 0x7d0;
					sb_SetVoiceVolume(d3snd_RainDripVoice, rain_voice_volume);
				}
				if (d3snd_RainLightFarVoice != 0) {
					sb_StopVoice(d3snd_RainLightFarVoice, 0);
					d3snd_RainLightFarVoice = 0;
				}
				if (d3snd_RainLightNearVoice != 0) {
					sb_StopVoice(d3snd_RainLightNearVoice, 0);
					d3snd_RainLightNearVoice = 0;
				}
			}
			else if (rain_effect_count >= 0x95) {
				tier_rain_intensity = (float) (rain_effect_count - 0x95);
				if (d3snd_RainMediumNearVoice == 0) {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   910000.0f);
					d3snd_RainMediumNearVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "MittelNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   910000.0f);
					sb_SetVoiceVolume(d3snd_RainMediumNearVoice, rain_voice_volume);
				}
				if (d3snd_RainMediumFarVoice == 0) {
					d3snd_RainMediumFarVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"MittelFern_l_01",
						0,
						0x3f,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 910000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainMediumFarVoice,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 910000.0f)
					);
				}
				next_lower_tier_intensity = flt_350 - tier_rain_intensity;
				if (d3snd_RainLightNearVoice == 0) {
					d3snd_RainLightNearVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"LeichtNah_l_01",
						0,
						0x3f,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   910000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLightNearVoice,
						(int) ((((dbl_2600 - camera_height_above_terrain) * next_lower_tier_intensity) * flt_889) /
							   910000.0f)
					);
				}
				if (d3snd_RainLightFarVoice == 0) {
					d3snd_RainLightFarVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"LeichtFern_l_01",
						0,
						0x3f,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 910000.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLightFarVoice,
						(int) (((next_lower_tier_intensity * camera_height_above_terrain) * flt_889) / 910000.0f)
					);
				}
				if (d3snd_RainDripVoice == 0) {
					d3snd_RainDripVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"Tropfen_s",
						1,
						0x3f,
						(int) (((dbl_2600 - camera_height_above_terrain) * flt_889) / 2600.0f),
						0,
						0xbb8
					);
				}
				else {
					*(int*) ((char*) d3snd_RainDripVoice + 0x18) = 0xbb8;
					sb_SetVoiceVolume(d3snd_RainDripVoice, rain_voice_volume);
				}
				if (d3snd_RainHeavyFarVoice != 0) {
					sb_StopVoice(d3snd_RainHeavyFarVoice, 0);
					d3snd_RainHeavyFarVoice = 0;
				}
				if (d3snd_RainHeavyNearVoice != 0) {
					sb_StopVoice(d3snd_RainHeavyNearVoice, 0);
					d3snd_RainHeavyNearVoice = 0;
				}
			}
			else {
				tier_rain_intensity = (float) rain_effect_count;
				if (d3snd_RainLightNearVoice == 0) {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   387400.0f);
					d3snd_RainLightNearVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "LeichtNah_l_01", 0, 0x3f, rain_voice_volume, 0, 0);
				}
				else {
					rain_voice_volume =
						(int) ((((dbl_2600 - camera_height_above_terrain) * tier_rain_intensity) * flt_889) /
							   387400.0f);
					sb_SetVoiceVolume(d3snd_RainLightNearVoice, rain_voice_volume);
				}
				if (d3snd_RainLightFarVoice == 0) {
					d3snd_RainLightFarVoice = sb_PlayVoice(
						(char*) d3snd_RainSampleBank,
						"LeichtFern_l_01",
						0,
						0x3f,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 387400.0f),
						0,
						0
					);
				}
				else {
					sb_SetVoiceVolume(
						d3snd_RainLightFarVoice,
						(int) (((tier_rain_intensity * camera_height_above_terrain) * flt_889) / 387400.0f)
					);
				}
				if (d3snd_RainDripVoice == 0) {
					d3snd_RainDripVoice =
						sb_PlayVoice((char*) d3snd_RainSampleBank, "Tropfen_s", 0, 0x3f, rain_voice_volume, 0, 0xfa0);
				}
				else {
					*(int*) ((char*) d3snd_RainDripVoice + 0x18) = 0xfa0;
					sb_SetVoiceVolume(d3snd_RainDripVoice, rain_voice_volume);
				}
				if (d3snd_RainHeavyFarVoice != 0) {
					sb_StopVoice(d3snd_RainHeavyFarVoice, 0);
					d3snd_RainHeavyFarVoice = 0;
				}
				if (d3snd_RainHeavyNearVoice != 0) {
					sb_StopVoice(d3snd_RainHeavyNearVoice, 0);
					d3snd_RainHeavyNearVoice = 0;
				}
				if (d3snd_RainMediumFarVoice != 0) {
					sb_StopVoice(d3snd_RainMediumFarVoice, 0);
					d3snd_RainMediumFarVoice = 0;
				}
				if (d3snd_RainMediumNearVoice != 0) {
					sb_StopVoice(d3snd_RainMediumNearVoice, 0);
					d3snd_RainMediumNearVoice = 0;
				}
			}
		}
		else {
			if (d3snd_RainHeavyFarVoice != 0) {
				sb_StopVoice(d3snd_RainHeavyFarVoice, 0);
				d3snd_RainHeavyFarVoice = 0;
			}
			if (d3snd_RainHeavyNearVoice != 0) {
				sb_StopVoice(d3snd_RainHeavyNearVoice, 0);
				d3snd_RainHeavyNearVoice = 0;
			}
			if (d3snd_RainMediumFarVoice != 0) {
				sb_StopVoice(d3snd_RainMediumFarVoice, 0);
				d3snd_RainMediumFarVoice = 0;
			}
			if (d3snd_RainMediumNearVoice != 0) {
				sb_StopVoice(d3snd_RainMediumNearVoice, 0);
				d3snd_RainMediumNearVoice = 0;
			}
			if (d3snd_RainLightFarVoice != 0) {
				sb_StopVoice(d3snd_RainLightFarVoice, 0);
				d3snd_RainLightFarVoice = 0;
			}
			if (d3snd_RainLightNearVoice != 0) {
				sb_StopVoice(d3snd_RainLightNearVoice, 0);
				d3snd_RainLightNearVoice = 0;
			}
			if (d3snd_RainDripVoice != 0) {
				sb_StopVoice(d3snd_RainDripVoice, 0);
				d3snd_RainDripVoice = 0;
			}
		}
		if (d3_CurrentFloor != 0 && d3snd_AmbientEnabled != 0 &&
			(unsigned int) ((gm_GameTicks + gm_GameTicks * 2) * 4 - d3snd_WindGustLastTick + scaled_rain_effect_count +
							gm_GameTicks) >= (unsigned int) d3snd_WIND_INT[d3snd_RainLastSeason * 3]) {
			d3snd_WindGustLastTick = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
			if (d3snd_WIND_PROB[d3snd_RainLastSeason * 3] + (float) rand() * flt_inv32768 > flt_1) {
				wind_name_index = 0;
				if (scaled_rain_effect_count > 0x28a) {
					wind_name_index = rand() % 3;
				}
				else if (scaled_rain_effect_count > 0xfa) {
					wind_name_index = rand() % 2;
				}
				sb_PlayVoice(
					0,
					d3snd_WindNames[wind_name_index],
					1,
					0x3f,
					(d3snd_WIND_VOL[d3snd_RainLastSeason * 3] * flt_127),
					0,
					0
				);
			}
		}
	}
	else {
		d3snd_RainLastSeason = gm_GetSeason(&gm_GameTime);
		if (d3snd_RainHeavyFarVoice != 0) {
			sb_StopVoice(d3snd_RainHeavyFarVoice, 0);
			d3snd_RainHeavyFarVoice = 0;
		}
		if (d3snd_RainHeavyNearVoice != 0) {
			sb_StopVoice(d3snd_RainHeavyNearVoice, 0);
			d3snd_RainHeavyNearVoice = 0;
		}
		if (d3snd_RainMediumFarVoice != 0) {
			sb_StopVoice(d3snd_RainMediumFarVoice, 0);
			d3snd_RainMediumFarVoice = 0;
		}
		if (d3snd_RainMediumNearVoice != 0) {
			sb_StopVoice(d3snd_RainMediumNearVoice, 0);
			d3snd_RainMediumNearVoice = 0;
		}
		if (d3snd_RainLightFarVoice != 0) {
			sb_StopVoice(d3snd_RainLightFarVoice, 0);
			d3snd_RainLightFarVoice = 0;
		}
		if (d3snd_RainLightNearVoice != 0) {
			sb_StopVoice(d3snd_RainLightNearVoice, 0);
			d3snd_RainLightNearVoice = 0;
		}
		if (d3snd_RainDripVoice != 0) {
			sb_StopVoice(d3snd_RainDripVoice, 0);
			d3snd_RainDripVoice = 0;
		}
	}
}
