/* d2_UpdateBuildingInterior0xd6 -- d2_ClearStatusTextSlots once, then main_RunFrameLoop until it returns 0. */

void d2_ClearStatusTextSlots(void);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDDE 0x00596060 */
void d2_UpdateBuildingInterior0xd6(void)
{
	int r;

	d2_ClearStatusTextSlots();
	do {
		r = main_RunFrameLoop((void*) d2_UpdateBuildingInterior0xd6, 0x67fff);
	} while (r != 0);
}
