void d3_RadixSortRenderEntries(int count, int flag);
void d3_FlushSortedRenderEntriesShort(void);
void d3_FlushSortedRenderEntriesLong(void);

/* ADDRESS: GOLD 0x0043b600 */
void d3_FlushRenderQueues(void)
{
	unsigned char flag = *(unsigned char*) 0x633450;

	*(int*) 0x63346c = 0;
	if (flag != 0) {
		d3_RadixSortRenderEntries(*(int*) 0xfc2dcc, 1);
		d3_FlushSortedRenderEntriesShort();
	} else {
		d3_RadixSortRenderEntries(*(int*) 0xfc2dcc, 0);
		d3_FlushSortedRenderEntriesLong();
	}
	*(int*) 0xfc2dc8 = *(int*) 0xfc2de0;
	*(int*) 0xfc2dcc = 0;
	*(int*) 0xfc7b60 = 0;
	*(int*) 0xfc2dc4 = 0;
	*(int*) 0xfe75b0 = 0;
}
