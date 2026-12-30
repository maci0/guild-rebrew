/* The compiler calls _ftol for every conversion from float to int. The one in the library switches the rounding of the
 * FPU twice, which costs more than most of the arithmetic around it. This one takes its place in the link. */
#pragma warning(disable : 4035)

__declspec(naked) long __cdecl _ftol(void)
{
	__asm {
		sub esp, 8
		fst qword ptr [esp]
		cvttsd2si eax, qword ptr [esp]
		cmp eax, 80000000h
		je wide
		fstp st(0)
		add esp, 8
		cdq
		ret
	wide: /* does not fit into 32 bits */
		fnstcw word ptr [esp]
		movzx eax, word ptr [esp]
		or eax, 0c00h
		mov dword ptr [esp + 4], eax
		fldcw word ptr [esp + 4]
		mov ax, word ptr [esp]
		push eax
		sub esp, 8
		fistp qword ptr [esp]
		pop eax
		pop edx
		fldcw word ptr [esp]
		add esp, 12
		ret
	}
}
