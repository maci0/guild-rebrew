extern char str_empty[];
/* d2_FocusTutorialBuilding0x0a -- on the first pass, tag the filtered entry. */

void* gm_StartFilteredEntitySearch(int, int, int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

/* ADDRESS: GOLDTL 0x0057f3b0 */
/* ADDRESS: GOLDDETL 0x005650b0 */
/* ADDRESS: GOLDDE 0x00576a80 */
/* ADDRESS: GOLD 0x00576d40 */
void d2_FocusTutorialBuilding0x0a(int step)
{
	void* entry;

	if (step == 1) {
		entry = gm_StartFilteredEntitySearch(1, 5, 0xa);
		if (entry != 0) {
			d2_EnterBuildingObjekt(entry, -1, (char*) &str_empty);
		}
	}
}
