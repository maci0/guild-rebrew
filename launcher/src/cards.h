/* A corner of the town on the two cards of the editions. */
#ifndef LAUNCHER_CARDS_H
#define LAUNCHER_CARDS_H

#include "gfx.h"

#define CARD_W 216
#define CARD_H 84

/* Lit as at this solar hour, or `flat` in the bare colors of 2002. */
const Image* town_card(int flat, float hour);
void cards_free(void);

#endif
