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
#define ExpandPathNode ((unsigned short (__cdecl *)(PathGrid*, unsigned short)) 0x00425780)
#define ReversePathLinks ((void (__cdecl *)(PathGrid*, unsigned short)) 0x00425af0)

/* Inferred Gold name; full native twin is GoldTL 4214c0. */
/* ADDRESS: GOLD 0x004250a0 */
unsigned short __cdecl SearchGridPathBidirectionally(PathGrid* grid, int x, int y, int goal_x, int goal_y, int kind)
{
	int t;
	int i;
	unsigned short node;
	unsigned short goal;

	ch_PathGridShift = 0;
	ch_PathGridMask = grid->width - 1;
	t = grid->width >> 1;
	while (t != 0) {
		ch_PathGridShift++;
		t >>= 1;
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
	node = (y << ch_PathGridShift) + x;
	ch_PathTargetNode = (goal_y << ch_PathGridShift) + goal_x;
	ch_PathStartNode = node;
	++ch_PathSearchMark;
	grid->nodes[node].mark = ch_PathSearchMark;
	grid->nodes[node].g = 0;
	grid->nodes[node].h = 0;
	grid->nodes[node].f = grid->nodes[node].h + grid->nodes[node].g;
	grid->nodes[node].flags = 5;
	grid->nodes[node].f16 = 0xffff;
	grid->nodes[node].f18 = 0xffff;
	grid->nodes[node].parent = 0xffff;
	if (ch_PathStartNode == ch_PathTargetNode) {
		return ch_PathStartNode;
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
	g_14cbc6c = g_678db8[kind];
	g_14cbc78 = g_678dd0[kind];
	ch_PathCostTable = ch_PathTerrainCostMatrix[kind];
	if (ch_PathCostTable[grid->nodes[node].type] < 0.0 || ch_PathCostTable[grid->nodes[goal].type] < 0.0) {
		return 0xffff;
	}
	ch_PathHeuristicScale = 0;
	for (i = 1; i < 15; i++) {
		if (ch_PathCostTable[i] > 0.0) {
			ch_PathHeuristicScale += ch_PathCostTable[i];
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
		ch_PathGoalNode = ch_PathStartNode;
		ch_PathForwardFlag = 8;
		ch_PathReverseFlag = 4;
		goal = ExpandPathNode(grid, goal);
		if (goal == 0xffff) {
			return 0xffff;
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
	return 0xffff;
}
