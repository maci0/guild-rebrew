#ifdef REBREW_GOLD
/* clang-format off */
#include <stdarg.h>
#include <stdio.h>
#include "Develop/client_types.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/d2_book_record.h"
/* clang-format on */
extern unsigned char d3_WBufferEnabled;
int d3_FindSceneObjectByName(int, int);
char d3_SetObjectVisible(char*, char);
char* d3_CreateSceneModelObject(char*, float*, float*, char*);
void d3_UpdateObjectLighting(char*);
int d2_CreateRenderableForm(int, int, int);
void d2_CaptureFormPageTextures(int, void*, void*);
void d2_RenderFormToTextures(int);
void d2_SetGroupVisibility(int, int);
void d3_SetZEnable(int);
SOUND_VOICE* sb_PlayVoice(char*, const char*, int, int, int, int, int);
extern int d3snd_BookSampleBank;

/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
int d3_RemoveObjectAnim(char*);
void d2_RestoreFormPageTextures(int);
void d2_DestroyForm(int);
void d2_DestroyElement(int);

/* Inferred: close a book and release its temporary object and page resources. */

/* ADDRESS: GOLD 0x0052f560 */
/* ADDRESS: GOLDDE 0x0052f530 */
void d3_CloseBookPagerDialog(char* book)
{
	int i;
	if (book != 0) {
		d3_RemoveObjectAnim(*(char**) book);
		if (*(char**) (book + 4) != 0) {
			d3_SetObjectVisible(*(char**) (book + 4), 1);
			d3_DestroyObject(*(D3_OBJECT**) book);
			*(char**) book = *(char**) (book + 4);
		}
		for (i = 0; i < *(signed char*) (book + 0x271); ++i) {
			d2_RestoreFormPageTextures(((int*) (book + 0x228))[i]);
			d2_DestroyForm(((int*) (book + 0x228))[i]);
		}
		if (*(int*) (book + 0x268) != -1) {
			d2_DestroyElement(*(int*) (book + 0x268));
		}
		if (*(int*) (book + 0x26c) != -1) {
			d2_DestroyElement(*(int*) (book + 0x26c));
		}
		if (book[0x272] != 0) {
			d3_SetZEnable(1);
		}
		m_FreeTracked(book);
		sb_PlayVoice((char*) d3snd_BookSampleBank, "Zuklappen_s", 1, 0x3f, 0x7f, 0, 0);
	}
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* SIZE 0x274 */
typedef struct {
	char* obj;
	char* next;
	char pad8[0x228 - 8];
	int items[16];
	int cb_a;
	int cb_b;
	char first;
	char count;
	char sound;
	char pad273;
} Pager;

/* SIZE 0x2bc */
typedef struct {
	char pad0[4];
	char* a;
	char* b;
	char padc[0x114 - 0xc];
	int va;
	int vb;
	char pad11c[0x2bc - 0x11c];
} Item;

extern Item g_10382e0[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_RemoveObjectAnim(char* o);
void d3_SetObjectVisible(char* o, int v);

void d2_DestroyForm(int h);
void d3_SetFogEnabled(int v);
void sb_PlayVoice(int h, char* s, int a, int b, int c, int d, int e);

/* ADDRESS: GOLDDETL 0x0051d820 */
void d3_CloseBookPagerDialog(Pager* p)
{
	char* e;
	int i;
	int j;

	if (p != 0) {
		d3_RemoveObjectAnim(p->obj);
		if (p->next != 0) {
			d3_SetObjectVisible(p->next, 1);
			for (j = 0; j < *(int*) (*(char**) (*(char**) (p->obj + 0x1cc) + 0x318) + 0x1e4); j++) {
				for (i = 0; i < p->count; i++) {
					e = (*(char***) (*(char**) (p->obj + 0x1cc) + 0x31c))[j];
					if (*(int*) (e + 0x50) == *(int*) (g_10382e0[p->items[i]].a + 0x20)) {
						*(int*) (e + 0x50) = g_10382e0[p->items[i]].va;
					}
					else if (*(int*) (e + 0x50) == *(int*) (g_10382e0[p->items[i]].b + 0x20)) {
						*(int*) (e + 0x50) = g_10382e0[p->items[i]].vb;
					}
				}
			}
			d3_DestroyObject((D3_OBJECT*) (p->obj));
			p->obj = p->next;
		}
		for (i = 0; i < p->count; i++) {
			d2_ResetFormBackground(p->items[i]);
			d2_DestroyForm(p->items[i]);
		}
		if (p->cb_a != -1) {
			d2_DestroyElement(p->cb_a);
		}
		if (p->cb_b != -1) {
			d2_DestroyElement(p->cb_b);
		}
		if (p->sound != 0) {
			d3_SetFogEnabled(1);
		}
		m_FreeTracked(p);
		sb_PlayVoice(d3snd_BookSampleBank, "Zuklappen_s", 1, 0x3f, 0x7f, 0, 0);
	}
}
#endif
