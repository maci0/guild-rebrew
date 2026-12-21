extern unsigned short gm_BuildingSlotLimits[];

/* SIZE 0x8 */
typedef struct {
	int a;
	int b;
} gm_GetBuildingSlotLimits_E;

/* ADDRESS: GOLDDETL 0x004e6a60 */
/* ADDRESS: GOLDDE 0x004f8890 */
int gm_GetBuildingSlotLimits(int idx, int* out)
{
	gm_GetBuildingSlotLimits_E* t;

	if (idx >= 0x58) {
		return 0;
	}
	t = (gm_GetBuildingSlotLimits_E*) gm_BuildingSlotLimits;
	out[0] = t[idx].a;
	out[1] = t[idx].b;
	return 1;
}
