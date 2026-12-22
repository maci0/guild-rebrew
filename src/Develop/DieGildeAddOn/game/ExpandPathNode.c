#include <stdlib.h>

extern short ch_PathNeighborRowOffsets[8];
extern short ch_PathSearchMark;
extern unsigned char ch_PathReverseFlag;
extern float* ch_PathCostTable;
extern int ch_PathGridShift;
extern unsigned short ch_PathGoalNode;
extern int ch_PathGridMask;
extern float ch_PathHeuristicScale;
extern unsigned char ch_PathForwardFlag;
extern unsigned short ch_PathMeetNode;
extern short g_678c10[8];
extern float g_678c30[8];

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
	char pad00[0x24];
	PathNode* nodes;
} PathGrid;
/* ADDRESS: GOLDTL 0x00421ba0 */
/* ADDRESS: GOLDDETL 0x0041ea70 */
/* ADDRESS: GOLDDE 0x00425780 */
unsigned short ExpandPathNode(PathGrid* grid, unsigned short node)
{
	PathNode* p;
	PathNode* q;
	PathNode* r;
	unsigned short idx;
	unsigned short start;
	unsigned short cursor;
	float score;
	float x;
	float ng;
	float* cost;
	int i;
	int shift;

	start = node;
	p = &grid->nodes[node];
	node = p->f16;
	p->flags = (p->flags & 0xfe) | 2;
	if (node != 0xffff) {
		grid->nodes[node].f18 = p->f18;
	}
	for (i = 0; i < 8; i++) {
		idx = start + g_678c10[i & 7] + ch_PathNeighborRowOffsets[i & 7];
		q = &grid->nodes[idx];
		if (q->mark == ch_PathSearchMark && (q->flags & ch_PathReverseFlag) != 0) {
			q->flags |= ch_PathForwardFlag;
			p->flags |= ch_PathReverseFlag;
			ch_PathMeetNode = idx;
			return start;
		}
		cost = &ch_PathCostTable[q->type];
		ng = g_678c30[i] * *cost + p->g;
		if (*cost >= 0.0) {
			if (q->mark == ch_PathSearchMark && !(ng < q->g)) {
				continue;
			}
			if (q->mark == ch_PathSearchMark && (q->flags & 1) != 0) {
				x = q->h;
				if (q->f18 != 0xffff) {
					grid->nodes[q->f18].f16 = q->f16;
				}
				else {
					node = q->f16;
				}
				if (q->f16 != 0xffff) {
					grid->nodes[q->f16].f18 = q->f18;
				}
			}
			else {
				shift = ch_PathGridShift & 0xffff;
				x = (float)(abs((ch_PathGoalNode >> shift) - (idx >> shift)) + abs((ch_PathGoalNode & ch_PathGridMask) - (idx & ch_PathGridMask))) * ch_PathHeuristicScale;
			}
			score = x + ng;
			q->f = score;
			q->g = ng;
			q->h = x;
			q->parent = start;
			if (q->mark != ch_PathSearchMark || (q->flags & 2) == 0) {
				q->mark = ch_PathSearchMark;
				q->flags = (q->flags & 0xfd);
				q->flags = ((q->flags & ~ch_PathReverseFlag) | 1);
				q->flags = (q->flags | ch_PathForwardFlag);
				if (node == 0xffff) {
					q->f18 = 0xffff;
					q->f16 = 0xffff;
					node = idx;
				}
				else {
					cursor = node;
					while (grid->nodes[cursor].f16 != 0xffff) {
						r = &grid->nodes[cursor];
						if (score < r->f) {
							q->f18 = r->f18;
							q->f16 = cursor;
							if (r->f18 != 0xffff) {
								grid->nodes[r->f18].f16 = idx;
							}
							else {
								node = idx;
							}
							r->f18 = idx;
							break;
						}
						cursor = grid->nodes[cursor].f16;
					}
					if (((PathNode*) (cursor * sizeof(PathNode) + (int) grid->nodes))->f16 == 0xffff) {
						q->f18 = cursor;
						q->f16 = 0xffff;
						((PathNode*) (cursor * sizeof(PathNode) + (int) grid->nodes))->f16 = idx;
					}
				}
			}
			if (idx == ch_PathGoalNode) {
				return node;
			}
		}
	}
	return node;
}
