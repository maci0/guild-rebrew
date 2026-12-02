/* ADDRESS: GOLD 0x00479cc0 */
// fcn_00479cc0: if(e){ e[0x24]=a; e[0x28]=b; e[0x2c]=a+c; e[0x30]=b+d; }.

void __cdecl fcn_00479cc0(int a, int b, int c, int d, char* e)
{
	if (e != 0) {
		*(int*) (e + 0x24) = a;
		*(int*) (e + 0x28) = b;
		*(int*) (e + 0x2c) = a + c;
		*(int*) (e + 0x30) = b + d;
	}
}

void* __cdecl m_alloc(unsigned int size, const char* tag);
void __cdecl d3_UnpackSurfaceRgb(int color, unsigned char* red, unsigned char* green, unsigned char* blue);
unsigned int __cdecl d3_PackSurfaceRgb(unsigned int r, unsigned int g, unsigned int b);

#define shp_LightTable (*(unsigned short**) 0x6f0460)

/* ADDRESS: GOLD 0x00479cf0 */
int __cdecl shp_BuildLightTable(signed char bias)
{
	int i;
	int limit;
	unsigned char red = 0;
	unsigned char green = 0;
	unsigned char blue = 0;

	shp_LightTable = (unsigned short*) m_alloc(0x20000, "d2:shp:shp_LightTable");
	if (shp_LightTable == 0)
		return 0;

	limit = 255 - bias;
	for (i = 0; i < 0x10000; i++) {
		d3_UnpackSurfaceRgb(i, &red, &green, &blue);
		red = red < limit ? (unsigned char) (red + bias) : 255;
		green = green < limit ? (unsigned char) (green + bias) : 255;
		blue = blue < limit ? (unsigned char) (blue + bias) : 255;
		shp_LightTable[i] = (unsigned short) d3_PackSurfaceRgb(red, green, blue);
	}
	return 1;
}
