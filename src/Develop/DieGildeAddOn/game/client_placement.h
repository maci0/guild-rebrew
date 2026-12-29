#ifndef CLIENT_PLACEMENT_H
#define CLIENT_PLACEMENT_H

/* Inferred local views; native clears and accesses establish these extents. */
typedef struct LC_GEBAEUDE_BAUPLATZ {
	char name[0x40];
	float position[3];
	char unbekannt_4c[4];
	char* node;
} LC_GEBAEUDE_BAUPLATZ;

typedef struct LC_OBJECT_LIST {
	char* objects[32];
	int count;
} LC_OBJECT_LIST;

int lc_GetGebaeudeBauklasse(int key, char* out);
int lc_GetGebaeudeBauplatz(LC_GEBAEUDE_BAUPLATZ* out, unsigned char* obj);
char lc_GetGebaeudeBauplatzHelper(char* object, void* context);
char lc_GetBauplatzVegetationHelper(char* object, void* context);
char lc_GetBauplatzVegetationHelper(char* object, void* context);
void lc_SetBauplatzVegetationVisible(char* node, int flag);
int gm_CheckSecondaryAmountThreshold(int id, char* thr);
void lc_ValidateBauplatz(char* e);

#endif
