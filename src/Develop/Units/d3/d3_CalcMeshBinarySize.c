#ifdef REBREW_GOLD
/* GOLD twin of GOLDTL d3_CalcMeshBinarySize: the count field sits at 0x1e0, not 0x1e4. */

/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x58 */
typedef struct Bone {
	char name[0x40];
	float a[3];
	float b[3];
} Bone;

/* ADDRESS: GOLDDE 0x00451180 */
int d3_CalcMeshBinarySize(char* m, char* o)
{
	int sz;
	int n;
	int i;
	char* p;
	char* q;

	sz = 0x18;
	if (*(int*) (m + 0x44) > 0) {
		sz = (*(int*) (m + 0x44) * 3 + 0x1b) * 8;
	}
	n = *(int*) (m + 0x1e0);
	if (n > 0xfe) {
		sz += *(int*) (m + 0x4c) * 52;
	}
	else {
		sz += *(int*) (m + 0x4c) * 49;
	}
	sz += n * 6;
	if (n > 0) {
		p = *(char**) (o + 0x10);
		q = p + 0x40;
		for (i = 0; i < n; i++) {
			sz += strlen(p) + strlen(q) + strlen(q + 0x40) + 3;
			p += 0xe0;
			q += 0xe0;
		}
	}
	n = *(int*) (o + 0x34);
	sz += n * 24;
	for (i = 0; i < n; i++) {
		sz += strlen(((Bone*) (o + 0x38))[i].name) + 1;
	}
	return sz;
}
#else
/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x58 */
typedef struct Bone {
	char name[0x40];
	float a[3];
	float b[3];
} Bone;

/* ADDRESS: GOLDDETL 0x004457c0 */
int d3_CalcMeshBinarySize(char* mesh, char* obj)
{
	int sz;
	int n;
	int i;
	char* p;
	char* q;

	sz = 0x18;
	if (*(int*) (mesh + 0x44) > 0) {
		sz = (*(int*) (mesh + 0x44) * 3 + 0x1b) * 8;
	}
	n = *(int*) (mesh + 0x1e4);
	if (n > 0xfe) {
		sz += *(int*) (mesh + 0x4c) * 52;
	}
	else {
		sz += *(int*) (mesh + 0x4c) * 49;
	}
	sz += n * 6;
	if (n > 0) {
		p = *(char**) (obj + 0x10);
		q = p + 0x40;
		for (i = 0; i < n; i++) {
			sz += strlen(p) + strlen(q) + strlen(q + 0x40) + 3;
			p += 0xe0;
			q += 0xe0;
		}
	}
	n = *(int*) (obj + 0x34);
	sz += n * 24;
	for (i = 0; i < n; i++) {
		sz += strlen(((Bone*) (obj + 0x38))[i].name) + 1;
	}
	return sz;
}
#endif
