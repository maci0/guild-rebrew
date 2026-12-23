extern float flt_0_2;
extern float g_5ebbfc;
extern float g_fc2990[4];
extern float g_fc2980[4];
extern float g_fc2970[4];
#define D3_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D3_MIN(a, b) ((a) < (b) ? (a) : (b))
#if defined(REBREW_GOLD)
/* clang-format off */
#include <math.h>
/* clang-format on */

void d3_LerpVec3(float*, float*, float, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_NormalizeVector(float*);
void d3_TransposeMatrix4x4(float*, float*);

extern char* d3_ActiveCamera;
extern float d3_UnitAxisVectors[3];
extern float d3_FrustumCornerRays[20];

/* ADDRESS: GOLD 0x0045d020 */
/* ADDRESS: GOLDDE 0x0045d030 */
void d3_RebuildSkyDomeMesh(unsigned char* p)
{
	float m[16];
	float v[4];
	float corners[4][4];
	float edges[2][4];
	int r;
	int c;
	int sample;
	int count;
	float t;

	if (p == 0) {
		return;
	}

	v[0] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x18c) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x19c) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1ac);
	v[1] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x190) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a0) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b0);
	v[2] = d3_UnitAxisVectors[0] * *(float*) (d3_ActiveCamera + 0x194) +
		   d3_UnitAxisVectors[1] * *(float*) (d3_ActiveCamera + 0x1a4) +
		   d3_UnitAxisVectors[2] * *(float*) (d3_ActiveCamera + 0x1b4);

	*(float*) (p + 0xab0) = (float) fmod(d3_SignedPlanarAngle(d3_UnitAxisVectors, v), 6.2831854820251465);
	*(unsigned int*) (p + 0xaa8) = 0x30;

	d3_TransposeMatrix4x4((float*) (d3_ActiveCamera + 0x18c), m);

	corners[0][0] = g_fc2990[0] * m[0] + g_fc2990[1] * m[4] + g_fc2990[2] * m[8];
	corners[0][1] = g_fc2990[0] * m[1] + g_fc2990[1] * m[5] + g_fc2990[2] * m[9];
	corners[0][2] = g_fc2990[0] * m[2] + g_fc2990[1] * m[6] + g_fc2990[2] * m[10];
	corners[1][0] = g_fc2980[0] * m[0] + g_fc2980[1] * m[4] + g_fc2980[2] * m[8];
	corners[1][1] = g_fc2980[0] * m[1] + g_fc2980[1] * m[5] + g_fc2980[2] * m[9];
	corners[1][2] = g_fc2980[0] * m[2] + g_fc2980[1] * m[6] + g_fc2980[2] * m[10];
	corners[2][0] = g_fc2970[0] * m[0] + g_fc2970[1] * m[4] + g_fc2970[2] * m[8];
	corners[2][1] = g_fc2970[0] * m[1] + g_fc2970[1] * m[5] + g_fc2970[2] * m[9];
	corners[2][2] = g_fc2970[0] * m[2] + g_fc2970[1] * m[6] + g_fc2970[2] * m[10];
	corners[3][0] = d3_FrustumCornerRays[0] * m[0] + d3_FrustumCornerRays[1] * m[4] + d3_FrustumCornerRays[2] * m[8];
	corners[3][1] = d3_FrustumCornerRays[0] * m[1] + d3_FrustumCornerRays[1] * m[5] + d3_FrustumCornerRays[2] * m[9];
	corners[3][2] = d3_FrustumCornerRays[0] * m[2] + d3_FrustumCornerRays[1] * m[6] + d3_FrustumCornerRays[2] * m[10];

	for (r = 0; r < 6; r++) {
		t = (float) r * 0.2f;
		d3_LerpVec3(corners[0], corners[2], t, edges[0]);
		d3_LerpVec3(corners[1], corners[3], t, edges[1]);
		for (c = 0; c < 8; c++) {
			sample = c + r * 8;
			d3_LerpVec3(edges[0], edges[1], (float) c * 0.14285715f, (float*) (p + 0x600 + sample * 16));
			d3_NormalizeVector((float*) (p + 0x600 + sample * 16));
			p[sample * 32 + 0x16] = *(float*) (p + 0x604 + sample * 16) > *(float*) (p + 0xab4) ? 1 : 0;
			p[sample * 32 + 0x17] = (unsigned char) (int) D3_MIN(
				255.0f,
				D3_MAX(0.0f, (*(float*) (p + 0x604 + sample * 16) - *(float*) (p + 0xab8)) * *(float*) (p + 0xabc))
			);
		}
	}

	count = 0;
	for (r = 0; r < 5; r++) {
		for (c = 0; c < 7; c++) {
			if (p[(r * 8 + c) * 32 + 0x16] != 0 && p[(r * 8 + c) * 32 + 0x36] != 0 &&
				p[(r * 8 + c) * 32 + 0x116] != 0 && p[(r * 8 + c) * 32 + 0x136] != 0 &&
				(p[(r * 8 + c) * 32 + 0x17] > 0 || p[(r * 8 + c) * 32 + 0x37] > 0 || p[(r * 8 + c) * 32 + 0x117] > 0 ||
				 p[(r * 8 + c) * 32 + 0x137] > 0)) {
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 1);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 8);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 1);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 9);
				((short*) (p + 0x900))[count++] = (short) (r * 8 + c + 8);
			}
		}
	}
	*(int*) (p + 0xaac) = count;
}
#else
extern float d3_FrustumCornerRays[];
extern const float d3_UnitAxisVectors[3];
/* clang-format off */
#include <math.h>
/* clang-format on */

extern char* d3_ActiveCamera;

void d3_LerpVec3(float*, float*, float, float*);
float d3_SignedPlanarAngle(float*, float*);
void d3_NormalizeVector(float*);
float* __stdcall D3DXMatrixTranspose(float*, const float*);

/* ADDRESS: GOLDTL 0x00459050 */
/* ADDRESS: GOLDDETL 0x0044e810 */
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
	float* directions;
	short* indices;
	void* locked_indices;
	void* index_buffer;
	void** buffer_vtable;
	int row;
	int column;
	int index_count;
	int sample_index;
	unsigned char* visible_cell;
	unsigned char* alpha;

	sky = (unsigned char*) sky_handle;
	if (sky == 0) {
		return;
	}
	camera_matrix = (float*) (d3_ActiveCamera + 0x18c);
	heading[0] = d3_UnitAxisVectors[0] * camera_matrix[0] + d3_UnitAxisVectors[1] * camera_matrix[4] +
				 d3_UnitAxisVectors[2] * camera_matrix[8];
	heading[1] = d3_UnitAxisVectors[0] * camera_matrix[1] + d3_UnitAxisVectors[1] * camera_matrix[5] +
				 d3_UnitAxisVectors[2] * camera_matrix[9];
	heading[2] = d3_UnitAxisVectors[0] * camera_matrix[2] + d3_UnitAxisVectors[1] * camera_matrix[6] +
				 d3_UnitAxisVectors[2] * camera_matrix[10];
	*(float*) (sky + 0x14) =
		(float) fmod(d3_SignedPlanarAngle((float*) d3_UnitAxisVectors, heading), 6.2831854820251465);
	*(unsigned int*) (sky + 0xc) = 0x30;
	camera_matrix = (float*) (d3_ActiveCamera + 0x18c);
	D3DXMatrixTranspose(matrix, camera_matrix);
	corner_d[0] = d3_FrustumCornerRays[12] * matrix[0] + d3_FrustumCornerRays[13] * matrix[4] +
				  d3_FrustumCornerRays[14] * matrix[8];
	corner_d[1] = d3_FrustumCornerRays[12] * matrix[1] + d3_FrustumCornerRays[13] * matrix[5] +
				  d3_FrustumCornerRays[14] * matrix[9];
	corner_d[2] = d3_FrustumCornerRays[12] * matrix[2] + d3_FrustumCornerRays[13] * matrix[6] +
				  d3_FrustumCornerRays[14] * matrix[10];
	corner_c[0] = d3_FrustumCornerRays[8] * matrix[0] + d3_FrustumCornerRays[9] * matrix[4] +
				  d3_FrustumCornerRays[10] * matrix[8];
	corner_c[1] = d3_FrustumCornerRays[8] * matrix[1] + d3_FrustumCornerRays[9] * matrix[5] +
				  d3_FrustumCornerRays[10] * matrix[9];
	corner_c[2] = d3_FrustumCornerRays[8] * matrix[2] + d3_FrustumCornerRays[9] * matrix[6] +
				  d3_FrustumCornerRays[10] * matrix[10];
	corner_b[0] =
		d3_FrustumCornerRays[4] * matrix[0] + d3_FrustumCornerRays[5] * matrix[4] + d3_FrustumCornerRays[6] * matrix[8];
	corner_b[1] =
		d3_FrustumCornerRays[4] * matrix[1] + d3_FrustumCornerRays[5] * matrix[5] + d3_FrustumCornerRays[6] * matrix[9];
	corner_b[2] = d3_FrustumCornerRays[4] * matrix[2] + d3_FrustumCornerRays[5] * matrix[6] +
				  d3_FrustumCornerRays[6] * matrix[10];
	corner_a[0] =
		d3_FrustumCornerRays[0] * matrix[0] + d3_FrustumCornerRays[1] * matrix[4] + d3_FrustumCornerRays[2] * matrix[8];
	corner_a[1] =
		d3_FrustumCornerRays[0] * matrix[1] + d3_FrustumCornerRays[1] * matrix[5] + d3_FrustumCornerRays[2] * matrix[9];
	corner_a[2] = d3_FrustumCornerRays[0] * matrix[2] + d3_FrustumCornerRays[1] * matrix[6] +
				  d3_FrustumCornerRays[2] * matrix[10];
	alpha = sky + 0x60;
	visible_cell = sky + 0x30;
	directions = (float*) (sky + 0x94);
	for (row = 0; row < 6; row++) {
		row_fraction = (float) row * 0.2f;
		d3_LerpVec3(corner_d, corner_b, row_fraction, edge_db);
		d3_LerpVec3(corner_c, corner_a, row_fraction, edge_ca);
		for (column = 0; column < 8; column++) {
			d3_LerpVec3(edge_db, edge_ca, (float) column * 0.14285715f, directions - 1);
			d3_NormalizeVector(directions - 1);
			*visible_cell = directions[0] > *(float*) (sky + 0x18);
			alpha_value = (directions[0] - *(float*) (sky + 0x1c)) * *(float*) (sky + 0x20);
			if (!(0.0f > alpha_value) && 255.0f < alpha_value) {
				alpha_value = 255.0f;
			}
			else if (0.0f > alpha_value) {
				alpha_value = 0.0f;
			}
			visible_cell++;
			*alpha = (unsigned char) alpha_value;
			directions += 4;
			alpha++;
		}
	}
	index_count = 0;
	index_buffer = *(void**) (sky + 4);
	buffer_vtable = *(void***) index_buffer;
	((void(__stdcall*)(void*, unsigned int, unsigned int, void**, unsigned int))
		 buffer_vtable[11])(index_buffer, 0, 0x1a4, &locked_indices, 0x2000);
	indices = locked_indices;
	for (row = 0; row < 5; row++) {
		for (column = 0; column < 7; column++) {
			sample_index = column + row * 8;
			if (sky[0x30 + sample_index] && sky[0x31 + sample_index] && sky[0x38 + sample_index] &&
				sky[0x39 + sample_index]) {
				if (sky[0x60 + sample_index] > 0 || sky[0x61 + sample_index] > 0 || sky[0x68 + sample_index] > 0 ||
					sky[0x39 + sample_index] > 0) {
					indices[index_count] = (short) (column + row * 8);
					index_count++;
					indices[index_count] = (short) (column + row * 8 + 1);
					index_count++;
					indices[index_count] = (short) (column + row * 8 + 8);
					index_count++;
					indices[index_count] = (short) (column + row * 8 + 1);
					index_count++;
					indices[index_count] = (short) (column + row * 8 + 9);
					index_count++;
					indices[index_count] = (short) (column + row * 8 + 8);
					index_count++;
				}
			}
		}
	}
	index_buffer = *(void**) (sky + 4);
	buffer_vtable = *(void***) index_buffer;
	((void(__stdcall*)(void*)) buffer_vtable[12])(index_buffer);
	*(int*) (sky + 0x10) = index_count;
}
#endif
