extern char* gm_QueuedAnimalModels[];
extern int gm_QueuedAnimalModelCount;

char* __cdecl d3_AcquireModel(char* key, char* val);

void __cdecl gv_SpawnIfPending(char*);
extern char str_hund_HUND[];
extern char str_katze_KATZE[];
extern char str_kuh_KUH[];
extern char str_pferd_PFERD[];
extern char str_schaf_SCHAF[];
extern char str_schwein_SCHWEIN[];

void __cdecl anm_SpawnQueuedAnimals(void);
char* __cdecl anm_QueueAnimalModel(char*);

/* ADDRESS: GOLDTL 0x004bcab0 */
char* __cdecl anm_QueueAnimalModel(char* name)
{
	gm_QueuedAnimalModels[gm_QueuedAnimalModelCount++] = d3_AcquireModel(name, name);
	return gm_QueuedAnimalModels[gm_QueuedAnimalModelCount - 1];
}

/* ADDRESS: GOLDTL 0x004bcae0 */
void __cdecl anm_SpawnQueuedAnimals(void)
{
	int i;

	for (i = 0; i < gm_QueuedAnimalModelCount; i++) {
		if (gm_QueuedAnimalModels[i] != 0)
			gv_SpawnIfPending(gm_QueuedAnimalModels[i]);
		gm_QueuedAnimalModels[i] = 0;
	}
}

/* ADDRESS: GOLDTL 0x004bcb20 */
void __cdecl anm_QueueDefaultAnimalModels(void)
{
	if (gm_QueuedAnimalModelCount != 0)
		anm_SpawnQueuedAnimals();
	anm_QueueAnimalModel(str_hund_HUND);
	anm_QueueAnimalModel(str_katze_KATZE);
	anm_QueueAnimalModel(str_kuh_KUH);
	anm_QueueAnimalModel(str_pferd_PFERD);
	anm_QueueAnimalModel(str_schaf_SCHAF);
	anm_QueueAnimalModel(str_pferd_PFERD);
	anm_QueueAnimalModel(str_schwein_SCHWEIN);
}
