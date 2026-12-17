extern int d3_RainEffect;
extern int d3_SnowEffect;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeMinute;
extern int g_7e4408[];
extern int gm_SnowProbability[];
extern int g_7e4468;
extern int g_7e446c;
extern volatile int gm_GameTicks;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char* SonnenstrahlenObjekt;
extern int d3_LastStormHour;
extern int d3snd_ThunderSampleBank;
extern float d3snd_AmbientVolumeScale;
extern float flt_127_0;
extern char str_DonnerMittel_s[];

void d3_RenderRainLines(int);
void d3_RenderSnowLines(int);
unsigned short gm_RandomMod(int);
int sb_PlayVoice(int, char*, int, int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/sonnenstrahlen.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0051ea40 */
void d3_UpdateLightningAndThunder(void)
{
	if (d3_RainEffect != 0) {
		d3_RenderRainLines(d3_RainEffect);
	}
	if (d3_SnowEffect != 0) {
		d3_RenderSnowLines(d3_SnowEffect);
	}
	if (g_7e4408[(unsigned short) (*(int*) &gm_GameTimeHour)] != 0) {
		if (gm_RandomMod(300) == 0 ||
			(g_7e4408[(unsigned short) (*(int*) &gm_GameTimeHour)] == 3 && gm_RandomMod(100) == 0)) {
			g_7e4468 = gm_GameTicks;
			g_7e446c = gm_RandomMod(8) + 8;
			sb_PlayVoice(
				d3snd_ThunderSampleBank,
				str_DonnerMittel_s,
				1,
				0x3f,
				(flt_127_0 * d3snd_AmbientVolumeScale),
				0,
				0
			);
		}
	}
	if (d3_CurrentContextIndex == 0) {
		if ((unsigned short) (*(int*) &gm_GameTimeHour) >= 0xb && (unsigned short) (*(int*) &gm_GameTimeHour) <= 0x11 &&
			gm_SnowProbability[(unsigned short) (*(int*) &gm_GameTimeHour)] != 0 &&
			gm_SnowProbability[(unsigned short) (*(int*) &gm_GameTimeHour) + 1] == 0 && gm_GameTimeMinute > 0x1e) {
			if (gm_RandomMod(0x80) > 0x60 && (*(int*) &SonnenstrahlenObjekt) == 0) {
				CreateSonnenstrahlen();
			}
			d3_LastStormHour = (unsigned short) (*(int*) &gm_GameTimeHour);
		}
		if (d3_LastStormHour != -1 && (unsigned short) (*(int*) &gm_GameTimeHour) > d3_LastStormHour &&
			gm_GameTimeMinute > 0x1e) {
			if ((*(int*) &SonnenstrahlenObjekt) != 0) {
				StopSonnenstrahlen(SonnenstrahlenObjekt, 1);
			}
			d3_LastStormHour = -1;
		}
	}
}
