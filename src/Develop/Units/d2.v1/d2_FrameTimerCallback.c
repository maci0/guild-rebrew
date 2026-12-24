extern int d2_PreviousFrameCounter;
extern int d2_RenderedFrameCounter;

/* ADDRESS: GOLDTL 0x00470080 */
void __stdcall d2_FrameTimerCallback(int timerId, int msg, int userData, int reserved1, int reserved2)
{
	int previous;

	previous = d2_RenderedFrameCounter;
	d2_RenderedFrameCounter = 0;
	d2_PreviousFrameCounter = previous;
}
