#pragma pack(push, 1)
struct blk14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack(pop)

extern struct blk14 gm_CurrentYear;

void gm_AddTime(int, int, int, int);

/* ADDRESS: GOLD 0x00552290 */
/* ADDRESS: GOLDDE 0x00552040 */
void he_ScheduleActionFromCurrentTime(char* e)
{
	*(struct blk14*) (e + 0x52) = gm_CurrentYear;
	gm_AddTime(e + 0x52, 2, 0, 0);
	*(int*) (e + 0x70) = 0;
}
