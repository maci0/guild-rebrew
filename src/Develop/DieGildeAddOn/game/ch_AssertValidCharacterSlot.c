int m_is_tracked(void* p);

/* ADDRESS: GOLDTL 0x004e7310 */
void ch_AssertValidCharacterSlot(char* p)
{
	char* inner;

	if (p == 0) {
		return;
	}
	if (!m_is_tracked(p)) {
		/* clang-format off */
		__asm { int 3 }
		/* clang-format on */
	}
	inner = *(char**) (p + 0x34);
	if (inner == 0) {
		return;
	}
	if (!m_is_tracked(inner)) {
		/* clang-format off */
		__asm { int 3 }
		/* clang-format on */
	}
}
