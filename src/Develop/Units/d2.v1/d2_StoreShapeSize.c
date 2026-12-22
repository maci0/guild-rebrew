extern short d2_LastDrawnShapeHeight;
extern short d2_LastDrawnShapeWidth;
/* ADDRESS: GOLDTL 0x00478fa0 */
void d2_BlitRawShape16(int x, int y, int surf, short* shape)
{
	d2_LastDrawnShapeWidth = shape[3];
	d2_LastDrawnShapeHeight = shape[5];
}
