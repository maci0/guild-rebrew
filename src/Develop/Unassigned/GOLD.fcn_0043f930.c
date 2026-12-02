void __cdecl d3_ReloadFloorTextureSlot(void);
void __cdecl d3_RefreshFloorTexturesIfPresent(int);

/* ADDRESS: GOLD 0x0043f930 */
void __cdecl d3_SetFloorTextureMode(unsigned char c)
{
	int p;
	int s;

	if (c == *(unsigned char *)0x63373c)
		return;
	d3_ReloadFloorTextureSlot();
	p = *(int *)0x633738;
	*(unsigned char *)0x63373c = c;
	if (p != 0)
		d3_RefreshFloorTexturesIfPresent(p);
	for (s = 0xfd7c4c; s < 0xfe744c; s += 0x3e0) {
		p = *(int *)s;
		if (p != 0 && p != *(int *)0x633738)
			d3_RefreshFloorTexturesIfPresent(p);
	}
}
