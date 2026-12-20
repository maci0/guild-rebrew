extern int d2_SmapDebugObjectCount;

/* ADDRESS: GOLDTL 0x005b3460 */
char d2_CollectDebugObject(int value)
{
	int count;

	count = d2_SmapDebugObjectCount;
	if (count < 0x80) {
		*(int*) (0x778b20 + count * 4) = value;
		*(int*) 0x775280 = count + 1;
		return 1;
	}
	return 0;
}
