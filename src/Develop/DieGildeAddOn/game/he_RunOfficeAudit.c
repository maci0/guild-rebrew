typedef struct EvRec EvRec;
struct EvRec {
	unsigned char f00;
	char pad0[3];
	int id;
	unsigned char kind;
	char pad1[15];
};
#include "Develop/DieGildeAddOn/game/client_actions.h"
int __cdecl amt_GetRoleTemplate(int, int*);
int __cdecl amt_FindOfficeSlotsByKind(int, int, EvRec*);
unsigned char* __cdecl gm_LookupEntityRecordById(int);
unsigned short __cdecl gm_RandomMod(unsigned short);
int __cdecl amt_SendOfficeCommand(unsigned char, unsigned char*, unsigned char*, int, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);
void __cdecl io_FormatTextBuffer(void*, int, ...);
void __cdecl gm_AddTime(void*, int, int, int);
void __cdecl he_FreeAction(void*);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5403f0: addresses read from its body (D18) */
#define ADDR_868080 0x810120
#define ADDR_7F4CA2 0x79cd42
#define ADDR_6B5C60 0x65ef80
#define ADDR_85A0A2 0x802142
#define ADDR_7F4CA4 0x79cd44
#define ADDR_85A0A4 0x802144
#else
#define ADDR_868080 0x868080
#define ADDR_7F4CA2 0x7f4ca2
#define ADDR_6B5C60 0x6b5c60
#define ADDR_85A0A2 0x85a0a2
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_85A0A4 0x85a0a4
#endif
/* ADDRESS: GOLDTL 0x0055a0b0 */
/* ADDRESS: GOLDDE 0x005403f0 */
void __cdecl he_RunOfficeAudit(char* action)
{
	int cnt;
	int i;
	unsigned short b;
	int idx;
	int n;
	int tmp[6];
	EvRec arr[6];
	char buf[0x800];
	unsigned char* p;
	unsigned char* r;
	unsigned char* v3;

	idx = *(int*) (action + 0x70);
	if (idx == 0xc) {
		if (*(int*) (action + 0xac) == 0) {
			io_FormatTextBuffer(buf, 0x10bc, (unsigned char*) ADDR_868080 + gm_ActiveTownIndex * 0x2f4);
		} else {
			io_FormatTextBuffer(buf, 0x10be, (unsigned char*) ADDR_868080 + gm_ActiveTownIndex * 0x2f4);
		}
		p = (unsigned char*) ADDR_7F4CA2;
		do {
			if (*p == 6 || *p == 7) {
				he_PostEntityMessage(*(unsigned int*) (p + 2), -1, buf, 0x20, 0x600, (void*) ADDR_6B5C60);
			}
			p += 0x21c;
		} while ((int) p < ADDR_85A0A2);
		*(int*) (action + 0x70) = 0;
		gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
		return;
	} else {
		if (idx >= 0 && idx < 6) {
			cnt = amt_FindOfficeSlotsByKind(*(int*) (action + 0xb0 + idx * 4), 6, arr);
			for (i = 0, r = (unsigned char*) arr; i < cnt; i++) {
					v3 = gm_LookupEntityRecordById(*(int*) (r + 4));
					if (v3 != 0 && amt_GetRoleTemplate(*(unsigned char*) (r + 8), tmp)) {
						if (*(int*) (action + 0xac) == 1
						    && ((unsigned char) *(tmp + 2) == 9 || ((*(2 + tmp)) & 0xFF) == 6)) {
							if ((short) gm_RandomMod(3) != 0) {
								amt_SendOfficeCommand(*(unsigned char*) r, 0, 0, 4, 0xff);
							}
						}
						if (*(unsigned char*) (v3 + 2) != 3) {
							n = 0;
							p = (unsigned char*) ADDR_7F4CA4;
							do {
								if (*(unsigned int*) (p + 0x168) != 0
								    && *(unsigned int*) p != *(unsigned int*) (v3 + 4)
								    && *(unsigned short*) (*(unsigned int*) (p + 0x168) + 0x27) == *(unsigned short*) v3) {
									++n;
									b = (unsigned char) tmp[2] * 3;
									cm_RequestCopyEntityData(*(int*) (v3 + 4), *(int*) p,
									             -((unsigned short) gm_RandomMod(b) + (tmp[2] & 0xff) * 3), 1);
								}
								p += 0x21c;
							} while ((int) p < ADDR_85A0A4);
							if (n != 0) {
								if ((*(unsigned char*) (v3 + 2) == 6 || *(unsigned char*) (v3 + 2) == 7)) {
									if (!(*(int*) (action + 0xac) != 0)) {
										io_FormatTextBuffer(buf, 0x10bd, *(unsigned short*) v3);
										he_PostEntityMessage(*(int*) (v3 + 4), -1, buf, 1, 0x5fd, (void*) ADDR_6B5C60);
									} else {
										io_FormatTextBuffer(buf, 0x10bf, *(unsigned short*) v3);
										he_PostEntityMessage(*(int*) (v3 + 4), -1, (buf), 1, 0x5fd, (void*) ADDR_6B5C60);
									}
								}
							}
						}
					}
					r = r + 0x18;
			}
			(*(int*) (action + 0x70))++;
			gm_AddTime((unsigned char*) action + 0x52, 1, 0, 0);
			return;
		}
		he_FreeAction((unsigned char*) action);
	}
}
