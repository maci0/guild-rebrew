extern char str_dollar_C[];
extern int g_7e1d40;
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_RenderAndPresentFrame(void);

/* ADDRESS: GOLD 0x00510e50 */
/* ADDRESS: GOLDTL 0x00514570 */
/* ADDRESS: GOLDDE 0x004ff010 */
void d2_ShowNetworkLoadStatus(unsigned int message)
{
	d2_SetForm(*&g_7e1d40, 2);
	io_AppendText((char*) ((int) &str_dollar_C));
	io_AppendText((char*) (message));
	d2_RenderAndPresentFrame();
}
