#include <math.h>

extern char gm_EntitySlotTable[];

char* __cdecl gm_LookupEntityRecordById(int id);
void __cdecl cm_SendCancelCharacterActions(int a1);
int __cdecl ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
float __cdecl gm_GetEntitySkill(char* entity, int idx);
int __cdecl cm_SendSetHE(char a1, unsigned char* e);
void __cdecl io_FormatTextBuffer(char* buf, char* fmt, ...);
void __cdecl he_PostEntityMessage();

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x55dd40: addresses read from its body (D18) */
#define ADDR_7F4CA0 0x79cd40
#define ADDR_6A7EA8 0x652118
#define ADDR_6A7E3C 0x6520ac
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x56f9d0: lea at 0x56fabc, pushes at 0x56fb52/0x56fb83/0x56fbd7 */
#define ADDR_7F4CA0 0x770b80
#define ADDR_6A7EA8 0x628e58
#define ADDR_6A7E3C 0x628dec
#else
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_6A7EA8 0x6a7ea8
#define ADDR_6A7E3C 0x6a7e3c
#endif
/* ADDRESS: GOLDTL 0x00577e70 */
/* ADDRESS: GOLDDE 0x0055dd40 */
unsigned int __cdecl he_RunSpyKillerCheck(char* assassin, char* action, char* spyAction)
{
	char message[1024];
	char* v3;
	char* ent;
	unsigned char* v1;
	unsigned char* v8;
	unsigned short slot;
	float p1[3];
	float p2[3];
	float dx;
	float dy;
	float dz;
	float t0;
	float t1;
	float s0;
	float s1;

	if (spyAction != 0 && *spyAction == 0x18) {
		if (*(unsigned int*) (action + 0xc4) < 0x14) {
			*(unsigned int*) (action + 0xc4) = *(unsigned int*) (action + 0xc4) + 1;
			ent = gm_LookupEntityRecordById(*(unsigned int*) (spyAction + 0xd8));
			if (ent != 0 && *(int*) (ent + 0x184) != 0) {
				v3 = (char*) *(int*) (*(int*) (assassin + 0x184) + 0x34);
				p1[0] = *(float*) (v3 + 0x4c);
				p1[1] = *(float*) (v3 + 0x50);
				p1[2] = *(float*) (v3 + 0x54);
				ent = (char*) *(int*) (*(int*) (ent + 0x184) + 0x34);
				p2[0] = *(float*) (ent + 0x4c);
				p2[1] = *(float*) (ent + 0x50);
				p2[2] = *(float*) (ent + 0x54);
				dx = p1[0] - p2[0];
				dy = p1[1] - p2[1];
				dz = p1[2] - p2[2];
				if ((float) sqrt(dz * dz + dy * dy + dx * dx) < 1850.0f) {
				v1 = (unsigned char*) (ADDR_7F4CA0 + *(unsigned short*) (spyAction + 8) * 0x21c);
				v8 = (unsigned char*) gm_LookupEntityRecordById(*(unsigned int*) (spyAction + 0xc4));
				t0 = (float) (*(int*) (spyAction + 0xe8) + 1) * 0.5f;
				t1 = (float) (*(int*) (action + 0xc0) + 1) * 0.5f;
				s0 = gm_GetEntitySkill((char*) v1, 2);
				s1 = gm_GetEntitySkill((char*) v8, 2);
				if (s1 + t1 > s0 + t0) {
					*(unsigned int*) (spyAction + 0x84) = cm_SendSetHE(-1, (unsigned char*) spyAction);
					io_FormatTextBuffer(message, (char*) 0x4028, *(unsigned short*) v8);
					he_PostEntityMessage(*(unsigned int*) (v1 + 4), -1, message, 1, 0x5fb, (char*) ADDR_6A7EA8);
					io_FormatTextBuffer(message, (char*) 0x4029, *(unsigned short*) v1);
					he_PostEntityMessage(*(unsigned int*) (v8 + 4), -1, message, 1, 0x5fb, (char*) ADDR_6A7EA8);
					return 1;
				}
				} else {
					if (*(int*) (spyAction + 0xb4) != *(int*) (action + 0xac)) {
						*(int*) (action + 0xac) = *(int*) (spyAction + 0xb4);
						cm_SendCancelCharacterActions(*(unsigned int*) (assassin + 4));
						ch_StartMovement(*(unsigned int*) (assassin + 4), *(unsigned int*) (spyAction + 0xb4), -1, 0, 1, (char*) ADDR_6A7E3C);
					}
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}
