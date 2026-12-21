#include <string.h>

typedef struct {
	char name[0x20];
	char* list[0x20];
	int n;
} pickctx;
/* SIZE 0xa4 */

/* ADDRESS: GOLDDETL 0x004aa910 */
/* ADDRESS: GOLDDE 0x004bc4b0 */
int d3_CollectSceneObjectsByName(char* name, pickctx* c)
{
	if (strcmp(name, c->name) == 0) {
		c->list[c->n] = name;
		c->n++;
	}
	return c->n < 0x20;
}
