#if defined(REBREW_GOLD)
#include <math.h>

void d3_LerpVec3(float*, float*, float, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_NormalizeVector(float*);
void d3_TransposeMatrix4x4(float*, float*);

/* ADDRESS: GOLD 0x0045d020 */
void d3_RebuildSkyDomeMesh(int self)
{
	unsigned char* p;
	float* src;
	float m[16];
	float v[4];
	float dr[4];
	float cr[4];
	float br[4];
	float ar[4];
	float o1[4];
	float o2[4];
	float u;
	float* vp;
	short* ind;
	int r, c, count;
	unsigned char* cell;
	unsigned char* rowCell;
	float* c990;
	float* c980;
	float* c970;
	float* c960;
	float* axis;

	p = (unsigned char*) self;
	if (p == 0) {
		return;
	}
	src = (float*) (*(char**) 0xfc2dec + 0x18c);
	axis = (float*) 0x5ebb74;
	v[0] = axis[0] * src[0] + axis[1] * src[4] + axis[2] * src[8];
	v[1] = axis[0] * src[1] + axis[1] * src[5] + axis[2] * src[9];
	v[2] = axis[0] * src[2] + axis[1] * src[6] + axis[2] * src[10];
	*(float*) (p + 0xab0) = (float) fmod(d3_SignedPlanarAngle(axis, v), 6.2831854820251465);
	*(unsigned int*) (p + 0xaa8) = 0x30;
	d3_TransposeMatrix4x4(src, m);
	c990 = (float*) 0xfc2990;
	c980 = (float*) 0xfc2980;
	c970 = (float*) 0xfc2970;
	c960 = (float*) 0xfc2960;
	dr[0] = c990[0] * m[0] + c990[1] * m[4] + c990[2] * m[8];
	dr[1] = c990[0] * m[1] + c990[1] * m[5] + c990[2] * m[9];
	dr[2] = c990[0] * m[2] + c990[1] * m[6] + c990[2] * m[10];
	cr[0] = c980[0] * m[0] + c980[1] * m[4] + c980[2] * m[8];
	cr[1] = c980[0] * m[1] + c980[1] * m[5] + c980[2] * m[9];
	cr[2] = c980[0] * m[2] + c980[1] * m[6] + c980[2] * m[10];
	br[0] = c970[0] * m[0] + c970[1] * m[4] + c970[2] * m[8];
	br[1] = c970[0] * m[1] + c970[1] * m[5] + c970[2] * m[9];
	br[2] = c970[0] * m[2] + c970[1] * m[6] + c970[2] * m[10];
	ar[0] = c960[0] * m[0] + c960[1] * m[4] + c960[2] * m[8];
	ar[1] = c960[0] * m[1] + c960[1] * m[5] + c960[2] * m[9];
	ar[2] = c960[0] * m[2] + c960[1] * m[6] + c960[2] * m[10];
	vp = (float*) (p + 0x604);
	cell = p + 0x17;
	for (r = 0; r < 6; r++) {
		u = (float) r * 0.2f;
		d3_LerpVec3(dr, br, u, o1);
		d3_LerpVec3(cr, ar, u, o2);
		for (c = 0; c < 8; c++) {
			d3_LerpVec3(o1, o2, (float) c * 0.1428571492433548f, vp - 1);
			d3_NormalizeVector(vp - 1);
			cell[-1] = (unsigned char) (vp[0] > *(float*) (p + 0xab4));
			u = (vp[0] - *(float*) (p + 0xab8)) * *(float*) (p + 0xabc);
			if (u >= 0.0f && u > 255.0f) {
				u = 255.0f;
			} else if (u < 0.0f) {
				u = 0.0f;
			}
			cell[0] = (unsigned char) (int) u;
			vp += 4;
			cell += 0x20;
		}
	}
	rowCell = p + 0x36;
	count = 0;
	for (r = 0; r < 5; r++, rowCell += 0x100) {
		ind = (short*) (p + 0x900 + count * 2);
		cell = rowCell;
		for (c = 0; c < 7; c++, cell += 0x20) {
			if (cell[-0x20] && cell[0] && cell[0xe0] && cell[0x100] &&
				(cell[-0x1f] || cell[1] || cell[0xe1] || cell[0x101])) {
				ind[0] = (short) (c + r * 8);
				ind[1] = (short) (c + 1 + r * 8);
				ind[2] = (short) (c + 8 + r * 8);
				ind[3] = (short) (c + 1 + r * 8);
				ind[4] = (short) (c + 9 + r * 8);
				ind[5] = (short) (c + 8 + r * 8);
				count += 6;
				ind += 6;
			}
		}
	}
	*(int*) (p + 0xaac) = count;
}
#else
extern float d3_FrustumCornerRays[];
extern const float d3_UnitAxisVectors[3];
#include <math.h>

extern char* d3_ActiveCamera;

void d3_LerpVec3(float*, float*, float, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_NormalizeVector(float*);
float* __stdcall D3DXMatrixTranspose(float*, const float*);

/* ADDRESS: GOLDTL 0x00459050 */
/* ADDRESS: GOLDDE 0x0044e810 */
void d3_RebuildSkyDomeMesh(int sky_handle)
{
	unsigned char* sky;
	float* camera_matrix;
	float matrix[16];
	float heading[4];
	float corner_d[4];
	float corner_c[4];
	float corner_b[4];
	float corner_a[4];
	float edge_db[4];
	float edge_ca[4];
	float row_fraction;
	float alpha_value;
	float (*directions)[8][4];
	short* indices;
	void* locked_indices;
	void* index_buffer;
	void** buffer_vtable;
	int row;
	int column;
	int index_count;
	int sample_index;
	unsigned char* alpha_cell;
	unsigned char (*visible)[8];
	unsigned char (*alpha)[8];

	sky = (unsigned char*) sky_handle;
	if (sky == 0) {
		return;
	}
	camera_matrix = (float*) (d3_ActiveCamera + 0x18c);
	heading[0] = d3_UnitAxisVectors[0] * camera_matrix[0]
		+ d3_UnitAxisVectors[1] * camera_matrix[4]
		+ d3_UnitAxisVectors[2] * camera_matrix[8];
	heading[1] = d3_UnitAxisVectors[0] * camera_matrix[1]
		+ d3_UnitAxisVectors[1] * camera_matrix[5]
		+ d3_UnitAxisVectors[2] * camera_matrix[9];
	heading[2] = d3_UnitAxisVectors[0] * camera_matrix[2]
		+ d3_UnitAxisVectors[1] * camera_matrix[6]
		+ d3_UnitAxisVectors[2] * camera_matrix[10];
	*(float*) (sky + 0x14) = (float) fmod(d3_SignedPlanarAngle((float*) d3_UnitAxisVectors, heading), 6.2831854820251465);
	*(unsigned int*) (sky + 0xc) = 0x30;
	camera_matrix = (float*) (d3_ActiveCamera + 0x18c);
	D3DXMatrixTranspose(matrix, camera_matrix);
	corner_d[0] = d3_FrustumCornerRays[12] * matrix[0]
		+ d3_FrustumCornerRays[13] * matrix[4]
		+ d3_FrustumCornerRays[14] * matrix[8];
	corner_d[1] = d3_FrustumCornerRays[12] * matrix[1]
		+ d3_FrustumCornerRays[13] * matrix[5]
		+ d3_FrustumCornerRays[14] * matrix[9];
	corner_d[2] = d3_FrustumCornerRays[12] * matrix[2]
		+ d3_FrustumCornerRays[13] * matrix[6]
		+ d3_FrustumCornerRays[14] * matrix[10];
	corner_c[0] = d3_FrustumCornerRays[8] * matrix[0]
		+ d3_FrustumCornerRays[9] * matrix[4]
		+ d3_FrustumCornerRays[10] * matrix[8];
	corner_c[1] = d3_FrustumCornerRays[8] * matrix[1]
		+ d3_FrustumCornerRays[9] * matrix[5]
		+ d3_FrustumCornerRays[10] * matrix[9];
	corner_c[2] = d3_FrustumCornerRays[8] * matrix[2]
		+ d3_FrustumCornerRays[9] * matrix[6]
		+ d3_FrustumCornerRays[10] * matrix[10];
	corner_b[0] = d3_FrustumCornerRays[4] * matrix[0]
		+ d3_FrustumCornerRays[5] * matrix[4]
		+ d3_FrustumCornerRays[6] * matrix[8];
	corner_b[1] = d3_FrustumCornerRays[4] * matrix[1]
		+ d3_FrustumCornerRays[5] * matrix[5]
		+ d3_FrustumCornerRays[6] * matrix[9];
	corner_b[2] = d3_FrustumCornerRays[4] * matrix[2]
		+ d3_FrustumCornerRays[5] * matrix[6]
		+ d3_FrustumCornerRays[6] * matrix[10];
	corner_a[0] = d3_FrustumCornerRays[0] * matrix[0]
		+ d3_FrustumCornerRays[1] * matrix[4]
		+ d3_FrustumCornerRays[2] * matrix[8];
	corner_a[1] = d3_FrustumCornerRays[0] * matrix[1]
		+ d3_FrustumCornerRays[1] * matrix[5]
		+ d3_FrustumCornerRays[2] * matrix[9];
	corner_a[2] = d3_FrustumCornerRays[0] * matrix[2]
		+ d3_FrustumCornerRays[1] * matrix[6]
		+ d3_FrustumCornerRays[2] * matrix[10];
	directions = (float (*)[8][4]) (sky + 0x90);
	visible = (unsigned char (*)[8]) (sky + 0x30);
	alpha = (unsigned char (*)[8]) (sky + 0x60);
	for (row = 0; row < 6; row++) {
		row_fraction = (float) row * 0.2f;
		d3_LerpVec3(corner_d, corner_b, row_fraction, edge_db);
		d3_LerpVec3(corner_c, corner_a, row_fraction, edge_ca);
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edge_db, edge_ca, (float) column * 0.14285715f, directions[row][column]);
			d3_NormalizeVector(directions[row][column]);
			visible[row][column] = directions[row][column][1] > *(float*) (sky + 0x18);
			alpha_value = (directions[row][column][1] - *(float*) (sky + 0x1c)) * *(float*) (sky + 0x20);
			if (!(0.0f > alpha_value) && 255.0f < alpha_value) {
				alpha_value = 255.0f;
			} else if (0.0f > alpha_value) {
				alpha_value = 0.0f;
			}
			alpha[row][column] = (unsigned char) alpha_value;
		}
	}
	index_count = 0;
	index_buffer = *(void**) (sky + 4);
	buffer_vtable = *(void***) index_buffer;
	((void (__stdcall*) (void*, unsigned int, unsigned int, void**, unsigned int)) buffer_vtable[11])(
		index_buffer, 0, 0x1a4, &locked_indices, 0x2000);
	indices = (short*) locked_indices;
	for (row = 0; row < 5; row++) {
		alpha_cell = sky + 0x60 + row * 8;
		for (column = 0; column < 7; column++, alpha_cell++) {
			sample_index = column + row * 8;
			if (*(unsigned char*) (sky + 0x30 + sample_index)
				&& *(unsigned char*) (sky + 0x31 + sample_index)
				&& *(unsigned char*) (sky + 0x38 + sample_index)
				&& *(unsigned char*) (sky + 0x39 + sample_index)) {
				/* Native code reuses visibility for the final alpha test. */
				if (alpha_cell[0] > 0
					|| *(unsigned char*) (sky + 0x61 + sample_index) > 0
					|| *(unsigned char*) (sky + 0x68 + sample_index) > 0
					|| *(unsigned char*) (sky + 0x39 + sample_index) > 0) {
					indices[index_count] = (short) sample_index;
					index_count++;
					indices[index_count] = (short) (sample_index + 1);
					index_count++;
					indices[index_count] = (short) (sample_index + 8);
					index_count++;
					indices[index_count] = (short) (sample_index + 1);
					index_count++;
					indices[index_count] = (short) (sample_index + 9);
					index_count++;
					indices[index_count] = (short) (sample_index + 8);
					index_count++;
				}
			}
		}
	}
	index_buffer = *(void**) (sky + 4);
	buffer_vtable = *(void***) index_buffer;
	((void (__stdcall*) (void*)) buffer_vtable[12])(index_buffer);
	*(int*) (sky + 0x10) = index_count;
}
#endif

