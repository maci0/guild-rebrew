#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_GetSeason(char*);
int gm_CheckEntityType(unsigned char*);
void d3snd_PlayAmbientVoice(const char*, int, int);

/* ADDRESS: GOLDDETL 0x00500a20 */
/* ADDRESS: GOLDDE 0x00512840 */
void d3snd_PlayBuildingAmbient(unsigned char* building_entity)
{
	gm_GetSeason(((char*) &gm_GameTime));
	if (building_entity != 0 && gm_CheckEntityType(building_entity) && *(short*) (building_entity + 0x29) == 0xfd &&
		*building_entity == 0x1e) {
		d3snd_PlayAmbientVoice("AesteKnacken_s", 0x50, 0x1f40);
	}
}
