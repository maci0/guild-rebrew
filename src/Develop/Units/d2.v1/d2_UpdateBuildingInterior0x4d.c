/* d2_UpdateBuildingInterior0x4d -- d2_ClearInteractionSlots once, then main_RunFrameLoop until it returns 0. */

int d2_ClearInteractionSlots(void);
int main_RunFrameLoop(void *, int);

void d2_UpdateBuildingInterior0x4d(void)
{
	int r;

	d2_ClearInteractionSlots();
	do {
		r = main_RunFrameLoop((void *)d2_UpdateBuildingInterior0x4d, 0x67fff);
	} while (r != 0);
}
