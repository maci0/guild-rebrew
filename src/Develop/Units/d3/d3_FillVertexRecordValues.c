/* ADDRESS: GOLD 0x00459f80 */
/* d3_FillVertexRecordValues: fill stride-0x1c slots with val. */

void d3_FillVertexRecordValues(int val, int n, int* out)
{
	int i;
	for (i = 0; i < n; i++) {
		*out = val;
		out += 0x1c / 4;
	}
}
