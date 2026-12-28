#ifndef CH_GROUND_H
#define CH_GROUND_H

#ifdef REBREW_SERVER
void ch_UpdateCharacterHeight(void* object, int force);
#else
int ch_UpdateCharacterHeight(void* object, int force);
#endif

#endif
