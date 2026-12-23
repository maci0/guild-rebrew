extern int d3_FlaggedObjectCount;
extern char* d3_FlaggedObjects[];

/* Appends the object to the list when it is flagged; returns 0 once four are collected. */
/* ADDRESS: GOLD 0x0045c9b0 */
/* ADDRESS: GOLDDE 0x0045c9c0 */
int d3_CollectFlaggedObjectCallback(char* object)
{
	if (object[0x211] & 4) {
		d3_FlaggedObjects[d3_FlaggedObjectCount] = object;
		d3_FlaggedObjectCount++;
	}
	return (unsigned int) d3_FlaggedObjectCount < 4;
}
