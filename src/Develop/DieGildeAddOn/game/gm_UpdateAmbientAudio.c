#include "Develop/Units/d3/d3_object.h"
extern int gm_GetSeason(int *p);
extern int *sb_PlayVoice(char *bank, char *name, int loop, int pan, int vol,
    int a, int b);
extern void sb_SetVoiceVolume(int *voice, int vol);
extern void sb_StopVoice(int *voice, int flag);
extern void sprintf();
extern int rand(void);
extern int ch_CountCharacters(int a, int b);
extern int ch_CountCharactersNear(int a, int b, char *buf, int d);
extern void d3_TransformPoint(int a, int b, char *buf);
extern void d3snd_SetSourceVolume(int a, int b);
extern int msx_SetTrackVolume(int handle, int value);
extern int msx_StartAmbientTrack(char *name, int value);
extern void msx_StopAmbientTrack(int handle);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern int gm_GameTime;
extern char *d3_CurrentFloor;
extern unsigned char d3snd_AmbientEnabled;
extern volatile int gm_GameTicks;
extern int d3_CurrentContextIndex;
extern char *d3_ActiveCamera;
extern int gm_AmbientLastSeason;
extern int *gm_AmbientPrimaryVoice;
extern int *gm_AmbientSecondaryVoice;
extern int msx_ActiveAmbientTrackIdx;
extern int snd_MarketAmbientVoice;
extern unsigned char *d2_VisitedBuilding;
extern short *sv_SelectedBuilding;
extern int *gm_MarketEntity;
extern int *d3_RainEffect;
extern unsigned char *lpGebaeudePROT;
extern char gm_AmbientLogBuf;

extern float flt_inv_32767;


extern char s_689e18[];
extern char s_689e68[];
extern char s_689dfc[];
extern char s_689ddc[];
extern char s_689dc0[];
extern char s_689f48[];
extern char s_689ee8[];
extern char s_689fac[];
extern char s_68a0d0[];
extern char s_68a0c4[];
extern char s_68a09c[];
extern char s_689ff0[];
extern char s_68a03c[];
extern char s_68a070[];
extern char s_689ee0[];
extern char s_689ed4[];
extern char s_689ec8[];
extern char s_689ebc[];
extern char s_68a124[];

#define flt_64 (64.0f)
#define flt_time_scale (0.0005f)

#if defined(REBREW_GOLDDE)
#define AMBIENT_68184C 0x62be9c
#define AMBIENT_681850 0x62bea0
#define AMBIENT_681854 0x62bea4
#define AMBIENT_681858 0x62bea8
#define AMBIENT_68185C 0x62beac
#define AMBIENT_681860 0x62beb0
#define AMBIENT_681868 0x62beb8
#define AMBIENT_68186C 0x62bebc
#define AMBIENT_681874 0x62bec4
#define AMBIENT_68187C 0x62becc
#define AMBIENT_681880 0x62bed0
#else
#define AMBIENT_68184C 0x68184c
#define AMBIENT_681850 0x681850
#define AMBIENT_681854 0x681854
#define AMBIENT_681858 0x681858
#define AMBIENT_68185C 0x68185c
#define AMBIENT_681860 0x681860
#define AMBIENT_681868 0x681868
#define AMBIENT_68186C 0x68186c
#define AMBIENT_681874 0x681874
#define AMBIENT_68187C 0x68187c
#define AMBIENT_681880 0x681880
#endif

/* ADDRESS: GOLDTL 0x004c16c0 */
/* ADDRESS: GOLDDE 0x004af1e0 */
int gm_UpdateAmbientAudio(void)
{
	char buf[16];
	int tickOrOffset;
	int metric;
	int offset;
	int i;
	float f;
	float fv;
	unsigned char c;
	unsigned char *p;

	if (d3_CurrentFloor != 0 && d3snd_AmbientEnabled != 0) {
		metric = 0;
		tickOrOffset = (gm_GameTicks + gm_GameTicks * 2) * 4
		    + gm_GameTicks;
		if (gm_AmbientLastSeason != gm_GetSeason(&gm_GameTime)) {
			gm_AmbientLastSeason = gm_GetSeason(&gm_GameTime);
			if (gm_AmbientPrimaryVoice != 0) {
				sb_StopVoice(gm_AmbientPrimaryVoice, 0);
				*(int *) ((char *) gm_AmbientPrimaryVoice + 0x18) = 0;
				gm_AmbientPrimaryVoice = 0;
			}
			if (gm_AmbientSecondaryVoice != 0) {
				sb_StopVoice(gm_AmbientSecondaryVoice, 0);
				*(int *) ((char *) gm_AmbientSecondaryVoice + 0x18) = 0;
				gm_AmbientSecondaryVoice = 0;
			}
		}
		f = (2000.0f - *(float *) (d3_ActiveCamera + 0x50)
		    - d3_SampleAverageTerrainHeight((float *) (d3_ActiveCamera + 0x4c))) * flt_time_scale;
		if (d3_RainEffect != 0) {
			metric = *d3_RainEffect;
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int *) (offset + 0x681830)) >
		    (unsigned) (rand() % 2000 + *(int *) (offset + 0x68182c))) {
			if (metric < 0x15e) {
				*(int *) (offset + 0x681830) = tickOrOffset;
				offset = gm_AmbientLastSeason * 100;
				if (1.0f < (float) rand() * 3.0518509447574615e-05f
				    + *(float *) (offset + 0x681820)) {
					sb_PlayVoice(0, s_68a124,
					    rand() % *(int *) (gm_AmbientLastSeason * 100 + 0x681828) + 1,
					    0x3f,
					    ((*(float *) (offset + 0x681824)) * 127.0f),
					    0, 0);
				}
				if (rand() % 10 > 6) {
					sb_PlayVoice(0, s_68a124,
					    rand() % *(int *) (gm_AmbientLastSeason * 100 + 0x681828) + 1,
					    0x3f,
					    (*(float *) (gm_AmbientLastSeason * 100 + 0x681824) * 127.0f),
					    0, 0);
				}
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (tickOrOffset - *(int *) (offset + 0x681844)) <=
		    (unsigned) (rand() % 2000 + *(int *) (offset + 0x681840)) || metric >= 100) {
			if (metric > 0x64 || gm_AmbientLastSeason == 3) {
				if (gm_AmbientSecondaryVoice != 0) {
					sprintf(&gm_AmbientLogBuf, s_689f48, gm_AmbientSecondaryVoice);
					sb_StopVoice(gm_AmbientSecondaryVoice, 0);
					gm_AmbientSecondaryVoice = 0;
					*(int *) ((char *) gm_AmbientSecondaryVoice + 0x18) = 0; /* stores through the just-cleared pointer, as in the original */
				}
				if (gm_AmbientPrimaryVoice != 0) {
					sprintf(&gm_AmbientLogBuf, s_689ee8, gm_AmbientPrimaryVoice);
					sb_StopVoice(gm_AmbientPrimaryVoice, 0);
					*(int *) ((char *) gm_AmbientPrimaryVoice + 0x18) = 0;
					gm_AmbientPrimaryVoice = 0;
				}
			}
			else {
				sprintf(&gm_AmbientLogBuf, s_689fac, gm_AmbientPrimaryVoice, gm_AmbientSecondaryVoice);
				if (gm_AmbientSecondaryVoice != 0) {
					sb_SetVoiceVolume(gm_AmbientSecondaryVoice,
					    (int) (f * *(float *) (gm_AmbientLastSeason * 100 + 0x681838)
						* 127.0f) >> 1);
				}
				if (gm_AmbientPrimaryVoice != 0) {
					sb_SetVoiceVolume(gm_AmbientPrimaryVoice,
					    (int) (f * *(float *) (gm_AmbientLastSeason * 100 + 0x681838)
						* 127.0f) >> 1);
				}
			}
		}
		else {
			*(int *) (offset + 0x681844) = tickOrOffset;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f
			    + *(float *) (gm_AmbientLastSeason * 100 + 0x681834)) {
				if (gm_AmbientPrimaryVoice != 0) {
					i = *(int *) ((char *) gm_AmbientPrimaryVoice + 0xc);
					if (i > 2) {
						goto join;
					}
				}
				else {
					i = 0;
				}
				sprintf(&gm_AmbientLogBuf, s_68a0d0, gm_AmbientPrimaryVoice, i);
				gm_AmbientPrimaryVoice = sb_PlayVoice(0, s_68a0c4,
				    rand() % *(int *) (gm_AmbientLastSeason * 100 + 0x68183c) + 2,
				    0x3f,
				    (f * *(float *) (gm_AmbientLastSeason * 100 + 0x681838)
					* 127.0f),
				    0, 0);
				sprintf(&gm_AmbientLogBuf, s_68a09c, gm_AmbientPrimaryVoice);
			}
join:
			if (gm_AmbientLastSeason == 1) {
				if (gm_AmbientSecondaryVoice == 0) {
					gm_AmbientSecondaryVoice = sb_PlayVoice(0, s_68a0c4, 0, 0x3f,
					    (int) (*(float *) (gm_AmbientLastSeason * 100 + 0x681838) * f
						* 127.0f) >> 1, 0, 0);
					sprintf(&gm_AmbientLogBuf, s_68a070, gm_AmbientSecondaryVoice);
				}
				else {
					sb_SetVoiceVolume(gm_AmbientSecondaryVoice,
					    (int) (*(float *) (gm_AmbientLastSeason * 100 + 0x681838) * f
						* 127.0f) >> 1);
					sprintf(&gm_AmbientLogBuf, s_68a03c, gm_AmbientSecondaryVoice);
				}
			}
			else if (gm_AmbientSecondaryVoice != 0) {
				sprintf(&gm_AmbientLogBuf, s_689ff0, gm_AmbientSecondaryVoice);
				sb_StopVoice(gm_AmbientSecondaryVoice, 0);
				gm_AmbientSecondaryVoice = 0;
				*(int *) ((char *) gm_AmbientSecondaryVoice + 0x18) = 0; /* stores through the just-cleared pointer, as in the original */
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (rand() % 2000 + *(int *) (offset + AMBIENT_68187C)) <
		    (unsigned) (tickOrOffset - *(int *) (offset + AMBIENT_681880))) {
			*(int *) (offset + AMBIENT_681880) = tickOrOffset;
			offset = gm_AmbientLastSeason * 100;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f
			    + *(float *) (offset + 0x681820)) {
				sb_PlayVoice(0, s_689ee0, 1, 0x3f,
				    (f * *(float *) (offset + AMBIENT_681874) * 127.0f),
				    0, 0);
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (rand() % 2000 + *(int *) (offset + AMBIENT_681868)) <
		    (unsigned) (tickOrOffset - *(int *) (offset + AMBIENT_68186C))) {
			*(int *) (offset + AMBIENT_68186C) = tickOrOffset;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f
			    + *(float *) (gm_AmbientLastSeason * 100 + AMBIENT_68185C)) {
				p = s_689ed4;
				if (rand() % 10 >= 5) {
					p = s_689ec8;
				}
				sb_PlayVoice(0, p, 1, 0x3f,
				    (f * *(float *) (gm_AmbientLastSeason * 100 + AMBIENT_681860)
					* 127.0f), 0, 0);
			}
		}
		offset = gm_AmbientLastSeason * 100;
		if ((unsigned) (rand() % 2000 + *(int *) (offset + AMBIENT_681854)) <
		    (unsigned) (tickOrOffset - *(int *) (offset + AMBIENT_681858))) {
			*(int *) (offset + AMBIENT_681858) = tickOrOffset;
			offset = gm_AmbientLastSeason * 100;
			if (1.0f < (float) rand() * 3.0518509447574615e-05f
			    + *(float *) (offset + 0x681848)) {
				sb_PlayVoice(0, s_689ebc,
				    rand() % *(int *) (gm_AmbientLastSeason * 100 + AMBIENT_681850) + 1,
				    0x3f,
				    (f * *(float *) (offset + AMBIENT_68184C)
					* 127.0f), 0, 0);
			}
		}
		if (snd_MarketAmbientVoice != 0 && gm_MarketEntity != 0) {
			i = *(int *) ((char *) gm_MarketEntity + 0x61);
			d3_TransformPoint(i, i + 0x4c, buf);
			i = ch_CountCharactersNear(0, 0, buf, 0x44610000) * 0x14;
			if (i >= 0x7f) {
				i = 0x7f;
			}
			d3snd_SetSourceVolume(snd_MarketAmbientVoice, i);
		}
	}
	else {
		metric = (gm_GameTicks + gm_GameTicks * 2) * 4
		    + gm_GameTicks;
		if (gm_AmbientLastSeason != gm_GetSeason(&gm_GameTime)) {
			gm_AmbientLastSeason = gm_GetSeason(&gm_GameTime);
		}
		if (gm_AmbientSecondaryVoice != 0) {
			sprintf(&gm_AmbientLogBuf, s_689e68, gm_AmbientSecondaryVoice);
			sb_StopVoice(gm_AmbientSecondaryVoice, 0);
			*(int *) ((char *) gm_AmbientSecondaryVoice + 0x18) = 0;
			gm_AmbientSecondaryVoice = 0;
		}
		if (gm_AmbientPrimaryVoice != 0) {
			sprintf(&gm_AmbientLogBuf, s_689e18, gm_AmbientPrimaryVoice);
			sb_StopVoice(gm_AmbientPrimaryVoice, 0);
			*(int *) ((char *) gm_AmbientPrimaryVoice + 0x18) = 0;
			gm_AmbientPrimaryVoice = 0;
		}
		tickOrOffset = gm_AmbientLastSeason * 100;
		*(int *) (tickOrOffset + 0x681830) = metric;
		*(int *) (tickOrOffset + 0x681844) = metric;
		*(int *) (tickOrOffset + AMBIENT_68186C) = metric;
		*(int *) (tickOrOffset + AMBIENT_681858) = metric;
		*(int *) (tickOrOffset + AMBIENT_681880) = metric;
	}
	if (d2_VisitedBuilding != 0 && d3snd_AmbientEnabled != 0) {
		c = ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(unsigned) *d2_VisitedBuilding].category;
		if (c == 0x16 && sv_SelectedBuilding != 0 && *sv_SelectedBuilding == 0x120) {
			if (msx_ActiveAmbientTrackIdx == 0) {
				i = msx_StartAmbientTrack(s_689dfc, 5);
				msx_ActiveAmbientTrackIdx = i;
				return i;
			}
			i = ch_CountCharacters(d3_CurrentContextIndex, 0) * 9;
			fv = flt_64 < (float) i ? flt_64 : (float) i;
			return msx_SetTrackVolume(msx_ActiveAmbientTrackIdx, fv);
		}
		if (c != 0x12 && c != 0x14 && c != 8 && c != 0x15 && c != 0x0e) {
			if (c != 7 || sv_SelectedBuilding == 0 || *sv_SelectedBuilding != 0xf7) {
				goto label;
			}
			i = ch_CountCharacters(d3_CurrentContextIndex, 0) * 6;
			fv = flt_64 < (float) i ? flt_64 : (float) i;
			if (msx_ActiveAmbientTrackIdx == 0) {
				i = msx_StartAmbientTrack(s_689ddc, 5);
				msx_ActiveAmbientTrackIdx = i;
				return i;
			}
			return msx_SetTrackVolume(msx_ActiveAmbientTrackIdx, fv);
		}
		i = ch_CountCharacters(d3_CurrentContextIndex, 0) * 6;
		fv = flt_64 < (float) i ? flt_64 : (float) i;
		if (msx_ActiveAmbientTrackIdx == 0) {
			if (*(int *) ((char *) d2_VisitedBuilding + 0x95) == -1) {
				return 0;
			}
			i = msx_StartAmbientTrack(s_689dc0, fv);
			msx_ActiveAmbientTrackIdx = i;
			return i;
		}
		if (*(int *) ((char *) d2_VisitedBuilding + 0x95) == -1) {
			msx_StopAmbientTrack(msx_ActiveAmbientTrackIdx);
			msx_ActiveAmbientTrackIdx = 0;
			return 0;
		}
		return msx_SetTrackVolume(msx_ActiveAmbientTrackIdx, fv);
	}
label:
	if (msx_ActiveAmbientTrackIdx == 0) {
		return 0;
	}
	msx_StopAmbientTrack(msx_ActiveAmbientTrackIdx);
	msx_ActiveAmbientTrackIdx = 0;
	return 0;
}
