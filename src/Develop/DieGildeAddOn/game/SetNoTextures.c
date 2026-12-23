extern unsigned char d3_NoTextures;
#define NO_TEXTURES ((int) &d3_NoTextures)

/* ADDRESS: GOLDTL 0x0040f530 */
/* ADDRESS: GOLDDETL 0x0040e330 */
/* ADDRESS: GOLD 0x0040e620 */
/* ADDRESS: GOLDDE 0x0040e620 */
int SetNoTextures(int* value)
{
	*(int*) NO_TEXTURES = *value;
	return 1;
}
