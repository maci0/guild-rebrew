/* Separate translation unit for the two-argument stdcall (@8) symbol.
 * The three-argument (@12) symbol of the same C name is in
 * symbol_stubs.c; the decorations are distinct linker symbols. */
void* __stdcall D3DXMatrixReflectDispatch(void* out, void* plane)
{
	return (void*) 0;
}
