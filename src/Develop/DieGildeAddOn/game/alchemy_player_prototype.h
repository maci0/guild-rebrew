#ifndef G_772F90_H
#define G_772F90_H

/* GOLDTL 0x772fdc points to a shuffled deck of these; a g_772f90 slot holds
 * one drawn entry. */
typedef struct {
	char b;
	char c;
	char d;
	char e;
	char k;
	char pad5[3];
	int f;
} ALCHEMY_PLAYER_PROTOTYPE;
/* SIZE 0xc */

/* GOLDTL 0x772f90: 3 slots, saved and loaded field by field. */
typedef struct {
	int active;
	ALCHEMY_PLAYER_PROTOTYPE v;
	int y;
	int x;
} ALCHEMY_DRAW_SLOT;
/* SIZE 0x18 */

/* GOLDTL 0x772fe4 points to g_772fe0 of these. */
typedef struct {
	int key;
	int a;
	int b;
} ALCHEMY_RECIPE_PROTOTYPE;
/* SIZE 0xc */
extern ALCHEMY_DRAW_SLOT ahm_DrawSlots[3];
ALCHEMY_DRAW_SLOT* ahm_GetDrawSlot(int i);
int ahm_CalcRecipeScore(ALCHEMY_DRAW_SLOT* slot);
void ahm_ClearDrawSlot(ALCHEMY_DRAW_SLOT* slot);
ALCHEMY_RECIPE_PROTOTYPE* ahm_FindRecipePrototypeByKey(int key);
float ahm_CalcResearchStep(char* actor, ALCHEMY_RECIPE_PROTOTYPE* recipe, int* maxDuration);
int ahm_DispatchAlchemistCommand(char* building, ALCHEMY_DRAW_SLOT* order);

#endif
