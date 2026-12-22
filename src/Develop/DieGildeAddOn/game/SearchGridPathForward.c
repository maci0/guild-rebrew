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

extern int ch_PathGridMask;
extern int ch_PathGridShift;
extern short ch_PathNeighborRowOffsets[8];
extern float ch_PathTerrainCostMatrix[][15];
extern float g_5f8110[];
extern float g_5f8128[];
extern unsigned char ch_PathForwardFlag;
extern float* ch_PathCostTable;
extern unsigned char ch_PathReverseFlag;
extern float g_1460aac;
extern short ch_PathSearchSteps;
extern short ch_PathSearchMark;
extern unsigned short ch_PathTargetNode;
extern unsigned short ch_PathStartNode;
extern float g_1460ab8;
extern unsigned short ch_PathGoalNode;
extern unsigned short ch_PathMeetNode;
extern float ch_PathHeuristicScale;

unsigned short ExpandPathNode(PathGrid* grid, unsigned short node);
void ReversePathLinks(PathGrid* grid, unsigned short node);

/* Inferred Gold name; full native twin is GoldTL 421890. */
/* ADDRESS: GOLD 0x00425470 */
/* ADDRESS: GOLDDE 0x00425470 */
unsigned short RunForwardPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int kind)
{
	int t;
	int i;
	unsigned short goal;
	unsigned short node;
	float* costs;

	ch_PathGridMask = grid->width - 1;
	ch_PathGridShift = 0;
	for (t = grid->width >> 1; t != 0; t >>= 1) {
		ch_PathGridShift++;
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
	ch_PathStartNode = (y << ch_PathGridShift) + x;
	ch_PathTargetNode = (goal_y << ch_PathGridShift) + goal_x;
	ch_PathSearchMark++;
	node = ch_PathStartNode;
	grid->nodes[node].mark = ch_PathSearchMark;
	grid->nodes[node].g = 0;
	grid->nodes[node].h = 0;
	grid->nodes[node].f = grid->nodes[node].h + grid->nodes[node].g;
	grid->nodes[node].flags = 5;
	grid->nodes[node].f16 = 0xffff;
	grid->nodes[node].f18 = 0xffff;
	grid->nodes[node].parent = 0xffff;
	if (ch_PathStartNode == ch_PathTargetNode) {
		return node;
	}
	goal = ch_PathTargetNode;
	grid->nodes[goal].mark = ch_PathSearchMark;
	grid->nodes[goal].g = 0;
	grid->nodes[goal].h = 0;
	grid->nodes[goal].f = grid->nodes[goal].h + grid->nodes[goal].g;
	grid->nodes[goal].flags = 9;
	grid->nodes[goal].f16 = 0xffff;
	grid->nodes[goal].f18 = 0xffff;
	grid->nodes[goal].parent = 0xffff;
	g_1460aac = g_5f8110[kind];
	costs = ch_PathTerrainCostMatrix[kind];
	g_1460ab8 = g_5f8128[kind];
	ch_PathCostTable = costs;
	if (costs[grid->nodes[node].type] < 0.0 || costs[grid->nodes[goal].type] < 0.0) {
		return 0xffff;
	}
	ch_PathHeuristicScale = 0;
	for (i = 1; i < 15; i++) {
		if (costs[i] > 0.0) {
			ch_PathHeuristicScale += costs[i];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathTargetNode;
	ch_PathForwardFlag = 4;
	ch_PathReverseFlag = 8;
	node = ExpandPathNode(grid, node);
	while (node != 0xffff) {
		if (node == ch_PathTargetNode) {
			ReversePathLinks(grid, node);
			return ch_PathStartNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, node);
			grid->nodes[node].parent = ch_PathMeetNode;
			return ch_PathStartNode;
		}
		ch_PathSearchSteps++;
		ch_PathGoalNode = ch_PathTargetNode;
		ch_PathForwardFlag = 4;
		ch_PathReverseFlag = 8;
		node = ExpandPathNode(grid, node);
	}
	return 0xffff;
}
