void gm_AddTime(int, int, int, int);

/* ADDRESS: GOLDDETL 0x004ec4f0 */
void gm_AdvanceGameTime(int clock, int unused, int hours, int minutes, int seconds)
{
	gm_AddTime(clock, hours, minutes, seconds);
}
