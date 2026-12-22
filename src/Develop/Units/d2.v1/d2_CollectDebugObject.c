extern char* d2_SmapDebugObjects[];
extern int d2_SmapDebugObjectCount;

/* ADDRESS: GOLDTL 0x005b3460 */
char d2_CollectDebugObject(int value)
{
	int count;

	count = d2_SmapDebugObjectCount;
	if (count < 0x80) {
		*(int*) (((int) d2_SmapDebugObjects) + count * 4) = value;
		d2_SmapDebugObjectCount = count + 1;
		return 1;
	}
	return 0;
}
