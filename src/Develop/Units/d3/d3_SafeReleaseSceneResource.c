

void d3_ReleaseTexture(int);

/* ADDRESS: GOLDDE 0x0046be20 */
void d3_SafeReleaseSceneResource(int resource)
{
	if (resource == 0) {
		return;
	}
	d3_ReleaseTexture(resource);
}
