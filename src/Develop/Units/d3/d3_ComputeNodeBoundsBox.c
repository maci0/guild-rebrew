/* ADDRESS: GOLDTL 0x00455910 */
/* ADDRESS: GOLDDETL 0x0044b0d0 */
int d3_ComputeNodeBoundsBox(int unused, int node, float* matrix)
{
	float corners[32];
	float mn[4];
	float mx[4];

	if (*(int*) (node + 0x310) == 0) {
		return 0;
	}
	if (*(char*) (node + 0x4a0) != 0) {
		int* slot;
		int i;
		int rec;
		int base;
		mn[0] = 1e10f;
		mn[1] = 1e10f;
		mn[2] = 1e10f;
		mx[0] = -1e10f;
		mx[1] = -1e10f;
		mx[2] = -1e10f;
		slot = (int*) (node + 0x390);
		i = 3;
		do {
			if (*slot != 0) {
				rec = *(int*) (*slot + 0x15c);
				base = slot[-0x1a] * 0xc0 + rec;
				if (!(*(float*) (base + 0x3c) > mn[0])) {
					mn[0] = (float) *(float*) (base + 0x3c);
				}
				if (!(*(float*) (base + 0x40) > mn[1])) {
					mn[1] = (float) *(float*) (base + 0x40);
				}
				if (!(*(float*) (base + 0x44) > mn[2])) {
					mn[2] = (float) *(float*) (base + 0x44);
				}
				if (!(*(float*) (base + 0x48) < mx[0])) {
					mx[0] = (float) *(float*) (base + 0x48);
				}
				if (!(*(float*) (base + 0x4c) < mx[1])) {
					mx[1] = (float) *(float*) (base + 0x4c);
				}
				if (!(*(float*) (base + 0x50) < mx[2])) {
					mx[2] = (float) *(float*) (base + 0x50);
				}
				base = slot[-0x19] * 0xc0 + rec;
				if (!(*(float*) (base + 0x3c) > mn[0])) {
					mn[0] = (float) *(float*) (base + 0x3c);
				}
				if (!(*(float*) (base + 0x40) > mn[1])) {
					mn[1] = (float) *(float*) (base + 0x40);
				}
				if (!(*(float*) (base + 0x44) > mn[2])) {
					mn[2] = (float) *(float*) (base + 0x44);
				}
				if (!(*(float*) (base + 0x48) < mx[0])) {
					mx[0] = (float) *(float*) (base + 0x48);
				}
				if (!(*(float*) (base + 0x4c) < mx[1])) {
					mx[1] = (float) *(float*) (base + 0x4c);
				}
				if (!(*(float*) (base + 0x50) < mx[2])) {
					mx[2] = (float) *(float*) (base + 0x50);
				}
			}
			slot += 0x1f;
			i--;
		} while (i != 0);
		corners[0] = mn[0];
		corners[1] = mn[1];
		corners[2] = mn[2];
		corners[4] = mx[0];
		corners[5] = mn[1];
		corners[6] = mn[2];
		corners[8] = mn[0];
		corners[9] = mx[1];
		corners[10] = mn[2];
		corners[12] = mx[0];
		corners[13] = mx[1];
		corners[14] = mn[2];
		corners[16] = mn[0];
		corners[17] = mn[1];
		corners[20] = mx[0];
		corners[21] = mn[1];
		corners[24] = mn[0];
		corners[25] = mx[1];
		corners[28] = mx[0];
		corners[29] = mx[1];
		corners[18] = mx[2];
		corners[22] = mx[2];
		corners[26] = mx[2];
		corners[30] = mx[2];
		{
			float* p;
			float* q;
			p = (float*) (node + 8);
			q = corners;
			i = 8;
			do {
				p[0] = q[1] * matrix[4] + q[2] * matrix[8] + q[0] * matrix[0] + matrix[0xc];
				p[1] = q[1] * matrix[5] + q[2] * matrix[9] + q[0] * matrix[1] + matrix[0xd];
				p[2] = q[1] * matrix[6] + q[2] * matrix[10] + q[0] * matrix[2] + matrix[0xe];
				q += 4;
				p = (float*) ((char*) p + 0x50);
				i--;
			} while (i != 0);
		}
		return node;
	}
	{
		int i;
		int rec;
		float* p;
		p = (float*) (node + 8);
		for (i = 0; i < 0x60; i += 0xc) {
			rec = *(int*) (node + 0x318);
			p[0] = *(float*) (rec + i + 0x204) * matrix[0] + *(float*) (rec + i + 0x20c) * matrix[8] +
				   *(float*) (rec + i + 0x208) * matrix[4] + matrix[0xc];
			rec = *(int*) (node + 0x318);
			p[1] = *(float*) (rec + i + 0x204) * matrix[1] + *(float*) (rec + i + 0x20c) * matrix[9] +
				   *(float*) (rec + i + 0x208) * matrix[5] + matrix[0xd];
			rec = *(int*) (node + 0x318);
			p[2] = *(float*) (rec + i + 0x204) * matrix[2] + *(float*) (rec + i + 0x20c) * matrix[10] +
				   *(float*) (rec + i + 0x208) * matrix[6] + matrix[0xe];
			p = (float*) ((char*) p + 0x50);
		}
	}
	return node;
}
