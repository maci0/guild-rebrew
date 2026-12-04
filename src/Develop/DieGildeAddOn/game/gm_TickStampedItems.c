#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl gm_GetElapsedMinutes(void*, void*);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int);
int __cdecl gm_LookupSpecialObject(int);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl cm_SendSellObjekt(int, int, int, int, int, int);
void __cdecl io_FormatTextBuffer(char*, int, int);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);

extern int gm_LastStampedItemTime;
extern int g_775324;
extern int g_775328;
extern unsigned short g_77532c;
extern int gm_StampedItemScanCursor;
extern char str_NACHRICHTEN_HS_37[19];

/* Ages the transient scene objects of one 32-slot block of the object table:
 * each stamped object counts down, and expired ones are released with their
 * effect and sound. */

#if defined(REBREW_GOLD)
#define STAMPED_MESSAGE_TEXT ((char*)0x62cffc)
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5a8590: addresses read from its body (D18) */
#define STAMPED_MESSAGE_TEXT str_NACHRICHTEN_HS_37
#else
#define STAMPED_MESSAGE_TEXT ((char*)0x6ac758)
#endif
/* ADDRESS: GOLDTL 0x005c6310 */
/* ADDRESS: GOLDDE 0x005a8590 */
void __cdecl gm_TickStampedItems(void)
{
	char text[0x400];
	OBJECT_INSTANCE* item;
	OBJECT_INSTANCE* rec;
	int off;
	int n;
	int stamp;
	int left;
	int obj;

	if (gm_LocalPlayerSlot >= 0x300) {
		return;
	}
	gm_GetElapsedMinutes(gm_LastStampedItemTime, &gm_GameTime);
	n = gm_StampedItemScanCursor;
	off = n * 0x21c;
	for (; n < gm_StampedItemScanCursor + 0x20; n++) {
		if (off >= 0x65400) {
			break;
		}
		if (*(unsigned short*) (gm_EntitySlotTable + off) != 0xffff) {
			item = gm_QueryEntities(*(int*) (gm_EntitySlotTable + 376 + off), 1, 5);
			while (item != 0) {
				obj = gm_LookupSpecialObject(item->type.u16);
				if (obj != 0) {
					if (*(int*) (obj + 4) > 0) {
						rec = item;
						if (rec->f_21.s32 != 0) {
							stamp = gm_GetElapsedMinutes(((char *) rec) + 0x2d, &gm_GameTime);
							left = rec->f_1c.s32 - stamp;
							rec->f_1c.s32 = left;
							*(pos14_7f4c00*) (((char *) rec) + 0x2d) = gm_GameTime;
							if (left < 0) {
								rec->f_21.s32 = 0;
								if (*(gm_EntitySlotTable + 2 + off) == 6) {
									io_FormatTextBuffer(text, 0x1bc9, item->type.u16 * 2 + 0x9a8);
									he_PostEntityMessage(*(int*) (gm_EntitySlotTable + 4 + off),
										-1, text, 0, 0x5ec, STAMPED_MESSAGE_TEXT);
								}
								if (item->type.u16 == 0x178) {
									obj = gm_StartFilteredEntitySearch(1, 1, rec->f_25.s32);
									if (obj != 0) {
										cm_RequestChangeBits(*(int*) (obj + 1), 0x5a, 2, 0, 0x20);
									}
								}
								obj = gm_IsLocalSimEntity(gm_EntitySlotTable + off);
								if (obj != 0 && *(gm_EntitySlotTable + 2 + off) != 7) {
									cm_SendSellObjekt(-1, rec->f_6.s32, item->type.u16, 1,
										gm_ActiveTownIndex, 0);
								}
							}
						}
					} else if (item->f_21.s32 != 0) {
						item->f_21.s32 = 0;
					}
				}
				item = gm_NextEntityQueryMatch();
			}
		}
		off += 0x21c;
	}
	gm_LastStampedItemTime = gm_GameTime.a;
	g_775324 = gm_GameTime.b;
	g_775328 = gm_GameTime.c;
	g_77532c = gm_GameTime.d;
	gm_StampedItemScanCursor = (n + 1) % 0x300;
}
