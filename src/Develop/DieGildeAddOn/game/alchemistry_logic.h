#ifndef ALCHEMISTRY_LOGIC_H
#define ALCHEMISTRY_LOGIC_H

int __cdecl ahm_SlotClearMatch(char* data, char* target, char* src);
int* __cdecl ahm_FindRecipeSlotImpl(char* entity, int key);

#ifndef REBREW_SERVER
int __cdecl ahm_AccumulateClampedValue(void *a, void *b);
#endif

#ifndef REBREW_SERVER
float __cdecl ahm_ConsumeEssenceCapacity(int entityId, int which, int* cap);
#endif

#ifndef REBREW_SERVER
int __cdecl ahm_SendFireCommand(char* obj);
#endif

#ifndef REBREW_SERVER
int __cdecl ahm_HasActiveLabFeature(char* e, unsigned short t);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void __cdecl ahm_DealPlayerPrototypes(void);
int __cdecl ahm_HandleFireCommand(int cmd, int* ids, char* parent);
int __cdecl ahm_SetMatchingSlotValue(int* a1, char* a2);
#endif

#endif /* ALCHEMISTRY_LOGIC_H */
