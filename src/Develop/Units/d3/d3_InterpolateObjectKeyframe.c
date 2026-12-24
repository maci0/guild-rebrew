char d3_SetNodePosition(char*, float*);
char d3_SetObjectRotation(char*, float*);

typedef struct {
	float pos[3];
	float rot[3];
	float vec[3];
	float fov;
	float g28;
	float g2c;
	int unk[2];
} KEY;
typedef struct {
	KEY key[7];
	char pad[0x1c];
	float offset;
} KEYS;
typedef struct {
	char pad0[0x5c];
	float vec[3];
	char pad1[0x28];
	float g90;
	float fov;
	float g98;
	char pad2[0x14c];
	KEYS* keys;
	char pad3[0x2c];
	int state;
} OBJ;
#define LERP(a, b) (((b) - (a)) * t + (a))
/* ADDRESS: GOLDTL 0x00445aa0 */
/* ADDRESS: GOLD 0x00449b20 */
/* ADDRESS: GOLDDETL 0x0043d830 */
/* ADDRESS: GOLDDE 0x00449b20 */
char d3_InterpolateObjectKeyframe(char* interpObj, unsigned int keyIndex, float keyFraction)
{
	OBJ* obj = (OBJ*) interpObj;
	float newPosition[4];
	float newRotation[4];
	KEYS* keys;
	float t;
	unsigned int idx;
	unsigned int idx2;
	unsigned int u;
	KEY* first;
	int flag;
	int hasFirst;
	int hasNext;

	if (obj == 0 || keyIndex >= 7 || !(keyFraction >= 0.0f) || !(keyFraction <= 1.0f) || obj->state < 5 ||
		(keys = obj->keys) == 0) {
		return 0;
	}
	t = keyFraction + keys->offset;
	if (t > 1.0f) {
		t = t - 1.0f;
		idx = (keyIndex + 1) % 7;
	}
	else if (t < -1.0f) {
		t = t + 1.0f;
		idx = (keyIndex - 1) % 7;
	}
	else {
		idx = keyIndex;
	}
	idx2 = (idx + 1) % 7;
	flag = keys->key[(idx - 1) % 7].fov != 0.0f || obj->state == 8;
	first = &keys->key[idx];
	if (first->fov != 0.0f || obj->state == 8) {
		hasFirst = 1;
	}
	else {
		hasFirst = 0;
	}
	if (keys->key[idx2].fov != 0.0f || obj->state == 8) {
		hasNext = 1;
	}
	else {
		hasNext = 0;
	}
	if (flag && hasFirst && hasNext) {
		obj->fov = LERP(first->fov, keys->key[idx2].fov);
		goto L;
	}
	if (hasFirst && t < 0.5f) {
		obj->fov = first->fov;
		goto L;
	}
	if (hasNext && t >= 0.5f) {
		obj->fov = keys->key[idx2].fov;
	}
	else {
		obj->fov = 0.0f;
	}
L:
	obj->g90 = LERP(keys->key[idx].g28, keys->key[idx2].g28);
	obj->g98 = LERP(keys->key[idx].g2c, keys->key[idx2].g2c);
	u = 0;
	do {
		newPosition[u] = LERP(keys->key[idx].pos[u], keys->key[idx2].pos[u]);
		obj->vec[u] = LERP(keys->key[idx].vec[u], keys->key[idx2].vec[u]);
		newRotation[u] = LERP(keys->key[idx].rot[u], keys->key[idx2].rot[u]);
		u++;
	} while (u < 3);
	d3_SetNodePosition((char*) obj, newPosition);
	d3_SetObjectRotation((char*) obj, newRotation);
	return 1;
}
