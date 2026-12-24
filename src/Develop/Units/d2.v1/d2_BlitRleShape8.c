#ifndef REBREW_GOLD
extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
/* ADDRESS: GOLDTL 0x00477500 */
void d2_BlitRleShape8(void)
{
	d2_LastDrawnShapeWidth = 0;
	d2_LastDrawnShapeHeight = 0;
}
#endif
