#include "Develop/Units/d3/d3_object.h"
typedef struct {
	char pad0[0xa];
	unsigned short id;
	char padc;
	char state;
	char pade[6];
	void* obj;
} plt_UpdatePlantStages_Entry;
/* SIZE 0x18 */

#include "Develop/DieGildeAddOn/auxillary/plant.h"
void d3_ShowPflanzenMapEntries(plt_UpdatePlantStages_Entry* tab);

/* ADDRESS: GOLDTL 0x004bceb0 */
/* ADDRESS: GOLD 0x004bc8d0 */
/* ADDRESS: GOLDDETL 0x004aad30 */
/* ADDRESS: GOLDDE 0x004bc8d0 */
void plt_UpdatePlantStages(void* entries)
{
	plt_UpdatePlantStages_Entry* tab = entries;
	unsigned char* plant_info;
	int i;
	int id;
	char growth;

	for (i = 0; i < 64; i++) {
		if (tab[i].state != -1) {
			if (tab[i].obj != 0) {
				d3_DestroyObject((tab[i].obj));
				tab[i].obj = 0;
			}
			id = tab[i].id;
			plant_info = (unsigned char*) plt_FindPlantInfo(id);
			if (plant_info == 0) {
				plant_info = (unsigned char*) plt_FindPlantInfo(id);
			}
			growth = tab[i].state;
			if (growth < plant_info[0x44]) {
				tab[i].state = growth + 1;
			}
		}
	}
	d3_ShowPflanzenMapEntries(tab);
}
