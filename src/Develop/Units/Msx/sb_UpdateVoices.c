#include "Develop/DieGildeAddOn/game/game_data.h"
extern int sb_WaveDriver;
extern int sb_Voices;
extern int g_6b7e90;
extern int g_678de8;
extern int g_678dec;
extern volatile int gm_GameTicks;

extern int __cdecl msx_GetSampleStatus(int a0);
extern void __cdecl msx_SetSampleVolume(int a0, int a1);
extern void __cdecl msx_EndSample(int a0);
extern void __cdecl sb_StopVoice(void *a0, int a1);
extern void __cdecl sb_StartVoice(void *a0, int a1, int a2);

typedef struct
{
    int obj;
    int ptr04;
    int ptr08;
    int count0c;
    int start10;
    int flags14;
    int limit18;
    int stamp1c;
    int pad20;
    int speed24;
    int pad28;
    void (__cdecl *callback)(void *self);
} PART;

/* ADDRESS: GOLDTL 0x00422150 */
/* ADDRESS: GOLDDE 0x0041f010 */
void __cdecl sb_UpdateVoices(void)
{
    int now;
    PART *p;
    int i;
    unsigned int value;
    int dt;

    if (sb_WaveDriver == 0)
        return;
    if (g_6b7e90 == 0)
    {
        if (g_678de8 == 0)
            return;
        now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
        i = 0;
        if (sb_VoiceCount <= 0)
            return;
        do
        {
            p = (PART *)(sb_Voices + i * 0x30);
            if (p->ptr04 != 0)
            {
                if (p->flags14 & 0x10)
                {
                    *(int *)(p->ptr04 + 0x3c) = now;
                    p->ptr08 = now;
                }
                if (msx_GetSampleStatus(p->obj) == 4)
                {
                    if (p->flags14 & 3)
                    {
                        if ((unsigned int)(now - p->start10) < (unsigned int)g_678de8)
                        {
                            if (p->flags14 & 1)
                                msx_SetSampleVolume(p->obj, ((float)(unsigned int)(now - p->start10) / (unsigned int)g_678de8 * (unsigned int)p->speed24));
                            else
                                msx_SetSampleVolume(p->obj, ((float)(unsigned int)(p->start10 - now + g_678de8) / (unsigned int)g_678de8 * (unsigned int)p->speed24));
                        }
                        else if (p->flags14 & 2)
                        {
                            msx_EndSample(p->obj);
                            value = p->flags14 | 8;
                            *(volatile int *)&p->flags14 = value;
                            p->start10 = 0;
                            p->flags14 = p->flags14 & ~3;
                        }
                        else
                        {
                            msx_SetSampleVolume(p->obj, p->speed24);
                            p->flags14 = p->flags14 & ~3;
                            p->start10 = 0;
                        }
                    }
                }
                else if (p->limit18 != 0 && p->count0c != 1 && (p->flags14 & 0xe) == 0)
                {
                    if (p->stamp1c != 0)
                    {
                        if ((unsigned int)(p->stamp1c + p->limit18) <
                            (unsigned int)(gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks))
                        {
                            if (p->count0c != 0)
                                p->count0c--;
                            sb_StartVoice(p, 0, p->limit18);
                        }
                    }
                    else
                        p->stamp1c = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
                }
                else if (p->callback != 0)
                {
                    p->callback(p);
                    p->callback = 0;
                }
            }
            i++;
        } while (i < sb_VoiceCount);
    }
    else
    {
        now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
        i = 0;
        value = 1;
        if (sb_VoiceCount > 0)
        {
            do
            {
                p = (PART *)(sb_Voices + i * 0x30);
                if (p->ptr04 != 0 && msx_GetSampleStatus(p->obj) == 4)
                {
                    value = 0;
                    now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
                    if ((unsigned int)(now - p->start10) < (unsigned int)g_678dec)
                        msx_SetSampleVolume(p->obj,
                            ((float)(unsigned int)(now - p->start10) / (unsigned int)g_678dec * (unsigned int)p->speed24));
                    else
                        sb_StopVoice(p, 0);
                }
                i++;
            } while (i < sb_VoiceCount);
        }
        g_6b7e90 = value == 0 ? 1 : 0;
    }
}
