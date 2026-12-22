/* ADDRESS: GOLD 0x00417e00 */
/* ADDRESS: GOLDDE 0x00417e00 */
int d3snd_SetSourceVolume(int param1, int param2)
{
	*(int*) (param1 + 0x40) = param2;
	return param2;
}
