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

int lc_GetBauplatzPrefix(int key, char* out);
int lc_GetGebaeudeBauplatz(LC_GEBAEUDE_BAUPLATZ* out, unsigned char* obj);
char lc_MatchGebaeudeBauplatzNode(char* object, void* context);
char lc_CollectVegetationObjects(char* object, void* context);
char lc_CollectVegetationObjects(char* object, void* context);
void lc_SetVegetationVisible(char* node, int flag);
int gm_CheckSecondaryAmountThreshold(int id, char* thr);
void lc_UpdateBuildingVegetation(char* e);

#endif
