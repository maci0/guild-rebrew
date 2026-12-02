


// init_AllocateKind0bSceneSlot — gm_StartFilteredEntitySearch(1,5,0xb); if non-null init_AllocateGebaeudeSceneSlot(r).

int __cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl init_AllocateGebaeudeSceneSlot(int);

/* ADDRESS: GOLDDE 0x005006b0 */
void __cdecl init_AllocateKind0bSceneSlot(void)
{
	int r;
	r = gm_StartFilteredEntitySearch(1, 5, 0xb);
	if (r != 0) {
		init_AllocateGebaeudeSceneSlot(r);
	}
}

