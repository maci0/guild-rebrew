#include <string.h>

typedef struct Rec24 {
	int v[6];
} Rec24;
// SIZE 0x18

typedef struct Rec64 {
	int id;
	int kind;
	Rec24 a;
	Rec24 b;
	int pad[2];
} Rec64;
// SIZE 0x40

int __cdecl ls_ReadVfsDataChecked(void* dst, int size, int count, int handle);
void* __cdecl m_alloc(int size, char* file);
void __cdecl m_FreeTracked(void* p);
int __cdecl gm_FindRecordById(int id);
char* __cdecl rt_AllocRoutePoint(int head);

#if defined(REBREW_GOLDDE)
#define LS_ROUTE_ALLOC_TAG ((char*) 0x62bd98)
#elif defined(REBREW_GOLD)
#define LS_ROUTE_ALLOC_TAG ((char*) 0x602ae0)
#else
#define LS_ROUTE_ALLOC_TAG ((char*) 0x681748)
#endif

/* Reads a table of 0x40-byte records and appends each record to its owner list. */
/* ADDRESS: GOLDTL 0x004c0840 */
/* ADDRESS: GOLDDE 0x004ae3c0 */
int __cdecl ls_LoadRoutePoints(int n)
{
	Rec64* rec;
	Rec64* buf;
	char* x;
	char* dst;
	int handle;
	int i;

	handle = n;
	if (ls_ReadVfsDataChecked(&n, 4, 1, handle) == 0)
		return 0;
	buf = (Rec64*) m_alloc(n * sizeof(Rec64), LS_ROUTE_ALLOC_TAG);
	for (i = 0; i < n; i++) {
		if (ls_ReadVfsDataChecked(&buf[i].id, 4, 1, handle) == 0)
			return 0;
		if (ls_ReadVfsDataChecked(&buf[i].kind, 4, 1, handle) == 0)
			return 0;
		if (ls_ReadVfsDataChecked(&buf[i].a, 0x18, 1, handle) == 0)
			return 0;
		if (ls_ReadVfsDataChecked(&buf[i].b, 0x18, 1, handle) == 0)
			return 0;
	}
	i = 0;
	while (i < n) {
		rec = &buf[i];
		x = (char*) gm_FindRecordById(rec->id);
		*(int*) (x + 0x29) = 0;
		do {
			dst = (char*) rt_AllocRoutePoint(*(int*) (x + 0x29));
			if (*(int*) (x + 0x29) == 0)
				*(int*) (x + 0x29) = (int) dst;
			*(int*) (dst + 4) = rec->kind;
			*(int*) dst = rec->id;
			*(Rec24*) (dst + 8) = rec->a;
			*(Rec24*) (dst + 0x20) = rec->b;
			i++;
			if (i < n)
				rec = &buf[i];
			else
				rec = 0;
		} while (rec != 0 && *(int*) (x + 2) == rec->id);
	}
	m_FreeTracked(buf);
	return 1;
}
