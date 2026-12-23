/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char* g_entity_type_table;
extern int d2_DepDiagramMaxDepth;
extern unsigned short d2_DepDiagramDepthOffsets[];

/* clang-format off */
#include "Develop/Units/d2.v1/d2_dependency_node.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004f94c0 */
/* ADDRESS: GOLDDE 0x0050b2f0 */
int d2_CalculateDependencyDepth(int i)
{
	int a;
	int b;
	int k;
	int n;
	int p;

	a = 0;
	b = 0;
	if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth != 0xffff) {
		return ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth;
	}
	if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
		return 0;
	}
	n = d2_DependencyNodeCount;
	for (k = 0; k < n; k++) {
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a ==
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[k].item_id) {
			a = d2_CalculateDependencyDepth(k) + 1;
			break;
		}
	}
	p = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b;
	if (p == 0) {
		return a;
	}
	for (k = 0; k < n; k++) {
		if (p == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[k].item_id) {
			b = d2_CalculateDependencyDepth(k) + 1;
			break;
		}
	}
	return a > b ? a : b;
}

/* ADDRESS: GOLDTL 0x0050e830 */
/* ADDRESS: GOLDDETL 0x004f9570 */
/* ADDRESS: GOLDDE 0x0050b3a0 */
int d2_BuildDependencyDiagram(unsigned char* a0, unsigned short* a1, int width, int height)
{
	char* rec;
	char* pItem;
	char* pParent;
	char* pDef;
	int cnt;
	int i;
	DEPENDENCY_DIAGRAM_NODE tmp;

	int j;
	int k;
	unsigned short n;
	int sum;
	int max;
	int min;
	int v;
	int rootCount;
	int span;
	int h;
	int len;
	int acc;
	int d;
	int base;
	int flag;
	float scale;

	rec = g_entity_type_table + *a0 * 0x24d;
	i = 0;
	cnt = *(unsigned char*) (rec + 0x22);
	if (cnt > 0) {
		n = *a1;
		pItem = rec + 0x23;
		do {
			if ((*(unsigned short*) pItem & 0x7fff) == n) {
				break;
			}
			i++;
			pItem += 2;
		} while (i < cnt);
	}
	if (i >= *(unsigned char*) (rec + 0x22)) {
		return 1;
	}
	d2_DependencyNodeCount = 0;

	i++;
	flag = -1;
	if (i >= *(unsigned char*) (rec + 0x22)) {
		goto countcheck;
	}
	pParent = rec + 0xa5 + i * 4;
	pItem = rec + 0x23 + i * 2;
	do {
		j = *(unsigned short*) pItem & 0x7fff;
		pDef = g_item_def_table + j * 0x41;
		if (*pDef == 2 || *pDef == 6) {
			break;
		}
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].item_id = j;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].parent_a =
			*(unsigned short*) (pParent - 2);
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].parent_b =
			*(unsigned short*) pParent;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].depth = 0xffff;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].x = 0;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].y = 0;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].window_id = flag;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].icon_ctrl_id = flag;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].icon_id = flag;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].extra_icon_id = flag;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].label_window_id = flag;
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[d2_DependencyNodeCount].state = 0xff;
		d2_DependencyNodeCount++;
		pItem += 2;
		i++;
		pParent += 4;
	} while (i < *(unsigned char*) (rec + 0x22));
countcheck:
	if (d2_DependencyNodeCount == 0) {
		return 1;
	}
	max = 0;
	for (i = 0; i < (d2_DependencyNodeCount); i++) {
		v = d2_CalculateDependencyDepth(i);
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth = v;
		if (max <= (v & 0xffff)) {
			max = v & 0xffff;
		}
	}
	max++;
	d2_DepDiagramMaxDepth = max;
	do {
		v = 0;
		for (i = 0; i < d2_DependencyNodeCount; i++) {
			for (j = i + 1; j < d2_DependencyNodeCount; j++) {
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].depth <
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth) {
					tmp = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i];
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i] =
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j];
					v = 1;
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j] = tmp;
				}
			}
		}
	} while (v);
	k = 0;
	d2_DepDiagramDepthOffsets[k] = 0;
	for (i = 0; i < d2_DependencyNodeCount; i++) {
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth > k) {
			k++;
			d2_DepDiagramDepthOffsets[k] = i;
		}
	}
	d2_DepDiagramDepthOffsets[d2_DepDiagramMaxDepth] = d2_DependencyNodeCount;
	rootCount = d2_DepDiagramDepthOffsets[1];
	span = width / (rootCount * 2);
	if (rootCount > 0) {
		v = span * 2;
		span -= 0x18;
		for (i = rootCount; i > 0; i--) {
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[rootCount - i].x = span;
			span += v;
		}
	}
	for (k = 1; k < d2_DepDiagramMaxDepth; k++) {
		for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
			h = 0;
			v = 0;
			sum = 0;
			if (h < d2_DepDiagramDepthOffsets[k]) {
				do {
					if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].item_id ==
							((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a ||
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].item_id ==
							((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b) {
						sum += ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x;
						v++;
					}
					h++;
				} while (h < d2_DepDiagramDepthOffsets[k]);
			}
			if (v != 0) {
				sum /= v;
			}
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x = sum;
		}
		do {
			v = 0;
			for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
				for (h = i + 1; h < d2_DepDiagramDepthOffsets[k + 1]; h++) {
					if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x <
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x) {
						tmp = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i];
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i] =
							((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h];
						v = 1;
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h] = tmp;
					}
				}
			}
		} while (v);
		for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
			h = i;
			while (h < d2_DepDiagramDepthOffsets[k + 1] &&
				   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x ==
					   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x) {
				h++;
			}
			if (h > i + 1) {
				len = h - i;
				base = (width / rootCount >> (k - 1)) - (len * 3 + 3) * 8;
				acc = 0;
				for (h = 0; h < len; h++) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i + h].x += acc / (len - 1) - (base >> 1);
					acc += base;
				}
			}
		}
		for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
			for (h = i + 1; h < d2_DepDiagramDepthOffsets[k + 1]; h++) {
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x -
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x <
					0x50) {
					d = (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x -
						 ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x + 0x50) >>
						1;
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x -= d;
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[h].x += d;
				}
			}
		}
	}
	max = -1;
	min = width + 1;
	for (k = 0; k < d2_DepDiagramMaxDepth; k++) {
		for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
			if (min > ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x) {
				min = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x;
			}
			if (max < ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x) {
				max = ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x;
			}
		}
	}
	if ((min - 0x18) < 0 || max + 0x60 >= width) {
		scale = (float) width / ((max - min) + 0x78);
		base = -((float) (min - 0x18) * scale);
		for (k = 0; k < d2_DepDiagramMaxDepth; k++) {
			for (i = d2_DepDiagramDepthOffsets[k]; i < d2_DepDiagramDepthOffsets[k + 1]; i++) {
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x =
					(int) ((float) ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x * scale) + base;
			}
		}
	}
	v = d2_DepDiagramMaxDepth * 0x60;
	h = height - 0x10;
	if (v >= h) {
		v = h;
	}
	for (i = 0; i < d2_DependencyNodeCount; i++) {
		((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y =
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].depth * v / d2_DepDiagramMaxDepth + 0x10;
	}
	return 0;
}
