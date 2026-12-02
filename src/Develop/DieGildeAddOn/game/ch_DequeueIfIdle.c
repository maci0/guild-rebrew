


// ch_DequeueIfIdle — if(!a[0xc]) { ch_SetVisible(a[0x14], a[0x30]); ch_RemoveQueueEntry(a); }.

int __cdecl ch_SetVisible(int, int);
int __cdecl ch_RemoveQueueEntry(void*);

/* ADDRESS: GOLDDE 0x0040a900 */
void __cdecl ch_DequeueIfIdle(char* a)
{
	if (*(int*) (a + 0xc) != 0) {
		return;
	}
	ch_SetVisible(*(int*) (a + 0x14), *(int*) (a + 0x30));
	ch_RemoveQueueEntry(a);
}

