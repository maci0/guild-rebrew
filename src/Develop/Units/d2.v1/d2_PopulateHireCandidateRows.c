#include "Develop/DieGildeAddOn/game/entity_slot.h"
void __cdecl d2_FormatWorkerFullName(void*, void*);
void __cdecl d2_FormatCandidateRolePair(char*, char*);
int __cdecl d2_EqualizeWindowButtonWidths(void*, int, void*, int);
void __cdecl d2_DrawSegmentedBar(int, int, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl d2_AddWindowTextButton(int, int, int, int, int);
void __cdecl d2_SetElementWidth(int, int);
void __cdecl d2_UpdateWindowScroll(int);
void __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void __cdecl d2_SetElementFont(int, int);
#ifdef REBREW_GOLD
int __cdecl d2_AddElementToWindow(short, short, int, int);
#else
int __cdecl d2_AddElementToWindow(int, int, int, int);
#endif
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl io_FormatTextBuffer(void*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_WindowMetricsView[1];
extern int he_GraveSlotTextIds[];
extern char str_dollar_C[];
extern int g_6652f8[];
#if defined(REBREW_GOLD)
#define HIRE_BTN_TEXT_ADDR 0x144ad84
#elif defined(REBREW_GOLDDE)
#define HIRE_BTN_TEXT_ADDR 0x145ae44
#else
#define HIRE_BTN_TEXT_ADDR 0x14b5ee4
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_window.h"
int __cdecl d2_ShowTxt(short, short, char*, int);
int __cdecl d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
int __cdecl fcn_0046bf00(int, int, int, int, int);
void __cdecl fcn_0046c250(int, int);
#define d2_EqualizeWindowButtonWidths d2_ShowTxt
#define d2_CreateWindowScrollbar d2_AddSpinControl
#define d2_AddWindowTextButton fcn_0046bf00
#define d2_SetElementWidth fcn_0046c250
#define HIRE_WIDTH(n) (g_f8f120[(n)].width)
#define HIRE_HEIGHT(n) (g_f8f120[(n)].height)
#define HIRE_SCROLL(n) (g_f8f120[(n)].scroll)
#define g_6652f8 ((int*)0x5ee054)
#define he_GraveSlotTextIds ((int*)0x5eecd0)
#define str_dollar_C ((char*)0x602548)
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x4c - 0x16];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x1c0 - 0x60];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL;
#define HIRE_CONTROL_WIDTH(n) (((D2_CONTROL_TL*)d2_Controls)[(n)].width)
#define d2_Controls g_00f8f080
#endif
extern int d2_CurrentWindowId;
/* Fill and draw the eight trade-goods rows of the market window: compact the
   non-empty entries from the supplier record, build one icon plus five price
   gauges per row, then draw the detail text for the selected entry. */
#ifndef REBREW_GOLD
#define HIRE_CONTROL_WIDTH(n) (((D2_CONTROL_TL*)d2_Controls)[(n)].width)
#define HIRE_WIDTH(n) (*(int*)((n)*0x3cc+(char*)d2_WindowMetricsView))
#define HIRE_HEIGHT(n) (*(int*)((n)*0x3cc+(char*)d2_WindowMetricsView+4))
#define HIRE_SCROLL(n) (*(unsigned int*)((n)*0x3cc+(char*)d2_WindowMetricsView+0x24c))
#endif
/* ADDRESS: GOLDTL 0x0058b440 */
/* ADDRESS: GOLDDE 0x00571100 */
void __cdecl d2_PopulateHireCandidateRows(unsigned int a0, unsigned int* a1, int a2, int a3)
{
    int* v1;
    char v11[4];
    char v10[4];
    char v12[256];
    char v13[256];
    int v14;
    int* v15;
    int rowCount;
    int v17;
    unsigned int v19;
    int rowIndex;
    unsigned int* v2;
    unsigned int* v3;
    unsigned int* v4;
    ENTITY_SLOT* v5;
    unsigned int v6;
    int v7;
    int v8;
    char v9[4];
    v2 = a1;
    v19 = 0;
    rowCount = 0;
    v1 = (int*) a1[a1[0x4d] * 4 + 0xe];
    {
        int count;
        int i;
        count = g_6652f8[*v1];
        v4 = &a1[0x51];
        for (i = 0; i < count; i++) {
            if (*(int*) (v1[4] + i * 0x44) != -1) {
                v4[-1] = v1[4] + i * 0x44;
                rowCount++;
                v4[-2] = 0xffffffff;
                *v4 = *(unsigned int*) (v1[4] + i * 0x44);
                v4 += 3;
            }
        }
        for (i = rowCount; i < 8; i++) {
            a1[i * 3 + 0x50] = 0;
            a1[i * 3 + 0x51] = 0xffffffff;
            a1[i * 3 + 0x4f] = 0xffffffff;
        }
    }
    a1[0x4e] = 0xffffffff;
    if (a2 == (int) a1[0x4d]) {
        v19 = HIRE_SCROLL(a1[3]);
    }
    d2_SetForm(*a1, 3);
    io_AppendText(str_dollar_C);
    d2_SetForm(*v2, 5);
    io_AppendText(str_dollar_C);
    d2_SetForm(*v2, 7);
    io_AppendText(str_dollar_C);
    d2_CreateWindowScrollbar(0, 0, v2[6], v2[3],
                 HIRE_HEIGHT(v2[3]), (int*) v11,
                 (int*) v10, (int*) v9);
    d2_SetForm(*v2, 3);
    rowIndex = 0;
    if (rowCount > 0) {
        v17 = a3 == 0;
        v15 = (int*) &v2[0x50];
        do {
            v14 = v2[3];
            v8 = (HIRE_WIDTH(v14) -
                  (int) *(short*) ((int) d2_FileObjTable + 0x2399c)) / 2;
            v15[-1] = d2_AddElementToWindow(v8, HIRE_HEIGHT(v14) * rowIndex + 2, 0x6c7, v14);
            v14 = d2_AddElementToWindow(v8 + 2,
                               HIRE_HEIGHT(v2[3]) * rowIndex + 4,
                               *(unsigned int*) (*v15 + 0x3c), v2[3]);
            v15[-1] = v14;
            *(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[v14].value_05c) = v17;
            *(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[v15[-1]].flags_1d0) = 3;
            d2_FormatWorkerFullName((void*) *v15, v12);
            d2_FormatCandidateRolePair((char*) *v15, v13);
            v7 = HIRE_HEIGHT(v2[3]) * rowIndex + 0x38;
            v14 = d2_EqualizeWindowButtonWidths(0, v7, v12, v2[3]);
            *(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[v14].value_06c) = 1;
            HIRE_CONTROL_WIDTH(v14) =
                HIRE_WIDTH(v2[3]);
            d2_SetElementFont(v14, 0x54);
            v7 += 0xd;
            v14 = d2_EqualizeWindowButtonWidths(0, v7, v13, v2[3]);
            *(unsigned int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[v14].value_06c) = 1;
            HIRE_CONTROL_WIDTH(v14) =
                HIRE_WIDTH(v2[3]);
            d2_SetElementFont(v14, 0x54);
            v7 += 0x12;
            v14 = 0;
            do {
                io_FormatTextBuffer(v12, "%s:", v14 + 0x16b7);
                v8 = d2_EqualizeWindowButtonWidths(0x28, v7, v12, v2[3]);
                HIRE_CONTROL_WIDTH(v8) = 300;
                d2_SetElementFont(v8, 0x54);
                d2_DrawSegmentedBar(0xa0, v7, *(unsigned char*) (*v15 + 0x24 + v14), 0x4df);
                v14 += 1;
                v7 += 0xd;
            } while (v14 < 5);
            rowIndex += 1;
            v15 = &v15[3];
        } while (rowIndex < rowCount);
    }
    HIRE_SCROLL(v2[3]) = v19;
    d2_SetForm(*v2, 7);
    io_AppendText(str_dollar_C);
    if (v1[1] == -1) {
        v12[0] = 0;
        io_FormatTextBuffer(v12, 0x4100, *(unsigned int*) (*v1 * 4 + (char*) he_GraveSlotTextIds));
        io_AppendText("$Z%s", (int) v12);
    } else {
        v5 = gm_LookupEntityRecordById(v1[1]);
        v12[0] = 0;
        if (v5) {
            io_FormatTextBuffer(v12, "%1N3", v5->entity_index.u16);
        } else {
            v14 = 0;
            if (rowCount > 0) {
                v4 = &v2[0x50];
                do {
                    if (*(int*) *v4 == v1[1]) {
                        d2_FormatWorkerFullName((void*) v2[v14 * 3 + 0x50], v12);
                        break;
                    }
                    v14 += 1;
                    v4 = &v4[3];
                } while (v14 < rowCount);
            }
        }
        io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4101, (int) v12);
        io_FormatTextBuffer(v12, "AD %i",
                     *(unsigned short*) ((char*) v1 + 10) + 0x578);
        io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4102, (int) v12);
        io_FormatTextBuffer(v12, "%i %%",
                     (int) (((float) *(unsigned char*) ((char*) v1 + 0xc) /
                            255.0f) * 100.0f));
        io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4103, (int) v12);
        if (a3 == 1) {
            v14 = d2_CurrentWindowId;
            v6 = d2_AddWindowTextButton(
                (HIRE_WIDTH(v14) - 0xb4) / 2,
                HIRE_HEIGHT(v14) - 0x21, 0xbf,
                *(int*) HIRE_BTN_TEXT_ADDR, v14);
            v2[0x4e] = v6;
            d2_SetElementWidth(v6, 0xb4);
        }
    }
    HIRE_SCROLL(v2[3]) = v19;
    d2_UpdateWindowScroll(v2[3]);
    return;
}
