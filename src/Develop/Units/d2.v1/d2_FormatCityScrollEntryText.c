int io_FormatTextBuffer(int, int, int);

/* ADDRESS: GOLDDE 0x005a6b50 */
void d2_FormatCityScrollEntryText(int arg, int textBuf)
{
	io_FormatTextBuffer(textBuf, ((int) "%1G"), arg);
}
