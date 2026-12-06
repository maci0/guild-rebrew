extern float g_6628a0;
extern float g_6628cc;

double __cdecl fcn_0064fbd8(double);
int __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_HasActiveSpecialObject(int, int);

typedef struct Action {
    int field_00;
    float amount;
    int fields_08[4];
    int entity_id;
} Action;

/* ADDRESS: GOLDDE 0x00482a30 */
/* ADDRESS: GOLDTL 0x00493be0 */
int __cdecl gm_CalcProzessBasePenalty(Action *action)
{
    float f;
    float frac;
    int n;
    int mask;
    int v;
    int k;

    n = (int)(action->amount - g_6628a0);
    f = action->amount;
    frac = f - fcn_0064fbd8(f);
    v = gm_LookupEntityRecordById(action->entity_id);
    if (frac >= g_6628cc) {
        n++;
    }
    if (n < 0) {
        mask = 1;
    } else {
        mask = 0;
    }
    switch ((mask - 1) & n) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 0;
    case 4:
    case 5:
        k = 1;
        break;
    case 6:
    case 7:
        k = 2;
        break;
    case 8:
    case 9:
        k = 3;
        break;
    case 10:
    case 11:
        k = 4;
        break;
    case 12:
    case 13:
        k = 5;
        break;
    case 14:
    case 15:
    case 16:
        k = 6;
        break;
    default:
        k = 7;
        break;
    }
    if (gm_HasActiveSpecialObject(v, 0x22e) != 0) {
        k--;
    }
    return k;
}
