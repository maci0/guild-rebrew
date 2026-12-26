/* Start values of the game variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_cursor.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"

float gm_PregnancyAgeWeights[6] = {0.2400154f, 0.2222f, 0.125f, 0.05555f, 0.01385f};

int main_LanguageId = 65535;
float main_FrameRate = 30.0f;
int main_FrameCounter = 30;
char cut_CameraUpdateEnabled = 1;
int sv_HoverCursorX = -1;
int sv_HoverCursorY = -1;
int ch_UpdateCharactersEnabled = 1;

#ifdef REBREW_GOLD

unsigned char d2_DirectDrawModeFlag = 1;
int d2_PixelFormatCode = 655;
int main_RenderElementsEnabled = 1;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int main_ScriptTickEnabled = 1;
int main_D2TickEnabled = 1;
#endif

#ifdef REBREW_GOLDDETL
int ch_MorphFrameValue = -1;
#endif
