#ifndef REBREW_GOLD
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
/* ADDRESS: GOLDTL 0x004774e0 */
void d2_BlitRleShape16Clipped(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}
#endif
