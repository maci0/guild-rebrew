/* d2_UpdateBuildingInteriorLoop — d2_ClearInteractionSlots once, then main_RunFrameLoop until it returns 0. */

int __cdecl d2_ClearInteractionSlots(void);
int __cdecl main_RunFrameLoop(void *, int);

void __cdecl d2_UpdateBuildingInteriorLoop(void)
{
	int r;

	d2_ClearInteractionSlots();
	do {
		r = main_RunFrameLoop((void *)d2_UpdateBuildingInteriorLoop, 0x67fff);
	} while (r != 0);
}
