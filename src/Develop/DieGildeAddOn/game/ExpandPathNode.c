#include <stdlib.h>
extern double dbl_0_0;
extern unsigned char ch_PathForwardFlag, ch_PathReverseFlag; extern float* ch_PathCostTable;
extern short ch_PathSearchMark, ch_PathNeighborRowOffsets[8]; extern unsigned short ch_PathGoalNode, ch_PathMeetNode;
extern float ch_PathHeuristicScale; extern int ch_PathGridMask, ch_PathGridShift;

/* SIZE 0x1c */
typedef struct PathNode {
	int type;
	short mark;
	short pad06;
	float f;
	float g;
	float h;
	unsigned char flags;
	unsigned char pad15;
	unsigned short f16;
	unsigned short f18;
	unsigned short parent;
} PathNode;

typedef struct PathGrid {
	char pad00[0x20];
	int width;
	PathNode* nodes;
} PathGrid;
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x41ea70: addresses read from its body (D18) */
#define ADDR_678C10 0xfd0c8d
#else
#define ADDR_678C10 0x678c10
#endif
#if defined(REBREW_GOLD)
/* Native Gold path state and neighbor/cost tables. */
#define ch_PathGridMask (*(int*) 0x005f7f60)
#define ch_PathGridShift (*(int*) 0x005f7f64)
#define ch_PathNeighborRowOffsets ((short*) 0x005f7f78)
#define ch_PathForwardFlag (*(unsigned char*) 0x01460aa0)
#define ch_PathCostTable (*(float**) 0x01460aa4)
#define ch_PathReverseFlag (*(unsigned char*) 0x01460aa8)
#define ch_PathSearchMark (*(short*) 0x01460ab2)
#define ch_PathGoalNode (*(unsigned short*) 0x01460abc)
#define ch_PathMeetNode (*(unsigned short*) 0x01460abe)
#define ch_PathHeuristicScale (*(float*) 0x01460ac0)
#define PATH_X_ADDRESS 0x005f7f68
#define PATH_STEP_ADDRESS 0x005f7f88
#else
#define PATH_X_ADDRESS ADDR_678C10
#define PATH_STEP_ADDRESS 0x00678c30
#endif

/* ADDRESS: GOLDTL 0x00421ba0 */
/* ADDRESS: GOLDDE 0x0041ea70 */
unsigned short ExpandPathNode(PathGrid* grid, unsigned short node)
{
	unsigned short h;
	float score;
	int dist;
	int orig;
	int i;
	PathNode* q;
	unsigned short idx;
	PathNode* r;
	float* costs;
	float ng;
	float x;
	unsigned short cursor;

	float* cp;
	unsigned short* np;
	int j;
	PathNode* p;
	p = &grid->nodes[node];
	orig = node;
	h = p->f16;
	p->flags = ((p->flags & 0xfe) | 2);
	if (h != 0xffff) {
		grid->nodes[h].f18 = p->f18;
	}
	for (i = 0; i < 8; i++) {
		j = i & 7;
		j += j;
		idx = (unsigned short) (orig + *(short*) ((char*) ch_PathNeighborRowOffsets + j) +
								*(short*) ((char*) PATH_X_ADDRESS + j));
		q = &grid->nodes[idx];
		if (q->mark == ch_PathSearchMark && (q->flags & ch_PathReverseFlag) != 0) {
			q->flags = (q->flags | ch_PathForwardFlag);
			p->flags = (p->flags | ch_PathReverseFlag);
			ch_PathMeetNode = idx;
			return orig;
		}
		costs = ch_PathCostTable;
		cp = &costs[q->type];
		ng = *(float*) ((char*) PATH_STEP_ADDRESS + (i << 2)) * *cp + p->g;
		if (*cp >= dbl_0_0) {
			if (q->mark == ch_PathSearchMark) {
				if (!(ng < q->g)) {
					continue;
				}
				if (q->mark == ch_PathSearchMark && (q->flags & 1) != 0) {
					x = q->h;
					if (q->f18 != 0xffff) {
						grid->nodes[q->f18].f16 = q->f16;
					}
					else {
						h = q->f16;
					}
					if (q->f16 != 0xffff) {
						grid->nodes[q->f16].f18 = q->f18;
					}
				}
				else {
					goto calc;
				}
			}
			else {
			calc:
				dist = (int) ((unsigned int) ch_PathGoalNode >> (unsigned short) ch_PathGridShift) -
					   (int) ((unsigned int) idx >> (unsigned short) ch_PathGridShift);
				dist = abs(dist);
				dist += abs((ch_PathGoalNode & ch_PathGridMask) - (idx & ch_PathGridMask));
				x = (float) dist * ch_PathHeuristicScale;
			}
			q->parent = orig;
			score = x + ng;
			q->f = score;
			q->g = ng;
			q->h = x;
			if (q->mark != ch_PathSearchMark || (q->flags & 2) == 0) {
				q->mark = ch_PathSearchMark;
				q->flags = (q->flags & 0xfd);
				q->flags = ((q->flags & ~ch_PathReverseFlag) | 1);
				q->flags = (q->flags | ch_PathForwardFlag);
				if (h == 0xffff) {
					q->f18 = 0xffff;
					q->f16 = 0xffff;
					h = idx;
				}
				else {
					cursor = h;
					np = &grid->nodes[cursor].f16;
					r = (PathNode*) ((char*) np - 0x16);
					while (*np != 0xffff) {
						if (score < r->f) {
							q->f16 = cursor;
							q->f18 = r->f18;
							if (r->f18 != 0xffff) {
								grid->nodes[r->f18].f16 = idx;
							}
							else {
								h = idx;
							}
							r->f18 = idx;
							break;
						}
						cursor = *np;
						np = &grid->nodes[cursor].f16;
						r = (PathNode*) ((char*) np - 0x16);
					}
					if (grid->nodes[cursor].f16 == 0xffff) {
						q->f18 = cursor;
						q->f16 = 0xffff;
						grid->nodes[cursor].f16 = idx;
					}
				}
			}
			if (idx == ch_PathGoalNode) {
				return h;
			}
		}
	}
	return h;
}
