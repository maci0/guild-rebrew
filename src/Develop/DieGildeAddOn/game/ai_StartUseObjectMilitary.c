#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/building_record.h"

#include <string.h>
extern unsigned char g_entity_base[];
typedef struct {
	unsigned char valid;
	char pad1[3];
	int v[4];
	float f14;
} Pos;

/* SIZE 0x10 */
typedef struct {
	int id;
	int a;
	int b;
	char* item;
} Slot;

/* SIZE 0xc */
typedef struct {
	int total;
	int blocked;
	int free;
} Counts;

/* SIZE 0x8 */
typedef struct {
	int mask;
	int b;
} F8;

extern int g_7f4e0c[];

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void gm_ResolveEntityById(char** out, int existing, int static_ptr, int entity_id);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int gm_RandomMod(unsigned short n);

/* ADDRESS: GOLD 0x0049a380 */
/* ADDRESS: GOLDDE 0x0049a390 */
int ai_StartUseObjectMilitary(int methodKindArg, char* e, int busy, void* target, void* destination)
{
	Pos* out1 = (Pos*) target;
	Pos* out2 = (Pos*) destination;
	Slot slot;
	Counts cnt;
	F8 f;
	char* p;
	int kind;
	int found;
	int count;
	int sum;
	int roll;
	int r;
	char* q;

	kind = methodKindArg;
	if (kind == 0) {
		kind = 0x1c;
	}
	if (busy == 0 && methodKindArg == 0) {
		f.mask = 0x90010;
		f.b = 0;
		if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(e, 4, f, 0, 100.0f, &found) != 0) {
			gm_ResolveEntityById(&p, 0, 0, found);
			if (p != 0) {
				count = 0;
				sum = 0;
				q = (char*) g_7f4e0c + 0x59;
				do {
					if (*(char**) (q - 0x59) == p) {
						count++;
						sum += *(unsigned char*) q;
					}
					q += 0x21c;
				} while ((int) q < ((int) g_entity_base + 0x1c5));
				roll = (unsigned short) gm_RandomMod(4);
				if (!((float) roll + (float) sum / (float) count < 6.0f)) {
					memset(&slot, 0, sizeof(slot));
					slot.id = 0x161;
					gm_CheckEntityObjectSlots(e, 1, &slot, &cnt);
					if (!(cnt.total == 6 && cnt.free == 0) && cnt.blocked != 1) {
						if (cnt.total < 6 && cnt.free == 0) {
							Pos a;
							Pos b;
							a.valid = 2;
							a.v[0] = slot.id;
							a.v[1] = 1;
							a.f14 = 0.05f;
							b.valid = 7;
							b.v[0] = *(int*) (e + 4);
							b.v[1] = 1;
							r = ai_SelectBestMethod(kind, *(unsigned short*) e, 2, &a, &b);
							if (r != 0) {
								*out1 = a;
								*out2 = b;
							}
							return r;
						}
						if (cnt.free != 0) {
							Pos a;
							Pos b;
							a.valid = 1;
							a.v[0] = slot.b;
							b.valid = 4;
							b.v[0] = ((BUILDING_RECORD*) p)->entity_id.s32;
							a.v[1] = 1;
							b.v[1] = -1;
							b.v[3] = 0x1b;
							*out1 = a;
							*out2 = b;
							return 0x1b;
						}
					}
				}
			}
		}
	}
	return 0;
}
#else
#include "Develop/DieGildeAddOn/game/building_record.h"

#include <string.h>
extern unsigned char g_entity_base[];
typedef struct {
	unsigned char valid;
	char pad1[3];
	int v[4];
	float f14;
} Pos;

/* SIZE 0x10 */
typedef struct {
	int id;
	int a;
	int b;
	char* item;
} Slot;

/* SIZE 0xc */
typedef struct {
	int total;
	int blocked;
	int free;
} Counts;

/* SIZE 0x8 */
typedef struct {
	int mask;
	int b;
} F8;

extern int g_7f4e0c[];

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
void gm_ResolveEntityById(char** out, int existing, int static_ptr, int entity_id);
void gm_CheckEntityObjectSlots(char* e, int n, Slot* slots, Counts* cnt);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
int gm_RandomMod(unsigned short n);

/* ADDRESS: GOLDTL 0x00499dc0 */
/* ADDRESS: GOLDDETL 0x00488800 */
int ai_StartUseObjectMilitary(int methodKindArg, char* e, int busy, Pos* out1, Pos* out2)
{
	Slot slot;
	Counts cnt;
	F8 f;
	char* p;
	int kind;
	int found;
	int count;
	int sum;
	int roll;
	int r;
	char* q;

	kind = methodKindArg;
	if (kind == 0) {
		kind = 0x1c;
	}
	if (busy == 0 && methodKindArg == 0) {
		f.mask = 0x90010;
		f.b = 0;
		if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
				 ai_FindEntityInFavorRange)(e, 4, f, 0, 100.0f, &found) != 0) {
			gm_ResolveEntityById(&p, 0, 0, found);
			if (p != 0) {
				count = 0;
				sum = 0;
				q = (char*) g_7f4e0c + 0x59;
				do {
					if (*(char**) (q - 0x59) == p) {
						count++;
						sum += *(unsigned char*) q;
					}
					q += 0x21c;
				} while ((int) q < ((int) g_entity_base + 0x1c5));
				roll = (unsigned short) gm_RandomMod(4);
				if (!((float) roll + (float) sum / (float) count < 6.0f)) {
					memset(&slot, 0, sizeof(slot));
					slot.id = 0x161;
					gm_CheckEntityObjectSlots(e, 1, &slot, &cnt);
					if (!(cnt.total == 6 && cnt.free == 0) && cnt.blocked != 1) {
						if (cnt.total < 6 && cnt.free == 0) {
							Pos a;
							Pos b;
							a.valid = 2;
							a.v[0] = slot.id;
							a.v[1] = 1;
							a.f14 = 0.05f;
							b.valid = 7;
							b.v[0] = *(int*) (e + 4);
							b.v[1] = 1;
							r = ai_SelectBestMethod(kind, *(unsigned short*) e, 2, &a, &b);
							if (r != 0) {
								*out1 = a;
								*out2 = b;
							}
							return r;
						}
						if (cnt.free != 0) {
							Pos a;
							Pos b;
							a.valid = 1;
							a.v[0] = slot.b;
							b.valid = 4;
							b.v[0] = ((BUILDING_RECORD*) p)->entity_id.s32;
							a.v[1] = 1;
							b.v[1] = -1;
							b.v[3] = 0x1b;
							*out1 = a;
							*out2 = b;
							return 0x1b;
						}
					}
				}
			}
		}
	}
	return 0;
}
#endif
