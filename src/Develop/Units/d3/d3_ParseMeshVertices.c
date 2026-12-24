/* SIZE 0x18 */
typedef struct Vert {
	float x;
	float y;
	float z;
	float rest[3];
} Vert;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

extern const char str_space[];

char* strtok(char*, const char*);
double atof(char*);

/* ADDRESS: GOLDDETL 0x004433d0 */
/* ADDRESS: GOLDDE 0x0044eda0 */
void d3_ParseMeshVertices(void* r, char* o)
{
	int i;
	char* line;

	for (i = 0; i < *(int*) (o + 0x24); i++) {
		line = vfs_ReadConfigLine(r);
		(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].x = atof(strtok(line, str_space));
		(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].y = atof(strtok(0, str_space));
		(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].z = atof(strtok(0, str_space));
		(*(int*) (o + 0x28))++;
	}
	vfs_ReadConfigLine(r);
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
