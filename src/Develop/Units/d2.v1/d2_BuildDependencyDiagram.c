#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char* g_entity_type_table;
extern int d2_DepDiagramMaxDepth;
extern unsigned short d2_DepDiagramDepthOffsets[];

#include "Develop/Units/d2.v1/d2_dependency_node.h"


/* ADDRESS: GOLDTL 0x0050e830 */
/* ADDRESS: GOLDDE 0x004f9570 */
int d2_BuildDependencyDiagram(unsigned char* a0, unsigned short* a1, int width, int height)
{
	char* rec;
	DEPENDENCY_DIAGRAM_NODE tmp;

	int i;
	int j;
	int k;
	int n;
	int num;
	int sum;
	int max;
	int min;
	int v;
	int rootCount;
	int span;
	int h;
	int len;
	int acc;
	int half;
	int d;
	int base;
	float scale;

	rec = g_entity_type_table + (int) *a0 * 0x24d;

	i = 0;
	for (; i < *(unsigned char*) (rec + 0x22); i++) {
		if ((*(unsigned short*) (rec + 0x23 + i * 2) & 0x7fff) == *a1) {
			break;
		}
	}
	if (i >= *(unsigned char*) (rec + 0x22)) {
		return 1;
	}
	d2_DependencyNodeCount = 0;

	i++;
	for (; i < *(unsigned char*) (rec + 0x22); i++) {
		j = *(unsigned short*) (rec + 0x23 + i * 2) & 0x7fff;
		if (g_item_def_table[j * 0x41] == 2 || g_item_def_table[j * 0x41] == 6) {
			break;
		}
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].item_id = j;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].parent_a = *(unsigned short*) (rec + 0xa3 + i * 4);
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].parent_b = *(unsigned short*) (rec + 0xa5 + i * 4);
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].depth = 0xffff;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].x = 0;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].y = 0;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].window_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].icon_ctrl_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].icon_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].extra_icon_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].label_window_id = -1;
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[d2_DependencyNodeCount].state = 0xff;
		d2_DependencyNodeCount++;

	}
	n = d2_DependencyNodeCount;
	if (n == 0) {
		return 1;
	}
	max = 0;
	for (i = 0; i < n; i++) {
		v = d2_CalculateDependencyDepth(i);
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].depth = v;
		if (max <= (v & 0xffff)) {
			max = v & 0xffff;
		}
	}
	max++;
	d2_DepDiagramMaxDepth = max;
	i = 1;
	do {
		v = 0;
		for (; i < n; i++) {
			for (j = i; j < n; j++) {
				if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[j].depth < ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i - 1].depth) {
					tmp = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i - 1];
					((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i - 1] = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[j];
					v = 1;
					((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[j] = tmp;
				}
			}
		}
		i = 1;
	} while (v);
	d2_DepDiagramDepthOffsets[0] = 0;
	if (n > 0) {
		k = 0;
		for (i = 0; i < n; i++) {
			if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].depth > k) {
				k++;
				d2_DepDiagramDepthOffsets[k] = i;
			}
		}
	}
	d2_DepDiagramDepthOffsets[d2_DepDiagramMaxDepth] = n;
	rootCount = d2_DepDiagramDepthOffsets[1];
	span = width / (rootCount * 2);
	v = span - 0x18;
	for (i = 0; i < rootCount; i++) {
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x = v;
		v += span * 2;
	}
	for (k = 1; k < d2_DepDiagramMaxDepth; k++) {
		v = d2_DepDiagramDepthOffsets[k];
		j = d2_DepDiagramDepthOffsets[k + 1];
		for (i = v; i < j; i++) {
			sum = 0;
			num = 0;
			for (h = 0; h < v; h++) {
				if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].item_id == ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].parent_a
				    || ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].item_id == ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].parent_b) {
					sum += ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x;
					num++;
				}
			}
			if (num != 0) {
				sum /= num;
			}
			((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x = sum;
		}
		do {
			n = 0;
			for (i = v + 1; i < j; i++) {
				for (h = i; h < j; h++) {
					if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x < ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i - 1].x) {
						tmp = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i - 1];
						((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i - 1] = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h];
						((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h] = tmp;
						n = 1;
					}
				}
			}
		} while (n);
		for (i = v; i < j; i++) {
			for (h = i; h < j; h++) {
				if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x != ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x) {
					break;
				}
			}
			len = h - i;
			if (len > 1) {
				d = (width / rootCount >> (k - 1)) - (len * 3 + 3) * 8;
				half = d >> 1;
				acc = 0;
				for (h = i; h < i + len; h++) {
					((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x += acc / (len - 1) - half;
					acc += d;
				}
			}
		}
		for (i = v; i < j; i++) {
			for (h = i + 1; h < j; h++) {
				if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x - ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x < 0x50) {
					d = (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x - ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x + 0x50) >> 1;
					((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x -= d;
					((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[h].x += d;
				}
			}
		}
	}
	min = width + 1;
	max = -1;
	for (k = 0; k < d2_DepDiagramMaxDepth; k++) {
		for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
			if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x <= min) {
				min = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x;
			}
			if (((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x >= max) {
				max = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x;
			}
		}
	}
	if ((min - 0x18) < 0 || width <= max + 0x60) {
		scale = (float) width / ((max - min) + 0x78);
		base = -((float) (min - 0x18) * scale);
		for (k = 0; k < d2_DepDiagramMaxDepth; k++) {
			for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
				((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x = (int) ((float) ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].x * scale) + base;
			}
		}
	}
	v = d2_DepDiagramMaxDepth * 0x60;
	h = height - 0x10;
	if (v >= h) {
		v = h;
	}
	for (i = 0; i < d2_DependencyNodeCount; i++) {
		((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].y = ((DEPENDENCY_DIAGRAM_NODE*)d2_DependencyDiagramNodes)[i].depth * v / d2_DepDiagramMaxDepth + 0x10;
	}
	return 0;
}
