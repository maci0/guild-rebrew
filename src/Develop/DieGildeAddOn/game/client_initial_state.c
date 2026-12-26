/* Start values of the game variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_cursor.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"

#ifdef REBREW_GOLD
unsigned char d2_DirectDrawModeFlag = 1;
int d2_PixelFormatCode = 655;
#endif

#ifdef REBREW_GOLDDETL
int ch_MorphFrameValue = -1;
#endif
