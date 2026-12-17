char d3_SetNodePosition(char*, float*);
char d3_SetObjectRotation(char*, float*);

/* ADDRESS: GOLDTL 0x00445aa0 */
/* ADDRESS: GOLD 0x00449b20 */
/* ADDRESS: GOLDDETL 0x0043d830 */
char d3_InterpolateObjectKeyframe(char* interpObj, unsigned int keyIndex, float keyFraction)
{
	float newPosition[4];
	float newRotation[4];
	char* keyframes;
	float t;
	unsigned int idx;
	unsigned int idx2;
	char* firstFrame;
	char* nextFrame;
	unsigned int i;
	char* dst;
	int flag;
	int firstFrameValuePresent;
	int nextFrameValuePresent;

	if (interpObj == 0 || keyIndex >= 7 || !(keyFraction >= 0.0f) || !(keyFraction <= 1.0f) ||
		*(int*) (interpObj + 0x218) < 5 || (keyframes = *(char**) (interpObj + 0x1e8)) == 0) {
		return 0;
	}
	t = keyFraction + *(float*) (keyframes + 0x1a4);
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
	flag = (*(float*) (keyframes + 0x24 + ((idx - 1) % 7) * 0x38) != 0.0f) || (*(int*) (interpObj + 0x218) == 8);
	firstFrame = keyframes + idx * 0x38;
	if (*(float*) (firstFrame + 0x24) != 0.0f || *(int*) (interpObj + 0x218) == 8) {
		firstFrameValuePresent = 1;
	}
	else {
		firstFrameValuePresent = 0;
	}
	nextFrame = keyframes + idx2 * 0x38;
	if (*(float*) (nextFrame + 0x24) != 0.0f || *(int*) (interpObj + 0x218) == 8) {
		nextFrameValuePresent = 1;
	}
	else {
		nextFrameValuePresent = 0;
	}
	if (flag && firstFrameValuePresent && nextFrameValuePresent) {
		*(float*) (interpObj + 0x94) =
			(*(float*) (nextFrame + 0x24) - *(float*) (firstFrame + 0x24)) * t + *(float*) (firstFrame + 0x24);
		goto L;
	}
	if (firstFrameValuePresent && t < 0.5f) {
		*(int*) (interpObj + 0x94) = *(int*) (firstFrame + 0x24);
		goto L;
	}
	if (nextFrameValuePresent && t >= 0.5f) {
		*(int*) (interpObj + 0x94) = *(int*) (nextFrame + 0x24);
	}
	else {
		*(int*) (interpObj + 0x94) = 0;
	}
L:
	*(float*) (interpObj + 0x90) =
		(*(float*) (nextFrame + 0x28) - *(float*) (firstFrame + 0x28)) * t + *(float*) (firstFrame + 0x28);
	*(float*) (interpObj + 0x98) =
		(*(float*) (nextFrame + 0x2c) - *(float*) (firstFrame + 0x2c)) * t + *(float*) (firstFrame + 0x2c);
	firstFrame += 0x18;
	nextFrame += 0x18;
	dst = interpObj + 0x5c;
	idx = 0;
	do {
		*(float*) ((char*) newPosition + idx) =
			(*(float*) (nextFrame - 0x18) - *(float*) (firstFrame - 0x18)) * t + *(float*) (firstFrame - 0x18);
		idx += 4;
		*(float*) dst = (*(float*) nextFrame - *(float*) firstFrame) * t + *(float*) firstFrame;
		*(float*) ((char*) newRotation + idx) =
			(*(float*) (nextFrame - 0xc) - *(float*) (firstFrame - 0xc)) * t + *(float*) (firstFrame - 0xc);
		nextFrame += 4;
		firstFrame += 4;
		dst += 4;
	} while (idx < 12);
	d3_SetNodePosition(interpObj, newPosition);
	d3_SetObjectRotation(interpObj, newRotation);
	return 1;
}
