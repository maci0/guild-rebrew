int __cdecl strtok(int, int);
int __cdecl atoi(int);

/* ADDRESS: GOLD 0x0044e9a0 */
void __cdecl d3_ParseMeshRecordByte(int unused, int obj)
{
	char v;
	int idx;
	int base;

	(void) unused;
	v = (char) atoi(strtok(0, 0x5ebb58));
	idx = *(int*) (obj + 8);
	base = *(int*) (obj + 0x10);
	*(unsigned char*) (base + idx * 224 + 0xc8) = (unsigned char) v;
}
