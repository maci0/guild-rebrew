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

typedef struct {
	float x, y, z;
	char pad_0c[0x44];
} D3_BOUNDS_VERTEX;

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

typedef struct {
	int frame_a;
	int frame_b;
	char pad_08[0x60];
	D3_BOUNDS_ANIM* anim;
	char pad_6c[0x10];
} D3_BOUNDS_CHANNEL;

typedef struct {
	char pad_00[0x204];
	D3_BOUNDS_VEC3 corners[8];
} D3_BOUNDS_MESH;

typedef struct {
	D3_BOUNDS_VERTEX vertices[8];
	char pad_280[0x90];
	int has_mesh;
	int pad_314;
	D3_BOUNDS_MESH* mesh;
	char pad_31c[0xc];
	D3_BOUNDS_CHANNEL channels[3];
	int pad_49c;
	char animated;
} D3_BOUNDS_NODE;

/* ADDRESS: GOLDTL 0x00455910 */
/* ADDRESS: GOLDDETL 0x0044b0d0 */
int d3_ComputeNodeBoundsBox(int unused, int node, float* matrix)
{
	D3_BOUNDS_VEC4 corners[8];
	D3_BOUNDS_BOX box;
	D3_BOUNDS_FRAME* frame;
	D3_BOUNDS_NODE* n;
	D3_BOUNDS_VERTEX* vertex;
	int i;

	n = (D3_BOUNDS_NODE*) node;
	if (n->has_mesh == 0) {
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
				frame = &n->channels[i].anim->frames[n->channels[i].frame_b];
				box.lo.x = MIN(box.lo.x, frame->lo.x);
				box.lo.y = MIN(box.lo.y, frame->lo.y);
				box.lo.z = MIN(box.lo.z, frame->lo.z);
				box.hi.x = MAX(box.hi.x, frame->hi.x);
				box.hi.y = MAX(box.hi.y, frame->hi.y);
				box.hi.z = MAX(box.hi.z, frame->hi.z);
			}
		}
		corners[0].x = box.lo.x;
		corners[0].y = box.lo.y;
		corners[0].z = box.lo.z;
		corners[1].x = box.hi.x;
		corners[1].y = box.lo.y;
		corners[1].z = box.lo.z;
		corners[2].x = box.lo.x;
		corners[2].y = box.hi.y;
		corners[2].z = box.lo.z;
		corners[3].x = box.hi.x;
		corners[3].y = box.hi.y;
		corners[3].z = box.lo.z;
		corners[4].x = box.lo.x;
		corners[4].y = box.lo.y;
		corners[4].z = box.hi.z;
		corners[5].x = box.hi.x;
		corners[5].y = box.lo.y;
		corners[5].z = box.hi.z;
		corners[6].x = box.lo.x;
		corners[6].y = box.hi.y;
		corners[6].z = box.hi.z;
		corners[7].x = box.hi.x;
		corners[7].y = box.hi.y;
		corners[7].z = box.hi.z;
		vertex = n->vertices;
		for (i = 0; i < 8; i++, vertex++) {
			vertex->x = corners[i].x * matrix[0] + corners[i].y * matrix[4] + corners[i].z * matrix[8] + matrix[12];
			vertex->y = corners[i].x * matrix[1] + corners[i].y * matrix[5] + corners[i].z * matrix[9] + matrix[13];
			vertex->z = corners[i].x * matrix[2] + corners[i].y * matrix[6] + corners[i].z * matrix[10] + matrix[14];
		}
	}
	else {
		vertex = n->vertices;
		for (i = 0; i < 8; i++, vertex++) {
			vertex->x = n->mesh->corners[i].x * matrix[0] + n->mesh->corners[i].y * matrix[4] +
						n->mesh->corners[i].z * matrix[8] + matrix[12];
			vertex->y = n->mesh->corners[i].x * matrix[1] + n->mesh->corners[i].y * matrix[5] +
						n->mesh->corners[i].z * matrix[9] + matrix[13];
			vertex->z = n->mesh->corners[i].x * matrix[2] + n->mesh->corners[i].y * matrix[6] +
						n->mesh->corners[i].z * matrix[10] + matrix[14];
		}
	}
	return node;
}
