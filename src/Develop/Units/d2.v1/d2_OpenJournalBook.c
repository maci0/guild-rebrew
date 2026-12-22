#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>
extern D2_FORM_RECORD d2_Forms[];
extern char str_Aufklappen_s[13];
extern char str_Buch_Seite_i_oben_ns_nm[24];
extern char str_Buch_Seite_i_unten_ns_nm[25];
extern char str_f3_sv_OpenBook_b[17];
extern void d3_SetObjectVisible(int object, int on);
extern int d3_CreateSceneModelObject(int parent, int position, int rotation, int id);
extern int d2_CreateRenderableForm(int x, int y, int formName);
extern void d3_SetFogEnabled(int on);
extern void sb_PlayVoice(int bank, char* name, int loop, int pan, int vol, int fade_in, int repeat_interval);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x51d530: addresses read from its body (D18) */
#define D2_BOOK_FORM_TABLE_BASE ((int) d2_Forms + 0x1a4)
#else
#define D2_BOOK_FORM_TABLE_BASE 0x10382e4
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

	journalBook = m_alloc(0x274, str_f3_sv_OpenBook_b);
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
			sprintf(topPageTextureName, str_Buch_Seite_i_oben_ns_nm, v4);
			sprintf(bottomPageTextureName, str_Buch_Seite_i_unten_ns_nm, v4);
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
	sb_PlayVoice(d3snd_BookSampleBank, str_Aufklappen_s, 1, 0x3f, 0x7f, 0, 0);
	return journalBook;
}
