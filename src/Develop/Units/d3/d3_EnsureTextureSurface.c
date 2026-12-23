extern unsigned char g_633450;
void d3_AcquireCachedSurface(void*, unsigned int, unsigned char*);

/* ADDRESS: GOLD 0x004614b0 */
/* ADDRESS: GOLDDE 0x004614c0 */
char* d3_EnsureTextureSurface(char* obj)
{
	if (g_633450 != 0 && (obj[0x68] & 4) != 0) {
		d3_AcquireCachedSurface(obj, 0, 0);
	}
	return obj;
}
