typedef int BOOL;

typedef struct tagPOINT {
    long x;
    long y;
} POINT;

typedef struct DIMOUSESTATE {
    long lX;
    long lY;
    long lZ;
    unsigned char rgbButtons[4];
} DIMOUSESTATE;

typedef struct INPUT_DEVICE_VTABLE {
    char pad[0x24];
    int (__stdcall *GetDeviceState)(void* self, int size, void* data);
} INPUT_DEVICE_VTABLE;

typedef struct INPUT_DEVICE {
    INPUT_DEVICE_VTABLE* vtbl;
} INPUT_DEVICE;

extern INPUT_DEVICE* g_14ce8a0;
extern void* g_14ce89c;
extern int g_14ce8d0;
extern int g_14ce8d8;
extern int g_6772c4;
extern int g_14ce920;
extern short g_14ce922;
extern short g_14ce8c0;
extern short g_14ce8c2;
extern short g_14cf900;
extern short g_14cf902;
extern BOOL (__stdcall *g_662304)(void*, POINT*);
extern BOOL (__stdcall *g_662300)(int, int);
extern void io_FormatInputError(int, int, char*);
/* ADDRESS: GOLDTL 0x004123a0 */
void io_PollDirectInputMouse(void)
{
    DIMOUSESTATE state;
    POINT pt;
    INPUT_DEVICE* dev;
    int err;
    short dx;
    short dy;

    dev = g_14ce8a0;
    err = dev->vtbl->GetDeviceState(dev, sizeof(state), &state);
    if (err != 0) {
        if (err == 0x8007001e)
            io_FormatInputError(0, err, "Access to Input Device Lost");
        else if (err == 0x80070057)
            io_FormatInputError(0, err, "Invalid Param");
        else if (err == 0x8007000c)
            io_FormatInputError(0, err, "Device not aquired");
        else if (err == 0x80070015)
            io_FormatInputError(0, err, "Device not initialized");
        else if (err == 0x8000000a)
            io_FormatInputError(0, err, "Data not available");
    }
    if (state.rgbButtons[0] & 0x80)
        g_14ce8d0 = 1;
    if ((state.rgbButtons[0] & 0x80) == 0) {
        g_14ce8d8 = 0;
        g_14ce8d0 = 0;
    }
    dx = (short)(g_14ce920 + state.lX);
    dy = (short)(g_14ce922 + state.lY);
    g_6772c4 = 1;
    g_14ce8c0 = dx;
    g_14cf900 = dx;
    g_14ce8c2 = dy;
    g_14cf902 = dy;
    *(short*)&g_14ce920 = dx;
    g_14ce922 = dy;
    pt.x = dx;
    pt.y = dy;
    g_662304(g_14ce89c, &pt);
    g_662300(pt.x, pt.y);
}
