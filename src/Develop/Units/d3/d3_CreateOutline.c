#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

typedef struct D3_OUTLINE_VEC {
	float x;
	float y;
	float z;
	float w;
} D3_OUTLINE_VEC;

unsigned char d3_CollectHullEdges(
	unsigned int count,
	unsigned char* flags,
	float** points,
	unsigned int* out_count,
	float** out
);

/* Builds the outline of a point set as start/end pairs, joining collinear hull edges.
 * The caller frees *out_points. Returns 0 for fewer than three points. */
/* ADDRESS: GOLD 0x00454880 */
/* ADDRESS: GOLDDE 0x00454890 */
unsigned char d3_CreateOutline(float** points, unsigned int count, unsigned int* out_count, float*** out_points)
{
	unsigned int edge_count;
	float** edges;
	float** outline;
	unsigned char* tried;
	unsigned char* used;
	float* start;
	float* end;
	unsigned int outline_count;
	unsigned int start_edge;
	unsigned int end_edge;
	unsigned int i;
	unsigned int k;
	D3_OUTLINE_VEC direction;
	D3_OUTLINE_VEC v;
	D3_OUTLINE_VEC reversed;

	if (count < 3) {
		return 0;
	}
	edges = m_alloc(count * 8 * sizeof(float*), "d3_mir:CreateOutlineMaxOut");
	tried = m_alloc((count + 8) * count, "d3_mir:track_connections");
	d3_CollectHullEdges(count, tried, points, &edge_count, edges);
	outline = m_alloc(edge_count * sizeof(float*), "d3_mir:CreateOutlineOutput");
	outline_count = 0;
	if (edge_count > 0) {
		used = tried + edge_count;
		memset(tried, 0, edge_count * 2);
		used[0] = 1;
		tried[0] = 1;
		start = edges[0];
		end = edges[1];
		start_edge = 0;
		end_edge = 0;
		direction.x = end[0] - start[0];
		direction.y = end[1] - start[1];
		direction.z = end[2] - start[2];
		d3_NormalizeVector(&direction.x);
		do {
			for (i = 0; i < edge_count; i += 2) {
				if (tried[i] == 0 && edges[i] == end) {
					v.x = edges[i][0] - edges[i + 1][0];
					v.y = edges[i][1] - edges[i + 1][1];
					v.z = edges[i][2] - edges[i + 1][2];
					d3_NormalizeVector(&v.x);
					reversed.x = -v.x;
					reversed.y = -v.y;
					reversed.z = -v.z;
					if (CompareVector3WithinTolerance(&direction.x, &v.x, 0.001f) ||
						CompareVector3WithinTolerance(&direction.x, &reversed.x, 0.001f)) {
						tried[i] = 1;
						used[end_edge] = 1;
						end_edge = i;
						end = edges[i + 1];
						break;
					}
				}
				if (tried[i] == 0 && edges[i + 1] == start) {
					v.x = edges[i + 1][0] - edges[i][0];
					v.y = edges[i + 1][1] - edges[i][1];
					v.z = edges[i + 1][2] - edges[i][2];
					d3_NormalizeVector(&v.x);
					reversed.x = -v.x;
					reversed.y = -v.y;
					reversed.z = -v.z;
					if (CompareVector3WithinTolerance(&direction.x, &v.x, 0.001f) ||
						CompareVector3WithinTolerance(&direction.x, &reversed.x, 0.001f)) {
						tried[i] = 1;
						used[start_edge] = 1;
						start_edge = i;
						start = edges[i];
						break;
					}
				}
			}
			if (i < edge_count) {
				continue;
			}
			for (k = 0; k < outline_count; k += 2) {
				if ((outline[k] == start && outline[k + 1] == end) || (outline[k + 1] == start && outline[k] == end)) {
					break;
				}
			}
			if (k >= outline_count) {
				outline[outline_count++] = start;
				outline[outline_count++] = end;
			}
			for (k = 0; k < edge_count; k += 2) {
				if (used[k] == 0) {
					break;
				}
			}
			if (k >= edge_count) {
				break;
			}
			memset(tried, 0, edge_count);
			start_edge = k;
			end_edge = k;
			used[k] = 1;
			tried[k] = 1;
			start = edges[k];
			end = edges[k + 1];
			direction.x = end[0] - start[0];
			direction.y = end[1] - start[1];
			direction.z = end[2] - start[2];
			d3_NormalizeVector(&direction.x);
		} while (start != 0);
	}
	m_FreeTracked(tried);
	m_FreeTracked(edges);
	*out_count = outline_count;
	*out_points = outline;
	return 1;
}
