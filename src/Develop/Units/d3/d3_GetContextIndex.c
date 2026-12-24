extern char d3_Universes[];

/* Size of a universe record. */
#ifdef REBREW_GOLD
#define UNIVERSE_SIZE 992
#else
#define UNIVERSE_SIZE 988
#endif

/* ADDRESS: GOLD 0x00411be0 */
/* ADDRESS: GOLDDETL 0x00411900 */
/* ADDRESS: GOLDDE 0x00411be0 */
int d3_GetContextIndex(char* p)
{
	int r;

	r = (unsigned int) (p - d3_Universes) / UNIVERSE_SIZE;
	if (r < 0 || r > 0x3f) {
		r = -1;
	}
	return r;
}
