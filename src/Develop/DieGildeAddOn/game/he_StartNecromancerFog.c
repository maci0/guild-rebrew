/* ADDRESS: GOLDTL 0x0057ae40 */
/* ADDRESS: GOLDDETL 0x00560ca0 */
/* ADDRESS: GOLD 0x005729a0 */
/* ADDRESS: GOLDDE 0x005726a0 */
void he_StartNecromancerFog(char* p)
{
	*(int*) (p + 0x70) = 0;
}
