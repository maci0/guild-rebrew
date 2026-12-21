/* ch_DequeueIfIdle -- if(!a[0xc]) { ch_SetVisible(a[0x14], a[0x30]); ch_RemoveQueueEntry(a); }. */

int ch_SetVisible(int, int);
int ch_RemoveQueueEntry(void*);

/* ADDRESS: GOLDDETL 0x0040a900 */
/* ADDRESS: GOLDDE 0x0040abd0 */
void ch_DequeueIfIdle(char* a)
{
	if (*(int*) (a + 0xc) != 0) {
		return;
	}
	ch_SetVisible(*(int*) (a + 0x14), *(int*) (a + 0x30));
	ch_RemoveQueueEntry(a);
}
