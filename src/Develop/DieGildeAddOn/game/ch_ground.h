#ifndef CH_GROUND_H
#define CH_GROUND_H

#ifdef REBREW_SERVER
void ch_PlaceOnGround(void* object, int force);
#else
int ch_PlaceOnGround(void* object, int force);
#endif

#endif
