extern int d2_DependencyDiagramFormId;


void d2_DestroyForm(int);

/* ADDRESS: GOLDDE 0x004fa640 */
void d2_CloseDependencyDiagram(void)
{
	d2_DestroyForm(*&d2_DependencyDiagramFormId);
}
