extern char g_662d18[];
int strtok(int, int);
int atoi(int);

/* ADDRESS: GOLD 0x0044e9a0 */
void d3_ParseMeshRecordByte(int unused, int obj)
{
	char v;
	int idx;
	int base;

	(void) unused;
	v = atoi(strtok(0, (int) g_662d18));
	idx = *(int*) (obj + 8);
	base = *(int*) (obj + 0x10);
	*(unsigned char*) (base + idx * 224 + 0xc8) = v;
}
