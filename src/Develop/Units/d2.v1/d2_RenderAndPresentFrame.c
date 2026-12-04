void d2_RenderAllElements(int a);
void d3_PresentFrame(void);

/* ADDRESS: GOLDTL 0x0046ac30 */
/* ADDRESS: GOLDDE 0x0045e420 */
void d2_RenderAndPresentFrame(void)
{
	d2_RenderAllElements(1);
	d3_PresentFrame();
}
