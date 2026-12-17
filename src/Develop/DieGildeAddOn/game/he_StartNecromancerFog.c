/* ADDRESS: GOLDTL 0x0057ae40 */
/* ADDRESS: GOLDDETL 0x00560ca0 */
void he_StartNecromancerFog(char* p)
{
	*(int*) (p + 0x70) = 0;
}
