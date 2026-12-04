#include <string.h>
#include "game_data.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/DieGildeAddOn/game/weapon_spec.h"
WEAPON_SPEC* __cdecl gm_GetEquippedCombatGear(char*);
int __cdecl d3sm_GetObjectSuperMap(char*);
float __cdecl gm_CalcEntityFlatDistance(char*, unsigned int);
unsigned short* __cdecl gm_FindEntityActiveItem(char*);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldValue(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);
unsigned int __cdecl cut_RandMod(unsigned int);
void __cdecl d3_ScheduleActionTimer(char*, int, int);
int __cdecl d3snd_QueueSound(int, int, char*, int, int);
void* __cdecl sb_PlayVoice(char*, char*, int, int, int, int, int);
int __cdecl cut_HandleUnitDefeat(char*);
int* __cdecl d3_SpawnBlutEffect(int, int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
extern int cut_AttackerPainSampleBank;
extern int cut_DefenderPainSampleBank;
extern char str_Daneben_s[10];
extern char str_K_C2C_SCHMERZ[15];
extern char str_Schmerzschrei[14];
extern char str_Treffer[8];
extern char str_kampf_ausweichen_seite[23];
extern char str_kampf_stich_abwehr[19];
extern char str_schuss_s[9];
char* __cdecl ch_NewAnimationAction(int, char*, int, float);
int __cdecl io_FormatTextBuffer(void*, ...);
void __cdecl d2_ShowStatusBanner(char*);

/* Message-dialog handler: look up the topic text and the current page, pick
   the reply text by message kind, then lay out the portrait, the speaker and
   the page counter. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4c18a0: addresses read from its body (D18) */
#define ADDR_772ECC 0x71c1ec
#define ADDR_772EC8 0x71c1e8
#define ADDR_772ED0 0x71c1f0
#else
#define ADDR_772ECC 0x772ecc
#define ADDR_772EC8 0x772ec8
#define ADDR_772ED0 0x772ed0
#endif
/* ADDRESS: GOLDTL 0x004d4950 */
/* ADDRESS: GOLDDE 0x004c18a0 */
void __cdecl gm_ResolveDuelHit(int ctx)
{
    char* v3;
    unsigned short* v4;
    WEAPON_SPEC* v7;
    WEAPON_SPEC* v9;
    int v5;
    int v22;
    char animations[2][0x20] = { "kampf/arm_greifen", "kampf/bauch_greifen" };
    char message[0x100];
    int v8;
    int r;

    v3 = *(char**) (ctx + 0x180);
    v4 = *(unsigned short**) (ctx + 0x17c);
    v22 = *(int*) (ctx + 0x184);
    v5 = 1;
    v9 = gm_GetEquippedCombatGear((char*) v4);
    v7 = gm_GetEquippedCombatGear(v3);
    d3sm_GetObjectSuperMap((char*) *(int*) ((char*) v4 + 0x184));
    if (!v7 ||
        v7->f_c <
            gm_CalcEntityFlatDistance(v3,
                         *(unsigned int*) (*(int*) ((char*) v4 + 0x184) + 0x34))) {
        v22 = 0;
        v5 = 0;
    }
    if (*(int*)((char*)cut_ActivePlayerEntity + 4) == g_68b79c &&
        (v7->f_58 == 1 || v7->f_58 == 2)) {
        v8 = (int) gm_FindEntityActiveItem(v3);
        if (v8) {
            int v11;
            v11 = -1;
            cm_BeginPacketFieldDelta((char*) v8, *(int*) (v8 + 2));
            cm_AppendPacketFieldValue(4, 1, (v8 - (int)cm_PacketDeltaBase) + 0x20, &v11);
            cm_RequestChangeAttribute();
        }
    }
    if (v22) {
        r = cut_RandMod(10);
        if ((int) cut_CombatDefenderEntity == *(int*) ((char*) v4 + 0x16c)) {
            d3_ScheduleActionTimer((char*) v4, v22, 1);
        } else {
            d3_ScheduleActionTimer((char*) v4, v22, 2);
        }
        if (r > 8) {
            if (*(int*) (ctx + 0x188) != *(int*) ((int)cut_CombatDefenderEntity + 4)) {
                d3snd_QueueSound(*v4, cut_AttackerPainSampleBank, str_K_C2C_SCHMERZ, -1, 500);
            } else {
                d3snd_QueueSound(*v4, cut_DefenderPainSampleBank, str_K_C2C_SCHMERZ, -1, 500);
            }
        } else if (r > 5) {
            sb_PlayVoice((char*) 0, str_Schmerzschrei, 1, 0x3f, 0x7f, 0, 0);
        }
    }
    if (!*((char*) v4 + 8)) {
        return;
    }
    if (!v3[8]) {
        return;
    }
    if (!v5) {
        return;
    }
    if (v7->f_0 == 0x156 || v7->f_0 == 0x158) {
        if (v22) {
            sb_PlayVoice(0, str_Treffer, 1, 0x3f, 0x7f, 0, 0);
        } else {
            sb_PlayVoice(*(char**) ADDR_772ED0, str_Daneben_s, 1, 0x3f, 0x7f, 0, 0);
        }
    } else if (v7->f_0 == 0x154 || v7->f_0 == 0x16e || v7->f_0 == 0x172) {
        if (v22) {
            sb_PlayVoice(0, str_Treffer, 1, 0x3f, 0x7f, 0, 0);
        } else {
            sb_PlayVoice(*(char**) ADDR_772EC8, str_Daneben_s, 1, 0x3f, 0x7f, 0, 0);
        }
    } else if (v7->f_0 == 0x15e) {
        sb_PlayVoice(*(char**) ADDR_772ECC, str_schuss_s, 1, 0x3f, 0x7f, 0, 0);
    } else {
        if (v7->f_0 == 0x160) {
            if (!v22) goto draw;
        } else if (v7->f_0) {
            goto draw;
        }
        sb_PlayVoice(0, str_Treffer, 1, 0x3f, 0x7f, 0, 0);
    }
draw:
    if (cut_HandleUnitDefeat((char*) v4)) {
        return;
    }
    if (v22) {
        d3_SpawnBlutEffect(*(unsigned int*) (*(int*) ((char*) v4 + 0x184) + 0x34),
                     0x40, 0x3e800000, 0x3dcccccd, 0x3e0f5c29, 0x425c0000);
        v8 = *(int*) (*(int*)((char*)v4 + 0x184) + 0x128);
        if (!v8 || *(char*) (v8 + 9) == ';') {
            ch_CancelActionQueue((char*) *(int*) ((char*) v4 + 0x184));
            ch_NewAnimationAction(*(unsigned int*) ((char*) v4 + 0x184),
                         animations[cut_RandMod(2)], 1, 1.4f);
        }
        if (v7->f_0 == 0x16e) {
            *((char*) v4 + 8) = 4;
            io_FormatTextBuffer(message, 0x1188, v9->f_54, *v4);
            d2_ShowStatusBanner(message);
            return;
        }
    } else {
        v8 = *(int*) (*(int*)((char*)v4 + 0x184) + 0x128);
        if (!v8 || *(char*) (v8 + 9) == ';') {
            ch_CancelActionQueue((char*) *(int*) ((char*) v4 + 0x184));
            if (v7->f_0 != 0x15e && v7->f_0 != 0x160) {
                ch_NewAnimationAction(*(unsigned int*) ((char*) v4 + 0x184),
                             str_kampf_stich_abwehr, 1, 1.4f);
                return;
            }
            ch_NewAnimationAction(*(unsigned int*) ((char*) v4 + 0x184),
                         str_kampf_ausweichen_seite, 1, 1.4f);
            return;
        }
    }
}
