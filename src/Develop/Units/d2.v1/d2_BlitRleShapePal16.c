#ifndef REBREW_GOLD
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
/* ADDRESS: GOLDTL 0x004774f0 */
void d2_BlitRleShapePal16(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}
#endif
