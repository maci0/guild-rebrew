/* d2_UpdateBuildingInterior0xd6 -- d2_ClearInteractionSlots once, then main_RunFrameLoop until it returns 0. */

int d2_ClearInteractionSlots(void);
int main_RunFrameLoop(void *, int);

void d2_UpdateBuildingInterior0xd6(void)
{
	int r;

	d2_ClearInteractionSlots();
	do {
		r = main_RunFrameLoop((void *)d2_UpdateBuildingInterior0xd6, 0x67fff);
	} while (r != 0);
}
