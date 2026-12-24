/* Path search setup: seeds the start and goal nodes of the grid and runs the */
/* expansion step (0x421ba0) until it reaches the goal or runs out. */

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
/* The two current path costs have no common name yet. */
#ifdef REBREW_GOLD
#define g_14cbc6c g_1460aac
#define g_14cbc78 g_1460ab8
#endif
float g_678db8[6] = {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.0f};
float g_678dd0[6] = {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.0f};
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

/* ADDRESS: GOLDTL 0x00421890 */
/* ADDRESS: GOLDDETL 0x0041e760 */
/* ADDRESS: GOLD 0x00425470 */
/* ADDRESS: GOLDDE 0x00425470 */
unsigned short RunForwardPathSearch(PathGrid* grid, int x, int y, int goal_x, int goal_y, int terrain_kind)
{
	int grid_half_width;
	int terrain_type_index;
	unsigned short goal_node;
	unsigned short node;
	float* costs;

	ch_PathGridMask = grid->width - 1;
	ch_PathGridShift = 0;
	for (grid_half_width = grid->width >> 1; grid_half_width != 0; grid_half_width >>= 1) {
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
	g_14cbc6c = g_678db8[terrain_kind];
	costs = ch_PathTerrainCostMatrix[terrain_kind];
	g_14cbc78 = g_678dd0[terrain_kind];
	ch_PathCostTable = costs;
	if (costs[grid->nodes[node].terrain_type] < 0.0 || costs[grid->nodes[goal_node].terrain_type] < 0.0) {
		return 0xffff;
	}
	ch_PathHeuristicScale = 0;
	for (terrain_type_index = 1; terrain_type_index < 15; terrain_type_index++) {
		if (costs[terrain_type_index] > 0.0) {
			ch_PathHeuristicScale += costs[terrain_type_index];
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
			grid->nodes[node].path_parent = ch_PathMeetNode;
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
