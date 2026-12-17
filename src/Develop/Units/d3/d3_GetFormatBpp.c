/* ADDRESS: GOLDTL 0x0041a950 */
/* ADDRESS: GOLDDETL 0x00418690 */
int d3_GetFormatBpp(int format)
{
	if (format < 0x14 || format > 0x1f) {
		return 0;
	}
#if defined(REBREW_GOLDDETL)
	return ((int*) 0x615aa8)[format];
#else
	return ((int*) 0x662ba8)[format];
#endif
}
