#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char gm_GameTime[];
extern unsigned char d3_GfxDetails;
extern volatile unsigned int gm_GameTicks;
extern unsigned int gm_AmbientAnimalSpawnTick;
extern int gm_ActiveAmbientAnimalCount;
extern int gm_AmbientAnimalRetireCursor;

int gm_GetSeason(char*);
void d3_SelectSceneContext(int, int);
unsigned short gm_RandomMod(unsigned short);
double gm_RandomFloat01(void);
AMBIENT_ANIMAL_SLOT* gm_AllocAmbientAnimalSlot(void);
void gm_DestroyAmbientAnimal(AMBIENT_ANIMAL_SLOT*);
void gm_InitAmbientBirds(AMBIENT_ANIMAL_SLOT*);
void gm_SpawnAmbientCat(AMBIENT_ANIMAL_SLOT*);
void ch_SpawnAmbientDog(AMBIENT_ANIMAL_SLOT*);
void gm_SpawnAmbientSheep(AMBIENT_ANIMAL_SLOT*);
void ch_SpawnAmbientCow(AMBIENT_ANIMAL_SLOT*);
void ch_SpawnAmbientLivestock(AMBIENT_ANIMAL_SLOT*, int);
void anm_UpdateCat(AMBIENT_ANIMAL_SLOT*);
void anm_UpdateSheep(AMBIENT_ANIMAL_SLOT*);

/* Per-tick driver for the 32 ambient slots: may spawn one, then updates and
   retires the slot at the rotating cursor g_7728ec. */
/* ADDRESS: GOLDTL 0x004bbd70 */
/* ADDRESS: GOLDDETL 0x004a9cc0 */
void gm_UpdateAmbientAnimals(void)
{
	int saved;
	int season;
	int lim;
	AMBIENT_ANIMAL_SLOT* animal_slot;

	saved = d3_CurrentContextIndex;
	season = gm_GetSeason(gm_GameTime);
	d3_SelectSceneContext(0, 1);
	if (d3_GfxDetails == 0) {
		lim = 0;
	}
	else {
		lim = d3_GfxDetails == 1 ? 0x10 : 0x20;
	}
	if (gm_GameTicks > gm_AmbientAnimalSpawnTick + 0x15e) {
		if ((int) gm_RandomMod(lim * 2) - lim > gm_ActiveAmbientAnimalCount && season != 3) {
			animal_slot = gm_AllocAmbientAnimalSlot();
			if (animal_slot != 0) {
				switch (gm_RandomMod(100) > 30 ? gm_RandomMod(5) + 3 : gm_RandomMod(2)) {
				case 1:
					gm_SpawnAmbientCat(animal_slot);
					break;
				case 0:
					ch_SpawnAmbientDog(animal_slot);
					break;
				case 4:
					gm_SpawnAmbientSheep(animal_slot);
					break;
				case 3:
					ch_SpawnAmbientCow(animal_slot);
					break;
				case 6:
					ch_SpawnAmbientLivestock(animal_slot, 6);
					break;
				case 7:
					ch_SpawnAmbientLivestock(animal_slot, 7);
					break;
				}
			}
		}
		gm_AmbientAnimalSpawnTick = gm_GameTicks;
	}
	animal_slot = &gm_AmbientAnimals[gm_AmbientAnimalRetireCursor];
	if (animal_slot->objekt != 0) {
		switch (animal_slot->kind) {
		case 0:
		case 1:
			anm_UpdateCat(animal_slot);
			break;
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			anm_UpdateSheep(animal_slot);
			break;
		case 2:
			gm_InitAmbientBirds(animal_slot);
			break;
		}
		if (season == 3) {
			gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].done = 1;
		}
		if (gm_GameTicks > gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834 &&
			gm_RandomFloat01() >
				(gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834) /
					(gm_GameTicks - (gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834))) {
			gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].done = 1;
		}
		animal_slot = &gm_AmbientAnimals[gm_AmbientAnimalRetireCursor];
		if (animal_slot->done != 0 &&
#if defined(REBREW_GOLD)
			((*(unsigned char*) (*(char**) (*(char**) (animal_slot->objekt + 0x34) + 0x1ec) + 0x096d) & 0x40) ||
			 season == 3 ||
#else
			((*(unsigned char*) (*(char**) (*(char**) (animal_slot->objekt + 0x34) + 0x1ec) + 0x163d) & 0x40) ||
			 season == 3 ||
#endif
			 gm_ActiveAmbientAnimalCount > lim)) {
			gm_DestroyAmbientAnimal(animal_slot);
		}
	}
	d3_SelectSceneContext(saved, 1);
	gm_AmbientAnimalRetireCursor = (gm_AmbientAnimalRetireCursor + 1) % 32;
}
unsigned char _dpad_775318[4940];
