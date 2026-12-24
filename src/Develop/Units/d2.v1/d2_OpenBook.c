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

/* ADDRESS: GOLD 0x0052f390 */
/* ADDRESS: GOLDDE 0x0052f360 */
char* d2_OpenJournalBook(int model, char* parent, signed char count, ...)
{
	D2_BOOK_RECORD* book;
	char* object;
	char upper[96];
	char lower[96];
	int i;
	int page;
	va_list ap;

	book = m_alloc(0x274, "f3_sv:OpenBook:b");
	if (book == 0) {
		return 0;
	}
	object = (char*) d3_FindSceneObjectByName(model, 1);
	book->f_0 = object;
	if (object == 0) {
		m_FreeTracked(book);
		return 0;
	}
	if (parent != 0) {
		d3_SetObjectVisible(object, 0);
		book->f_4.p = book->f_0;
		object = book->f_0;
		book->f_0 = d3_CreateSceneModelObject(
			*(char**) (object + 0x1f8),
			(float*) (object + 0x4c),
			(float*) (object + 0x84),
			parent
		);
	}
	else {
		book->f_4.s32 = 0;
	}
	*(unsigned char*) (book->f_0 + 0x210) &= 0xdf;
	d3_UpdateObjectLighting(book->f_0);
	book->f_271 = count;
	book->f_270 = 0;
	book->f_268 = -1;
	book->f_26c = -1;
	va_start(ap, count);
	for (i = 0; i < count; i++) {
		page = d2_CreateRenderableForm(0, 0, va_arg(ap, int));
		((int*) (((char*) book) + 0x228))[i] = page;
		if (page == 0) {
			va_end(ap);
			m_FreeTracked(book);
			return 0;
		}
		sprintf(upper, "Buch_Seite%i_oben_ns_nm", i + 1);
		sprintf(lower, "Buch_Seite%i_unten_ns_nm", i + 1);
		d2_CaptureFormPageTextures(((int*) (((char*) book) + 0x228))[i], upper, lower);
		d2_RenderFormToTextures(((int*) (((char*) book) + 0x228))[i]);
		if (i > 2) {
			d2_SetGroupVisibility(((int*) (((char*) book) + 0x228))[i], 0);
		}
	}
	va_end(ap);
	{
		char flag;

		flag = d3_WBufferEnabled;
		if (flag != 0) {
			book->f_272 = flag;
			d3_SetZEnable(0);
		}
	}
	sb_PlayVoice((char*) d3snd_BookSampleBank, "Aufklappen_s", 1, 0x3f, 0x7f, 0, 0);
	return (char*) book;
}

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
