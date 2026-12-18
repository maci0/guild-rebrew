extern int gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
extern void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
extern char str_empty;

/* ADDRESS: GOLDTL 0x0057f2e0 */
void d2_InitTutCh2GildeStep(int mode)
{
	int obj;

	if (mode != 1) {
		return;
	}
	obj = gm_StartFilteredEntitySearch(1, 5, 10);
	if (obj != 0) {
		d2_EnterBuildingObjekt((void*) obj, -1, &str_empty);
	}
}
