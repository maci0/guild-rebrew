/* clang-format off */
#include "Develop/Units/d3/client_scene_resources.h"
/* clang-format on */
/* ADDRESS: GOLD 0x00460dd0 */
/* ADDRESS: GOLDDE 0x00460de0 */
void d3_PropagateTextureAliasState(SCENE_RESOURCE* obj)
{
	SCENE_RESOURCE* base;
	unsigned int n;
	unsigned int i;
	int idx;
	SCENE_RESOURCE* p;

	if ((obj->flags & 2) != 0 || obj->name[0] == 0x2a) {
		return;
	}
	base = d3_TextureBank;
	n = d3_TextureBankCount;
	idx = ((char*) obj - (char*) base) >> 7;
	i = 0;
	if (n > 0) {
		p = base;
		do {
			if (p->level > 0 && (p->flags & 2) != 0 && p->alias == idx) {
				p->com60 = obj->com60;
				p->com64 = obj->com64;
				p->tracked = obj->tracked;
				p->shifted = obj->shifted;
				p->value = obj->value;
			}
			n = d3_TextureBankCount;
			i++;
			p++;
		} while (i < n);
	}
}
