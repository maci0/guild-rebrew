extern int d2_DependencyDiagramFormId;

void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x004fa640 */
/* ADDRESS: GOLDDE 0x0050c4d0 */
void d2_CloseDependencyDiagram(void)
{
	d2_DestroyForm(*&d2_DependencyDiagramFormId);
}
