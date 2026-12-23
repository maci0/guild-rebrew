
void io_FormatTextBuffer(int, int, int);

/* ADDRESS: GOLDDETL 0x00594ad0 */
void d2_FormatPriceText(int a1, int output)
{
	io_FormatTextBuffer(output, (int) "%1G", a1);
}
