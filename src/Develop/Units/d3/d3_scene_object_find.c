#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
int _strcmpi(const char*, const char*);

void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, void* context);
int d3_FindSceneObjectMatchCallback(char*, char**);

/* ADDRESS: GOLD 0x00449710 */
/* ADDRESS: GOLDTL 0x00445680 */
/* ADDRESS: GOLDDETL 0x0043d410 */
/* ADDRESS: GOLDDE 0x00449710 */
int d3_FindSceneObjectMatchCallback(char* s, char** st)
{
	char* p;

	if (st[0] != 0) {
		p = s[0] == '!' ? s + 1 : s;
		if (st[1] != 0) {
			if (_strcmpi(p, st[0]) == 0 && st[1] == s) {
				st[2] = s;
			}
		}
		else if (_strcmpi(p, st[0]) == 0) {
			st[2] = s;
		}
	}
	else if (st[1] == s) {
		st[2] = s;
	}
	return st[2] != s;
}

/* ADDRESS: GOLD 0x00449770 */
/* ADDRESS: GOLDTL 0x004456e0 */
/* ADDRESS: GOLDDETL 0x0043d470 */
/* ADDRESS: GOLDDE 0x00449770 */
char* d3_FindSceneObjectByPtrOrName(char* o, int flags, char* ptr, char* name)
{
	char* st[3];
	D3_OBJECT* saved;

	if (ptr == 0 && name == 0) {
		return 0;
	}
	st[1] = ptr;
	st[0] = name;
	st[2] = 0;
	if (o != 0) {
		saved = ((D3_OBJECT*) o)->naechstes;
		((D3_OBJECT*) o)->naechstes = 0;
	}
	d3_VisitSceneObjects(d3_ActiveScene, o, flags | 0x200, d3_FindSceneObjectMatchCallback, st);
	if (o != 0) {
		((D3_OBJECT*) o)->naechstes = saved;
	}
	return st[2];
}
