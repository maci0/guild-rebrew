#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
	float x, y, z;
} D3_BOUNDS_VEC3;

typedef struct {
	float x, y, z, w;
} D3_BOUNDS_VEC4;

typedef struct {
	D3_BOUNDS_VEC4 lo;
	D3_BOUNDS_VEC4 hi;
} D3_BOUNDS_BOX;

/* SIZE 0x50 */
typedef struct {
	float x, y, z;
	char pad_0c[0x3c];
	D3_BOUNDS_VEC3* point;
	char pad_4c[4];
} D3_BOUNDS_VERTEX;

/* SIZE 0xc0 */
typedef struct {
	char pad_00[0x3c];
	D3_BOUNDS_VEC3 lo;
	D3_BOUNDS_VEC3 hi;
	char pad_54[0x6c];
} D3_BOUNDS_FRAME;

typedef struct {
	char pad_00[0x15c];
	D3_BOUNDS_FRAME* frames;
} D3_BOUNDS_ANIM;

/* SIZE 0x7c */
typedef struct {
	int frame_a;
	int frame_b;
	char pad_08[0x60];
	D3_BOUNDS_ANIM* anim;
	char pad_6c[0x10];
} D3_BOUNDS_CHANNEL;

/* The eight bounds corners follow the vertex_count vertices. */
typedef struct {
	D3_BOUNDS_VERTEX* vertices;
	int pad_04;
	int vertex_count;
	char pad_0c[0x10];
	D3_BOUNDS_CHANNEL channels[3];
	int pad_190;
	char animated;
} D3_BOUNDS_MESH;

/* Transforms the eight bounds corners of the mesh and returns the first. */
/* ADDRESS: GOLD 0x00459aa0 */
/* ADDRESS: GOLDDE 0x00459ab0 */
D3_BOUNDS_VERTEX* d3_ComputeNodeBoundsBox(char* object, D3_BOUNDS_MESH* n, float* matrix)
{
	float corners[8][4];
	D3_BOUNDS_BOX box;
	D3_BOUNDS_FRAME* frame;
	D3_BOUNDS_VERTEX* vertex;
	int i;

	if (n->vertex_count == 0) {
		return 0;
	}
	if (n->animated) {
		box.lo.x = 1e10f;
		box.lo.y = 1e10f;
		box.lo.z = 1e10f;
		box.hi.x = -1e10f;
		box.hi.y = -1e10f;
		box.hi.z = -1e10f;
		for (i = 0; i < 3; i++) {
			if (n->channels[i].anim != 0) {
				frame = &n->channels[i].anim->frames[n->channels[i].frame_a];
				box.lo.x = MIN(box.lo.x, frame->lo.x);
				box.lo.y = MIN(box.lo.y, frame->lo.y);
				box.lo.z = MIN(box.lo.z, frame->lo.z);
				box.hi.x = MAX(box.hi.x, frame->hi.x);
				box.hi.y = MAX(box.hi.y, frame->hi.y);
				box.hi.z = MAX(box.hi.z, frame->hi.z);
			}
		}
		corners[0][0] = box.lo.x;
		corners[0][1] = box.lo.y;
		corners[0][2] = box.lo.z;
		corners[1][0] = box.hi.x;
		corners[1][1] = box.lo.y;
		corners[1][2] = box.lo.z;
		corners[2][0] = box.lo.x;
		corners[2][1] = box.hi.y;
		corners[2][2] = box.lo.z;
		corners[3][0] = box.hi.x;
		corners[3][1] = box.hi.y;
		corners[3][2] = box.lo.z;
		corners[4][0] = box.lo.x;
		corners[4][1] = box.lo.y;
		corners[4][2] = box.hi.z;
		corners[5][0] = box.hi.x;
		corners[5][1] = box.lo.y;
		corners[5][2] = box.hi.z;
		corners[6][0] = box.lo.x;
		corners[6][1] = box.hi.y;
		corners[6][2] = box.hi.z;
		corners[7][0] = box.hi.x;
		corners[7][1] = box.hi.y;
		corners[7][2] = box.hi.z;
		vertex = n->vertices + n->vertex_count;
		for (i = 0; i < 8; i++, vertex++) {
			vertex->x = corners[i][0] * matrix[0] + corners[i][1] * matrix[4] + corners[i][2] * matrix[8] + matrix[12];
			vertex->y = corners[i][0] * matrix[1] + corners[i][1] * matrix[5] + corners[i][2] * matrix[9] + matrix[13];
			vertex->z =
				corners[i][0] * matrix[2] + (corners[i][1] * matrix[6] + corners[i][2] * matrix[10]) + matrix[14];
		}
	}
	else {
		vertex = n->vertices + n->vertex_count;
		for (i = 0; i < 8; i++, vertex++) {
			float sum;
			float factor;

			factor = vertex->point->y;
			sum = factor * matrix[4];
			factor = matrix[0];
			sum += factor * vertex->point->x;
			factor = matrix[8];
			sum += factor * vertex->point->z;
			sum += matrix[12];
			vertex->x = sum;
			factor = vertex->point->z;
			sum = factor * matrix[9];
			factor = vertex->point->y;
			sum += factor * matrix[5];
			factor = matrix[1];
			sum += factor * vertex->point->x;
			sum += matrix[13];
			vertex->y = sum;
			sum = vertex->point->z * matrix[10];
			sum += vertex->point->y * matrix[6];
			sum += vertex->point->x * matrix[2];
			sum += matrix[14];
			vertex->z = sum;
		}
	}
	return n->vertices + n->vertex_count;
}
