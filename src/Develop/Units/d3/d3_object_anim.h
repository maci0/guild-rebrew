/* Object-animation option block and frame pair passed to
 * d3_CreateObjectAnimation. Inferred layouts; untouched bytes unknown. */
#ifndef D3_OBJECT_ANIM_H
#define D3_OBJECT_ANIM_H

typedef struct {
    unsigned char unbekannt_000;
    unsigned char bit_1_0 : 1;
    unsigned char bit_1_1 : 1;
    unsigned char bit_1_2 : 1;
    unsigned char bit_1_3 : 1;
    unsigned char bit_1_4 : 1;
    unsigned char unbekannt_1_rest : 3;
    unsigned char unbekannt_002[6];
    unsigned char bit_8_0 : 1;
    unsigned char bit_8_1 : 1;
    unsigned char unbekannt_8_rest : 6;
    unsigned char unbekannt_009[3];
} D3_OBJ_ANIM_FLAGS;

typedef struct {
    int unbekannt_000;
    float position[3];
    char unbekannt_010[4];
    float drehung[3];
    char unbekannt_020[0x58 - 0x20];
} D3_OBJ_ANIM_FRAME;

int d3_CreateObjectAnimation(char*, D3_OBJ_ANIM_FLAGS, int, D3_OBJ_ANIM_FRAME*);

#endif /* D3_OBJECT_ANIM_H */
