#ifndef ALCHEMISTRY_LOGIC_H
#define ALCHEMISTRY_LOGIC_H

int ahm_SlotClearMatch(char* data, char* target, char* src);
int* ahm_FindRecipeSlotImpl(char* entity, int key);

#ifndef REBREW_SERVER
int ahm_AccumulateClampedValue(void *a, void *b);
#endif

#ifndef REBREW_SERVER
float ahm_ConsumeEssenceCapacity(int entityId, int which, int* cap);
#endif

#ifndef REBREW_SERVER
int ahm_SendFireCommand(char* obj);
#endif

#ifndef REBREW_SERVER
int ahm_HasActiveLabFeature(char* e, unsigned short t);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void ahm_DealPlayerPrototypes(void);
int ahm_HandleFireCommand(int cmd, int* ids, char* parent);
int ahm_SetMatchingSlotValue(int* a1, char* a2);
#endif

#endif /* ALCHEMISTRY_LOGIC_H */
