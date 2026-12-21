/* ADDRESS: GOLD 0x00549360 */
/* ADDRESS: GOLDTL 0x005513c0 */
/* ADDRESS: GOLDDETL 0x00537770 */
/* ADDRESS: GOLDDE 0x00549110 */
void he_InitAction0x5d(char* e)
{
	*(int*) (e + 0x70) = 0;
	*(int*) (e + 0xac) = 0;
}
