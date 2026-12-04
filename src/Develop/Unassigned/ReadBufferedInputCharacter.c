
/* ReadBufferedInputCharacter - if(--a[1] < 0) return filbuf(a); return (unsigned char)*(*a)++; */

int filbuf(void*);

int ReadBufferedInputCharacter(void* a)
{
	unsigned int c;

	if (--*(int*) ((char*) a + 4) >= 0) {
		c = *(*(unsigned char**) a)++;
		return c;
	}
	return filbuf(a);
}
