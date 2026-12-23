extern unsigned char d3_NoTextures;
#if defined(REBREW_GOLDDETL)
#define NO_TEXTURES 0x661339
#else
#define NO_TEXTURES ((int) &d3_NoTextures)
#endif

/* ADDRESS: GOLDTL 0x0040f530 */
/* ADDRESS: GOLDDETL 0x0040e330 */
/* ADDRESS: GOLD 0x0040e620 */
/* ADDRESS: GOLDDE 0x0040e620 */
int SetNoTextures(int* value)
{
	*(int*) NO_TEXTURES = *value;
	return 1;
}
