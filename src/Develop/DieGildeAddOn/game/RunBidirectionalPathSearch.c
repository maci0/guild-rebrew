/* Bidirectional path search: seeds the start and goal nodes, then alternates
   expansion steps (0x421ba0) until one side reaches the other's node. */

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
extern float g_678db8[];
extern float g_678dd0[];
extern unsigned char ch_PathForwardFlag;
extern float* ch_PathCostTable;
extern unsigned char ch_PathReverseFlag;
extern float g_14cbc6c;
extern short ch_PathSearchSteps;
extern short ch_PathSearchMark;
extern unsigned short ch_PathTargetNode;
extern unsigned short ch_PathStartNode;
extern float g_14cbc78;
extern unsigned short ch_PathGoalNode;
extern unsigned short ch_PathMeetNode;
extern float ch_PathHeuristicScale;

unsigned short ExpandPathNode(PathGrid* grid, unsigned short node);
void ReversePathLinks(PathGrid* grid, unsigned short node);

/* ADDRESS: GOLDTL 0x004214c0 */
/* ADDRESS: GOLDDE 0x0041e390 */
unsigned short RunBidirectionalPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int kind)
{
	int t;
	int i;
	unsigned short node;
	unsigned short goal;
	unsigned short mark;
	unsigned short invalid;
	float* costTable;

	ch_PathGridShift = 0;
	ch_PathGridMask = grid->width - 1;
	t = grid->width >> 1;
	while (t != 0) {
		ch_PathGridShift++;
		t >>= 1;
	}
	t = x;
	ch_PathNeighborRowOffsets[0] = 0;
	ch_PathNeighborRowOffsets[1] = -(short) grid->width;
	ch_PathNeighborRowOffsets[2] = 0;
	ch_PathNeighborRowOffsets[3] = grid->width;
	ch_PathNeighborRowOffsets[4] = -(short) grid->width;
	ch_PathNeighborRowOffsets[5] = -(short) grid->width;
	ch_PathNeighborRowOffsets[6] = grid->width;
	ch_PathNeighborRowOffsets[7] = grid->width;
	ch_PathSearchSteps = 0;
	node = (y << ch_PathGridShift) + t;
	ch_PathTargetNode = (goal_y << ch_PathGridShift) + goal_x;
	goal = ch_PathTargetNode;
	ch_PathStartNode = node;
	invalid = 0xffff;
	mark = ch_PathSearchMark;
	mark++;
	ch_PathSearchMark = mark;
	grid->nodes[node].mark = mark;
	grid->nodes[node].g = 0;
	grid->nodes[node].h = 0;
	grid->nodes[node].f = grid->nodes[node].h;
	grid->nodes[node].f += grid->nodes[node].g;
	grid->nodes[node].flags = 5;
	grid->nodes[node].f16 = invalid;
	grid->nodes[node].f18 = invalid;
	grid->nodes[node].parent = invalid;
	if (ch_PathStartNode == goal) {
		return ch_PathStartNode;
	}
	grid->nodes[goal].mark = mark;
	grid->nodes[goal].g = 0;
	grid->nodes[goal].h = 0;
	grid->nodes[goal].f = grid->nodes[goal].h;
	grid->nodes[goal].f += grid->nodes[goal].g;
	grid->nodes[goal].flags = 9;
	grid->nodes[goal].f16 = invalid;
	grid->nodes[goal].f18 = invalid;
	grid->nodes[goal].parent = invalid;
	g_14cbc6c = g_678db8[kind];
	g_14cbc78 = g_678dd0[kind];
	costTable = ch_PathTerrainCostMatrix[kind];
	ch_PathCostTable = costTable;
	if (costTable[grid->nodes[node].type] < 0.0 || costTable[grid->nodes[goal].type] < 0.0) {
		return invalid;
	}
	ch_PathHeuristicScale = 0;
	for (i = 1; i < 15; i++) {
		if (costTable[i] > 0.0) {
			ch_PathHeuristicScale += costTable[i];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathTargetNode;
	ch_PathForwardFlag = 4;
	ch_PathReverseFlag = 8;
	node = ExpandPathNode(grid, node);
	while (node != invalid) {
		if (node == ch_PathTargetNode) {
			ReversePathLinks(grid, node);
			return ch_PathStartNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, node);
			grid->nodes[node].parent = ch_PathMeetNode;
			return ch_PathStartNode;
		}
		ch_PathGoalNode = ch_PathStartNode;
		ch_PathForwardFlag = 8;
		ch_PathReverseFlag = 4;
		goal = ExpandPathNode(grid, goal);
		if (goal == invalid) {
			return invalid;
		}
		if (goal == ch_PathStartNode) {
			return ch_PathStartNode;
		}
		if ((grid->nodes[goal].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, ch_PathMeetNode);
			grid->nodes[ch_PathMeetNode].parent = goal;
			return ch_PathStartNode;
		}
		++ch_PathSearchSteps;
		ch_PathGoalNode = ch_PathTargetNode;
		ch_PathForwardFlag = 4;
		ch_PathReverseFlag = 8;
		node = ExpandPathNode(grid, node);
	}
	return invalid;
}
