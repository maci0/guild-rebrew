/* Inferred function/type names and unit. Native options and frames are only
 * partly initialized; untouched bytes remain unknown. Globals are declaration views. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object_anim.h"
#include "Develop/Units/d3/d3_camera.h"

/* ADDRESS: GOLDTL 0x00412d30 */
int StartObjectTransformAnimation(char* objekt, float x, float y, float z,
                                         float rx, float ry, float rz, int parameter)
{
    D3_OBJ_ANIM_FRAME frames[2];
    D3_OBJ_ANIM_FLAGS flags;
    int ergebnis;

    if (d3_CameraAnimating != 0 && objekt == d3_ActiveCamera) {
        return 0;
    }
    flags.bit_1_4 = 1;
    flags.bit_1_2 = 1;
    flags.bit_8_1 = 1;
    flags.bit_1_3 = 0;
    flags.bit_1_0 = 0;
    frames[0].unbekannt_000 = parameter;
    frames[1].drehung[0] = rx;
    frames[1].drehung[1] = ry;
    frames[1].drehung[2] = rz;
    frames[1].position[0] = x;
    frames[1].position[1] = y;
    frames[1].position[2] = z;
    frames[0].drehung[0] = 0.0f;
    frames[0].drehung[1] = 0.0f;
    frames[0].drehung[2] = 0.0f;
    frames[0].position[0] = 0.0f;
    frames[0].position[1] = 0.0f;
    frames[0].position[2] = 0.0f;
    ergebnis = d3_CreateObjectAnimation(objekt, flags, 2, frames);
    if (objekt == d3_ActiveCamera) {
        d3_CameraAnimating = 1;
        d3_ActiveCameraAnimation = ergebnis;
    }
    return 1;
}
