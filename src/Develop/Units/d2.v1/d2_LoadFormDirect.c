extern int d2_LoadFormDirectFlag;

int __cdecl d2_LoadForm(int a0, int a1, char* a2);

/* ADDRESS: GOLDTL 0x00471160 */
int __cdecl d2_LoadFormDirect(int a0, int a1, char* resource)
{
	d2_LoadFormDirectFlag = 1;
	return d2_LoadForm(a0, a1, resource);
}
