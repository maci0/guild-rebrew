/* SIZE 0x3d6 */
typedef struct {
	char pad0[0x3d5];
	unsigned char hidden;
} Model;

/* SIZE 0x219 */
typedef struct {
	char pad0[0x4c];
	char position[0x10];
	char pad5c[0x28];
	char rotation[0xc];
	char pad90[0x188];
	unsigned char state;
} Body;

/* SIZE 0x6c */
typedef struct Link {
	char pad0[0x68];
	char* name;
} Link;

/* SIZE 0x1a0 */
typedef struct {
	int id;
	char pad4[4];
	char name[0x20];
	char pad28[4];
	int scene_building_id;
	int scene_object_entity_id;
	Body* body;
	char pad38[0x2c];
	char* title;
	char pad68[8];
	Link* home;
	Link* work;
	char pad78[0x10];
	Model* model;
	unsigned short flags;
	char pad8e[0xa2];
	char character_resource_component[0x40];
	char character_resource_prefix[0x30];
} Figure;

unsigned int vfs_fwrite(void*, int, int, char*);

/* ADDRESS: GOLDDETL 0x00509020 */
/* ADDRESS: GOLDDE 0x0051ad80 */
int vfs_WriteFigure(Figure* figure, int linked_entity_id, void* stream)
{
	float fallback[7];

	if (vfs_fwrite(figure, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(figure->name, 0x20, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&figure->scene_building_id, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&figure->scene_object_entity_id, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&figure->flags, 2, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(figure->character_resource_prefix, 0x30, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(figure->character_resource_component, 0x40, 1, stream) <= 0) {
		return 0;
	}
	if (figure->model != 0 && figure->model->hidden == 0) {
		if (vfs_fwrite(figure->body->position, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(figure->body->rotation, 0xc, 1, stream) <= 0) {
			return 0;
		}
	}
	else {
		fallback[0] = 0.0f;
		fallback[1] = 0.0f;
		fallback[2] = 0.0f;
		fallback[3] = 0.0f;
		fallback[4] = 0.0f;
		fallback[5] = 0.0f;
		fallback[6] = 0.0f;
		if (vfs_fwrite(fallback, 0x10, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite(fallback + 3, 0xc, 1, stream) <= 0) {
			return 0;
		}
	}
	if (vfs_fwrite(&figure->body->state, 1, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite(&linked_entity_id, 4, 1, stream) <= 0) {
		return 0;
	}
	if (figure->title != 0) {
		if (vfs_fwrite(figure->title, 0x40, 1, stream) <= 0) {
			return 0;
		}
	}
	else {
		char empty[0x40] = "";

		if (vfs_fwrite(empty, 0x40, 1, stream) <= 0) {
			return 0;
		}
	}
	if (figure->work != 0 && figure->work != figure->home && figure->work->name != 0) {
		if (vfs_fwrite(figure->work->name, 1, 0x40, stream) != 0x40) {
			return 0;
		}
	}
	else {
		char none[0x40] = "";

		if (vfs_fwrite(none, 1, 0x40, stream) != 0x40) {
			return 0;
		}
	}
	return 1;
}
