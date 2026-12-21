#if defined(REBREW_GOLD)
/* SIZE 0x214 */
struct node_403ce0 {
	char pad0[0x211];
	unsigned char pad211_0 : 1;
	unsigned char shown : 1;
	unsigned char pad211_2 : 6;
	unsigned char pad212_0 : 2;
	unsigned char attached : 1;
	unsigned char detached : 1;
	unsigned char pad212_4 : 4;
	unsigned char pad213_0 : 2;
	unsigned char moving : 1;
};
#else
/* SIZE 0x218 */
struct node_403ce0 {
	char pad0[0x214];
	unsigned char pad214 : 7;
	unsigned char shown : 1;
	unsigned char pad215;
	unsigned char attached : 1;
	unsigned char detached : 1;
	unsigned char pad216 : 6;
	unsigned char moving : 1;
};
#endif

/* SIZE 0x18 */
struct link_403ce0 {
	struct node_403ce0* node;
	char pad[0x10];
	int next;
};

#include "Develop/Units/m_alloc/m_alloc.h"
void d3_SetNodePosition(struct node_403ce0*, float*);
void d3_SetObjectRotation(struct node_403ce0*, char*);

typedef struct D3_OBJECT D3_OBJECT;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Attaches a transport node to an object at the object's anchor point. */
/* ADDRESS: GOLD 0x004034e0 */
/* ADDRESS: GOLDTL 0x00403ce0 */
/* ADDRESS: GOLDDETL 0x00403210 */
/* ADDRESS: GOLDDE 0x004034e0 */
void* ch_AttachTransport(char* obj, D3_OBJECT* node_arg)
{
	struct node_403ce0* node = (struct node_403ce0*) node_arg;
	struct link_403ce0* link;
	char* n;
	float pos[4];

	link = (struct link_403ce0*) m_alloc(0x18, "ch:ch_AttachTransport");
	n = *(char**) (obj + 0x34);
	pos[0] = (*(float*) (n + 0x19c) + *(float*) (n + 0x18c)) * flt_0_0 - *(float*) (n + 0x1ac) * 70.0f +
			 *(float*) (n + 0x1bc);
	pos[1] = (*(float*) (n + 0x1a0) + *(float*) (n + 0x190)) * flt_0_0 - *(float*) (n + 0x1b0) * 70.0f +
			 *(float*) (n + 0x1c0);
	pos[2] = (*(float*) (n + 0x1a4) + *(float*) (n + 0x194)) * flt_0_0 - *(float*) (n + 0x1b4) * 70.0f +
			 *(float*) (n + 0x1c4);
	d3_SetNodePosition(node, pos);
	d3_SetObjectRotation(node, *(char**) (obj + 0x34) + 0x84);
	node->moving = 0;
	node->attached = 1;
	node->detached = 0;
	node->shown = 0;
	*(struct link_403ce0**) (obj + 0x124) = link;
	link->next = 0;
	link->node = node;
	return link;
}
