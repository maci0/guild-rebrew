/* d2_UpdateBuildingInteriorLoop -- d2_ClearStatusTextSlots once, then main_RunFrameLoop until it returns 0. */

void d2_ClearStatusTextSlots(void);
int main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDDE 0x005a4f50 */
void d2_UpdateBuildingInteriorLoop(void)
{
	int r;

	d2_ClearStatusTextSlots();
	do {
		r = main_RunFrameLoop((void*) d2_UpdateBuildingInteriorLoop, 0x67fff);
	} while (r != 0);
}
