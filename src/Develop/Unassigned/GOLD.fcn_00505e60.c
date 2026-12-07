typedef struct {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
} OFFICE_ROLE_TEMPLATE;

extern char gm_EntityIdField[];
extern unsigned char g_770b88[];
extern unsigned char g_770ce6[];
extern int g_770be0[];
extern int __cdecl amt_GetRoleTemplate(int role, OFFICE_ROLE_TEMPLATE *out);
extern unsigned short *__cdecl gm_LookupEntityRecordById(int id);

/* ADDRESS: GOLD 0x00505e60 */
int __cdecl amt_GetOfficeScore(unsigned short entity, int local_only)
{
    int offset;
    int score;
    unsigned short *other;
    OFFICE_ROLE_TEMPLATE role;

    offset = (unsigned int)entity * 0x21c;
    if (*(int *)(gm_EntityIdField + offset) == -1 ||
        g_770b88[offset] <= 0)
        return 0;

    if (!amt_GetRoleTemplate(g_770ce6[offset], &role))
        return 1;

    score = (unsigned char)role.f8 + 1;
    if ((unsigned char)role.f8 == 10)
        return score;
    if (local_only)
        return score;

    other = gm_LookupEntityRecordById(*(int *)((char *)g_770be0 + offset));
    if (other)
        return score > amt_GetOfficeScore(*other, 1) ? score : amt_GetOfficeScore(*other, 1);
    return score;
}
