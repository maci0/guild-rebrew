/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int gm_GetSeason(int* p);
extern int* sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol, int a, int b);
extern void sb_SetVoiceVolume(int* voice, int vol);
extern void sb_StopVoice(int* voice, int flag);
extern int sprintf(char* buf, const char* fmt, ...);
extern int rand(void);
extern int ch_CountCharacters(int a, int b);
extern int ch_CountCharactersNear(int a, int b, char* buf, int d);
extern void d3_TransformPoint(int a, int b, char* buf);
extern void d3snd_SetSourceVolume(int a, int b);
extern int msx_SetTrackVolume(int handle, int value);
extern int msx_StartAmbientTrack(char* name, int value);
extern void msx_StopAmbientTrack(int handle);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
extern int gm_GameTime;
extern char* d3_CurrentFloor;
extern unsigned char d3snd_AmbientEnabled;
extern volatile int gm_GameTicks;
extern int d3_CurrentContextIndex;
extern char* d3_ActiveCamera;
extern int gm_AmbientLastSeason;
extern int* gm_AmbientPrimaryVoice;
extern int* gm_AmbientSecondaryVoice;
extern int msx_ActiveAmbientTrackIdx;
extern int snd_MarketAmbientVoice;
extern unsigned char* d2_VisitedBuilding;
extern short* sv_SelectedBuilding;
extern int* gm_MarketEntity;
extern unsigned char* lpGebaeudePROT;
extern char gm_AmbientLogBuf;

/* An animal call: chance per check, volume, number of samples, pause and last start in ticks. SIZE 0x14 */
typedef struct {
	float probability;
	float volume;
	int sample_count;
	int interval;
	int last_tick;
} AMBIENT_CALL;

/* Five calls for each season; the first is the birds', the second the crickets'. */
AMBIENT_CALL gm_AmbientCalls[4][5] = {
	{
		{0.9f, 0.7f, 2, 4000, 0},
		{0.45f, 0.3f, 2, 7000, 0},
		{0.4f, 0.5f, 2, 30000, 0},
		{0.5f, 0.6f, 0, 27000, 0},
		{0.6f, 0.6f, 0, 20000, 0},
	},
	{
		{0.7f, 0.7f, 2, 5000, 0},
		{0.9f, 0.7f, 4, 5000, 0},
		{0.7f, 0.5f, 2, 20000, 0},
		{0.6f, 0.6f, 0, 25000, 0},
		{0.9f, 0.6f, 0, 17000, 0},
	},
	{
		{0.3f, 0.25f, 1, 17000, 0},
		{0.2f, 0.2f, 1, 18000, 0},
		{0.8f, 0.5f, 2, 12000, 0},
		{0.3f, 0.6f, 0, 20000, 0},
		{0.6f, 0.6f, 0, 20000, 0},
	},
	{
		{0.15f, 0.2f, 1, 30000, 0},
		{0.0f, 0.0f, 1, 500000, 0},
		{0.2f, 0.4f, 2, 23000, 0},
		{0.2f, 0.5f, 0, 22000, 0},
		{0.4f, 0.5f, 0, 20000, 0},
	},
};

#define flt_64 (64.0f)
#define flt_time_scale (0.0005f)

#include "Develop/DieGildeAddOn/game/hourly_weather.h"
/* ADDRESS: GOLDTL 0x004c16c0 */
/* ADDRESS: GOLDDETL 0x004af1e0 */
/* ADDRESS: GOLDDE 0x004c0e60 */
void gm_UpdateAmbientAudio(void)
{
	char buf[16];
	int tickOrOffset;
	int metric;
	int offset;
	int i;
	float f;
	float fv;
	unsigned char* p;

	if (d3_CurrentFloor != 0 && d3snd_AmbientEnabled != 0) {
		metric = 0;
		tickOrOffset = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
		if (gm_AmbientLastSeason != gm_GetSeason(&gm_GameTime)) {
			gm_AmbientLastSeason = gm_GetSeason(&gm_GameTime);
			if (gm_AmbientPrimaryVoice != 0) {
				sb_StopVoice(gm_AmbientPrimaryVoice, 0);
				*(int*) ((char*) gm_AmbientPrimaryVoice + 0x18) = 0;
				gm_AmbientPrimaryVoice = 0;
			}
			if (gm_AmbientSecondaryVoice != 0) {
				sb_StopVoice(gm_AmbientSecondaryVoice, 0);
				*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) = 0;
				gm_AmbientSecondaryVoice = 0;
			}
		}
		f = (2000.0f - *(float*) (d3_ActiveCamera + 0x50) -
			 d3_SampleAverageTerrainHeight((float*) (d3_ActiveCamera + 0x4c))) *
			flt_time_scale;
		if (gm_HourlyWeatherSlots.rain_effect != 0) {
			metric = *(int*) gm_HourlyWeatherSlots.rain_effect;
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x10 + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0xc + offset))) {
			if (metric < 0x15e) {
				*(int*) ((char*) gm_AmbientCalls + 0x10 + offset) = tickOrOffset;
				offset = gm_AmbientLastSeason * 100;
				if (1.0f < (float) rand() * 3.0518509447574615e-05f + *(float*) ((char*) gm_AmbientCalls + offset)) {
					sb_PlayVoice(
						0,
						"Voegel_s",
						rand() % *(int*) ((char*) gm_AmbientCalls + 0x8 + gm_AmbientLastSeason * 100) + 1,
						0x3f,
						((*(float*) ((char*) gm_AmbientCalls + 0x4 + offset)) * 127.0f),
						0,
						0
					);
				}
				if (rand() % 10 > 6) {
					sb_PlayVoice(
						0,
						"Voegel_s",
						rand() % *(int*) ((char*) gm_AmbientCalls + 0x8 + gm_AmbientLastSeason * 100) + 1,
						0x3f,
						(*(float*) ((char*) gm_AmbientCalls + 0x4 + gm_AmbientLastSeason * 100) * 127.0f),
						0,
						0
					);
				}
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x24 + offset)) <=
				(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x20 + offset)) ||
			metric >= 100) {
			if (metric > 0x64 || gm_AmbientLastSeason == 3) {
				if (gm_AmbientSecondaryVoice != 0) {
					sprintf(
						&gm_AmbientLogBuf,
						"hpLocustsPerm stopped, reason: numDropsModifier > 100 || s_season == GM_WINTER ! Handlevalue "
						"is %x",
						gm_AmbientSecondaryVoice
					);
					sb_StopVoice(gm_AmbientSecondaryVoice, 0);
					*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) = 0;
					gm_AmbientSecondaryVoice = 0;
				}
				if (gm_AmbientPrimaryVoice != 0) {
					sprintf(
						&gm_AmbientLogBuf,
						"hpLocusts stopped, reason: numDropsModifier > 100 || s_season == GM_WINTER ! Handlevalue is "
						"%x",
						gm_AmbientPrimaryVoice
					);
					sb_StopVoice(gm_AmbientPrimaryVoice, 0);
					*(int*) ((char*) gm_AmbientPrimaryVoice + 0x18) = 0;
					gm_AmbientPrimaryVoice = 0;
				}
			}
			else {
				sprintf(
					&gm_AmbientLogBuf,
					"Adjusting Volume for hpLocusts (%x) and hpLocustsPerm (%x) !",
					gm_AmbientPrimaryVoice,
					gm_AmbientSecondaryVoice
				);
				if (gm_AmbientSecondaryVoice != 0) {
					sb_SetVoiceVolume(
						gm_AmbientSecondaryVoice,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1
					);
				}
				if (gm_AmbientPrimaryVoice != 0) {
					sb_SetVoiceVolume(
						gm_AmbientPrimaryVoice,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1
					);
				}
			}
		}
		else {
			*(int*) ((char*) gm_AmbientCalls + 0x24 + offset) = tickOrOffset;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f +
						   *(float*) ((char*) gm_AmbientCalls + 0x14 + gm_AmbientLastSeason * 100)) {
				if (gm_AmbientPrimaryVoice != 0) {
					i = *(int*) ((char*) gm_AmbientPrimaryVoice + 0xc);
					if (i > 2) {
						goto join;
					}
				}
				else {
					i = 0;
				}
				sprintf(
					&gm_AmbientLogBuf,
					"About to trigger hpLocusts ! Handlevalue before triggering is %x, loopCount is %d.",
					gm_AmbientPrimaryVoice,
					i
				);
				gm_AmbientPrimaryVoice = sb_PlayVoice(
					0,
					"Grillen_l",
					rand() % *(int*) ((char*) gm_AmbientCalls + 0x1c + gm_AmbientLastSeason * 100) + 2,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f),
					0,
					0
				);
				sprintf(&gm_AmbientLogBuf, "hpLocusts triggered ! Handlevalue is %x", gm_AmbientPrimaryVoice);
			}
		join:
			if (gm_AmbientLastSeason == 1) {
				if (gm_AmbientSecondaryVoice == 0) {
					gm_AmbientSecondaryVoice = sb_PlayVoice(
						0,
						"Grillen_l",
						0,
						0x3f,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1,
						0,
						0
					);
					sprintf(&gm_AmbientLogBuf, "hpLocustsPerm triggered ! Handlevalue is %x", gm_AmbientSecondaryVoice);
				}
				else {
					sb_SetVoiceVolume(
						gm_AmbientSecondaryVoice,
						(int) (f * *(float*) ((char*) gm_AmbientCalls + 0x18 + gm_AmbientLastSeason * 100) * 127.0f) >>
							1
					);
					sprintf(
						&gm_AmbientLogBuf,
						"hpLocustsPerm volume adjusted ! Handlevalue is %x",
						gm_AmbientSecondaryVoice
					);
				}
			}
			else if (gm_AmbientSecondaryVoice != 0) {
				sprintf(
					&gm_AmbientLogBuf,
					"hpLocustsPerm stopped, reason: s_season != GM_SUMMER ! Handlevalue is %x",
					gm_AmbientSecondaryVoice
				);
				sb_StopVoice(gm_AmbientSecondaryVoice, 0);
				gm_AmbientSecondaryVoice = 0;
				*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) =
					0; /* stores through the just-cleared pointer, as in the original */
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x60 + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x5c + offset))) {
			*(int*) ((char*) gm_AmbientCalls + 0x60 + offset) = tickOrOffset;
			offset = gm_AmbientLastSeason * 100;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f + *(float*) ((char*) gm_AmbientCalls + offset)) {
				sb_PlayVoice(
					0,
					"Bellt_s",
					1,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x54 + offset) * 127.0f),
					0,
					0
				);
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x4c + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x48 + offset))) {
			*(int*) ((char*) gm_AmbientCalls + 0x4c + offset) = tickOrOffset;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f +
						   *(float*) ((char*) gm_AmbientCalls + 0x3c + gm_AmbientLastSeason * 100)) {
				p = rand() % 10 < 5 ? "Wiehern_s" : "Schnauben_s";
				sb_PlayVoice(
					0,
					p,
					1,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x40 + gm_AmbientLastSeason * 100) * 127.0f),
					0,
					0
				);
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int*) ((char*) gm_AmbientCalls + 0x38 + offset)) >
			(unsigned) (rand() % 2000 + *(int*) ((char*) gm_AmbientCalls + 0x34 + offset))) {
			*(int*) ((char*) gm_AmbientCalls + 0x38 + offset) = tickOrOffset;
			offset = gm_AmbientLastSeason * 100;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f + *(float*) ((char*) gm_AmbientCalls + 0x28 + offset)) {
				sb_PlayVoice(
					0,
					"Gackern_s",
					rand() % *(int*) ((char*) gm_AmbientCalls + 0x30 + gm_AmbientLastSeason * 100) + 1,
					0x3f,
					(f * *(float*) ((char*) gm_AmbientCalls + 0x2c + offset) * 127.0f),
					0,
					0
				);
			}
		}
		if (snd_MarketAmbientVoice != 0 && gm_MarketEntity != 0) {
			i = *(int*) ((char*) gm_MarketEntity + 0x61);
			d3_TransformPoint(i, i + 0x4c, buf);
			i = ch_CountCharactersNear(0, 0, buf, 0x44610000) * 0x14;
			if (i >= 0x7f) {
				i = 0x7f;
			}
			d3snd_SetSourceVolume(snd_MarketAmbientVoice, i);
		}
	}
	else {
		metric = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
		if (gm_AmbientLastSeason != gm_GetSeason(&gm_GameTime)) {
			gm_AmbientLastSeason = gm_GetSeason(&gm_GameTime);
		}
		if (gm_AmbientSecondaryVoice != 0) {
			sprintf(
				&gm_AmbientLogBuf,
				"hpLocustsPerm stopped, reason: !(boden && snd_AmbientActive) ! Handlevalue is %x",
				gm_AmbientSecondaryVoice
			);
			sb_StopVoice(gm_AmbientSecondaryVoice, 0);
			*(int*) ((char*) gm_AmbientSecondaryVoice + 0x18) = 0;
			gm_AmbientSecondaryVoice = 0;
		}
		if (gm_AmbientPrimaryVoice != 0) {
			sprintf(
				&gm_AmbientLogBuf,
				"hpLocusts stopped, reason: !(boden && snd_AmbientActive) ! Handlevalue is %x",
				gm_AmbientPrimaryVoice
			);
			sb_StopVoice(gm_AmbientPrimaryVoice, 0);
			*(int*) ((char*) gm_AmbientPrimaryVoice + 0x18) = 0;
			gm_AmbientPrimaryVoice = 0;
		}
		tickOrOffset = gm_AmbientLastSeason * 100;
		*(int*) ((char*) gm_AmbientCalls + 0x10 + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x24 + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x4c + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x38 + tickOrOffset) = metric;
		*(int*) ((char*) gm_AmbientCalls + 0x60 + tickOrOffset) = metric;
	}
	if (d2_VisitedBuilding != 0 && d3snd_AmbientEnabled != 0) {
#define CAT (*(unsigned char*) offset)
		offset = (int) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned) *d2_VisitedBuilding];
		p = (unsigned char*) sv_SelectedBuilding;
		if (CAT == 0x16 && p != 0 && *(short*) p == 0x120) {
			if (msx_ActiveAmbientTrackIdx == 0) {
				msx_ActiveAmbientTrackIdx = msx_StartAmbientTrack("Athmos\\Athmo_Witshaus.mp3", 5);
				return;
			}
			fv = (float) (ch_CountCharacters(d3_CurrentContextIndex, 0) * 9);
			fv = flt_64 < fv ? flt_64 : fv;
			msx_SetTrackVolume(msx_ActiveAmbientTrackIdx, fv);
			return;
		}
		if (CAT != 0x12 && CAT != 0x14 && CAT != 8 && CAT != 0x15 && CAT != 0x0e) {
			if (CAT != 7 || p == 0 || *(short*) p != 0xf7) {
				goto label;
			}
			fv = (float) (ch_CountCharacters(d3_CurrentContextIndex, 0) * 6);
			fv = flt_64 < fv ? flt_64 : fv;
			if (msx_ActiveAmbientTrackIdx == 0) {
				msx_ActiveAmbientTrackIdx = msx_StartAmbientTrack("Athmos\\Athmo_Schreibstube.mp3", fv);
				return;
			}
			msx_SetTrackVolume(msx_ActiveAmbientTrackIdx, fv);
			return;
		}
		fv = (float) (ch_CountCharacters(d3_CurrentContextIndex, 0) * 6);
		fv = flt_64 < fv ? flt_64 : fv;
		if (msx_ActiveAmbientTrackIdx == 0) {
			if (*(int*) ((char*) d2_VisitedBuilding + 0x95) == -1) {
				return;
			}
			msx_ActiveAmbientTrackIdx = msx_StartAmbientTrack("Athmos\\Athmo_Handwerk.mp3", fv);
			return;
		}
		if (*(int*) ((char*) d2_VisitedBuilding + 0x95) == -1) {
			msx_StopAmbientTrack(msx_ActiveAmbientTrackIdx);
			msx_ActiveAmbientTrackIdx = 0;
			return;
		}
		msx_SetTrackVolume(msx_ActiveAmbientTrackIdx, fv);
		return;
	}
label:
	if (msx_ActiveAmbientTrackIdx == 0) {
		return;
	}
	msx_StopAmbientTrack(msx_ActiveAmbientTrackIdx);
	msx_ActiveAmbientTrackIdx = 0;
}
