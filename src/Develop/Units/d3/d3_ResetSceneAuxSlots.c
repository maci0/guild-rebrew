void d3_CleanupObjectAuxSlots();
extern int d3_ActiveScene;

void d3_TraverseSceneObjects(int, int, int, int);

/* ADDRESS: GOLDDETL 0x0044c420 */
void d3_ResetSceneAuxSlots(void)
{
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (int) d3_CleanupObjectAuxSlots);
}
