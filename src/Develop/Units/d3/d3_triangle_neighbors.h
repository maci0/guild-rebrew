#ifndef D3_TRIANGLE_NEIGHBORS_H
#define D3_TRIANGLE_NEIGHBORS_H

typedef struct {
	int next;
	int previous;
} D3_TRIANGLE_NEIGHBORS;
/* SIZE 0x08 */

extern const D3_TRIANGLE_NEIGHBORS d3_TriangleVertexNeighbors[];

#endif
