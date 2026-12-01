typedef struct Req {
	unsigned short* s;
	int id;
	int arg;
	int dir;
	int pad;
} Req;
// SIZE 0x14

extern float g_1009510;
extern float g_1009530;

unsigned short* __cdecl gm_QueryEntities(int a, int b, int c, int d);
float* __cdecl gm_LookupSpecialObject(int id);
int __cdecl gm_UseSpecialObject(char* e, Req* r);

/* ADDRESS: GOLD 0x0049a5a0 */
/* ADDRESS: GOLDTL 0x00499fe0 */
/* ADDRESS: GOLDDE 0x00488a20 */
int __cdecl ai_RunUseObjectMilitary(char* e, int* p, int* q)
{
	float* d;
	unsigned short* s;
	Req r;

	s = gm_QueryEntities(*(int*) (e + 0x178), 1, 1, p[1]);
	if (!s) {
		return 0;
	}
	d = gm_LookupSpecialObject(*s);
	if (d) {
		r.s = s;
		r.id = q[1];
		r.arg = -1;
		r.dir = 0;
		r.pad = 0;
		if (gm_UseSpecialObject(e, &r) == 1) {
			if (r.dir == 1) {
				g_1009530 = g_1009510 * d[3];
				return 0x1b;
			}
			if (r.dir == -1) {
				g_1009530 = g_1009510 * d[3] * -0.5f;
			}
			return 0x1b;
		}
	}
	return 0;
}
