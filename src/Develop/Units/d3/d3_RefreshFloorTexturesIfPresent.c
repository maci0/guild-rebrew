void d3_ReloadFloorTextureMipmaps(char* floor);

/* ADDRESS: GOLD 0x0043f910 */
/* ADDRESS: GOLDDE 0x0043f910 */
void d3_RefreshFloorTexturesIfPresent(int a)
{
	if (a) {
		d3_ReloadFloorTextureMipmaps((char*) (unsigned int) a);
	}
}
