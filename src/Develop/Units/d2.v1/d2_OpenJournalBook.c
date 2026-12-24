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
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
extern D2_FORM_RECORD d2_Forms[];
extern void d3_SetObjectVisible(int object, int on);
extern int d3_CreateSceneModelObject(int parent, int position, int rotation, int id);
extern int d2_CreateRenderableForm(int x, int y, int formName);
extern void d3_SetFogEnabled(int on);
extern void sb_PlayVoice(int bank, char* name, int loop, int pan, int vol, int fade_in, int repeat_interval);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x51d530: addresses read from its body (D18) */
#define D2_BOOK_FORM_TABLE_BASE ((int) d2_Forms + 0x1a4)
#else
#define D2_BOOK_FORM_TABLE_BASE ((int) &d2_Forms + 0x1a4)
#endif
/* ADDRESS: GOLDTL 0x00534c40 */
/* ADDRESS: GOLDDETL 0x0051d530 */
int* d2_OpenJournalBook(unsigned int sceneObjectName, int createModelInstance, char pageCount, ...)
{
	int v4;
	int* journalBook;
	int pageLimit;
	int renderedPageIndex;
	char* pageArguments;
	char topPageTextureName[96];
	char bottomPageTextureName[96];
	unsigned int* formHandleSlot;

	journalBook = m_alloc(0x274, "f3_sv:OpenBook:b");
	if (journalBook == 0) {
		return 0;
	}
	v4 = d3_FindSceneObjectByName(sceneObjectName, 1);
	*journalBook = v4;
	if (v4 == 0) {
		m_FreeTracked(journalBook);
		return 0;
	}
	if (createModelInstance != 0) {
		d3_SetObjectVisible(v4, 0);
		v4 = *journalBook;
		journalBook[1] = v4;
		*journalBook = d3_CreateSceneModelObject(*(int*) (v4 + 0x1fc), v4 + 0x4c, v4 + 0x84, createModelInstance);
	}
	else {
		journalBook[1] = 0;
	}
	v4 = 0;
	renderedPageIndex = 0;
	*(unsigned char*) (*journalBook + 0x215) &= 0xf7;
	*((char*) journalBook + 0x271) = pageCount;
	*((char*) journalBook + 0x270) = 0;
	journalBook[0x9a] = -1;
	journalBook[0x9b] = -1;
	pageLimit = pageCount;
	if (v4 < pageLimit) {
		pageArguments = &pageCount;
		formHandleSlot = (unsigned int*) &journalBook[0x8a];
		while (v4 < pageLimit) {
			pageArguments = pageArguments + 4;
			*formHandleSlot = d2_CreateRenderableForm(0, 0, *(unsigned int*) pageArguments);
			if (*formHandleSlot == 0) {
				m_FreeTracked(journalBook);
				return 0;
			}
			v4 = renderedPageIndex + 1;
			sprintf(topPageTextureName, "Buch_Seite%i_oben_ns_nm", v4);
			sprintf(bottomPageTextureName, "Buch_Seite%i_unten_ns_nm", v4);
			d2_CaptureFormPageTextures(*formHandleSlot, topPageTextureName, bottomPageTextureName);
			{
				int i;
				for (i = 0; i < *(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x318) + 0x1e4); i++) {
					if (strcmpi(
							*(char**) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4),
							topPageTextureName
						) == 0) {
						*(unsigned int*) (*formHandleSlot * 700 + (D2_BOOK_FORM_TABLE_BASE + 0x110)) =
							*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) +
											  0x50);
						*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) + 0x50) =
							*(unsigned int*) (*(int*) (*formHandleSlot * 700 + D2_BOOK_FORM_TABLE_BASE) + 0x20);
					}
					else if (
						strcmpi(
							*(char**) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4),
							bottomPageTextureName
						) == 0
					) {
						*(unsigned int*) (*formHandleSlot * 700 + (D2_BOOK_FORM_TABLE_BASE + 0x114)) =
							*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) +
											  0x50);
						*(unsigned int*) (*(int*) (*(int*) (*(int*) (*journalBook + 0x1cc) + 0x31c) + i * 4) + 0x50) =
							*(unsigned int*) (*(int*) (*formHandleSlot * 700 + (D2_BOOK_FORM_TABLE_BASE + 4)) + 0x20);
					}
				}
			}
			d2_RenderFormToTextures(*formHandleSlot);
			if (renderedPageIndex > 2) {
				d2_SetGroupVisibility(*formHandleSlot, 0);
			}
			renderedPageIndex = v4;
			formHandleSlot = formHandleSlot + 1;
		}
	}
finish:
	if ((unsigned char) (*(int*) &d3_WBufferEnabled) != 0) {
		*((char*) journalBook + 0x272) = (*(int*) &d3_WBufferEnabled);
		d3_SetFogEnabled(0);
	}
	sb_PlayVoice(d3snd_BookSampleBank, "Aufklappen_s", 1, 0x3f, 0x7f, 0, 0);
	return journalBook;
}
#endif
