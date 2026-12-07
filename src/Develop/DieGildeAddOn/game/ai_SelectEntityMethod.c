typedef struct {
    unsigned char name;
    int x;
    int y;
    int rest[3];
} Position;

typedef int (__cdecl *RateMethod)(float *, float *, int, unsigned char *, int, Position *, Position *);
typedef int (__cdecl *PickMethod)(int, unsigned char *, int, Position *, Position *);

typedef struct {
    unsigned char kind;
    unsigned char padding[0x23];
    RateMethod rate;
    PickMethod pick;
    unsigned char reserved[0x64];
    unsigned int flags : 8;
} Method;

extern Method g_1008540[];
extern unsigned char g_7f4ca0[];
extern float g_6628a8;
extern unsigned char g_100af9c[];

/* ADDRESS: GOLDDE 0x00483c40 */
/* ADDRESS: GOLDTL 0x00495180 */
int __cdecl ai_SelectEntityMethod(int entityId)
{
    Position secondPos;
    Position firstPos;
    Position firstOther;
    Position secondBest;
    Position firstBest;
    Position secondOther;
    float firstScore;
    float secondScore;
    float firstValue;
    float secondValue;
    int index;
    int secondKind;
    int firstKind;
    int firstResult;
    int secondResult;
    unsigned char *entity;
    Method *method;
    int result;

    entity = g_7f4ca0 + entityId * 0x21c;
    firstScore = -1.0e30f;
    secondScore = -1.0e30f;
    firstKind = 0;
    secondKind = 0;
    firstResult = 0;
    secondResult = 0;
    firstBest.name = 0;
    secondBest.name = 0;
    firstOther.name = 0;
    secondOther.name = 0;
    index = 0;
    method = g_1008540;

    do {
        if (method->kind == 0)
            continue;
        if (method->kind == entity[0x132])
            continue;
        if ((entity[0x218] & method->flags) == 0)
            continue;

        firstPos.name = 0;
        firstPos.x = 0;
        firstPos.y = 0;
        secondPos.name = 0;
        secondPos.x = 0;
        secondPos.y = 0;
        if (method->rate == 0)
            continue;
        result = method->rate(&firstValue, &secondValue, index, entity, 0, &firstPos, &secondPos);
        if (0 == result) {
            index += result;
            continue;
        }
        if (firstValue >= firstScore || secondValue >= secondScore) {
            if (method->pick == 0)
                continue;
            result = method->pick(0, entity, 0, &firstPos, &secondPos);
            if (result == 0)
                continue;
            if (firstValue >= firstScore) {
                firstBest = firstPos;
                firstScore = firstValue;
                firstKind = method->kind;
                firstOther = secondPos;
                firstResult = result;
            }
            if (secondValue >= secondScore) {
                secondScore = secondValue;
                secondKind = method->kind;
                secondBest = firstPos;
                secondResult = result;
                secondOther = secondPos;
            }
        }
    } while (++index, (int)((char *)++method + 0x28) < (int)g_100af9c);

    if (firstScore != g_6628a8 && firstScore >= secondScore) {
        entity[0x131] = (unsigned char)firstKind;
        *(Position *)(entity + 0x134) = firstBest;
        entity[0x132] = (unsigned char)firstResult;
        *(Position *)(entity + 0x14c) = firstOther;
    } else {
        entity[0x131] = (unsigned char)secondKind;
        *(Position *)(entity + 0x134) = secondBest;
        entity[0x132] = (unsigned char)secondResult;
        *(Position *)(entity + 0x14c) = secondOther;
    }
    return entity[0x132];
}
