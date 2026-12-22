extern int gm_LookupEntityRecordById(int id);
extern void cm_RequestChangeBits(int, int, int, int, int);
extern void gm_ModifyHealth(int, int);
extern void cm_RequestCopyEntityData(int, int, int, int);

/* ADDRESS: GOLD 0x004abe60 */
/* ADDRESS: GOLDTL 0x004abf80 */
/* ADDRESS: GOLDDETL 0x0049a2c0 */
/* ADDRESS: GOLDDE 0x004abe60 */
int ai_RunEhrerbietung(char* entity, char* action)
{
	unsigned short* p;

	p = (unsigned short*) gm_LookupEntityRecordById(*(int*) (action + 4));
	if (p == 0) {
		return 0;
	}
	cm_RequestChangeBits(*(int*) (entity + 4), 0x1cc, 4, 0x20, 0);
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (action + 0x10));
	cm_RequestCopyEntityData(*(unsigned short*) entity, *p, *(int*) (action + 0x10) * 5, 1);
	return 0x47;
}
