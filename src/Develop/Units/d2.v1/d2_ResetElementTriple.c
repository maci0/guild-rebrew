/* ADDRESS: GOLD 0x004be930 */
/* ADDRESS: GOLDTL 0x004bf1a0 */
/* ADDRESS: GOLDDETL 0x004acd20 */
/* ADDRESS: GOLDDE 0x004be930 */
void d2_ResetElementTriple(char* obj)
{
	*(int*) obj = -1;
	*(int*) (obj + 4) = -1;
	*(int*) (obj + 8) = -1;
}
