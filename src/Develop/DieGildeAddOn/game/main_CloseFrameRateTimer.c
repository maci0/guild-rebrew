void main_SampleFrameCounter();
int tb_CloseFunction(void* callback);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00520f40 */
/* ADDRESS: GOLDDE 0x00520f10 */
void main_CloseFrameRateTimer(void)
{
	tb_CloseFunction((void*) main_SampleFrameCounter);
}
#else
/* ADDRESS: GOLDTL 0x00525ee0 */
/* ADDRESS: GOLDDETL 0x0050f1a0 */
void main_CloseFrameRateTimer(void)
{
	tb_CloseFunction((void*) main_SampleFrameCounter);
}
#endif
