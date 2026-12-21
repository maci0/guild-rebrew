/* gm_NextCyclicShuffledIndex -- out = [0x9afe00 + ([0x772f60] % [0x68bfc8])*4] % a; [0x772f60]++; return out. */

#if defined(REBREW_GOLD)
#define SHUFFLE_CNT_ADDR 0x6f0db0
#define SHUFFLE_MOD_ADDR 0x60d350
#define SHUFFLE_TBL_ADDR 0x92bcc0
#elif defined(REBREW_GOLDDETL)
#define SHUFFLE_CNT_ADDR 0x71c280
#define SHUFFLE_MOD_ADDR 0x636600
#define SHUFFLE_TBL_ADDR 0x957e80
#else
#define SHUFFLE_CNT_ADDR 0x772f60
#define SHUFFLE_MOD_ADDR 0x68bfc8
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
