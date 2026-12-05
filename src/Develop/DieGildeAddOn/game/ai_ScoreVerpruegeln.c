#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/DieGildeAddOn/game/game_law.h"

/* ADDRESS: GOLDTL 0x004995b0 */
/* ADDRESS: GOLDDE 0x00487ff0 */
int ai_ScoreVerpruegeln(float* outFirst, float* outSecond, int methodIndex,
    unsigned char* entity, int extra, int* firstResult, int* secondResult)
{
    int actionDef[9];

    *outFirst = 0.0f;
    *outSecond = 0.0f;
    gm_GetLawEntry(0x15, actionDef);
    if (actionDef[6] && (entity[2] != 5 || !(entity[0x1c8] & 2))) {
        return ai_ComputeActionScore(outFirst, outSecond, methodIndex, (char*) entity, actionDef);
    }
    return ai_ComputeBaseActionScore(outFirst, outSecond, methodIndex, entity,
        extra, firstResult, secondResult);
}
