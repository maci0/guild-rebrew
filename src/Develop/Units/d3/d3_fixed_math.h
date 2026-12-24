#ifndef D3_FIXED_MATH_H
#define D3_FIXED_MATH_H

/*
 * Fixed point helpers of the software rasterizers. Gold has them as inline
 * assembly (docs/handwritten-asm.md); the T&L clients as macros that do not
 * parenthesize x, so imul14(a - b, y) is (a - b * y) >> 14 there.
 */

#ifdef REBREW_GOLD

/* (x * y) >> 14 */
__inline static int imul14(int x, int y)
{
#ifdef NOASM
	return (int) (((__int64) x * y) >> 14);
#else
	/* clang-format off */
	__asm {
		mov eax, x         ; eax = x
		mov edx, y         ; edx = y
		imul edx           ; edx:eax = x * y
		shrd eax, edx, 14  ; eax = (x * y) >> 14
	}
	/* clang-format on */
#endif
}

/* (x * y) >> 16 */
__inline static int imul16(int x, int y)
{
#ifdef NOASM
	return (int) (((__int64) x * y) >> 16);
#else
	/* clang-format off */
	__asm {
		mov eax, x         ; eax = x
		mov edx, y         ; edx = y
		imul edx           ; edx:eax = x * y
		shrd eax, edx, 16  ; eax = (x * y) >> 16
	}
	/* clang-format on */
#endif
}

/* (x << 16) / y */
__inline static int idiv16(int x, int y)
{
#ifdef NOASM
	return (int) ((__int64) x * 0x10000 / y);
#else
	/* clang-format off */
	__asm {
		mov eax, x         ; eax = x
		mov ebx, y         ; ebx = y
		mov edx, eax       ; edx:eax = x << 16
		sar edx, 16
		shl eax, 16
		idiv ebx           ; eax = quotient
	}
	/* clang-format on */
#endif
}

#else

/* NOLINTBEGIN(bugprone-macro-parentheses) */
#define imul14(x, y) ((x * y) >> 14)
#define imul16(x, y) ((x * y) >> 16)
#define idiv16(x, y) ((int) (((__int64) x) * 0x10000 / y))
/* NOLINTEND(bugprone-macro-parentheses) */

#endif

#endif
