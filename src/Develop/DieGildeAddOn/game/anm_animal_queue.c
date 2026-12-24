extern char* gm_QueuedAnimalModels[];
extern int gm_QueuedAnimalModelCount;

char* d3_AcquireModel(char* key, char* val);

void d3_ReleaseModelIfUsed(char*);

void anm_SpawnQueuedAnimals(void);
char* anm_QueueAnimalModel(char*);

/* ADDRESS: GOLDTL 0x004bcab0 */
char* anm_QueueAnimalModel(char* name)
{
	gm_QueuedAnimalModels[gm_QueuedAnimalModelCount++] = d3_AcquireModel(name, name);
	return gm_QueuedAnimalModels[gm_QueuedAnimalModelCount - 1];
}

/* ADDRESS: GOLDTL 0x004bcae0 */
void anm_SpawnQueuedAnimals(void)
{
	int i;

	for (i = 0; i < gm_QueuedAnimalModelCount; i++) {
		if (gm_QueuedAnimalModels[i] != 0) {
			d3_ReleaseModelIfUsed(gm_QueuedAnimalModels[i]);
		}
		gm_QueuedAnimalModels[i] = 0;
	}
}

/* ADDRESS: GOLDTL 0x004bcb20 */
void anm_QueueDefaultAnimalModels(void)
{
	if (gm_QueuedAnimalModelCount != 0) {
		anm_SpawnQueuedAnimals();
	}
	anm_QueueAnimalModel("hund_HUND");
	anm_QueueAnimalModel("katze_KATZE");
	anm_QueueAnimalModel("kuh_KUH");
	anm_QueueAnimalModel("pferd_PFERD");
	anm_QueueAnimalModel("schaf_SCHAF");
	anm_QueueAnimalModel("pferd_PFERD");
	anm_QueueAnimalModel("schwein_SCHWEIN");
}
