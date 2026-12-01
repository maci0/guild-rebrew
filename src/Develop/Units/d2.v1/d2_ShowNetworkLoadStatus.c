extern char str_dollar_C[];
extern char g_7e1d40[];
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_RenderAndPresentFrame(void);

/* ADDRESS: GOLD 0x00510e50 */
/* ADDRESS: GOLDTL 0x00514570 */
/* ADDRESS: GOLDDE 0x004ff010 */
void __cdecl d2_ShowNetworkLoadStatus(unsigned int message)
{
	d2_SetForm(*(int*) &g_7e1d40, 2);
	io_AppendText((char*) ((int) &str_dollar_C));
	io_AppendText((char*) (message));
	d2_RenderAndPresentFrame();
}
