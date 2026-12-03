#include <stdio.h>
#include <string.h>

extern unsigned char g_6b7ff9;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern void *__cdecl m_alloc(unsigned int size, const char *tag);
extern void __cdecl m_FreeTracked(void *p);
extern int __cdecl d3_FindSceneObjectByName(int a0, int a1);
extern void __cdecl d3_SetObjectVisible(int a0, int a1);
extern int __cdecl d3_CreateSceneModelObject(int a0, int a1, int a2, int a3);
extern int __cdecl d2_CreateRenderableForm(int a0, int a1, int a2);
extern void __cdecl d2_CaptureFormPageTextures(int a0, char *a1, char *a2);
extern void __cdecl d2_RenderFormToTextures(int a0);
extern void __cdecl d2_SetGroupVisibility(int a0, int a1);
extern void __cdecl d3_SetFogEnabled(int a0);
extern void __cdecl sb_PlayVoice(int a0, char *a1, int a2, int a3, int a4, int a5, int a6);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x51d530: addresses read from its body (D18) */
#define ADDR_6A3180 0x64d6b8
#define ADDR_6A3168 0x64d6a0
#define ADDR_6A314C 0x64d684
#define ADDR_6A313C 0x64d674
#define D2_BOOK_FORM_TABLE_BASE 0xfdd744
#else
#define ADDR_6A3180 0x6a3180
#define ADDR_6A3168 0x6a3168
#define ADDR_6A314C 0x6a314c
#define ADDR_6A313C 0x6a313c
#define D2_BOOK_FORM_TABLE_BASE 0x10382e4
#endif
/* ADDRESS: GOLDTL 0x00534c40 */
/* ADDRESS: GOLDDE 0x0051d530 */
int *__cdecl d2_OpenJournalBook(unsigned int a0, int a1, char a2, ...)
{
    int *blk;
    int *v3;
    int v4;
    int v5;
    int v7;
    int i;
    int index;
    char v8[96];
    char v9[96];
    char *v6;
    unsigned int *v10;
    unsigned int *v1;

    v3 = (int *)m_alloc(0x274, (char *)ADDR_6A3180);
    if (v3 == 0)
        return 0;
    v4 = d3_FindSceneObjectByName(a0, 1);
    *v3 = v4;
    if (v4 == 0)
    {
        m_FreeTracked(v3);
        return 0;
    }
    if (a1 != 0)
    {
        d3_SetObjectVisible(v4, 0);
        v4 = *v3;
        v3[1] = v4;
        *v3 = d3_CreateSceneModelObject(*(int *)(v4 + 0x1fc), v4 + 0x4c, v4 + 0x84, a1);
    }
    else
        v3[1] = 0;
    index = 0;
    *(unsigned char *)(*v3 + 0x215) = *(unsigned char *)(*v3 + 0x215) & 0xf7;
    *(char *)((char *)v3 + 0x271) = a2;
    *(char *)((char *)v3 + 0x270) = 0;
    v3[0x9a] = -1;
    v3[0x9b] = -1;
    v5 = a2;
    if (v5 <= 0)
        goto finish;
    v6 = &a2;
    v10 = (unsigned int *)&v3[0x8a];
    for (;;)
    {
        v1 = (unsigned int *)(v6 + 4);
        v6 = v6 + 4;
        *v10 = d2_CreateRenderableForm(0, 0, *v1);
        if (*v10 == 0)
            break;
        v4 = index + 1;
        sprintf(v8, (char *)ADDR_6A3168, v4);
        sprintf(v9, (char *)ADDR_6A314C, v4);
        d2_CaptureFormPageTextures(*v10, v8, v9);
        for (i = 0; i < *(int *)(*(int *)(*(int *)(*v3 + 0x1cc) + 0x318) + 0x1e4); i++)
        {
            if (strcmpi(*(char **)(*(int *)(*(int *)(*v3 + 0x1cc) + 0x31c) + i * 4), v8) == 0)
            {
                *(unsigned int *)(*v10 * 700 + (D2_BOOK_FORM_TABLE_BASE + 0x110)) =
                    *(unsigned int *)(*(int *)(*(int *)(*(int *)(*v3 + 0x1cc) + 0x31c) + i * 4) + 0x50);
                v7 = *(int *)(*v10 * 700 + D2_BOOK_FORM_TABLE_BASE);
            }
            else
            {
                if (strcmpi(*(char **)(*(int *)(*(int *)(*v3 + 0x1cc) + 0x31c) + i * 4), v9) != 0)
                    continue;
                *(unsigned int *)(*v10 * 700 + (D2_BOOK_FORM_TABLE_BASE + 0x114)) =
                    *(unsigned int *)(*(int *)(*(int *)(*(int *)(*v3 + 0x1cc) + 0x31c) + i * 4) + 0x50);
                v7 = *(int *)(*v10 * 700 + (D2_BOOK_FORM_TABLE_BASE + 4));
            }
            *(unsigned int *)(*(int *)(*(int *)(*(int *)(*v3 + 0x1cc) + 0x31c) + i * 4) + 0x50) =
                *(unsigned int *)(v7 + 0x20);
        }
        d2_RenderFormToTextures(*v10);
        if (v5 > 2)
            d2_SetGroupVisibility(*v10, 0);
        v10 = v10 + 1;
        if (v5 <= v4)
            goto finish;
        index = v4;
    }
    m_FreeTracked(v3);
    return 0;
finish:
    if ((unsigned char)(*(int *)&g_6b7ff9) != 0)
    {
        *(char *)((char *)v3 + 0x272) = (*(int *)&g_6b7ff9);
        d3_SetFogEnabled(0);
    }
    sb_PlayVoice(g_7747c4, (char *)ADDR_6A313C, 1, 0x3f, 0x7f, 0, 0);
    return v3;
}
