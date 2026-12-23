/* Bidirectional path search: seeds the start and goal nodes, then alternates
   expansion steps (0x425780) until one side reaches the other's node. */

/* SIZE 0x1c */
typedef struct PathNode {
	int terrain_type;
	short search_generation;
	short pad06;
	float total_cost;
	float travel_cost;
	float heuristic_cost;
	unsigned char flags;
	unsigned char pad15;
	unsigned short frontier_next;
	unsigned short frontier_prev;
	unsigned short path_parent;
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

/* Inferred Gold name; full native twin is GoldTL 4214c0. */
/* ADDRESS: GOLD 0x004250a0 */
/* ADDRESS: GOLDDE 0x004250a0 */
unsigned short RunBidirectionalPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int terrain_kind)
{
	int terrain_type_index;
	int t;
	unsigned short goal_node;
	unsigned short node;

	ch_PathGridMask = grid->width - 1;
	ch_PathGridShift = 0;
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
	ch_PathStartNode = (y << ch_PathGridShift) + x;
	node = ch_PathStartNode;
	ch_PathTargetNode = (goal_y << ch_PathGridShift) + goal_x;
	ch_PathSearchSteps = 0;
	++ch_PathSearchMark;
	grid->nodes[node].search_generation = ch_PathSearchMark;
	grid->nodes[node].travel_cost = 0;
	grid->nodes[node].heuristic_cost = 0;
	grid->nodes[node].total_cost = grid->nodes[node].heuristic_cost + grid->nodes[node].travel_cost;
	grid->nodes[node].flags = 5;
	grid->nodes[node].frontier_next = 0xffff;
	grid->nodes[node].frontier_prev = 0xffff;
	grid->nodes[node].path_parent = 0xffff;
	if (ch_PathStartNode == ch_PathTargetNode) {
		return node;
	}
	goal_node = ch_PathTargetNode;
	grid->nodes[goal_node].search_generation = ch_PathSearchMark;
	grid->nodes[goal_node].travel_cost = 0;
	grid->nodes[goal_node].heuristic_cost = 0;
	grid->nodes[goal_node].total_cost = grid->nodes[goal_node].heuristic_cost + grid->nodes[goal_node].travel_cost;
	grid->nodes[goal_node].flags = 9;
	grid->nodes[goal_node].frontier_next = 0xffff;
	grid->nodes[goal_node].frontier_prev = 0xffff;
	grid->nodes[goal_node].path_parent = 0xffff;
	ch_PathCostTable = &ch_PathTerrainCostMatrix[terrain_kind][0];
	g_1460aac = g_5f8110[terrain_kind];
	g_1460ab8 = g_5f8128[terrain_kind];
	if (ch_PathCostTable[grid->nodes[node].terrain_type] < 0.0 ||
		ch_PathCostTable[grid->nodes[goal_node].terrain_type] < 0.0) {
		return 0xffff;
	}
	ch_PathHeuristicScale = 0;
	for (terrain_type_index = 1; terrain_type_index < 15; terrain_type_index++) {
		if (ch_PathCostTable[terrain_type_index] > 0.0) {
			ch_PathHeuristicScale += ch_PathCostTable[terrain_type_index];
		}
	}
	ch_PathHeuristicScale = 7.0f;
	ch_PathGoalNode = ch_PathTargetNode;
	ch_PathForwardFlag = 4;
	ch_PathReverseFlag = 8;
	node = ExpandPathNode(grid, node);
	if (node == 0xffff) {
		return 0xffff;
	}
	while (1) {
		if (node == ch_PathTargetNode) {
			ReversePathLinks(grid, node);
			return ch_PathStartNode;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, node);
			grid->nodes[node].path_parent = ch_PathMeetNode;
			return ch_PathStartNode;
		}
		ch_PathGoalNode = ch_PathStartNode;
		ch_PathForwardFlag = 8;
		ch_PathReverseFlag = 4;
		goal_node = ExpandPathNode(grid, goal_node);
		if (goal_node == 0xffff) {
			return 0xffff;
		}
		if (goal_node == ch_PathStartNode) {
			return ch_PathStartNode;
		}
		if ((grid->nodes[goal_node].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, ch_PathMeetNode);
			grid->nodes[ch_PathMeetNode].path_parent = goal_node;
			return ch_PathStartNode;
		}
		++ch_PathSearchSteps;
		ch_PathGoalNode = ch_PathTargetNode;
		ch_PathForwardFlag = 4;
		ch_PathReverseFlag = 8;
		node = ExpandPathNode(grid, node);
		if (node == 0xffff) {
			return 0xffff;
		}
	}
}
