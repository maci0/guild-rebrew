


#pragma pack(push, 1)
typedef struct {
	int f0;
	unsigned short f4;
	int f6;
} gm_GetElapsedMinutes_rec;
#pragma pack(pop)
/* SIZE 0xa */

/* ADDRESS: GOLDDE 0x004ec460 */
int gm_GetElapsedMinutes(gm_GetElapsedMinutes_rec* start, gm_GetElapsedMinutes_rec* end)
{
	return ((end->f0 - start->f0) * 24 - start->f4 + end->f4) * 60 - start->f6 + end->f6;
}
