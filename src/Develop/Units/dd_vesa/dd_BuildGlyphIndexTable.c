#include <string.h>
#pragma intrinsic(memset)
#pragma optimize("y", off)
#include "Develop/Units/dd_vesa/dd_vesa.h"

/* ADDRESS: GOLD 0x00418ce0 */
void dd_BuildGlyphIndexTable(unsigned char* table)
{
	unsigned char* p;
	int size;

	if (!table) {
		return;
	}
	size = 256;
	p = table;
	{
		unsigned int n = (unsigned int) size;
		unsigned int head = n & 3;
		unsigned int body = (n - head) >> 2;
		unsigned int tail = n - head - (body << 2);
		unsigned int zero = 0;

		while (head--) {
			*p++ = 0;
		}
		while (body--) {
			*(unsigned int*) p = zero;
			p += 4;
		}
		while (tail--) {
			*p++ = 0;
		}
	}
	table[0x20] = 0x01;
	table['A'] = 0x02;
	table['B'] = 0x03;
	table['C'] = 0x04;
	table['D'] = 0x05;
	table['E'] = 0x06;
	table['F'] = 0x07;
	table['G'] = 0x08;
	table['H'] = 0x09;
	table['I'] = 0x0a;
	table['J'] = 0x0b;
	table['K'] = 0x0c;
	table['L'] = 0x0d;
	table['M'] = 0x0e;
	table['N'] = 0x0f;
	table['O'] = 0x10;
	table['P'] = 0x11;
	table['Q'] = 0x12;
	table['R'] = 0x13;
	table['S'] = 0x14;
	table['T'] = 0x15;
	table['U'] = 0x16;
	table['V'] = 0x17;
	table['W'] = 0x18;
	table['X'] = 0x19;
	table['Y'] = 0x1a;
	table['Z'] = 0x1b;
	table['a'] = 0x1c;
	table['b'] = 0x1d;
	table['c'] = 0x1e;
	table['d'] = 0x1f;
	table['e'] = 0x20;
	table['f'] = 0x21;
	table['g'] = 0x22;
	table['h'] = 0x23;
	table['i'] = 0x24;
	table['j'] = 0x25;
	table['k'] = 0x26;
	table['l'] = 0x27;
	table['m'] = 0x28;
	table['n'] = 0x29;
	table['o'] = 0x2a;
	table['p'] = 0x2b;
	table['q'] = 0x2c;
	table['r'] = 0x2d;
	table['s'] = 0x2e;
	table['t'] = 0x2f;
	table['u'] = 0x30;
	table['v'] = 0x31;
	table['w'] = 0x32;
	table['x'] = 0x33;
	table['y'] = 0x34;
	table['z'] = 0x35;
	table['/'] = 0x36;
	table['\\'] = 0x37;
	table['\''] = 0x38;
	table['.'] = 0x39;
	table[','] = 0x3a;
	table['-'] = 0x3b;
	table['+'] = 0x3c;
	table[':'] = 0x3d;
	table['('] = 0x3e;
	table[')'] = 0x3f;
	table['['] = 0x40;
	table[']'] = 0x41;
	table['&'] = 0x42;
	table['<'] = 0x43;
	table['>'] = 0x44;
	table['!'] = 0x45;
	table['?'] = 0x46;
	table[';'] = 0x47;
	table['"'] = 0x48;
	table['#'] = 0x49;
	table['$'] = 0x4a;
	table['%'] = 0x4b;
	table['*'] = 0x4c;
	table['='] = 0x4d;
	table['@'] = 0x4e;
	table['_'] = 0x4f;
	table['0'] = 0x50;
	table['1'] = 0x51;
	table['2'] = 0x52;
	table['3'] = 0x53;
	table['4'] = 0x54;
	table['5'] = 0x55;
	table['6'] = 0x56;
	table['7'] = 0x57;
	table['8'] = 0x58;
	table['9'] = 0x59;
	table['~'] = 0x5a;
}
