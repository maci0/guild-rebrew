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
	int zero;
	int t;
	int i;
	unsigned short tmp16;
	float* ct;
	int idx;
	int s;
	int low;
	unsigned short mark16;
	int m;

	zero = 0;
	s = 0;
	ch_PathGridShift = s;
	ch_PathGridMask = grid->width - 1;
	t = grid->width >> 1;
	if (t != 0) {
		do {
			s++;
			t >>= 1;
		} while (t != 0);
		ch_PathGridShift = s;
	}
	ch_PathNeighborRowOffsets[0] = zero;
	ch_PathNeighborRowOffsets[1] = -(short) grid->width;
	ch_PathNeighborRowOffsets[2] = zero;
	ch_PathNeighborRowOffsets[3] = grid->width;
	ch_PathNeighborRowOffsets[4] = -(short) grid->width;
	ch_PathNeighborRowOffsets[5] = -(short) grid->width;
	ch_PathNeighborRowOffsets[6] = grid->width;
	ch_PathNeighborRowOffsets[7] = grid->width;
	ch_PathSearchSteps = zero;
	x = (unsigned short) ((y << s) + x);
	y = (unsigned short) ((goal_y << s) + goal_x);
	ch_PathTargetNode = y;
	ch_PathStartNode = x;
	low = 0xffff;
	mark16 = ++ch_PathSearchMark;
	grid->nodes[x & low].mark = mark16;
	grid->nodes[x & low].g = 0;
	grid->nodes[x & low].h = 0;
	grid->nodes[x & low].f = grid->nodes[x & low].h + grid->nodes[x & low].g;
	grid->nodes[x & low].flags = 5;
	grid->nodes[x & low].f16 = low;
	grid->nodes[x & low].f18 = low;
	grid->nodes[x & low].parent = low;
	y = ch_PathTargetNode;
	if (ch_PathStartNode == (unsigned short) y) {
		return x;
	}
	grid->nodes[y & low].mark = mark16;
	grid->nodes[y & low].g = 0;
	grid->nodes[y & low].h = 0;
	grid->nodes[y & low].f = grid->nodes[y & low].h + grid->nodes[y & low].g;
	grid->nodes[y & low].flags = 9;
	grid->nodes[y & low].f16 = low;
	grid->nodes[y & low].f18 = low;
	grid->nodes[y & low].parent = low;
	m = kind * 3;
	g_14cbc6c = g_678db8[kind];
	m = m * 5;
	g_14cbc78 = g_678dd0[kind];
	ct = &((float*) ch_PathTerrainCostMatrix)[m];
	ch_PathCostTable = ct;
	idx = grid->nodes[y & low].type;
	if (ct[idx] < 0.0f) {
		return low;
	}
	idx = grid->nodes[x & low].type;
	if (ct[idx] < 0.0f) {
		return low;
	}
	ch_PathHeuristicScale = 0;
	for (i = 1; i < 15; i++) {
		if (ct[i] > 0.0f) {
			ch_PathHeuristicScale = ch_PathHeuristicScale + ct[i];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathTargetNode;
	ch_PathForwardFlag = 4;
	ch_PathReverseFlag = 8;
	x = ExpandPathNode(grid, x);
	if ((unsigned short) x == low) {
		return low;
	}
L_270:
	if (x == ch_PathTargetNode) {
		ReversePathLinks(grid, x);
		return ch_PathStartNode;
	}
	if ((grid->nodes[x & low].flags & 0xc) == 0xc) {
		ReversePathLinks(grid, x);
		grid->nodes[x & low].parent = ch_PathMeetNode;
		return ch_PathStartNode;
	}
	tmp16 = ch_PathStartNode;
	ch_PathGoalNode = tmp16;
	ch_PathForwardFlag = 8;
	ch_PathReverseFlag = 4;
	tmp16 = ExpandPathNode(grid, y);
	if (tmp16 == low) {
		return low;
	}
	if (tmp16 == ch_PathStartNode) {
		return ch_PathStartNode;
	}
	if ((grid->nodes[tmp16 & low].flags & 0xc) == 0xc) {
		ReversePathLinks(grid, ch_PathMeetNode);
		grid->nodes[ch_PathMeetNode & low].parent = tmp16;
		return ch_PathStartNode;
	}
	tmp16 = ch_PathTargetNode;
	++ch_PathSearchSteps;
	ch_PathGoalNode = tmp16;
	ch_PathForwardFlag = 4;
	ch_PathReverseFlag = 8;
	x = ExpandPathNode(grid, x);
	if ((unsigned short) x != low) {
		goto L_270;
	}
L_339:
	return low;
}
