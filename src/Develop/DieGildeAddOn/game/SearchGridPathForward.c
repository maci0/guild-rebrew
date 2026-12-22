/* Path search setup: seeds the start and goal nodes of the grid and runs the */
/* expansion step (0x425780) until it reaches the goal or runs out. */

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

/* Inferred Gold name; full native twin is GoldTL 421890. */
/* ADDRESS: GOLD 0x00425470 */
/* ADDRESS: GOLDDE 0x00425470 */
unsigned short SearchGridPathForward(PathGrid* grid, int x, int y, int goal_x, int goal_y, int kind)
{
	PathGrid* grid_local = grid;
#undef ExpandPathNode
	extern unsigned short ExpandPathNode(PathGrid*, unsigned short);
	int t;
	int i;
	int shift;
	unsigned short goal;
	unsigned short node;
	float* costs;

	ch_PathGridShift = 0;
	ch_PathGridMask = grid_local->width - 1;
	shift = 0;
	for (t = grid_local->width >> 1; t != 0; t >>= 1) {
		shift++;
	}
	ch_PathGridShift = shift;
	ch_PathNeighborRowOffsets[0] = 0;
	ch_PathNeighborRowOffsets[1] = -(short) grid_local->width;
	ch_PathNeighborRowOffsets[2] = 0;
	ch_PathNeighborRowOffsets[3] = grid_local->width;
	ch_PathNeighborRowOffsets[4] = -(short) grid_local->width;
	ch_PathNeighborRowOffsets[5] = -(short) grid_local->width;
	ch_PathNeighborRowOffsets[6] = grid_local->width;
	ch_PathNeighborRowOffsets[7] = grid_local->width;
	ch_PathSearchSteps = 0;
	node = (y << shift) + x;
	ch_PathStartNode = node;
	ch_PathTargetNode = (goal_y << shift) + goal_x;
	ch_PathSearchMark++;
	grid_local->nodes[node].mark = ch_PathSearchMark;
	grid_local->nodes[node].g = 0;
	grid_local->nodes[node].h = 0;
	grid_local->nodes[node].f = grid_local->nodes[node].h + grid_local->nodes[node].g;
	grid_local->nodes[node].flags = 5;
	grid_local->nodes[node].f16 = 0xffff;
	grid_local->nodes[node].f18 = 0xffff;
	grid_local->nodes[node].parent = 0xffff;
	goal = ch_PathTargetNode;
	if (ch_PathTargetNode != ch_PathStartNode) {
		grid_local->nodes[goal].mark = ch_PathSearchMark;
		grid_local->nodes[goal].g = 0;
		grid_local->nodes[goal].h = 0;
		grid_local->nodes[goal].f = grid_local->nodes[goal].h + grid_local->nodes[goal].g;
		grid_local->nodes[goal].flags = 9;
		grid_local->nodes[goal].f16 = 0xffff;
		grid_local->nodes[goal].f18 = 0xffff;
		grid_local->nodes[goal].parent = 0xffff;
		g_14cbc6c = g_678db8[kind];
		costs = ch_PathTerrainCostMatrix[kind];
		g_14cbc78 = g_678dd0[kind];
		ch_PathCostTable = costs;
		if (costs[grid_local->nodes[goal].type] < 0.0 || costs[grid_local->nodes[node].type] < 0.0) {
			return 0xffff;
		}
		ch_PathHeuristicScale = 0;
		for (i = 1; i < 15; i++) {
			if (costs[i] > 0.0) {
				ch_PathHeuristicScale = ch_PathHeuristicScale + costs[i];
			}
		}
		ch_PathGoalNode = goal;
		ch_PathHeuristicScale = 7.0f;
		ch_PathForwardFlag = 4;
		ch_PathReverseFlag = 8;
		if ((node = ExpandPathNode(grid_local, ch_PathStartNode)) != 0xffff) {
			do {
				goal = ch_PathTargetNode;
				if (node == goal) {
					ReversePathLinks(grid_local, node);
					return ch_PathStartNode;
				}
				if ((grid_local->nodes[node].flags & 0xc) == 0xc) {
					ReversePathLinks(grid_local, node);
					grid_local->nodes[node].parent = ch_PathMeetNode;
					return ch_PathStartNode;
				}
				ch_PathSearchSteps++;
				ch_PathGoalNode = goal;
				ch_PathForwardFlag = 4;
				ch_PathReverseFlag = 8;
			} while ((node = ExpandPathNode(grid_local, node)) != 0xffff);
		}
		return 0xffff;
	}
	return node;
}
