#include "Develop/DieGildeAddOn/game/ambient_animal_slot.h"


#include "Develop/DieGildeAddOn/game/game_data.h"
extern char gm_GameTime[];
extern unsigned char d3_GfxDetails;
extern volatile unsigned int gm_GameTicks;
extern unsigned int gm_AmbientAnimalSpawnTick;
extern int gm_ActiveAmbientAnimalCount;
extern int gm_AmbientAnimalRetireCursor;

int __cdecl gm_GetSeason(char*);
void __cdecl d3_SelectSceneContext(int, int);
unsigned short __cdecl gm_RandomMod(unsigned short);
double __cdecl gm_RandomFloat01(void);
AMBIENT_ANIMAL_SLOT* __cdecl gm_AllocAmbientAnimalSlot(void);
void __cdecl gm_DestroyAmbientAnimal(AMBIENT_ANIMAL_SLOT*);
void __cdecl gm_InitAmbientBirds(AMBIENT_ANIMAL_SLOT*);
void __cdecl gm_SpawnAmbientCat(AMBIENT_ANIMAL_SLOT*);
void __cdecl ch_SpawnAmbientDog(AMBIENT_ANIMAL_SLOT*);
void __cdecl gm_SpawnAmbientSheep(AMBIENT_ANIMAL_SLOT*);
void __cdecl ch_SpawnAmbientCow(AMBIENT_ANIMAL_SLOT*);
void __cdecl ch_SpawnAmbientLivestock(AMBIENT_ANIMAL_SLOT*, int);
void __cdecl anm_UpdateCat(AMBIENT_ANIMAL_SLOT*);
void __cdecl anm_UpdateSheep(AMBIENT_ANIMAL_SLOT*);


/* Per-tick driver for the 32 ambient slots: may spawn one, then updates and
   retires the slot at the rotating cursor g_7728ec. */
/* ADDRESS: GOLDTL 0x004bbd70 */
/* ADDRESS: GOLDDE 0x004a9cc0 */
void __cdecl gm_UpdateAmbientAnimals(void)
{
	int saved;
	int r;
	int lim;
	AMBIENT_ANIMAL_SLOT* s;

	saved = d3_CurrentContextIndex;
	r = gm_GetSeason(gm_GameTime);
	d3_SelectSceneContext(0, 1);
	if (d3_GfxDetails == 0) {
		lim = 0;
	} else {
		lim = d3_GfxDetails == 1 ? 0x10 : 0x20;
	}
	if (gm_GameTicks > gm_AmbientAnimalSpawnTick + 0x15e) {
		if ((int) gm_RandomMod(lim * 2) - lim > gm_ActiveAmbientAnimalCount && r != 3) {
			s = gm_AllocAmbientAnimalSlot();
			if (s != 0) {
				switch (gm_RandomMod(100) > 30 ? gm_RandomMod(5) + 3 : gm_RandomMod(2)) {
				case 1:
					gm_SpawnAmbientCat(s);
					break;
				case 0:
					ch_SpawnAmbientDog(s);
					break;
				case 4:
					gm_SpawnAmbientSheep(s);
					break;
				case 3:
					ch_SpawnAmbientCow(s);
					break;
				case 6:
					ch_SpawnAmbientLivestock(s, 6);
					break;
				case 7:
					ch_SpawnAmbientLivestock(s, 7);
					break;
				}
			}
		}
		gm_AmbientAnimalSpawnTick = gm_GameTicks;
	}
	s = &gm_AmbientAnimals[gm_AmbientAnimalRetireCursor];
	if (s->objekt != 0) {
		switch (s->kind) {
		case 0:
		case 1:
			anm_UpdateCat(s);
			break;
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			anm_UpdateSheep(s);
			break;
		case 2:
			gm_InitAmbientBirds(s);
			break;
		}
		if (r == 3) {
			gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].done = 1;
		}
		if (gm_GameTicks > gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834 &&
		    gm_RandomFloat01() > (gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834) / (gm_GameTicks - (gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].created_tick + 0x834))) {
			gm_AmbientAnimals[gm_AmbientAnimalRetireCursor].done = 1;
		}
		s = &gm_AmbientAnimals[gm_AmbientAnimalRetireCursor];
		if (s->done != 0 &&
#if defined(REBREW_GOLD)
		    ((*(unsigned char*) (*(char**) (*(char**) (s->objekt + 0x34) + 0x1ec) + 0x096d) & 0x40) || r == 3 ||
#else
		    ((*(unsigned char*) (*(char**) (*(char**) (s->objekt + 0x34) + 0x1ec) + 0x163d) & 0x40) || r == 3 ||
#endif
		     gm_ActiveAmbientAnimalCount > lim)) {
			gm_DestroyAmbientAnimal(s);
		}
	}
	d3_SelectSceneContext(saved, 1);
	gm_AmbientAnimalRetireCursor = (gm_AmbientAnimalRetireCursor + 1) % 32;
}
unsigned char _dpad_775318[4940];
