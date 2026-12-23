/* gm_NextCyclicShuffledIndex -- out = [0x9afe00 + ([0x772f60] % [0x68bfc8])*4] % a; [0x772f60]++; return out. */

extern char cut_ShufflePoolLimit[];
extern char cut_ShufflePoolPos[];
#if defined(REBREW_GOLD)
#define SHUFFLE_CNT_ADDR 0x6f0db0
#if defined(REBREW_GOLDDE)
#define SHUFFLE_MOD_ADDR ((int) cut_ShufflePoolLimit)
#else
#define SHUFFLE_MOD_ADDR 0x60d350
#endif
#define SHUFFLE_TBL_ADDR 0x92bcc0
#elif defined(REBREW_GOLDDETL)
#define SHUFFLE_CNT_ADDR ((int) cut_ShufflePoolPos)
#define SHUFFLE_MOD_ADDR ((int) cut_ShufflePoolLimit)
#define SHUFFLE_TBL_ADDR 0x957e80
#else
#define SHUFFLE_CNT_ADDR ((int) cut_ShufflePoolPos)
#define SHUFFLE_MOD_ADDR ((int) cut_ShufflePoolLimit)
#define SHUFFLE_TBL_ADDR 0x9afe00
#endif

/* ADDRESS: GOLDTL 0x004dff20 */
/* ADDRESS: GOLDDETL 0x004cc940 */
/* ADDRESS: GOLDDE 0x004de610 */
int gm_NextCyclicShuffledIndex(int a)
{
	int c;
	int r;
	int out;
	c = *(int*) SHUFFLE_CNT_ADDR;
	r = c % *(int*) SHUFFLE_MOD_ADDR;
	out = *(int*) (SHUFFLE_TBL_ADDR + r * 4) % a;
	*(int*) SHUFFLE_CNT_ADDR = c + 1;
	return out;
}
