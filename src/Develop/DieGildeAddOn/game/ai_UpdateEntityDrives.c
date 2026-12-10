#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x0047daa0 */
/* ADDRESS: GOLDTL 0x0047cf60 */
/* ADDRESS: GOLDDE 0x0046bf20 */
void ai_UpdateEntityDrives(char* e)
{
    double v;
    float best;
    float* state;
    int selected;
    int i;

    *(float*) (e + 0x12c) = (float) MIN(MAX(0.0, *(float*) (e + 0x124) + *(float*) (e + 0x12c) - *(float*) (e + 0x128) * *(float*) (e + 0x12c)), 1000.0);
    best = 0.0f;
    selected = *(int*) &best;
    for (i = 0; i < 13; i++) {
        if (i != *(unsigned char*) (e + 0x130)) {
            if (i == 1) {
                *(float*) (e + 0x9c) = 0.0f;
            } else if (i == 0) {
                if (*(int*) (e + 0x194) > 6)
                    *(float*) (e + 0x90) = 0.0f;
                else
                    goto update;
            } else if (i == 2) {
                if (*(int*) (e + 0x170) != 0 || e[2] == 3)
                    *(float*) (e + 0xa8) = 0.0f;
                else
                    goto update;
            } else if (i == 3) {
                *(float*) (e + 0x90 + i * 12) = (float) MIN(MAX(0.0, *(float*) (e + 0x88 + i * 12) * *(float*) (e + 0x1e4) + *(float*) (e + 0x90 + i * 12)
                    - *(float*) (e + 0x8c + i * 12) * *(float*) (e + 0x90 + i * 12)), 1000.0);
            } else {
update:
                state = (float*) (e + 0x90 + i * 12);
                *state = (float) MIN(MAX(0.0, *(float*) (e + 0x88 + i * 12) + *state - *(float*) (e + 0x8c + i * 12) * *state), 1000.0);
            }
        }
        if (i == *(unsigned char*) (e + 0x130)) {
            v = (2.0 - *(float*) (e + 0x12c) * 0.002) * *(float*) (e + 0x90 + i * 12);
            if (v >= best) {
                best = v;
                selected = i;
            }
        } else if (*(float*) (e + 0x90 + i * 12) >= best) {
            best = *(float*) (e + 0x90 + i * 12);
            selected = i;
        }
    }
    if (selected != *(unsigned char*) (e + 0x130)) {
        state = (float*) (e + 0x90 + *(unsigned char*) (e + 0x130) * 12);
        if (*state >= 1000.0f)
            *state -= 50.0f;
        e[0x130] = (unsigned char) selected;
        *(float*) (e + 0x12c) = 0.0f;
    }
}
