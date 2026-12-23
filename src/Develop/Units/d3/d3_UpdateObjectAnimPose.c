/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
/* clang-format on */

/* Field offsets that differ between the editions. */
#ifdef REBREW_GOLD
#define POSE_PLAN_NAMES 0x104
#define POSE_PLAN_ACTIVE 0x288
#define POSE_PLAN_SLOTS 0x110
#define POSE_NAME_COUNT 0x208
#define POSE_FIRST_CHILD 0x1fc
#define POSE_NEXT_CHILD 0x1f0
#else
#define POSE_PLAN_NAMES 0x40c
#define POSE_PLAN_ACTIVE 0x594
#define POSE_PLAN_SLOTS 0x41c
#define POSE_NAME_COUNT 0x2a0
#define POSE_FIRST_CHILD 0x200
#define POSE_NEXT_CHILD 0x1f4
#endif

typedef struct PathRec {
	char name[0x40];
	int flag;
	float target[4];
	float pos[4];
	float mat[3][4];
	char pad94[0x10];
} PathRec;
/* SIZE 0xa4 */

typedef struct Edge {
	int from;
	int to;
	int weight;
	char pad[0x34];
	float k;
	char pad44[0x24];
	int anim;
	char pad6c[0xc];
	unsigned char ids[4];
} Edge;
/* SIZE 0x7c */

typedef struct PoseState {
	char pad0[POSE_PLAN_SLOTS];
	Edge slots[3];
} PoseState;

void d3_SetNodePosition(int obj, float* v);
void d3_SetObjectRotation(int obj, float* v);
int strcmp(const char* a, const char* b);
char* strcpy(char* a, const char* b);

#pragma optimize("y", off)

/* Inferred name: blends bound object animation tracks into child poses. */
/* ADDRESS: GOLD 0x00431ae0 */
/* ADDRESS: GOLDDE 0x00431ae0 */
/* ADDRESS: GOLDTL 0x004316c0 */
/* ADDRESS: GOLDDETL 0x0042add0 */
void d3_UpdateObjectAnimPose(int obj)
{
	PathRec rec[4];
	float right[0x10];
	float left[0x10];
	float w;
	int* plan;
	unsigned char* cand;
	unsigned char* names;
	unsigned char* pose;
	Edge* edge;
	int child;
	int count;
	int lane;
	int i;
	int j;
	int k;
	int id;
	char* fd;
	int fn;

	if (obj == 0) {
		return;
	}
	plan = (int*) *(int*) (obj + 0x1ec);
	if (plan == 0) {
		return;
	}
	if (*(int*) ((char*) plan + POSE_PLAN_NAMES) == 0) {
		return;
	}
	count = 0;
	if (*((char*) plan + POSE_PLAN_ACTIVE) != 0) {
		fd = (char*) rec;
		fn = sizeof(rec);
		/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fd);
			int fill_len_ = (int) (fn);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fd          ; edi = destination
			mov ebx, fn          ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		for (i = 0; i < 3; i++) {
			int nblock;
			float out[4];

			edge = &(*(PoseState**) (obj + 0x1ec))->slots[i];
			nblock = edge->anim;
			if (edge->anim != 0) {
				lane = 0;
				do {
					if (edge->ids[lane] < 0xff) {
						id = edge->ids[lane];
						cand = (unsigned char*) ((id + 1) * 0x40 + nblock);
						for (j = 0; j < count; j++) {
							if (strcmp(rec[j].name, (char*) cand) == 0) {
								break;
							}
						}
						if (j >= count) {
							if (count >= 4) {
								continue;
							}
							names = (unsigned char*) *(int*) (*(int*) (obj + 0x1ec) + POSE_PLAN_NAMES);
							strcpy(rec[count].name, (char*) cand);
							for (k = 0; k < names[POSE_NAME_COUNT]; k++) {
								if (strcmp((char*) names + 0x74 + k * 0x58, (char*) cand) == 0) {
									rec[count].pos[0] = *(float*) ((char*) names + k * 0x58 + 0xb4);
									rec[count].pos[1] = *(float*) ((char*) names + k * 0x58 + 0xb8);
									rec[count].pos[2] = *(float*) ((char*) names + k * 0x58 + 0xbc);
									break;
								}
							}
							w = (float) edge->weight / *(int*) (*(char**) (nblock + 0x15c) + edge->from * 0xc0 + 4);
							d3_LerpVec3(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x54),
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x54),
								w,
								out
							);
							out[0] -= rec[count].pos[0];
							out[1] -= rec[count].pos[1];
							out[2] -= rec[count].pos[2];
							rec[count].target[0] = (float) ((double) edge->k * out[0]);
							rec[count].target[1] = (float) ((double) edge->k * out[1]);
							rec[count].target[2] = (float) ((double) edge->k * out[2]);
							rec[count].target[0] = (float) ((double) rec[count].target[0] + rec[count].pos[0]);
							rec[count].target[1] = rec[count].pos[1] + rec[count].target[1];
							rec[count].target[2] += rec[count].pos[2];
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x60),
								left
							);
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x60),
								right
							);
							for (k = 0; k < 3; k++) {
								d3_LerpVec3(left + k * 4, right + k * 4, w, rec[count].mat[k]);
							}
							rec[count].flag = 1;
							count++;
						}
						else {
							w = (float) edge->weight / *(int*) (*(char**) (nblock + 0x15c) + edge->from * 0xc0 + 4);
							d3_LerpVec3(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x54),
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x54),
								w,
								out
							);
							out[0] -= rec[j].target[0];
							out[1] -= rec[j].target[1];
							out[2] -= rec[j].target[2];
							rec[j].target[0] = (float) ((double) edge->k * out[0] + rec[j].target[0]);
							rec[j].target[1] = (float) ((double) edge->k * out[1]) + rec[j].target[1];
							rec[j].target[2] += (double) edge->k * out[2];
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x60),
								left
							);
							d3_BuildEulerRotationMatrix(
								(float*) (*(char**) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x60),
								right
							);
							for (k = 0; k < 3; k++) {
								d3_LerpVec3(left + k * 4, right + k * 4, w, out);
								rec[j].mat[k][0] = out[0] + rec[j].mat[k][0];
								rec[j].mat[k][1] = out[1] + rec[j].mat[k][1];
								rec[j].mat[k][2] = out[2] + rec[j].mat[k][2];
							}
							rec[j].flag++;
						}
					}
				} while (++lane < 4);
			}
		}
	}
	if (count == 0) {
		pose = (unsigned char*) *(int*) (*(int*) (obj + 0x1ec) + POSE_PLAN_NAMES);
		for (child = *(int*) (obj + POSE_FIRST_CHILD); child != 0; child = *(int*) (child + POSE_NEXT_CHILD)) {
			cand = (unsigned char*) *(int*) (child + 0x1ec);
			if (cand == 0 || cand[0xb4] == 0) {
				continue;
			}
			for (k = 0; k < pose[POSE_NAME_COUNT]; k++) {
				if (strcmp((char*) pose + 0x74 + k * 0x58, (char*) cand + 0xb4) == 0) {
					break;
				}
			}
			if (k < pose[POSE_NAME_COUNT]) {
				d3_SetNodePosition(child, (float*) (pose + k * 0x58 + 0xb4));
				d3_SetObjectRotation(child, (float*) (pose + k * 0x58 + 0xc0));
			}
		}
	}
	else {
		for (i = 0; i < count; i++) {
			float q[3];

			w = 1.0f / (float) rec[i].flag;
			for (k = 0; k < 3; k++) {
				rec[i].mat[k][0] = w * rec[i].mat[k][0];
				rec[i].mat[k][1] = w * rec[i].mat[k][1];
				rec[i].mat[k][2] = w * rec[i].mat[k][2];
			}
			d3_MatrixToEulerAngles(rec[i].mat[0], q);
			for (child = *(int*) (obj + POSE_FIRST_CHILD); child != 0; child = *(int*) (child + POSE_NEXT_CHILD)) {
				if (*(int*) (child + 0x1ec) != 0 &&
					strcmp(rec[i].name, (char*) (*(int*) (child + 0x1ec) + 0xb4)) == 0) {
					d3_SetNodePosition(child, rec[i].target);
					d3_SetObjectRotation(child, q);
				}
			}
		}
	}
}
