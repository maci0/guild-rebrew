/* The T&L build of gm_QueryEntities (SERVER 0x10016460): the invalid flag
 * combination returns NULL without the LogMessageInternal call. */

extern char* lpObjektePROT;
extern int gm_ObjectQueryIdFilter;
extern unsigned int gm_ObjectQueryOwnerFilter;
extern unsigned short gm_ObjectQueryTypeFilter;
extern unsigned char gm_QueryFilterState;
extern unsigned char gm_QueryFilterFlag3;
extern unsigned char gm_QueryFilterFlag1;
extern unsigned char gm_QueryFilterFlag2;
extern char gm_QueryActive;
extern int gm_QueryResultCount;
extern int gm_QueryMatchCount;
extern unsigned short* lpObjekteINST;
extern unsigned short* gm_QueryCursor;

void* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDDETL 0x004ee060 */
/* ADDRESS: GOLDDE 0x004ffe90 */
unsigned short* gm_QueryEntities(int container_id, int arg_count, ...)
{
	int* arg_ptr;
	int i;
	unsigned char flag1;
	unsigned char flag2;

	if ((*(int*) &lpObjektePROT) == 0) {
		return (unsigned short*) 0;
	}

	gm_ObjectQueryIdFilter = 0x7fff;
	gm_ObjectQueryOwnerFilter = 0xffffffff;
	gm_ObjectQueryTypeFilter = 0xffff;
	gm_QueryFilterState = 0xff;
	gm_QueryFilterFlag3 = 0;

	flag1 = 0;
	gm_QueryFilterFlag1 = flag1;
	flag2 = 0;
	gm_QueryFilterFlag2 = flag2;
	gm_QueryActive = 1;
	gm_QueryResultCount = 0;
	gm_QueryMatchCount = 0;

	if (arg_count > 0) {
		arg_ptr = &arg_count;
		i = arg_count;

		do {
			arg_ptr++;
			switch (*(unsigned char*) arg_ptr) {
			case 0:
				arg_ptr++;
				gm_ObjectQueryIdFilter = *(unsigned short*) arg_ptr;
				break;
			case 1:
				gm_ObjectQueryOwnerFilter = *(arg_ptr + 1);
				arg_ptr++;
				break;
			case 2:
				break;
			case 3:
				gm_ObjectQueryTypeFilter = *(short*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 4:
				gm_QueryFilterState = *(char*) (arg_ptr + 1);
				arg_ptr++;
				break;
			case 5:
				gm_QueryFilterFlag3 = 1;
				break;
			case 6:
				flag2 = 1;
				break;
			case 7:
				flag1 = 1;
				break;
			}
			i--;
		} while (i != 0);

		gm_QueryFilterFlag1 = flag1;
		gm_QueryFilterFlag2 = flag2;

		if (flag1 != 0) {
			if (flag2 != 0) {
				return (unsigned short*) 0;
			}
			container_id = (*(int*) &lpObjekteINST);
			goto query_tail;
		}
	}

	if (container_id == 0) {
		return (unsigned short*) container_id;
	}

query_tail:
	gm_QueryCursor = (unsigned short*) container_id;
	return gm_NextEntityQueryMatch();
}
