/*
 * Native operand map (0x005ce800):
 *   arg1 int id; arg2 int* out; arg3 int* value; arg4 int* slots;
 *   arg5 unsigned char* type; arg6 int text; arg7..arg10 16-byte config
 *   passed by value; arg11 int* handle; arg12 object pointer.
 *   Callers 0x5cefa0, 0x5cf000, 0x5cf320 push twelve dwords.
 */

typedef struct Ce800Config {
    unsigned int flags;
    int pad4;
    int pad8;
    int padc;
} Ce800Config;

typedef struct D2_PROD_OPTION_SOURCE {
    char pad00[0x38];
    float value38;
} D2_PROD_OPTION_SOURCE;

extern char* g_entity_type_table; /* 0x868050, BSS pointer */
extern unsigned char gm_ActiveTownIndex;    /* 0x773d75, BSS */
extern int d2_CurrentWindowId;              /* 0x772514, BSS */
extern float flt_100_0;            /* 0x662cf8, .rdata, 100.0f */

#if defined(REBREW_GOLD)
#define PROD_TEXT_OPTION 0
#else
#define PROD_TEXT_OPTION 2
#endif

int __cdecl d2_SetForm(int k, int i);
int __cdecl d2_GetWindowListItem(int k, int i, int j);
void __cdecl d2_SetElementValue(int element, ...);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddWindowValueGauge(int x, int y, int a3, int a4, int a5, int a6,
                         int a7, int win);

/* ADDRESS: GOLDTL 0x005ce800 */
/* ADDRESS: GOLDDE 0x005b0220 */
void __cdecl d2_InitProdSettingControls(int id, int* out, int* value, int* slots,
                          unsigned char* type, int text,
                          Ce800Config cfg, int* handle, int source)
{
    unsigned char* entry;
    int bit;
    int element;
    float f;

    d2_SetForm(id, 1);
    io_AppendText("$C");
    io_AppendText((char*) (0x1949));
    d2_SetForm(id, 2);
    io_AppendText("$C$A");

    bit = cfg.flags & 1;
    element = d2_GetWindowListItem(id, 2,
                           io_AppendText((char*) (0x194f), PROD_TEXT_OPTION, text, bit + 0x1951));
    slots[0] = element;
    d2_SetElementValue(element, bit);
    slots[1] = -1;
    slots[2] = -1;
    slots[3] = -1;

    entry = (unsigned char*) (g_entity_type_table + *type + *type * 0x24c);
    if (*entry != 5) {
        bit = (cfg.flags >> 1) & 1;
        element = d2_GetWindowListItem(id, 2,
                               io_AppendText((char*) (0x1954), PROD_TEXT_OPTION, text,
                                            bit + 0x1955));
        slots[1] = element;
        d2_SetElementValue(element, bit);

        bit = (cfg.flags >> 2) & 1;
        element = d2_GetWindowListItem(id, 2,
                               io_AppendText((char*) (0x1957), PROD_TEXT_OPTION, text,
                                            bit + 0x1958));
        slots[2] = element;
        d2_SetElementValue(element, bit);

        bit = (cfg.flags >> 3) & 1;
        element = d2_GetWindowListItem(id, 2,
                               io_AppendText((char*) (0x195a), PROD_TEXT_OPTION, text,
                                            bit + 0x195b));
        slots[3] = element;
        d2_SetElementValue(element, bit);
    }

    element = d2_GetWindowListItem(id, 2,
                           io_AppendText((char*) (0x1953), text, gm_ActiveTownIndex));
    *out = element;
    d2_SetElementValue(element, 1000, 9000, *value);

    if (*entry != 5 && source != 0) {
        io_AppendText((char*) (0x42c2));
        element = d2_AddWindowValueGauge(100, 300, 200, 50, 150, 123, 0x1002,
                               d2_CurrentWindowId);
        *handle = element;
        f = ((D2_PROD_OPTION_SOURCE*)source)->value38;
        d2_SetElementValue(element, 50, 150, (int) (f * flt_100_0));
        return;
    }
    *handle = -1;
}
