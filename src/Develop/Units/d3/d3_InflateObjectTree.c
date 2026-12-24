#ifdef REBREW_GOLD
/* d3_InflateObjectTree -- d3_InflateObject(a); for(p=a[0x1fc]; p; p=p[0x1f0]) d3_InflateObjectTree(p). */

int d3_InflateObject(void*);

/* ADDRESS: GOLDDE 0x00413b00 */
void d3_InflateObjectTree(void* a)
{
	char* p;
	d3_InflateObject(a);
	p = *(char**) ((char*) a + 0x1fc);
	while (p != 0) {
		d3_InflateObjectTree(p);
		p = *(char**) (p + 0x1f0);
	}
}
#else
/* ADDRESS: GOLDTL 0x00415300 */
void d3_InflateObjectTree(void)
{
}
#endif
