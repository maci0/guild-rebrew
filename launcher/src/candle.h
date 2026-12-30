/* Candlelight on the charter by night. */
#ifndef LAUNCHER_CANDLE_H
#define LAUNCHER_CANDLE_H

#include "gfx.h"

/* Lights the parchment inside `clip`, brightest near the mouse. The sheet lies at (ox, oy) on the frame.
 * Inside `direct`, if given, the frame does not have the parchment yet and takes it from the sheet. */
void candle_light(Image* frame, const Box* clip, int ox, int oy, float gloom, const Box* direct);

#endif
