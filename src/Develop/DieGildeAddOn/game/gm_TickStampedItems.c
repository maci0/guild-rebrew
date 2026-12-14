extern unsigned short g_6f25b8;
extern int g_6f2f68;
extern int g_6f2f6c;
extern int g_6f2f70;
extern unsigned short g_6f2f74;
extern int g_6f2f78;
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern unsigned short g_770aec;
extern unsigned short g_770b80;
extern unsigned char g_770b82;
extern int g_770b84;
extern int g_770cf8;
extern char g_6f1bc5;

int gm_GetElapsedMinutes(void*, void*);
void* gm_QueryEntities(int, int, int);
void* gm_LookupSpecialObject(int);
void* gm_NextEntityQueryMatch(void);
int gm_IsLocalSimEntity(void*);
void* gm_StartFilteredEntitySearch(int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_SendSellObjekt(int, int, int, int, char, int);
void io_FormatTextBuffer(char*, int, int);
void he_PostEntityMessage(int, int, char*, int, int, char*);
/* ADDRESS: GOLDTL 0x005c6310 */
/* ADDRESS: GOLDDE 0x005a8590 */
/* ADDRESS: GOLD 0x005ba8a0 */
void gm_TickStampedItems(void)
{
    char text[0x400];
    int n;
    int off;
    void* item;
    void* obj;
    int left;
    char* stamp;

    if (g_6f25b8 >= 0x300) {
        return;
    }
    gm_GetElapsedMinutes(&g_6f2f68, &g_770ae0);

    n = g_6f2f78;
    if (g_6f2f78 < g_6f2f78 + 0x20) {
        off = g_6f2f78 * 0x21c;
        do {
            if (off >= 0x65400) {
                break;
            }
            if (*(unsigned short*)((char*)&g_770b80 + off) != 0xffff) {
                item = gm_QueryEntities(*(int*)((char*)&g_770cf8 + off), 1, 5);
                while (item != 0) {
                    obj = gm_LookupSpecialObject(*(unsigned short*)item);
                    if (obj != 0) {
                        if (*(int*)((char*)obj + 4) > 0) {
                            if (*(int*)((char*)item + 0x21) != 0) {
                                stamp = (char*)item + 0x2d;
                                left = *(int*)((char*)item + 0x1c)
                                     - gm_GetElapsedMinutes(stamp, &g_770ae0);
                                *(int*)((char*)item + 0x1c) = left;
                                *(int*)stamp = g_770ae0;
                                *(int*)(stamp + 4) = g_770ae4;
                                *(int*)(stamp + 8) = g_770ae8;
                                *(unsigned short*)(stamp + 0xc) = g_770aec;
                                if (left < 0) {
                                    *(int*)((char*)item + 0x21) = 0;
                                    if (*(unsigned char*)((char*)&g_770b82 + off) == 6) {
                                        io_FormatTextBuffer(text, 0x1bc9,
                                            *(unsigned short*)item * 2 + 0x9a8);
                                        he_PostEntityMessage(
                                            *(int*)((char*)&g_770b84 + off),
                                            -1, text, 0, 0x5ec, "_NACHRICHTEN_HS_37");
                                    }
                                    if (*(unsigned short*)item == 0x178) {
                                        obj = gm_StartFilteredEntitySearch(1, 1,
                                            *(int*)((char*)item + 0x25));
                                        if (obj != 0) {
                                            cm_RequestChangeBits(*(int*)((char*)obj + 1),
                                                0x5a, 2, 0, 0x20);
                                        }
                                    }
                                    if (gm_IsLocalSimEntity((char*)&g_770b80 + off) != 0
                                        && *(unsigned char*)((char*)&g_770b82 + off) != 7) {
                                        cm_SendSellObjekt(-1,
                                            *(int*)((char*)item + 6),
                                            *(unsigned short*)item, 1, g_6f1bc5, 0);
                                    }
                                }
                            }
                        } else {
                            if (*(int*)((char*)item + 0x21) != 0) {
                                *(int*)((char*)item + 0x21) = 0;
                            }
                        }
                    }
                    item = gm_NextEntityQueryMatch();
                }
            }
            n++;
            off += 0x21c;
        } while (n < g_6f2f78 + 0x20);
    }

    g_6f2f68 = g_770ae0;
    g_6f2f6c = g_770ae4;
    g_6f2f70 = g_770ae8;
    g_6f2f74 = g_770aec;
    g_6f2f78 = (n + 1) % 0x300;
}
