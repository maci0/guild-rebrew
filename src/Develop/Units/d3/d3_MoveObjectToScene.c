typedef struct D3_SCENE_OBJ {
#if defined(REBREW_GOLD)
	char pad000[0x1f0];
#else
	char pad000[0x1f4];
#endif
	struct D3_SCENE_OBJ* next;
	struct D3_SCENE_OBJ* prev;
	struct D3_SCENE_CTX* scene;
} D3_SCENE_OBJ;
/* SIZE 0x200 */

typedef struct D3_SCENE_CTX {
	char pad00[0x80];
	D3_SCENE_OBJ* head;
	D3_SCENE_OBJ* tail;
	char pad88[0xa4 - 0x88];
	void* fa4;
	void* fa8;
} D3_SCENE_CTX;
/* SIZE 0xac */

typedef struct {
	D3_SCENE_CTX* from;
	D3_SCENE_CTX* to;
} D3_SCENE_MOVE_CTX;
/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d3_SceneObjectHeadSentinel;
extern char d3_SceneRootSentinel[];

void d3_VisitSceneObjects(D3_SCENE_CTX* scene, D3_SCENE_OBJ* node, int mask, void* callback, void* ctx);
void d3_TransferObjectSceneCallback(void);
void d3_InitSceneLevel(D3_SCENE_CTX* s);

#if defined(REBREW_GOLD)
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);
unsigned char d3_RefreshObjectEffects(int, int*);
char d3_InitializeSceneLevel(char*);
void d3_InflateObject(char*);
#define d3_ObjectListHead (*(int*) 0xfc52f0)
#define d3_SceneRootSentinelTail (*(int*) &d3_SceneRootSentinelTail)
#define d3_SceneRenderListHead (*(int*) 0xfb98f4)
#define d3_SceneRenderListTail (*(int*) 0xfb9598)
#define d3_SceneObjectSentinel d3_SceneRootSentinel
#define d3_SceneObjectHeadSentinel (*(char*) 0xfc5100)
#define d3_VisitSceneObjects(s, o, mask, fn, ctx)                                                                      \
	d3_VisitSceneObjectsUntilStopped((char*) (s), (char*) (o), (mask), (char (*)(char*, void*))(fn), (ctx))
#define d3_TransferObjectSceneCallback d3_RefreshObjectEffects
#define d3_InitSceneLevel(ctx) d3_InitializeSceneLevel((char*) (ctx))
#endif

/* ADDRESS: GOLD 0x00447fd0 */
/* ADDRESS: GOLDTL 0x00443900 */
/* ADDRESS: GOLDDETL 0x0043bd50 */
/* ADDRESS: GOLDDE 0x00447fd0 */
char d3_MoveObjectToScene(D3_SCENE_OBJ* o, D3_SCENE_CTX* from, D3_SCENE_CTX* to)
{
	D3_SCENE_OBJ* p;
	D3_SCENE_MOVE_CTX ctx;

	if (o == 0 || from == 0 || to == 0 || o->scene != 0) {
		return 0;
	}
	if (from == to) {
		return 1;
	}
	if (from == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		from->head = (*(D3_SCENE_OBJ**) &d3_ObjectListHead);
		from->tail = (*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail);
		from->fa4 = (*(void**) &d3_SceneRenderListHead);
		from->fa8 = (*(void**) &d3_SceneRenderListTail);
	}
	for (p = from->head; p != &(*(D3_SCENE_OBJ*) d3_SceneObjectSentinel); p = p->next) {
		if (p == o) {
			break;
		}
	}
	if (p != o) {
		return 0;
	}
	if (o->prev == &(*(D3_SCENE_OBJ*) &d3_SceneObjectHeadSentinel)) {
		from->head = o->next;
	}
	else {
		o->prev->next = o->next;
	}
	if (o->next == &(*(D3_SCENE_OBJ*) d3_SceneObjectSentinel)) {
		from->tail = o->prev;
	}
	else {
		o->next->prev = o->prev;
	}
	if (from == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		(*(D3_SCENE_OBJ**) &d3_ObjectListHead) = from->head;
		(*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail) = from->tail;
		(*(void**) &d3_SceneRenderListHead) = from->fa4;
		(*(void**) &d3_SceneRenderListTail) = from->fa8;
	}
	ctx.from = from;
	ctx.to = to;
	d3_VisitSceneObjects(from, o, 0x3ff, (void*) d3_TransferObjectSceneCallback, &ctx);
	if (to == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		to->head = (*(D3_SCENE_OBJ**) &d3_ObjectListHead);
		to->tail = (*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail);
		to->fa4 = (*(void**) &d3_SceneRenderListHead);
		to->fa8 = (*(void**) &d3_SceneRenderListTail);
	}
	else if (to->head == 0) {
		d3_InitSceneLevel(to);
	}
	o->next = &(*(D3_SCENE_OBJ*) d3_SceneObjectSentinel);
	p = to->tail;
	p->next = o;
	o->prev = p;
	to->tail = o;
#if defined(REBREW_GOLD)
	d3_InflateObject((char*) o);
#endif
	if (to == ((D3_SCENE_CTX*) d3_ActiveScene)) {
		(*(D3_SCENE_OBJ**) &d3_ObjectListHead) = to->head;
		(*(D3_SCENE_OBJ**) &d3_SceneRootSentinelTail) = to->tail;
		(*(void**) &d3_SceneRenderListHead) = to->fa4;
		(*(void**) &d3_SceneRenderListTail) = to->fa8;
	}
	return 1;
}
