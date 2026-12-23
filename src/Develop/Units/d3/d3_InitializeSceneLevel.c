/* clang-format off */
#include <string.h>
#include "Develop/Units/d3/d3_universe_view_gold.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern char str_MegaCam[8];
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);

extern char d3_SceneRootSentinel[];
extern char d3_SceneRenderListTailSentinel[];
/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} LevelVec;

/* SIZE 0xc */
typedef struct {
	int color;
	float f4;
	float f8;
} LevelPal;

/* SIZE 0x60 */
typedef struct {
	LevelVec a;
	LevelVec b;
	LevelPal pal[6];
} LevelSlot;

/* SIZE 0x214 */
typedef struct {
	char p0[0x1f0];
	void* next;
	void* prev;
	char p1f8[0x10];
	void* level;
	char p20c[4];
	unsigned char flags;
	char p211[3];
} LevelCamera;

/* SIZE 0x3e0 */
typedef struct {
	char p0[0x80];
	LevelCamera* e80;
	LevelCamera* e84;
	LevelCamera* e88;
	LevelVec pos;
	LevelVec rot;
	void* xa4;
	void* xa8;
	int xac;
	int xb0;
	int xb4;
	int xb8;
	LevelVec amb;
	LevelVec dir;
	LevelPal tmpl;
	LevelPal pal[6];
	LevelSlot slots[7];
	char p3c8[4];
	int x3cc;
	int x3d0;
	char p3d4[4];
	int x3d8;
	char x3dc;
} Level;

/* Inferred Gold level initialization; object and effect lists start at
 * sentinels. */
/* ADDRESS: GOLD 0x004475f0 */
/* ADDRESS: GOLDDE 0x004475f0 */
char d3_InitializeSceneLevel(void* levelArg)
{
	D3_UNIVERSE_VIEW_GOLD* level = (D3_UNIVERSE_VIEW_GOLD*) levelArg;
	Level* lv = (Level*) level;
	LevelCamera* e;
	int i;
	char* dst;
	char* src2;
	int n;

	if (lv == 0 || lv->e80 != 0 || lv->xa4 != 0) {
		return 0;
	}
	e = (LevelCamera*) d3_SpawnObject(3, str_MegaCam);
	lv->pos.x = 0.0f;
	lv->pos.y = 0.0f;
	lv->pos.z = -256.0f;
	d3_SetNodePosition((char*) e, (float*) &lv->pos);
	lv->rot.y = 0.0f;
	lv->rot.x = 0.0f;
	lv->rot.z = 0.0f;
	d3_SetObjectRotation((char*) e, (float*) &lv->rot);
	e->level = lv;
	e->next = d3_SceneRootSentinel;
	e->prev = (void*) 0xfc5100;
	e->flags |= 3;
	lv->e88 = e;
	lv->e84 = e;
	lv->e80 = e;
	lv->xa4 = d3_SceneRenderListTailSentinel;
	lv->xa8 = (void*) 0xfb95e0;
	lv->x3dc = *(char*) 0x633450;
	lv->x3d8 = 0;
	lv->amb.x = 200.0f;
	lv->amb.y = 200.0f;
	lv->amb.z = 200.0f;
	lv->xac = 0;
	lv->xb8 = 0;
	lv->xb4 = 0;
	lv->xb0 = 0;
	lv->dir.x = 0.0f;
	lv->dir.y = 0.0f;
	lv->dir.z = 0.0f;
	lv->tmpl.color = 0;
	lv->tmpl.f8 = 0.0f;
	lv->tmpl.f4 = 0.0f;
	for (i = 0; i < 6; i++) {
		lv->pal[i].color = lv->tmpl.color;
		lv->pal[i].f4 = lv->tmpl.f4;
		lv->pal[i].f8 = lv->tmpl.f8;
	}
	n = 0x48;
	src2 = (char*) lv->pal;
	for (i = 0; i < 7; i++) {
		lv->slots[i].a.x = lv->amb.x;
		lv->slots[i].a.y = lv->amb.y;
		lv->slots[i].a.z = lv->amb.z;
		lv->slots[i].b.x = lv->dir.x;
		lv->slots[i].b.y = lv->dir.y;
		lv->slots[i].b.z = lv->dir.z;
		dst = (char*) lv->slots[i].pal;
#ifdef NOASM
		{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src2;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src2        ; esi = source
				mov ebx, n           ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
	}
	lv->x3cc = 4;
	lv->x3d0 = 0xf;
	return 1;
}
