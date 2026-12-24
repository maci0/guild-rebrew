#ifdef REBREW_GOLD
extern char d3_Universes[];

/* ADDRESS: GOLD 0x00411be0 */
/* ADDRESS: GOLDDE 0x00411be0 */
int d3_GetContextIndex(char* p)
{
	int r;

	r = (unsigned int) (p - d3_Universes) / 992;
	if (r < 0 || r > 0x3f) {
		r = -1;
	}
	return r;
}
#else
extern char d3_Universes[];

/* ADDRESS: GOLDDETL 0x00411900 */
int d3_GetContextIndex(char* p)
{
	int r;

	r = (unsigned int) (p - d3_Universes) / 988;
	if (r < 0 || r > 0x3f) {
		r = -1;
	}
	return r;
}
#endif
