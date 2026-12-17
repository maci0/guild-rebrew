extern char str_1G[];

void io_FormatTextBuffer(int, int, int);

/* ADDRESS: GOLDDETL 0x00594ad0 */
void d2_FormatPriceText(int a1, int output)
{
	io_FormatTextBuffer(output, (int) &str_1G, a1);
}
