extern unsigned char g_1464fc4;
extern unsigned char g_1464fbc;
extern unsigned char g_1463581;
extern unsigned char g_1463578;
extern unsigned char g_14650e4;
extern unsigned char g_1463579;
/* ADDRESS: GOLD 0x0041e670 */
unsigned int d3_PackSurfaceRgb(unsigned int r, unsigned int g, unsigned int b)
{
    return (((r & 0xff) >> g_14650e4) << g_1463579)
        | (((g & 0xff) >> g_1463581) << g_1463578)
        | (((b & 0xff) >> g_1464fc4) << g_1464fbc);
}
