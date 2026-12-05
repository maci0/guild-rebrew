#include "Develop/DieGildeAddOn/game/spiel.h"

extern int gm_GetLawEntry(int idx, void* dst);
extern int ai_ComputeBaseActionScore(unsigned int* a0, unsigned int* a1,
    unsigned int a2, unsigned char* a3, unsigned int a4, unsigned int a5,
    unsigned int a6);
extern int ai_ComputeActionScore(unsigned int* a0, unsigned int* a1,
    unsigned int a2, unsigned char* a3, void* rec);

/* ADDRESS: GOLDTL 0x004995b0 */
/* ADDRESS: GOLDDE 0x00487ff0 */
int ai_ScoreVerpruegeln(unsigned int* outFirst, unsigned int* outSecond, unsigned int methodIndex,
    unsigned char* entity, unsigned int extra1, unsigned int extra2, unsigned int extra3)
{
    int actionDef[9];

    *outFirst = 0;
    *outSecond = 0;
    gm_GetLawEntry(0x15, actionDef);
    if (actionDef[6] && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
        return ai_ComputeActionScore(outFirst, outSecond, methodIndex, entity, actionDef);
    }
    return ai_ComputeBaseActionScore(outFirst, outSecond, methodIndex, entity, extra1, extra2, extra3);
}
