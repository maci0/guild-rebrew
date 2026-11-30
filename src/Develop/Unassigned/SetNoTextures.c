#if defined(REBREW_GOLDDE)
#define NO_TEXTURES 0x661339
#else
#define NO_TEXTURES 0x6b8019
#endif

/* ADDRESS: GOLDTL 0x0040f530 */
/* ADDRESS: GOLDDE 0x0040e330 */
int __cdecl SetNoTextures(int *value)
{
	*(int *) NO_TEXTURES = *value;
	return 1;
}
