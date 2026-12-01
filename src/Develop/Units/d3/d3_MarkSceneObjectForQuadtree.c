
/* Mark eligible scene objects for the edition's quadtree update. */

/* ADDRESS: GOLDTL 0x00514f90 */
/* ADDRESS: GOLDDE 0x004ffa00 */
void __cdecl d3_MarkSceneObjectForQuadtree(char* a)
{
	int t;
	t = *(int*) (a + 0x220);
	if (t == 3 || t == 4 || t == 1 || t == 0) {
#if defined(REBREW_GOLD)
		a[0x213] |= 4;
#else
		a[0x217] |= 1;
#endif
	}
}
