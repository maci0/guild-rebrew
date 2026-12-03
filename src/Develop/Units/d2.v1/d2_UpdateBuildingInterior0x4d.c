/* fcn_005a4040 — d2_ClearInteractionSlots once, then main_RunFrameLoop until it returns 0. */

int __cdecl d2_ClearInteractionSlots(void);
int __cdecl main_RunFrameLoop(void *, int);

void __cdecl d2_UpdateBuildingInterior0x4d(void)
{
	int r;

	d2_ClearInteractionSlots();
	do {
		r = main_RunFrameLoop((void *)d2_UpdateBuildingInterior0x4d, 0x67fff);
	} while (r != 0);
}
