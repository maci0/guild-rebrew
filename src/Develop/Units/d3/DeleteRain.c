int d3_DestroyRain(int value);

/* ADDRESS: GOLDTL 0x0040f9b0 */
/* ADDRESS: GOLDDETL 0x0040e7b0 */
int DeleteRain(int* arg)
{
	d3_DestroyRain(*arg);
	return 0;
}
