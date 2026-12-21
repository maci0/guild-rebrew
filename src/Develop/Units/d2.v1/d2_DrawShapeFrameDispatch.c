int sprintf(char* buf, const char* fmt, ...);

void d2_DrawGrayscaleRleSprite(int, int, void*, int);
extern int shp_SuppressDraw;
extern int d2_RenderSurfaceWidth;
extern char str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank[53];
/* ADDRESS: GOLDDE 0x0047c770 */
int d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx)
{
	int savedPitch;
	int entry;
	unsigned int kind;
	char buf[128];

	if (bank == 0) {
		return 0;
	}
	if ((unsigned short) (unsigned char) frameIdx > *(unsigned short*) ((char*) bank + 0x2a)) {
		sprintf(buf, str_shp_ShowShapeFromBank_Shapenr_is_invalidate_Bank, (char*) bank + 10);
		return 0;
	}
	entry = *(int*) ((char*) bank + (frameIdx & 0xff) * 4 + 0x45) + (int) bank;
	if (shp_SuppressDraw == 0) {
		savedPitch = d2_RenderSurfaceWidth;
		d2_RenderSurfaceWidth = ((int*) surf)[4];
		kind = (unsigned char) *(char*) (entry + 0xc);
		switch (kind) {
		case 0:
			return 0;
		case 1:
			d2_DrawGrayscaleRleSprite(x, y, surf, entry);
			break;
		case 2:
			break;
		default:
			d2_RenderSurfaceWidth = savedPitch;
			return 1;
		}
	}
	return 1;
}
