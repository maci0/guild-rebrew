/* Inferred name: append eight view-space bounds corners to the mesh vertices. */
/* ADDRESS: GOLD 0x00459aa0 */
char* d3_TransformMorphBoundsCorners(char* object, char* mesh, float* matrix)
{
	float low0;
	float low1;
	float low2;
	float high0;
	float high1;
	float high2;
	float corners[8][4];
	float* point;
	char* slot;
	char* frame;
	char* chain_ptr;
	char* output;
	int count;
	int i;

	(void) object;
	count = *(int*) (mesh + 8);
	if (count == 0) {
		return 0;
	}
	if (mesh[0x194]) {
		low0 = 1.0e10f;
		low1 = 1.0e10f;
		low2 = 1.0e10f;
		high0 = -1.0e10f;
		high1 = -1.0e10f;
		high2 = -1.0e10f;
		slot = mesh + 0x84;
		for (i = 3; i != 0; i--) {
			chain_ptr = *(char**) slot;
			if (chain_ptr) {
				frame = *(char**) (chain_ptr + 0x15c) + *(int*) (slot - 0x68) * 0xc0;
				if (*(float*) (frame + 0x3c) > low0) {
					low0 = *(float*) (frame + 0x3c);
				}
				if (*(float*) (frame + 0x40) > low1) {
					low1 = *(float*) (frame + 0x40);
				}
				if (*(float*) (frame + 0x44) > low2) {
					low2 = *(float*) (frame + 0x44);
				}
				if (*(float*) (frame + 0x48) < high0) {
					high0 = *(float*) (frame + 0x48);
				}
				if (*(float*) (frame + 0x4c) < high1) {
					high1 = *(float*) (frame + 0x4c);
				}
				if (*(float*) (frame + 0x50) < high2) {
					high2 = *(float*) (frame + 0x50);
				}
			}
			slot += 0x7c;
		}
		corners[0][0] = low0;
		corners[0][1] = low1;
		corners[0][2] = low2;
		corners[1][0] = high0;
		corners[1][1] = low1;
		corners[1][2] = low2;
		corners[2][0] = low0;
		corners[2][1] = high1;
		corners[2][2] = low2;
		corners[3][0] = high0;
		corners[3][1] = high1;
		corners[3][2] = low2;
		corners[4][0] = low0;
		corners[4][1] = low1;
		corners[4][2] = high2;
		corners[5][0] = high0;
		corners[5][1] = low1;
		corners[5][2] = high2;
		corners[6][0] = low0;
		corners[6][1] = high1;
		corners[6][2] = high2;
		corners[7][0] = high0;
		corners[7][1] = high1;
		corners[7][2] = high2;
		output = *(char**) mesh + count * 0x50;
		point = corners[0];
		for (i = 8; i != 0; i--) {
			*(float*) output = point[2] * matrix[8] + point[1] * matrix[4] + point[0] * matrix[0] + matrix[12];
			*(float*) (output + 4) = point[2] * matrix[9] + point[1] * matrix[5] + matrix[1] * point[0] + matrix[13];
			*(float*) (output + 8) = point[2] * matrix[10] + point[1] * matrix[6] + matrix[2] * point[0] + matrix[14];
			point += 4;
			output += 0x50;
		}
	}
	else {
		output = *(char**) mesh + count * 0x50;
		for (i = 8; i != 0; i--) {
			point = *(float**) (output + 0x48);
			output += 0x50;
			*(float*) (output - 0x50) = point[1] * matrix[4] + matrix[0] * point[0] + matrix[8] * point[2] + matrix[12];
			*(float*) (output - 0x4c) = point[1] * matrix[5] + point[0] * matrix[1] + matrix[9] * point[2] + matrix[13];
			*(float*) (output - 0x48) =
				point[1] * matrix[6] + point[0] * matrix[2] + matrix[10] * point[2] + matrix[14];
		}
	}
	return *(char**) mesh + *(int*) (mesh + 8) * 0x50;
}
