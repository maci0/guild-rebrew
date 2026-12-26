/* Start values of the d3 variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"

const float d3_TwoPi = 6.2831855f;

/* Flag bits, fill mode and, in Gold, the largest mip filter (D3D_RENDER_OPTIONS). */
#ifdef REBREW_GOLD
int d3_DefaultRenderStateFlags[3] = {350, 3, 2};
#else
int d3_DefaultRenderStateFlags[2] = {7, 3};
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

char d3_DebugMouseAxisXEnabled = 1;
char d3_DebugMouseAxisYEnabled = 1;
#endif
