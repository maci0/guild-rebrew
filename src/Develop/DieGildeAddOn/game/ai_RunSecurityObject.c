typedef struct Req {
	unsigned short* s;
	int id;
	int arg;
	int dir;
	int pad;
} Req;
// SIZE 0x14

extern float g_100991c;
extern float g_100993c;

unsigned short* __cdecl gm_QueryEntities(int a, int b, int c, int d);
float* __cdecl gm_LookupSpecialObject(int id);
int __cdecl gm_UseSpecialObject(char* e, Req* r);

/* ADDRESS: GOLD 0x0049bff0 */
/* ADDRESS: GOLDTL 0x0049ba30 */
/* ADDRESS: GOLDDE 0x0048a470 */
int __cdecl ai_RunSecurityObject(char* e, int* p)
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
		r.id = -1;
		r.arg = -1;
		r.dir = 0;
		r.pad = 0;
		if (gm_UseSpecialObject(e, &r) == 1) {
			if (r.dir == 1) {
				g_100993c = g_100991c * d[3];
				return 0x22;
			}
			if (r.dir == -1) {
				g_100993c = g_100991c * d[3] * -0.5f;
			}
			return 0x22;
		}
	}
	return 0;
}
