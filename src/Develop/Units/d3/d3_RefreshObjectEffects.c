extern char d3_SceneRenderListTailSentinel[];
void d3_FreeObjectLightNodes(void);
void d3_VisitSceneObjectsUntilStopped(int scene, int node, int flags, int callback, int context);
void d3_DestroyEffect(int);

/* ADDRESS: GOLD 0x00447f70 */
/* ADDRESS: GOLDDE 0x00447f70 */
unsigned char d3_RefreshObjectEffects(int obj, int* pair)
{
	int p;
	int n;

	d3_VisitSceneObjectsUntilStopped(*pair, 0, 7, (int) d3_FreeObjectLightNodes, obj);
	*(int*) (obj + 0x208) = pair[1];
	p = *(int*) (*pair + 0xa4);
	while (p != ((int) d3_SceneRenderListTailSentinel)) {
		n = *(int*) (p + 0x314);
		if (*(int*) (p + 0x2e0) == obj) {
			d3_DestroyEffect(p);
		}
		p = n;
	}
	return 1;
}
