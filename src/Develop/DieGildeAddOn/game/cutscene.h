#ifndef CUTSCENE_H
#define CUTSCENE_H

void cut_FreeCutscene(int id);
#ifndef REBREW_GOLD
void cut_FreeAllCutscenes(void);
#endif
int cut_AddParticipant(int id, int participant);
int cut_RemoveParticipant(int id, int participant);

#endif
