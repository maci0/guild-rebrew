/* Weather rain-sound tier handler: reads the rain counter at g_7e4538, picks
 * one of four intensity tiers, starts/stops the per-tier loop sounds and
 * returns the volume through the shared voice bank. */

extern int d3_CurrentFloor;
extern char d3snd_AmbientEnabled;
extern int g_772d3c;
extern int g_772d40;
extern volatile int gm_GameTicks;
extern char* d3_ActiveCamera;
extern int* d3_RainEffect;
extern int g_7747bc;
extern int* g_1005854;
extern int* g_100585c;
extern int* g_1005864;
extern int* g_100586c;
extern int* g_1005874;
extern int* g_100587c;
extern int* g_1005884;
extern int g_1005840;
extern int g_1005844;
extern int g_1005848;
extern short g_100584c;
extern short gm_GameTimeTailWord;
extern int gm_GameTime, gm_GameTimeHour, gm_GameTimeSliceDword;
float __cdecl d3_SampleAverageTerrainHeight(float* pos);
int __cdecl gm_GetSeason(int* p);
int* __cdecl sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol,
    int a, int b);
int __cdecl sb_SetVoiceVolume(int* voice, int vol);
void __cdecl sb_StopVoice(int* voice, int a2);
int __cdecl _ftol(void);
int __cdecl rand(void);

extern float g_664330;
extern float flt_1_0;
extern float g_662a18;
extern float g_664e80;
extern float g_664e88;
extern float d3snd_WindSoundVol;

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

#if defined(REBREW_GOLD)
#define d3snd_WIND_NAMES 0x602af0
#elif defined(REBREW_GOLDDE)
#define d3snd_WIND_NAMES 0x62bda8
#else
#define d3snd_WIND_NAMES 0x681758
#endif

/* The native probability and interval slots straddle the bound volume symbol. */
#define d3snd_WIND_PROB ((float*) ((unsigned int) &d3snd_WindSoundVol - 4))
#define d3snd_WIND_VOL (&d3snd_WindSoundVol)
#define d3snd_WIND_INT ((int*) ((unsigned int) &d3snd_WindSoundVol + 4))

/* ADDRESS: GOLDDE 0x004ae7f0 */
/* ADDRESS: GOLDTL 0x004c0cd0 */
void __cdecl d3snd_UpdateRainSoundTier(void)
{
    float d;
    float s;
    int count;
    float r;
    int scaled;
    int vol;
    int pick;

    if (d3_CurrentFloor != 0 && d3snd_AmbientEnabled != 0
        && g_772d3c == gm_GetSeason(&gm_GameTime)) {
        scaled = 0;
        d = *(float*) (d3_ActiveCamera + 0x50)
            - d3_SampleAverageTerrainHeight((float*) (d3_ActiveCamera + 0x4c));
        g_1005840 = gm_GameTime;
        g_1005844 = gm_GameTimeHour;
        g_1005848 = gm_GameTimeSliceDword;
        g_100584c = gm_GameTimeTailWord;
        if (d3_RainEffect != 0 && (count = *d3_RainEffect) != 0) {
            scaled = count * 8;
            if (count >= 999) {
                if (g_100586c == 0) {
                    vol = (int) (((dbl_2600 - d) * flt_889) / 2600.0f);
                    g_100586c = sb_PlayVoice((char*) g_7747bc, "StarkNah_l_01",
                        0, 0x3f, vol, 0, 0);
                } else {
                    vol = (int) (((dbl_2600 - d) * flt_889) / 2600.0f);
                    sb_SetVoiceVolume(g_100586c, vol);
                }
                if (g_1005884 == 0) {
                    g_1005884 = sb_PlayVoice((char*) g_7747bc, "StarkFern_l_01",
                        0, 0x3f, (int) ((d * flt_889) / 2600.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_1005884, (int) ((d * flt_889) / 2600.0f));
                }
                if (g_1005854 == 0) {
                    g_1005854 = sb_PlayVoice((char*) g_7747bc, "Tropfen_s",
                        0, 0x3f, vol, 0, 0x3e8);
                } else {
                    sb_SetVoiceVolume(g_1005854, vol);
                }
                if (g_1005864 != 0) {
                    sb_StopVoice(g_1005864, 0);
                    g_1005864 = 0;
                }
                if (g_100585c != 0) {
                    sb_StopVoice(g_100585c, 0);
                    g_100585c = 0;
                }
                if (g_100587c != 0) {
                    sb_StopVoice(g_100587c, 0);
                    g_100587c = 0;
                }
                if (g_1005874 != 0) {
                    sb_StopVoice(g_1005874, 0);
                    g_1005874 = 0;
                }
            } else if (count >= 499) {
                s = (float) (count - 0x1f3);
                if (g_100586c == 0) {
                    vol = (int) ((((dbl_2600 - d) * s) * flt_889) / 1300000.0f);
                    g_100586c = sb_PlayVoice((char*) g_7747bc, "StarkNah_l_01",
                        0, 0x3f, vol, 0, 0);
                } else {
                    vol = (int) ((((dbl_2600 - d) * s) * flt_889) / 1300000.0f);
                    sb_SetVoiceVolume(g_100586c, vol);
                }
                if (g_1005884 == 0) {
                    g_1005884 = sb_PlayVoice((char*) g_7747bc, "StarkFern_l_01",
                        0, 0x3f, (int) (((s * d) * flt_889) * flt_inv1300k), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_1005884,
                        (int) (((s * d) * flt_889) * flt_inv1300k));
                }
                r = flt_500 - s;
                if (g_1005864 == 0) {
                    g_1005864 = sb_PlayVoice((char*) g_7747bc, "MittelNah_l_01",
                        0, 0x3f, (int) ((((dbl_2600 - d) * r) * flt_889) / 1300000.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_1005864,
                        (int) ((((dbl_2600 - d) * r) * flt_889) / 1300000.0f));
                }
                if (g_100587c == 0) {
                    g_100587c = sb_PlayVoice((char*) g_7747bc, "MittelFern_l_01",
                        0, 0x3f, (int) (((r * d) * flt_889) / 1300000.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_100587c,
                        (int) (((r * d) * flt_889) / 1300000.0f));
                }
                if (g_1005854 == 0) {
                    g_1005854 = sb_PlayVoice((char*) g_7747bc, "Tropfen_s",
                        0, 0x3f, vol, 0, 0xa28);
                } else {
                    *(int*) ((char*) g_1005854 + 0x18) = 0x7d0;
                    sb_SetVoiceVolume(g_1005854, vol);
                }
                if (g_1005874 != 0) {
                    sb_StopVoice(g_1005874, 0);
                    g_1005874 = 0;
                }
                if (g_100585c != 0) {
                    sb_StopVoice(g_100585c, 0);
                    g_100585c = 0;
                }
            } else if (count >= 0x95) {
                s = (float) (count - 0x95);
                if (g_1005864 == 0) {
                    vol = (int) ((((dbl_2600 - d) * s) * flt_889) / 910000.0f);
                    g_1005864 = sb_PlayVoice((char*) g_7747bc, "MittelNah_l_01",
                        0, 0x3f, vol, 0, 0);
                } else {
                    vol = (int) ((((dbl_2600 - d) * s) * flt_889) / 910000.0f);
                    sb_SetVoiceVolume(g_1005864, vol);
                }
                if (g_100587c == 0) {
                    g_100587c = sb_PlayVoice((char*) g_7747bc, "MittelFern_l_01",
                        0, 0x3f, (int) (((s * d) * flt_889) / 910000.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_100587c,
                        (int) (((s * d) * flt_889) / 910000.0f));
                }
                r = flt_350 - s;
                if (g_100585c == 0) {
                    g_100585c = sb_PlayVoice((char*) g_7747bc, "LeichtNah_l_01",
                        0, 0x3f, (int) ((((dbl_2600 - d) * r) * flt_889) / 910000.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_100585c,
                        (int) ((((dbl_2600 - d) * r) * flt_889) / 910000.0f));
                }
                if (g_1005874 == 0) {
                    g_1005874 = sb_PlayVoice((char*) g_7747bc, "LeichtFern_l_01",
                        0, 0x3f, (int) (((r * d) * flt_889) / 910000.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_1005874,
                        (int) (((r * d) * flt_889) / 910000.0f));
                }
                if (g_1005854 == 0) {
                    g_1005854 = sb_PlayVoice((char*) g_7747bc, "Tropfen_s",
                        1, 0x3f, (int) (((dbl_2600 - d) * flt_889) / 2600.0f), 0, 0xbb8);
                } else {
                    *(int*) ((char*) g_1005854 + 0x18) = 0xbb8;
                    sb_SetVoiceVolume(g_1005854, vol);
                }
                if (g_1005884 != 0) {
                    sb_StopVoice(g_1005884, 0);
                    g_1005884 = 0;
                }
                if (g_100586c != 0) {
                    sb_StopVoice(g_100586c, 0);
                    g_100586c = 0;
                }
            } else {
                s = (float) count;
                if (g_100585c == 0) {
                    vol = (int) ((((dbl_2600 - d) * s) * flt_889) / 387400.0f);
                    g_100585c = sb_PlayVoice((char*) g_7747bc, "LeichtNah_l_01",
                        0, 0x3f, vol, 0, 0);
                } else {
                    vol = (int) ((((dbl_2600 - d) * s) * flt_889) / 387400.0f);
                    sb_SetVoiceVolume(g_100585c, vol);
                }
                if (g_1005874 == 0) {
                    g_1005874 = sb_PlayVoice((char*) g_7747bc, "LeichtFern_l_01",
                        0, 0x3f, (int) (((s * d) * flt_889) / 387400.0f), 0, 0);
                } else {
                    sb_SetVoiceVolume(g_1005874,
                        (int) (((s * d) * flt_889) / 387400.0f));
                }
                if (g_1005854 == 0) {
                    g_1005854 = sb_PlayVoice((char*) g_7747bc, "Tropfen_s",
                        0, 0x3f, vol, 0, 0xfa0);
                } else {
                    *(int*) ((char*) g_1005854 + 0x18) = 0xfa0;
                    sb_SetVoiceVolume(g_1005854, vol);
                }
                if (g_1005884 != 0) {
                    sb_StopVoice(g_1005884, 0);
                    g_1005884 = 0;
                }
                if (g_100586c != 0) {
                    sb_StopVoice(g_100586c, 0);
                    g_100586c = 0;
                }
                if (g_100587c != 0) {
                    sb_StopVoice(g_100587c, 0);
                    g_100587c = 0;
                }
                if (g_1005864 != 0) {
                    sb_StopVoice(g_1005864, 0);
                    g_1005864 = 0;
                }
            }
        } else {
            if (g_1005884 != 0) {
                sb_StopVoice(g_1005884, 0);
                g_1005884 = 0;
            }
            if (g_100586c != 0) {
                sb_StopVoice(g_100586c, 0);
                g_100586c = 0;
            }
            if (g_100587c != 0) {
                sb_StopVoice(g_100587c, 0);
                g_100587c = 0;
            }
            if (g_1005864 != 0) {
                sb_StopVoice(g_1005864, 0);
                g_1005864 = 0;
            }
            if (g_1005874 != 0) {
                sb_StopVoice(g_1005874, 0);
                g_1005874 = 0;
            }
            if (g_100585c != 0) {
                sb_StopVoice(g_100585c, 0);
                g_100585c = 0;
            }
            if (g_1005854 != 0) {
                sb_StopVoice(g_1005854, 0);
                g_1005854 = 0;
            }
        }
        if (d3_CurrentFloor != 0 && d3snd_AmbientEnabled != 0
            && (unsigned int) ((gm_GameTicks
                        + gm_GameTicks * 2) * 4
                    - g_772d40 + scaled + gm_GameTicks)
                >= (unsigned int) d3snd_WIND_INT[g_772d3c * 3]) {
            g_772d40 = (gm_GameTicks
                    + gm_GameTicks * 2) * 4
                + gm_GameTicks;
            if (d3snd_WIND_PROB[g_772d3c * 3]
                    + (float) rand() * flt_inv32768
                > flt_1) {
                pick = 0;
                if (scaled > 0x28a) {
                    pick = rand() % 3;
                } else if (scaled > 0xfa) {
                    pick = rand() % 2;
                }
                sb_PlayVoice(0, (char*) (d3snd_WIND_NAMES + pick * 0x32), 1, 0x3f,
                    (d3snd_WIND_VOL[g_772d3c * 3] * flt_127),
                    0, 0);
            }
        }
    } else {
        g_772d3c = gm_GetSeason(&gm_GameTime);
        if (g_1005884 != 0) {
            sb_StopVoice(g_1005884, 0);
            g_1005884 = 0;
        }
        if (g_100586c != 0) {
            sb_StopVoice(g_100586c, 0);
            g_100586c = 0;
        }
        if (g_100587c != 0) {
            sb_StopVoice(g_100587c, 0);
            g_100587c = 0;
        }
        if (g_1005864 != 0) {
            sb_StopVoice(g_1005864, 0);
            g_1005864 = 0;
        }
        if (g_1005874 != 0) {
            sb_StopVoice(g_1005874, 0);
            g_1005874 = 0;
        }
        if (g_100585c != 0) {
            sb_StopVoice(g_100585c, 0);
            g_100585c = 0;
        }
        if (g_1005854 != 0) {
            sb_StopVoice(g_1005854, 0);
            g_1005854 = 0;
        }
    }
}
