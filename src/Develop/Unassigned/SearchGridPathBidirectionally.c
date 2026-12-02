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




#define g_678c08 (*(int*) 0x005f7f60)
#define g_678c0c (*(int*) 0x005f7f64)
#define g_678c20 ((short*) 0x005f7f78)
#define g_678c50 ((float (*)[15]) 0x005f7fa8)
#define g_678db8 ((float*) 0x005f8110)
#define g_678dd0 ((float*) 0x005f8128)
#define g_14cbc60 (*(unsigned char*) 0x01460aa0)
#define g_14cbc64 (*(float**) 0x01460aa4)
#define g_14cbc68 (*(unsigned char*) 0x01460aa8)
#define g_14cbc6c (*(float*) 0x01460aac)
#define g_14cbc70 (*(short*) 0x01460ab0)
#define g_14cbc72 (*(short*) 0x01460ab2)
#define g_14cbc74 (*(unsigned short*) 0x01460ab4)
#define g_14cbc76 (*(unsigned short*) 0x01460ab6)
#define g_14cbc78 (*(float*) 0x01460ab8)
#define g_14cbc7c (*(unsigned short*) 0x01460abc)
#define g_14cbc7e (*(unsigned short*) 0x01460abe)
#define g_14cbc80 (*(float*) 0x01460ac0)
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

	g_678c0c = 0;
	g_678c08 = grid->width - 1;
	t = grid->width >> 1;
	while (t != 0) {
		g_678c0c++;
		t >>= 1;
	}
	g_678c20[0] = 0;
	g_678c20[1] = -(short) grid->width;
	g_678c20[2] = 0;
	g_678c20[3] = (short) grid->width;
	g_678c20[4] = -(short) grid->width;
	g_678c20[5] = -(short) grid->width;
	g_678c20[6] = (short) grid->width;
	g_678c20[7] = (short) grid->width;
	g_14cbc70 = 0;
	node = (y << g_678c0c) + x;
	g_14cbc74 = (goal_y << g_678c0c) + goal_x;
	g_14cbc76 = node;
	++g_14cbc72;
	grid->nodes[node].mark = g_14cbc72;
	grid->nodes[node].g = 0;
	grid->nodes[node].h = 0;
	grid->nodes[node].f = grid->nodes[node].h + grid->nodes[node].g;
	grid->nodes[node].flags = 5;
	grid->nodes[node].f16 = 0xffff;
	grid->nodes[node].f18 = 0xffff;
	grid->nodes[node].parent = 0xffff;
	if (g_14cbc76 == g_14cbc74) {
		return g_14cbc76;
	}
	goal = g_14cbc74;
	grid->nodes[goal].mark = g_14cbc72;
	grid->nodes[goal].g = 0;
	grid->nodes[goal].h = 0;
	grid->nodes[goal].f = grid->nodes[goal].h + grid->nodes[goal].g;
	grid->nodes[goal].flags = 9;
	grid->nodes[goal].f16 = 0xffff;
	grid->nodes[goal].f18 = 0xffff;
	grid->nodes[goal].parent = 0xffff;
	g_14cbc6c = g_678db8[kind];
	g_14cbc78 = g_678dd0[kind];
	g_14cbc64 = g_678c50[kind];
	if (g_14cbc64[grid->nodes[node].type] < 0.0 || g_14cbc64[grid->nodes[goal].type] < 0.0) {
		return 0xffff;
	}
	g_14cbc80 = 0;
	for (i = 1; i < 15; i++) {
		if (g_14cbc64[i] > 0.0) {
			g_14cbc80 += g_14cbc64[i];
		}
	}
	g_14cbc80 = 7.0f;
	g_14cbc7c = g_14cbc74;
	g_14cbc60 = 4;
	g_14cbc68 = 8;
	node = ExpandPathNode(grid, node);
	while (node != 0xffff) {
		if (node == g_14cbc74) {
			ReversePathLinks(grid, node);
			return g_14cbc76;
		}
		if ((grid->nodes[node].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, node);
			grid->nodes[node].parent = g_14cbc7e;
			return g_14cbc76;
		}
		g_14cbc7c = g_14cbc76;
		g_14cbc60 = 8;
		g_14cbc68 = 4;
		goal = ExpandPathNode(grid, goal);
		if (goal == 0xffff) {
			return 0xffff;
		}
		if (goal == g_14cbc76) {
			return g_14cbc76;
		}
		if ((grid->nodes[goal].flags & 0xc) == 0xc) {
			ReversePathLinks(grid, g_14cbc7e);
			grid->nodes[g_14cbc7e].parent = goal;
			return g_14cbc76;
		}
		++g_14cbc70;
		g_14cbc7c = g_14cbc74;
		g_14cbc60 = 4;
		g_14cbc68 = 8;
		node = ExpandPathNode(grid, node);
	}
	return 0xffff;
}
