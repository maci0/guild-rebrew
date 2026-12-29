#ifndef D2_DEPENDENCY_NODE_H
#define D2_DEPENDENCY_NODE_H

#include "Develop/client_types.h"

typedef struct DEPENDENCY_DIAGRAM_NODE {
	int item_id;
	int parent_a;
	int parent_b;
	unsigned short depth;
	unsigned short unk_0e;
	int x;
	int y;
	int unk_18;
	int window_id;
	int icon_ctrl_id;
	int icon_id;
	int extra_icon_id;
	int label_window_id;
	unsigned char state;
	unsigned char unk_31[3];
} DEPENDENCY_DIAGRAM_NODE;
/* SIZE 0x34 */

extern D2_DEPENDENCY_NODE_ENTRY d2_DependencyDiagramNodes[];

#endif
