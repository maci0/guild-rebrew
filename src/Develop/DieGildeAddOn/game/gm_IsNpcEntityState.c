
/* gm_IsNpcEntityState -- a[2] in {2,5,4,3}. */

/* ADDRESS: GOLD 0x0047dd60 */
/* ADDRESS: GOLDTL 0x0047d220 */
/* ADDRESS: GOLDDE 0x0046c1e0 */
int gm_IsNpcEntityState(char* a)
{
	return a[2] == 2 || a[2] == 5 || a[2] == 4 || a[2] == 3;
}

