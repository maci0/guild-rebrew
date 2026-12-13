/* Bidirectional path search: seeds the start and goal nodes, then alternates
   expansion steps (0x425780) until one side reaches the other's node. */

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


#define ch_PathGridMask (*(int*) 0x005f7f60)
#define ch_PathGridShift (*(int*) 0x005f7f64)
#define ch_PathNeighborRowOffsets ((short*) 0x005f7f78)
#define ch_PathTerrainCostMatrix ((float (*)[15]) 0x005f7fa8)
#define g_678db8 ((float*) 0x005f8110)
#define g_678dd0 ((float*) 0x005f8128)
#define ch_PathForwardFlag (*(unsigned char*) 0x01460aa0)
#define ch_PathCostTable (*(float**) 0x01460aa4)
#define ch_PathReverseFlag (*(unsigned char*) 0x01460aa8)
#define g_14cbc6c (*(float*) 0x01460aac)
#define ch_PathSearchSteps (*(short*) 0x01460ab0)
#define ch_PathSearchMark (*(short*) 0x01460ab2)
#define ch_PathTargetNode (*(unsigned short*) 0x01460ab4)
#define ch_PathStartNode (*(unsigned short*) 0x01460ab6)
#define g_14cbc78 (*(float*) 0x01460ab8)
#define ch_PathGoalNode (*(unsigned short*) 0x01460abc)
#define ch_PathMeetNode (*(unsigned short*) 0x01460abe)
#define ch_PathHeuristicScale (*(float*) 0x01460ac0)
#define ExpandPathNode ((unsigned short (*)(PathGrid*, unsigned short)) 0x00425780)
#define ReversePathLinks ((void (*)(PathGrid*, unsigned short)) 0x00425af0)

/* Inferred Gold name; full native twin is GoldTL 4214c0. */
/* ADDRESS: GOLD 0x004250a0 */
unsigned short SearchGridPathBidirectionally(PathGrid* grid, int x, int y, int goal_x, int goal_y, int kind)
{
	unsigned short fail;
	int shift;
	int t;
	int i;
	unsigned short node;
	unsigned short goal;
	float* ct;
	unsigned short idx;
	unsigned short result;

	shift = 0;
	ch_PathGridShift = shift;
	ch_PathGridMask = grid->width - 1;
	t = grid->width >> 1;
	if (t != 0) {
		do {
			shift++;
			t >>= 1;
		} while (t != 0);
		ch_PathGridShift = shift;
	}
	ch_PathNeighborRowOffsets[0] = 0;
	ch_PathNeighborRowOffsets[1] = -(short) grid->width;
	ch_PathNeighborRowOffsets[2] = 0;
	ch_PathNeighborRowOffsets[3] = grid->width;
	ch_PathNeighborRowOffsets[4] = -(short) grid->width;
	ch_PathNeighborRowOffsets[5] = -(short) grid->width;
	ch_PathNeighborRowOffsets[6] = grid->width;
	ch_PathNeighborRowOffsets[7] = grid->width;
	ch_PathSearchSteps = 0;
	node = (unsigned short) ((y << shift) + x);
	fail = 0xffff;
	ch_PathTargetNode = (unsigned short) ((goal_y << shift) + goal_x);
	ch_PathStartNode = node;
	++ch_PathSearchMark;
	grid->nodes[node & fail].mark = ch_PathSearchMark;
	grid->nodes[node & fail].g = 0;
	grid->nodes[node & fail].h = 0;
	grid->nodes[node & fail].f = grid->nodes[node & fail].h + grid->nodes[node & fail].g;
	grid->nodes[node & fail].flags = 5;
	grid->nodes[node & fail].f16 = fail;
	grid->nodes[node & fail].f18 = fail;
	grid->nodes[node & fail].parent = fail;
	result = ch_PathStartNode;
	if (ch_PathTargetNode == ch_PathStartNode) {
		goto done;
	}
	goal = ch_PathTargetNode;
	grid->nodes[goal & fail].mark = ch_PathSearchMark;
	grid->nodes[goal & fail].g = 0;
	grid->nodes[goal & fail].h = 0;
	grid->nodes[goal & fail].f = grid->nodes[goal & fail].h + grid->nodes[goal & fail].g;
	grid->nodes[goal & fail].flags = 9;
	grid->nodes[goal & fail].f16 = fail;
	grid->nodes[goal & fail].f18 = fail;
	grid->nodes[goal & fail].parent = fail;
	g_14cbc6c = (float) (double) g_678db8[kind];
	t = kind + kind * 2;
	g_14cbc78 = (float) (double) g_678dd0[kind];
	t = t + t * 4;
	ct = (float*) ((char*) ch_PathTerrainCostMatrix + t * 4);
	ch_PathCostTable = ct;
	idx = grid->nodes[node & fail].type;
	if (ct[idx] < 0.0) {
		return fail;
	}
	idx = grid->nodes[goal & fail].type;
	if (ct[idx] < 0.0) {
		return fail;
	}
	ch_PathHeuristicScale = 0;
	for (i = 1; i < 15; i++) {
		if (ct[i] > 0.0) {
			ch_PathHeuristicScale = ch_PathHeuristicScale + ct[i];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathTargetNode;
	ch_PathForwardFlag = 4;
	ch_PathReverseFlag = 8;
	node = ExpandPathNode(grid, node);
	if (node == fail) {
		return fail;
	}
	while (1) {
		if (node == ch_PathTargetNode) {
			ReversePathLinks(grid, node);
			return ch_PathStartNode;
		}
		if ((grid->nodes[node & fail].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, node);
			grid->nodes[node & fail].parent = ch_PathMeetNode;
			return ch_PathStartNode;
		}
		ch_PathGoalNode = ch_PathStartNode;
		ch_PathForwardFlag = 8;
		ch_PathReverseFlag = 4;
		goal = ExpandPathNode(grid, goal);
		if (goal == fail) {
			return fail;
		}
		if (ch_PathStartNode == goal) {
			return goal;
		}
		if ((grid->nodes[goal & fail].flags & 0xc) == 0xc) {
			idx = ch_PathMeetNode;
			ReversePathLinks(grid, idx);
			grid->nodes[idx].parent = goal;
			return ch_PathStartNode;
		}
		++ch_PathSearchSteps;
		ch_PathGoalNode = ch_PathTargetNode;
		ch_PathForwardFlag = 4;
		ch_PathReverseFlag = 8;
		node = ExpandPathNode(grid, node);
		if (node == fail) {
			return fail;
		}
	}
done:
	return result;
}
