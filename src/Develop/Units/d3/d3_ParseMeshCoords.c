extern const char str_space[];
typedef struct {
	float x;
	float y;
} PAIR;

extern char* strtok(char* s, const char* delim);
extern double atof(const char* s);

/* ADDRESS: GOLDTL 0x0044d480 */
/* ADDRESS: GOLDDETL 0x00443220 */
/* ADDRESS: GOLDDE 0x0044ebf0 */
/* ADDRESS: GOLD 0x0044ec00 */
void d3_ParseMeshCoords(int unused, char* obj)
{
	int i;

	for (i = 0; i < 3; i++) {
		((PAIR*) (*(char**) (obj + 0x20)))[*(int*) (obj + 0x18) * 7 + i].x = atof(strtok(0, str_space));
	}
	for (i = 0; i < 3; i++) {
		((PAIR*) (*(char**) (obj + 0x20)))[*(int*) (obj + 0x18) * 7 + i].y = atof(strtok(0, str_space));
	}
}
