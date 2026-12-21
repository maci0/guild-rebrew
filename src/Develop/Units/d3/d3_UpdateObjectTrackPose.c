/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
/* clang-format on */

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
} Edge;

void d3_SetNodePosition(int obj, float* v);
void d3_SetObjectRotation(int obj, float* v);
int strcmp(const char* a, const char* b);
char* strcpy(char* a, const char* b);

/* Inferred name: blends bound object animation tracks into child poses. */
/* ADDRESS: GOLDDE 0x00431ae0 */
void d3_UpdateObjectTrackPose(int obj)
{
	PathRec rec[4];
	float left[0xc];
	float right[0x10];
	float out[4];
	float q[4];
	float w;
	float t;
	int* plan;
	unsigned char* sec;
	unsigned char* cand;
	unsigned char* names;
	Edge* edge;
	int nblock;
	int count;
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
	if (*(int*) ((char*) plan + 0x104) == 0) {
		return;
	}
	count = 0;
	if (*((char*) plan + 0x288) != 0) {
		fn = sizeof(rec);
		fd = (char*) rec;
		memset(fd, 0, fn);
		for (i = 0; i < 0x174; i += 0x7c) {
			plan = (int*) *(int*) (obj + 0x1ec);
			sec = (unsigned char*) plan + i + 0x110;
			nblock = *(int*) ((char*) plan + i + 0x178);
			if (nblock == 0) {
				continue;
			}
			edge = (Edge*) sec;
			for (fd = (char*) sec + 0x78; fd != (char*) sec + 0x7c; fd++) {
				if ((unsigned char) *fd >= 0xff) {
					continue;
				}
				id = (unsigned char) *fd;
				cand = (unsigned char*) (nblock + (id + 1) * 0x40);
				for (j = 0; j < count; j++) {
					if (strcmp(rec[j].name, (char*) cand) == 0) {
						break;
					}
				}
				if (j >= count) {
					if (count >= 4) {
						continue;
					}
					names = (unsigned char*) *(int*) (*(int*) (obj + 0x1ec) + 0x104);
					strcpy(rec[count].name, (char*) cand);
					for (k = 0; k < names[0x208]; k++) {
						if (strcmp((char*) names + 0x74 + k * 0x58, (char*) cand) == 0) {
							rec[count].pos[0] = *(float*) ((char*) names + k * 0x58 + 0xb4);
							rec[count].pos[1] = *(float*) ((char*) names + k * 0x58 + 0xb8);
							rec[count].pos[2] = *(float*) ((char*) names + k * 0x58 + 0xbc);
							break;
						}
					}
					t = (float) edge->weight / *(int*) ((char*) *(int*) (nblock + 0x15c) + edge->from * 0xc0 + 4);
					d3_LerpVec3(
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x54),
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x54),
						t,
						out
					);
					out[0] -= rec[count].pos[0];
					out[1] -= rec[count].pos[1];
					out[2] -= rec[count].pos[2];
					rec[count].target[0] = edge->k * out[0];
					rec[count].target[1] = edge->k * out[1];
					rec[count].target[2] = edge->k * out[2];
					rec[count].target[0] += rec[count].pos[0];
					rec[count].target[1] += rec[count].pos[1];
					rec[count].target[2] += rec[count].pos[2];
					d3_BuildEulerRotationMatrix(
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x60),
						left
					);
					d3_BuildEulerRotationMatrix(
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x60),
						right
					);
					cand = (unsigned char*) rec[count].mat[0];
					for (k = 0; k < 0x30; k += 0x10) {
						d3_LerpVec3((float*) ((char*) left + k), (float*) ((char*) right + k), t, (float*) cand);
						cand += 0x10;
					}
					rec[count].flag = 1;
					count++;
				}
				else {
					t = (float) edge->weight / *(int*) ((char*) *(int*) (nblock + 0x15c) + edge->from * 0xc0 + 4);
					d3_LerpVec3(
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x54),
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x54),
						t,
						out
					);
					out[0] -= rec[j].target[0];
					out[1] -= rec[j].target[1];
					out[2] -= rec[j].target[2];
					rec[j].target[0] = edge->k * out[0] + rec[j].target[0];
					rec[j].target[1] = edge->k * out[1] + rec[j].target[1];
					rec[j].target[2] = edge->k * out[2] + rec[j].target[2];
					d3_BuildEulerRotationMatrix(
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->from * 8) * 0x18 + 0x60),
						left
					);
					d3_BuildEulerRotationMatrix(
						(float*) ((char*) *(int*) (nblock + 0x15c) + (id + edge->to * 8) * 0x18 + 0x60),
						right
					);
					names = (unsigned char*) rec[j].mat[0];
					for (k = 0; k < 0x30; k += 0x10) {
						d3_LerpVec3((float*) ((char*) left + k), (float*) ((char*) right + k), t, out);
						*(float*) names = out[0] + *(float*) names;
						*(float*) (names + 4) = out[1] + *(float*) (names + 4);
						*(float*) (names + 8) = out[2] + *(float*) (names + 8);
						names += 0x10;
					}
					rec[j].flag++;
				}
			}
		}
	}
	if (count == 0) {
		names = (unsigned char*) *(int*) (*(int*) (obj + 0x1ec) + 0x104);
		for (nblock = *(int*) (obj + 0x1fc); nblock != 0; nblock = *(int*) (nblock + 0x1f0)) {
			cand = (unsigned char*) *(int*) (nblock + 0x1ec);
			if (cand == 0 || cand[0xb4] == 0) {
				continue;
			}
			for (k = 0; k < names[0x208]; k++) {
				if (strcmp((char*) names + 0x74 + k * 0x58, (char*) cand + 0xb4) == 0) {
					break;
				}
			}
			if (k < names[0x208]) {
				d3_SetNodePosition(nblock, (float*) (names + k * 0x58 + 0xb4));
				d3_SetObjectRotation(nblock, (float*) (names + k * 0x58 + 0xc0));
			}
		}
	}
	else {
		for (i = 0; i < count; i++) {
			w = 1.0f / (float) rec[i].flag;
			for (k = 0; k < 3; k++) {
				rec[i].mat[k][0] = w * rec[i].mat[k][0];
				rec[i].mat[k][1] = w * rec[i].mat[k][1];
				rec[i].mat[k][2] = w * rec[i].mat[k][2];
			}
			d3_MatrixToEulerAngles(rec[i].mat[0], q);
			for (nblock = *(int*) (obj + 0x1fc); nblock != 0; nblock = *(int*) (nblock + 0x1f0)) {
				if (*(int*) (nblock + 0x1ec) != 0 &&
					strcmp(rec[i].name, (char*) (*(int*) (nblock + 0x1ec) + 0xb4)) == 0) {
					d3_SetNodePosition(nblock, rec[i].target);
					d3_SetObjectRotation(nblock, q);
				}
			}
		}
	}
}
