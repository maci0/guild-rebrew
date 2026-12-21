/* init_AllocateKind0bSceneSlot -- gm_StartFilteredEntitySearch(1,5,0xb); if non-null init_AllocateGebaeudeSceneSlot(r). */

int gm_StartFilteredEntitySearch(int, int, int);
int init_AllocateGebaeudeSceneSlot(int);

/* ADDRESS: GOLDDETL 0x005006b0 */
/* ADDRESS: GOLDDE 0x005124d0 */
void init_AllocateKind0bSceneSlot(void)
{
	int r;
	r = gm_StartFilteredEntitySearch(1, 5, 0xb);
	if (r != 0) {
		init_AllocateGebaeudeSceneSlot(r);
	}
}
