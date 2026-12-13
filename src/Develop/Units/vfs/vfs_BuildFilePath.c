#include <string.h>

/* Inferred name: builds a file or directory path up to a stop ancestor. */
char* vfs_BuildFilePath(unsigned int* a0, char* a1, char* a2, char* out)
{
	char buf[0x100];
	char* cur;
	char** link;
	char* tmp;

	if (a1 == 0) {
		return 0;
	}
	if (a1 != a2) {
		strcpy(out, a1);
		if (a0 != 0) {
			strcat(out, (char*) *a0);
			link = (char**) (a1 + 0x110);
			if (*link == 0) {
				goto done;
			}
			do {
				cur = *link;
				tmp = a2;
				if (cur == tmp) {
					goto done;
				}
				strcpy(buf, cur);
				strcat(buf, out);
				strcpy(out, buf);
				link = (char**) (cur + 0x110);
			} while (*(char**) (cur + 0x110) != 0);
			return out;
		}
		else {
			out[strlen(out) - 1] = '\0';
			link = (char**) (a1 + 0x110);
			if (*link == 0) {
				goto done;
			}
			do {
				cur = *link;
				tmp = a2;
				if (cur == tmp) {
					goto done;
				}
				strcpy(buf, cur);
				strcat(buf, out);
				strcpy(out, buf);
				link = (char**) (cur + 0x110);
			} while (*(char**) (cur + 0x110) != 0);
			return out;
		}
	}
	strcpy(out, (char*) *a0);
done:
	return out;
}
