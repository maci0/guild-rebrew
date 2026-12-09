#include "Develop/Units/d3/d3_object.h"
typedef struct
{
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

/* ADDRESS: GOLD 0x004bc8d0 */
/* ADDRESS: GOLDTL 0x004bceb0 */
/* ADDRESS: GOLDDE 0x004aad30 */
void plt_UpdatePlantStages(plt_UpdatePlantStages_Entry* tab)
{
	unsigned char* r;
	int i;
	int id;
	char c;

	for (i = 0; i < 64; i++) {
		if (tab[i].state != -1) {
			if (tab[i].obj != 0) {
				d3_DestroyObject((tab[i].obj));
				tab[i].obj = 0;
			}
			id = tab[i].id;
			r = (unsigned char*) plt_FindPlantInfo(id);
			if (r == 0)
				r = (unsigned char*) plt_FindPlantInfo(id);
			c = tab[i].state;
			if (c < r[0x44])
				tab[i].state = c + 1;
		}
	}
	d3_ShowPflanzenMapEntries(tab);
}
