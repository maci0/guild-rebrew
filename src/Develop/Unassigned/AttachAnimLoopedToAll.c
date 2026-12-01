


#include <string.h>

// SIZE 0xcc
typedef struct {
	char name[0x40];
	char name2[0x80];
	int a;
	int b;
	int found;
} Query;

extern int d3_ActiveScene;
void __cdecl d3_VisitSceneObjects(int a, int b, int c, void (__cdecl* cb)(void), Query* q);
char __cdecl d3_AttachMatchingAnimation(char* a0, char* a1);

/* ADDRESS: GOLDDE 0x0040e140 */
int __cdecl AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b)
{
	Query q;

	strcpy(q.name, *name);
	strcpy(q.name2, *name2);
	q.a = *a;
	q.b = *b;
	if (q.name[0] != 0) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x40, d3_AttachMatchingAnimation, &q);
	}
	return 0;
}
