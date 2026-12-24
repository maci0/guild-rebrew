int gm_LookupEntityRecordById(int);
int gm_CalcPersonWealth(unsigned short);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
float gm_GetEntityAge(unsigned short);
int gm_CheckPrivilege(int, char*, int);
/* ADDRESS: GOLDTL 0x005d2a40 */
/* ADDRESS: GOLDDETL 0x005b42a0 */
/* ADDRESS: GOLD 0x005c6770 */
/* ADDRESS: GOLDDE 0x005c6620 */
int gm_CalcWerbungSteps(int actorId, int targetId)
{
	float f60;
	float f64;
	float w;
	int buf[136];
	int* obj1;
	int* obj2;
	int* p;
	int tmp;
	int i;
	float sel;
	float ratio;
	float favor;
	float steps;
	int flag;

	f64 = 0.0f;
	f60 = 0.0f;
	for (i = 0; i < 136; i++) {
		buf[i] = 0;
	}
	buf[0] = 1;
	obj1 = (int*) gm_LookupEntityRecordById(actorId);
	obj2 = (int*) gm_LookupEntityRecordById(targetId);
	if (obj1 == 0 || obj2 == 0) {
		return 0;
	}
	p = (int*) gm_LookupEntityRecordById(*(int*) ((char*) obj2 + 0x60));
	if (p != 0) {
		f60 = (float) (gm_CalcPersonWealth(*(unsigned short*) p) / 2);
	}
	p = (int*) gm_LookupEntityRecordById(*(int*) ((char*) obj2 + 0x64));
	if (p != 0) {
		f64 = (float) (gm_CalcPersonWealth(*(unsigned short*) p) / 2);
	}
	w = (float) gm_CalcPersonWealth(*(unsigned short*) obj2) > 0.0f
			? (float) gm_CalcPersonWealth(*(unsigned short*) obj2)
			: 0.0f;
	w = w > (f60 > f64 ? f60 : f64) ? w : (f60 > f64 ? f60 : f64);
	tmp = gm_CalcPersonWealth(*(unsigned short*) obj1);
	ratio = (float) tmp > w ? 1.0f : ((w - (float) tmp) / w) * 5.0f + 1.0f;
	favor = (100.0f - gm_CalcEntityFavor(*(unsigned short*) obj1, *(unsigned short*) obj2, 1)) * 0.05f + 1.0f;
	sel =
		(30.0f < (gm_GetEntityAge(*(unsigned short*) obj2) > 15.0f ? gm_GetEntityAge(*(unsigned short*) obj2) : 15.0f)
			 ? 30.0f
			 : (gm_GetEntityAge(*(unsigned short*) obj2) > 15.0f ? gm_GetEntityAge(*(unsigned short*) obj2) : 15.0f));
	w = (1.0f - sel * 0.0666666701f) * 4.0f + 1.0f;
	steps = w + favor + ratio;
	for (i = 0; i < 5; i++) {
		tmp = ((unsigned char*) obj2)[0x80 + i];
		steps += (float) tmp * 0.0039682542f;
	}
	flag = gm_CheckPrivilege(16, (char*) obj1, (int) buf);
	if ((flag & 2) != 0) {
		steps *= 0.5f;
	}
	steps = ((steps > 2.0f ? steps : 2.0f) < 15.0f ? (steps > 2.0f ? steps : 2.0f) : 15.0f);
	return (int) steps;
}
