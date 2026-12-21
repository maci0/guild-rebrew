void d3_ReleaseStockModel(int);

/* ADDRESS: GOLD 0x0044e2c0 */
/* ADDRESS: GOLDDE 0x0044e2c0 */
void d3_RefreshObjectMeshIfPresent(int a)
{
	if (a != 0 && *(int*) (a + 0x1dc) > 0) {
		d3_ReleaseStockModel(a);
	}
}
