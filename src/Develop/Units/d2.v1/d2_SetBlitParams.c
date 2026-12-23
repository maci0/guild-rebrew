extern unsigned char shp_BlitMode;
extern unsigned int shp_BlitHeight;
extern int d2_DarkenRectWidth;
/* ADDRESS: GOLDDE 0x0047ced0 */
void d2_SetBlitParams(void* dst, void* src, void* buffer, short width, short height, short mode)
{
	shp_BlitHeight = (unsigned short) height;
	*(unsigned int*) &d2_DarkenRectWidth = (unsigned short) width;
	shp_BlitMode = (unsigned char) mode;
}
