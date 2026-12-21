/* Inferred name: append eight view-space bounds corners to the mesh vertices. */
/* ADDRESS: GOLD 0x00459aa0 */
/* ADDRESS: GOLDDE 0x00459ab0 */
char* d3_TransformMorphBoundsCorners(char* object, char* mesh, float* matrix)
{
	float low[4];
	float high[4];
	float corners[8][4];
	float* point;
	char* slot;
	char* frame;
	char* chain_ptr;
	char* output;
	int i;

	(void) object;
	if (*(int*) (mesh + 8) == 0) {
		return 0;
	}
	if (mesh[0x194]) {
		low[0] = 1.0e10f;
		low[1] = 1.0e10f;
		low[2] = 1.0e10f;
		high[0] = -1.0e10f;
		high[1] = -1.0e10f;
		high[2] = -1.0e10f;
		slot = mesh + 0x84;
		for (i = 3; i != 0; i--) {
			chain_ptr = *(char**) slot;
			if (chain_ptr) {
				frame = *(char**) (chain_ptr + 0x15c) + *(int*) (slot - 0x68) * 0xc0;
				if (*(float*) (frame + 0x3c) > low[0]) {
				}
				else {
					low[0] = *(float*) (frame + 0x3c);
				}
				if (*(float*) (frame + 0x40) > low[1]) {
				}
				else {
					low[1] = *(float*) (frame + 0x40);
				}
				if (*(float*) (frame + 0x44) > low[2]) {
				}
				else {
					low[2] = *(float*) (frame + 0x44);
				}
				if (*(float*) (frame + 0x48) < high[0]) {
				}
				else {
					high[0] = *(float*) (frame + 0x48);
				}
				if (*(float*) (frame + 0x4c) < high[1]) {
				}
				else {
					high[1] = *(float*) (frame + 0x4c);
				}
				if (high[2] > *(float*) (frame + 0x50)) {
				}
				else {
					high[2] = *(float*) (frame + 0x50);
				}
			}
			slot += 0x7c;
		}
		corners[0][0] = low[0];
		corners[1][0] = high[0];
		corners[0][1] = low[1];
		corners[2][0] = low[0];
		corners[2][1] = high[1];
		corners[3][0] = high[0];
		corners[1][1] = low[1];
		corners[3][1] = high[1];
		corners[2][2] = low[2];
		corners[1][2] = low[2];
		corners[0][2] = low[2];
		corners[3][2] = low[2];
		corners[4][0] = low[0];
		corners[4][1] = low[1];
		corners[4][2] = high[2];
		corners[5][0] = high[0];
		corners[5][2] = high[2];
		corners[6][2] = high[2];
		corners[7][2] = high[2];
		corners[5][1] = low[1];
		corners[6][0] = low[0];
		corners[7][1] = high[1];
		corners[7][0] = high[0];
		corners[6][1] = high[1];
		point = corners[0];
		output = *(char**) mesh + *(int*) (mesh + 8) * 0x50;
		for (i = 8; i != 0; i--, point += 4, output += 0x50) {
			*(float*) output = point[1] * matrix[4] + point[0] * matrix[0] + point[2] * matrix[8] + matrix[12];
			*(float*) (output + 4) = point[0] * matrix[1] + point[1] * matrix[5] + point[2] * matrix[9] + matrix[13];
			*(float*) (output + 8) = point[0] * matrix[2] + point[1] * matrix[6] + point[2] * matrix[10] + matrix[14];
		}
	}
	else {
		output = *(char**) mesh + *(int*) (mesh + 8) * 0x50;
		for (i = 8; i != 0; i--, output += 0x50) {
			point = *(float**) (output + 0x48);
			*(float*) output = point[1] * matrix[4] + matrix[0] * point[0] + matrix[8] * point[2] + matrix[12];
			*(float*) (output + 4) = matrix[1] * point[0] + point[1] * matrix[5] + point[2] * matrix[9] + matrix[13];
			*(float*) (output + 8) = matrix[2] * point[0] + point[1] * matrix[6] + point[2] * matrix[10] + matrix[14];
		}
	}
	return *(char**) mesh + *(int*) (mesh + 8) * 0x50;
}
