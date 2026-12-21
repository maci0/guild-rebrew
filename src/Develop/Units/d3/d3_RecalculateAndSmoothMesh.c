int d3_RecalculateObjectBounds(int);
int d3_CalculateMeshNormals(int);

/* ADDRESS: GOLDDE 0x0044d1c0 */
void d3_RecalculateAndSmoothMesh(int a, char b)
{
	d3_RecalculateObjectBounds(a);
	if (b != 0) {
		d3_CalculateMeshNormals(a);
	}
}
