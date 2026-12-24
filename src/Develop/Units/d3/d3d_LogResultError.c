#include <d3d.h>
#include <ddraw.h>
#include <string.h>
#include <windows.h>

#ifndef DDERR_EXPIRED
#define DDERR_EXPIRED MAKE_DDHRESULT(691)
#endif
#ifndef DDERR_OVERLAPPINGRECTS
#define DDERR_OVERLAPPINGRECTS MAKE_DDHRESULT(270)
#endif
#ifndef DDERR_INVALIDSTREAM
#define DDERR_INVALIDSTREAM MAKE_DDHRESULT(521)
#endif

/* Direct3D 8 codes, as in d3d8.h. */
#define D3DERR_WRONGTEXTUREFORMAT MAKE_DDHRESULT(2072)
#define D3DERR_UNSUPPORTEDCOLOROPERATION MAKE_DDHRESULT(2073)
#define D3DERR_UNSUPPORTEDCOLORARG MAKE_DDHRESULT(2074)
#define D3DERR_UNSUPPORTEDALPHAOPERATION MAKE_DDHRESULT(2075)
#define D3DERR_UNSUPPORTEDALPHAARG MAKE_DDHRESULT(2076)
#define D3DERR_TOOMANYOPERATIONS MAKE_DDHRESULT(2077)
#define D3DERR_CONFLICTINGTEXTUREFILTER MAKE_DDHRESULT(2078)
#define D3DERR_UNSUPPORTEDFACTORVALUE MAKE_DDHRESULT(2079)
#define D3DERR_CONFLICTINGRENDERSTATE MAKE_DDHRESULT(2081)
#define D3DERR_UNSUPPORTEDTEXTUREFILTER MAKE_DDHRESULT(2082)
#define D3DERR_CONFLICTINGTEXTUREPALETTE MAKE_DDHRESULT(2086)
#define D3DERR_DRIVERINTERNALERROR MAKE_DDHRESULT(2087)
#define D3DERR_NOTFOUND MAKE_DDHRESULT(2150)
#define D3DERR_MOREDATA MAKE_DDHRESULT(2151)
#define D3DERR_DEVICELOST MAKE_DDHRESULT(2152)
#define D3DERR_DEVICENOTRESET MAKE_DDHRESULT(2153)
#define D3DERR_NOTAVAILABLE MAKE_DDHRESULT(2154)
#define D3DERR_INVALIDDEVICE MAKE_DDHRESULT(2155)
#define D3DERR_INVALIDCALL MAKE_DDHRESULT(2156)
#define D3DERR_DRIVERINVALIDCALL MAKE_DDHRESULT(2157)

extern int d3d_LastResult;

/* Builds the DirectDraw message of the last result; the text is not written anywhere. */
/* ADDRESS: GOLD 0x00418e90 */
/* ADDRESS: GOLDDE 0x00418e90 */
void d3d_LogResultError(char* file, int line, char* expression)
{
	char text[0x400];

	if (d3d_LastResult == DD_OK) {
		return;
	}
	switch (d3d_LastResult) {
	case DDERR_GENERIC:
		strcpy(text, "DDERR_GENERIC");
		strcat(text, ": ");
		strcat(text, "Generic failure.");
		break;
	case DDERR_UNSUPPORTED:
		strcpy(text, "DDERR_UNSUPPORTED");
		strcat(text, ": ");
		strcat(text, "Action not supported.");
		break;
	case DDERR_NOTINITIALIZED:
		strcpy(text, "DDERR_NOTINITIALIZED");
		strcat(text, ": ");
		strcat(
			text,
			"An attempt was made to invoke an interface member of a DirectDraw object created by CoCreateInstance() "
			"before it was initialized."
		);
		break;
	case DDERR_INVALIDPARAMS:
		strcpy(text, "DDERR_INVALIDPARAMS");
		strcat(text, ": ");
		strcat(text, "One or more of the parameters passed to the callback function are incorrect.");
		break;
	case DDERR_OUTOFMEMORY:
		strcpy(text, "DDERR_OUTOFMEMORY");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not have enough memory to perform the operation.");
		break;
	case DDERR_ALREADYINITIALIZED:
		strcpy(text, "DDERR_ALREADYINITIALIZED");
		strcat(text, ": ");
		strcat(text, "This object is already initialized.");
		break;
	case DDERR_CANNOTATTACHSURFACE:
		strcpy(text, "DDERR_CANNOTATTACHSURFACE");
		strcat(text, ": ");
		strcat(text, "This surface can not be attached to the requested surface.");
		break;
	case DDERR_CANNOTDETACHSURFACE:
		strcpy(text, "DDERR_CANNOTDETACHSURFACE");
		strcat(text, ": ");
		strcat(text, "This surface can not be detached from the requested surface.");
		break;
	case DDERR_CURRENTLYNOTAVAIL:
		strcpy(text, "DDERR_CURRENTLYNOTAVAIL");
		strcat(text, ": ");
		strcat(text, "Support is currently not available.");
		break;
	case DDERR_EXCEPTION:
		strcpy(text, "DDERR_EXCEPTION");
		strcat(text, ": ");
		strcat(text, "An exception was encountered while performing the requested operation.");
		break;
	case DDERR_HEIGHTALIGN:
		strcpy(text, "DDERR_HEIGHTALIGN");
		strcat(text, ": ");
		strcat(text, "Height of rectangle provided is not a multiple of reqd alignment.");
		break;
	case DDERR_INCOMPATIBLEPRIMARY:
		strcpy(text, "DDERR_INCOMPATIBLEPRIMARY");
		strcat(text, ": ");
		strcat(text, "Unable to match primary surface creation request with existing primary surface.");
		break;
	case DDERR_INVALIDCAPS:
		strcpy(text, "DDERR_INVALIDCAPS");
		strcat(text, ": ");
		strcat(text, "One or more of the caps bits passed to the callback are incorrect.");
		break;
	case DDERR_INVALIDCLIPLIST:
		strcpy(text, "DDERR_INVALIDCLIPLIST");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not support provided Cliplist.");
		break;
	case DDERR_INVALIDMODE:
		strcpy(text, "DDERR_INVALIDMODE");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not support the requested mode.");
		break;
	case DDERR_INVALIDOBJECT:
		strcpy(text, "DDERR_INVALIDOBJECT");
		strcat(text, ": ");
		strcat(text, "DirectDraw received a pointer that was an invalid DIRECTDRAW object.");
		break;
	case DDERR_INVALIDPIXELFORMAT:
		strcpy(text, "DDERR_INVALIDPIXELFORMAT");
		strcat(text, ": ");
		strcat(text, "Pixel format was invalid as specified.");
		break;
	case DDERR_INVALIDRECT:
		strcpy(text, "DDERR_INVALIDRECT");
		strcat(text, ": ");
		strcat(text, "Rectangle provided was invalid.");
		break;
	case DDERR_LOCKEDSURFACES:
		strcpy(text, "DDERR_LOCKEDSURFACES");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because one or more surfaces are locked.");
		break;
	case DDERR_NO3D:
		strcpy(text, "DDERR_NO3D");
		strcat(text, ": ");
		strcat(text, "There is no 3D present.");
		break;
	case DDERR_NOALPHAHW:
		strcpy(text, "DDERR_NOALPHAHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no alpha accleration hardware present or available."
		);
		break;
	case DDERR_NOCLIPLIST:
		strcpy(text, "DDERR_NOCLIPLIST");
		strcat(text, ": ");
		strcat(text, "No clip list available.");
		break;
	case DDERR_NOCOLORCONVHW:
		strcpy(text, "DDERR_NOCOLORCONVHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no color conversion hardware present or available."
		);
		break;
	case DDERR_NOCOOPERATIVELEVELSET:
		strcpy(text, "DDERR_NOCOOPERATIVELEVELSET");
		strcat(text, ": ");
		strcat(text, "Create function called without DirectDraw object method SetCooperativeLevel being called.");
		break;
	case DDERR_NOCOLORKEY:
		strcpy(text, "DDERR_NOCOLORKEY");
		strcat(text, ": ");
		strcat(text, "Surface doesn't currently have a color key");
		break;
	case DDERR_NOCOLORKEYHW:
		strcpy(text, "DDERR_NOCOLORKEYHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no hardware support of the dest color key.");
		break;
	case DDERR_NODIRECTDRAWSUPPORT:
		strcpy(text, "DDERR_NODIRECTDRAWSUPPORT");
		strcat(text, ": ");
		strcat(text, "No DirectDraw support possible with current display driver.");
		break;
	case DDERR_NOEXCLUSIVEMODE:
		strcpy(text, "DDERR_NOEXCLUSIVEMODE");
		strcat(text, ": ");
		strcat(
			text,
			"Operation requires the application to have exclusive mode but the application does not have exclusive "
			"mode."
		);
		break;
	case DDERR_NOFLIPHW:
		strcpy(text, "DDERR_NOFLIPHW");
		strcat(text, ": ");
		strcat(text, "Flipping visible surfaces is not supported.");
		break;
	case DDERR_NOGDI:
		strcpy(text, "DDERR_NOGDI");
		strcat(text, ": ");
		strcat(text, "There is no GDI present.");
		break;
	case DDERR_NOMIRRORHW:
		strcpy(text, "DDERR_NOMIRRORHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because no mirroring hardware is present or available.");
		break;
	case DDERR_NOTFOUND:
		strcpy(text, "DDERR_NOTFOUND");
		strcat(text, ": ");
		strcat(text, "Requested item was not found.");
		break;
	case DDERR_NOOVERLAYHW:
		strcpy(text, "DDERR_NOOVERLAYHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no overlay hardware present or available.");
		break;
	case DDERR_OVERLAPPINGRECTS:
		strcpy(text, "DDERR_OVERLAPPINGRECTS");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because the source and destination rectangles are on the same surface "
			"and overlap each other."
		);
		break;
	case DDERR_NORASTEROPHW:
		strcpy(text, "DDERR_NORASTEROPHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no appropriate raster op hardware present or "
			"available."
		);
		break;
	case DDERR_NOROTATIONHW:
		strcpy(text, "DDERR_NOROTATIONHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no rotation hardware present or available.");
		break;
	case DDERR_NOSTRETCHHW:
		strcpy(text, "DDERR_NOSTRETCHHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no hardware support for stretching.");
		break;
	case DDERR_NOT4BITCOLOR:
		strcpy(text, "DDERR_NOT4BITCOLOR");
		strcat(text, ": ");
		strcat(
			text,
			"DirectDrawSurface is not in 4 bit color palette and the requested operation requires 4 bit color palette."
		);
		break;
	case DDERR_NOT4BITCOLORINDEX:
		strcpy(text, "DDERR_NOT4BITCOLORINDEX");
		strcat(text, ": ");
		strcat(
			text,
			"DirectDrawSurface is not in 4 bit color index palette and the requested operation requires 4 bit color "
			"index palette."
		);
		break;
	case DDERR_NOT8BITCOLOR:
		strcpy(text, "DDERR_NOT8BITCOLOR");
		strcat(text, ": ");
		strcat(text, "DirectDraw Surface is not in 8 bit color mode and the requested operation requires 8 bit color.");
		break;
	case DDERR_NOTEXTUREHW:
		strcpy(text, "DDERR_NOTEXTUREHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no texture mapping hardware present or available."
		);
		break;
	case DDERR_NOVSYNCHW:
		strcpy(text, "DDERR_NOVSYNCHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no hardware support for vertical blank synchronized "
			"operations."
		);
		break;
	case DDERR_NOZBUFFERHW:
		strcpy(text, "DDERR_NOZBUFFERHW");
		strcat(text, ": ");
		strcat(text, "Operation could not be carried out because there is no hardware support for zbuffer blting.");
		break;
	case DDERR_NOZOVERLAYHW:
		strcpy(text, "DDERR_NOZOVERLAYHW");
		strcat(text, ": ");
		strcat(
			text,
			"Overlay surfaces could not be z layered based on their BltOrder because the hardware does not support z "
			"layering of overlays."
		);
		break;
	case DDERR_OUTOFCAPS:
		strcpy(text, "DDERR_OUTOFCAPS");
		strcat(text, ": ");
		strcat(text, "The hardware needed for the requested operation has already been allocated.");
		break;
	case DDERR_OUTOFVIDEOMEMORY:
		strcpy(text, "DDERR_OUTOFVIDEOMEMORY");
		strcat(text, ": ");
		strcat(text, "DirectDraw does not have enough video memory to perform the operation.");
		break;
	case DDERR_OVERLAYCANTCLIP:
		strcpy(text, "DDERR_OVERLAYCANTCLIP");
		strcat(text, ": ");
		strcat(text, "Hardware does not support clipped overlays.");
		break;
	case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
		strcpy(text, "DDERR_OVERLAYCOLORKEYONLYONEACTIVE");
		strcat(text, ": ");
		strcat(text, "Can only have ony color key active at one time for overlays.");
		break;
	case DDERR_PALETTEBUSY:
		strcpy(text, "DDERR_PALETTEBUSY");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this palette is being refused because the palette is already locked by another thread."
		);
		break;
	case DDERR_COLORKEYNOTSET:
		strcpy(text, "DDERR_COLORKEYNOTSET");
		strcat(text, ": ");
		strcat(text, "No src color key specified for this operation.");
		break;
	case DDERR_SURFACEALREADYATTACHED:
		strcpy(text, "DDERR_SURFACEALREADYATTACHED");
		strcat(text, ": ");
		strcat(text, "This surface is already attached to the surface it is being attached to.");
		break;
	case DDERR_SURFACEALREADYDEPENDENT:
		strcpy(text, "DDERR_SURFACEALREADYDEPENDENT");
		strcat(text, ": ");
		strcat(text, "This surface is already a dependency of the surface it is being made a dependency of.");
		break;
	case DDERR_SURFACEBUSY:
		strcpy(text, "DDERR_SURFACEBUSY");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this surface is being refused because the surface is already locked by another thread."
		);
		break;
	case DDERR_CANTLOCKSURFACE:
		strcpy(text, "DDERR_CANTLOCKSURFACE");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this surface is being refused because no driver exists which can supply a pointer to the "
			"surface (No DCI-provider or optimized surface)."
		);
		break;
	case DDERR_SURFACEISOBSCURED:
		strcpy(text, "DDERR_SURFACEISOBSCURED");
		strcat(text, ": ");
		strcat(text, "Access to Surface refused because Surface is obscured.");
		break;
	case DDERR_SURFACELOST:
		strcpy(text, "DDERR_SURFACELOST");
		strcat(text, ": ");
		strcat(
			text,
			"Access to this surface is being refused because the surface is gone. The DIRECTDRAWSURFACE object "
			"representing this surface should have Restore called on it."
		);
		break;
	case DDERR_SURFACENOTATTACHED:
		strcpy(text, "DDERR_SURFACENOTATTACHED");
		strcat(text, ": ");
		strcat(text, "The requested surface is not attached.");
		break;
	case DDERR_TOOBIGHEIGHT:
		strcpy(text, "DDERR_TOOBIGHEIGHT");
		strcat(text, ": ");
		strcat(text, "Height requested by DirectDraw is too large.");
		break;
	case DDERR_TOOBIGSIZE:
		strcpy(text, "DDERR_TOOBIGSIZE");
		strcat(text, ": ");
		strcat(text, "Size requested by DirectDraw is too large --  The individual height and width are OK.");
		break;
	case DDERR_TOOBIGWIDTH:
		strcpy(text, "DDERR_TOOBIGWIDTH");
		strcat(text, ": ");
		strcat(text, "Width requested by DirectDraw is too large.");
		break;
	case DDERR_UNSUPPORTEDFORMAT:
		strcpy(text, "DDERR_UNSUPPORTEDFORMAT");
		strcat(text, ": ");
		strcat(text, "FOURCC format requested is unsupported by DirectDraw.");
		break;
	case DDERR_UNSUPPORTEDMASK:
		strcpy(text, "DDERR_UNSUPPORTEDMASK");
		strcat(text, ": ");
		strcat(text, "Bitmask in the pixel format requested is unsupported by DirectDraw.");
		break;
	case DDERR_INVALIDSTREAM:
		strcpy(text, "DDERR_INVALIDSTREAM");
		strcat(text, ": ");
		strcat(text, "The specified stream contains invalid data.");
		break;
	case DDERR_VERTICALBLANKINPROGRESS:
		strcpy(text, "DDERR_VERTICALBLANKINPROGRESS");
		strcat(text, ": ");
		strcat(text, "Vertical blank is in progress.");
		break;
	case DDERR_WASSTILLDRAWING:
		strcpy(text, "DDERR_WASSTILLDRAWING");
		strcat(text, ": ");
		strcat(
			text,
			"Informs DirectDraw that the previous Blt which is transfering information to or from this Surface is "
			"incomplete."
		);
		break;
	case DDERR_XALIGN:
		strcpy(text, "DDERR_XALIGN");
		strcat(text, ": ");
		strcat(text, "Rectangle provided was not horizontally aligned on reqd. boundary.");
		break;
	case DDERR_INVALIDDIRECTDRAWGUID:
		strcpy(text, "DDERR_INVALIDDIRECTDRAWGUID");
		strcat(text, ": ");
		strcat(text, "The GUID passed to DirectDrawCreate is not a valid DirectDraw driver identifier.");
		break;
	case DDERR_DIRECTDRAWALREADYCREATED:
		strcpy(text, "DDERR_DIRECTDRAWALREADYCREATED");
		strcat(text, ": ");
		strcat(text, "A DirectDraw object representing this driver has already been created for this process.");
		break;
	case DDERR_NODIRECTDRAWHW:
		strcpy(text, "DDERR_NODIRECTDRAWHW");
		strcat(text, ": ");
		strcat(
			text,
			"A hardware only DirectDraw object creation was attempted but the driver did not support any hardware."
		);
		break;
	case DDERR_PRIMARYSURFACEALREADYEXISTS:
		strcpy(text, "DDERR_PRIMARYSURFACEALREADYEXISTS");
		strcat(text, ": ");
		strcat(text, "This process already has created a primary surface.");
		break;
	case DDERR_NOEMULATION:
		strcpy(text, "DDERR_NOEMULATION");
		strcat(text, ": ");
		strcat(text, "Software emulation not available.");
		break;
	case DDERR_REGIONTOOSMALL:
		strcpy(text, "DDERR_REGIONTOOSMALL");
		strcat(text, ": ");
		strcat(text, "Region passed to Clipper::GetClipList is too small.");
		break;
	case DDERR_CLIPPERISUSINGHWND:
		strcpy(text, "DDERR_CLIPPERISUSINGHWND");
		strcat(text, ": ");
		strcat(text, "An attempt was made to set a clip list for a clipper object that is already monitoring an hwnd.");
		break;
	case DDERR_NOCLIPPERATTACHED:
		strcpy(text, "DDERR_NOCLIPPERATTACHED");
		strcat(text, ": ");
		strcat(text, "No clipper object attached to surface object.");
		break;
	case DDERR_NOHWND:
		strcpy(text, "DDERR_NOHWND");
		strcat(text, ": ");
		strcat(
			text,
			"Clipper notification requires an HWND or no HWND has previously been set as the CooperativeLevel HWND."
		);
		break;
	case DDERR_HWNDSUBCLASSED:
		strcpy(text, "DDERR_HWNDSUBCLASSED");
		strcat(text, ": ");
		strcat(
			text,
			"HWND used by DirectDraw CooperativeLevel has been subclassed, this prevents DirectDraw from restoring "
			"state."
		);
		break;
	case DDERR_HWNDALREADYSET:
		strcpy(text, "DDERR_HWNDALREADYSET");
		strcat(text, ": ");
		strcat(
			text,
			"The CooperativeLevel HWND has already been set. It can not be reset while the process has surfaces or "
			"palettes created."
		);
		break;
	case DDERR_NOPALETTEATTACHED:
		strcpy(text, "DDERR_NOPALETTEATTACHED");
		strcat(text, ": ");
		strcat(text, "No palette object attached to this surface.");
		break;
	case DDERR_NOPALETTEHW:
		strcpy(text, "DDERR_NOPALETTEHW");
		strcat(text, ": ");
		strcat(text, "No hardware support for 16 or 256 color palettes.");
		break;
	case DDERR_BLTFASTCANTCLIP:
		strcpy(text, "DDERR_BLTFASTCANTCLIP");
		strcat(text, ": ");
		strcat(text, "Cannot BltFast if a clipper object is attached to the source surface.");
		break;
	case DDERR_NOBLTHW:
		strcpy(text, "DDERR_NOBLTHW");
		strcat(text, ": ");
		strcat(text, "No blter.");
		break;
	case DDERR_NODDROPSHW:
		strcpy(text, "DDERR_NODDROPSHW");
		strcat(text, ": ");
		strcat(text, "No DirectDraw ROP hardware.");
		break;
	case DDERR_OVERLAYNOTVISIBLE:
		strcpy(text, "DDERR_OVERLAYNOTVISIBLE");
		strcat(text, ": ");
		strcat(text, "Overlay is not visible (GetOverlayPosition).");
		break;
	case DDERR_NOOVERLAYDEST:
		strcpy(text, "DDERR_NOOVERLAYDEST");
		strcat(text, ": ");
		strcat(text, "Overlay has no destination (No UpdateOverlay).");
		break;
	case DDERR_INVALIDPOSITION:
		strcpy(text, "DDERR_INVALIDPOSITION");
		strcat(text, ": ");
		strcat(text, "Overlay has invalid position.");
		break;
	case DDERR_NOTAOVERLAYSURFACE:
		strcpy(text, "DDERR_NOTAOVERLAYSURFACE");
		strcat(text, ": ");
		strcat(text, "Overlay member called for a non-overlay surface.");
		break;
	case DDERR_EXCLUSIVEMODEALREADYSET:
		strcpy(text, "DDERR_EXCLUSIVEMODEALREADYSET");
		strcat(text, ": ");
		strcat(text, "An attempt was made to set the cooperative level when it was already set to exclusive.");
		break;
	case DDERR_NOTFLIPPABLE:
		strcpy(text, "DDERR_NOTFLIPPABLE");
		strcat(text, ": ");
		strcat(text, "An attempt has been made to flip a surface that is not flippable.");
		break;
	case DDERR_CANTDUPLICATE:
		strcpy(text, "DDERR_CANTDUPLICATE");
		strcat(text, ": ");
		strcat(text, "Can't duplicate primary & 3D surfaces, or surfaces that are implicitly created.");
		break;
	case DDERR_NOTLOCKED:
		strcpy(text, "DDERR_NOTLOCKED");
		strcat(text, ": ");
		strcat(
			text,
			"Surface was not locked.  An attempt to unlock a surface that was not locked at all, or by this process, "
			"has been attempted."
		);
		break;
	case DDERR_CANTCREATEDC:
		strcpy(text, "DDERR_CANTCREATEDC");
		strcat(text, ": ");
		strcat(
			text,
			"Windows can not create any more DCs, or a DC was requested for a palette-indexed surface with an unset "
			"palette."
		);
		break;
	case DDERR_NODC:
		strcpy(text, "DDERR_NODC");
		strcat(text, ": ");
		strcat(text, "No DC was ever created for this surface.");
		break;
	case DDERR_WRONGMODE:
		strcpy(text, "DDERR_WRONGMODE");
		strcat(text, ": ");
		strcat(text, "This surface can not be restored because it was created in a different mode.");
		break;
	case DDERR_IMPLICITLYCREATED:
		strcpy(text, "DDERR_IMPLICITLYCREATED");
		strcat(text, ": ");
		strcat(text, "This surface can not be restored because it is an implicitly created surface.");
		break;
	case DDERR_NOTPALETTIZED:
		strcpy(text, "DDERR_NOTPALETTIZED");
		strcat(text, ": ");
		strcat(text, "The surface being used is not a palette-based surface.");
		break;
	case DDERR_UNSUPPORTEDMODE:
		strcpy(text, "DDERR_UNSUPPORTEDMODE");
		strcat(text, ": ");
		strcat(text, "The display is currently in an unsupported mode.");
		break;
	case DDERR_NOMIPMAPHW:
		strcpy(text, "DDERR_NOMIPMAPHW");
		strcat(text, ": ");
		strcat(
			text,
			"Operation could not be carried out because there is no mip-map texture mapping hardware present or "
			"available."
		);
		break;
	case DDERR_INVALIDSURFACETYPE:
		strcpy(text, "DDERR_INVALIDSURFACETYPE");
		strcat(text, ": ");
		strcat(text, "The requested action could not be performed because the surface was of the wrong type.");
		break;
	case DDERR_NOOPTIMIZEHW:
		strcpy(text, "DDERR_NOOPTIMIZEHW");
		strcat(text, ": ");
		strcat(text, "Device does not support optimized surfaces, therefore no video memory optimized surfaces.");
		break;
	case DDERR_NOTLOADED:
		strcpy(text, "DDERR_NOTLOADED");
		strcat(text, ": ");
		strcat(text, "Surface is an optimized surface, but has not yet been allocated any memory.");
		break;
	case DDERR_NOFOCUSWINDOW:
		strcpy(text, "DDERR_NOFOCUSWINDOW");
		strcat(text, ": ");
		strcat(text, "Attempt was made to create or set a device window without first setting the focus window.");
		break;
	case DDERR_DCALREADYCREATED:
		strcpy(text, "DDERR_DCALREADYCREATED");
		strcat(text, ": ");
		strcat(text, "A DC has already been returned for this surface. Only one DC can be retrieved per surface.");
		break;
	case DDERR_NONONLOCALVIDMEM:
		strcpy(text, "DDERR_NONONLOCALVIDMEM");
		strcat(text, ": ");
		strcat(
			text,
			"An attempt was made to allocate non-local video memory from a device that does not support non-local "
			"video memory."
		);
		break;
	case DDERR_CANTPAGELOCK:
		strcpy(text, "DDERR_CANTPAGELOCK");
		strcat(text, ": ");
		strcat(text, "The attempt to page lock a surface failed.");
		break;
	case DDERR_CANTPAGEUNLOCK:
		strcpy(text, "DDERR_CANTPAGEUNLOCK");
		strcat(text, ": ");
		strcat(text, "The attempt to page unlock a surface failed.");
		break;
	case DDERR_NOTPAGELOCKED:
		strcpy(text, "DDERR_NOTPAGELOCKED");
		strcat(text, ": ");
		strcat(text, "An attempt was made to page unlock a surface with no outstanding page locks.");
		break;
	case DDERR_MOREDATA:
		strcpy(text, "DDERR_MOREDATA");
		strcat(text, ": ");
		strcat(text, "There is more data available than the specified buffer size could hold.");
		break;
	case DDERR_EXPIRED:
		strcpy(text, "DDERR_EXPIRED");
		strcat(text, ": ");
		strcat(text, "The data has expired and is therefore no longer valid.");
		break;
	case DDERR_VIDEONOTACTIVE:
		strcpy(text, "DDERR_VIDEONOTACTIVE");
		strcat(text, ": ");
		strcat(text, "The video port is not active.");
		break;
	case DDERR_DEVICEDOESNTOWNSURFACE:
		strcpy(text, "DDERR_DEVICEDOESNTOWNSURFACE");
		strcat(text, ": ");
		strcat(
			text,
			"Surfaces created by one direct draw device cannot be used directly by another direct draw device."
		);
		break;
	/* These codes have no text. The native compare tree has one case per code. */
	/* NOLINTBEGIN(bugprone-branch-clone) */
	case D3DERR_BADMAJORVERSION:
		return;
	case D3DERR_BADMINORVERSION:
		return;
	case D3DERR_INVALID_DEVICE:
		return;
	case D3DERR_INITFAILED:
		return;
	case D3DERR_DEVICEAGGREGATED:
		return;
	case D3DERR_EXECUTE_CREATE_FAILED:
		return;
	case D3DERR_EXECUTE_DESTROY_FAILED:
		return;
	case D3DERR_EXECUTE_LOCK_FAILED:
		return;
	case D3DERR_EXECUTE_UNLOCK_FAILED:
		return;
	case D3DERR_EXECUTE_LOCKED:
		return;
	case D3DERR_EXECUTE_NOT_LOCKED:
		return;
	case D3DERR_EXECUTE_FAILED:
		return;
	case D3DERR_EXECUTE_CLIPPED_FAILED:
		return;
	case D3DERR_TEXTURE_NO_SUPPORT:
		return;
	case D3DERR_TEXTURE_CREATE_FAILED:
		return;
	case D3DERR_TEXTURE_DESTROY_FAILED:
		return;
	case D3DERR_TEXTURE_LOCK_FAILED:
		return;
	case D3DERR_TEXTURE_UNLOCK_FAILED:
		return;
	case D3DERR_TEXTURE_LOAD_FAILED:
		return;
	case D3DERR_TEXTURE_SWAP_FAILED:
		return;
	case D3DERR_TEXTURE_LOCKED:
		return;
	case D3DERR_TEXTURE_NOT_LOCKED:
		return;
	case D3DERR_TEXTURE_GETSURF_FAILED:
		return;
	case D3DERR_MATRIX_CREATE_FAILED:
		return;
	case D3DERR_MATRIX_DESTROY_FAILED:
		return;
	case D3DERR_MATRIX_SETDATA_FAILED:
		return;
	case D3DERR_MATRIX_GETDATA_FAILED:
		return;
	case D3DERR_SETVIEWPORTDATA_FAILED:
		return;
	case D3DERR_INVALIDCURRENTVIEWPORT:
		return;
	case D3DERR_INVALIDPRIMITIVETYPE:
		return;
	case D3DERR_INVALIDVERTEXTYPE:
		return;
	case D3DERR_TEXTURE_BADSIZE:
		return;
	case D3DERR_INVALIDRAMPTEXTURE:
		return;
	case D3DERR_MATERIAL_CREATE_FAILED:
		return;
	case D3DERR_MATERIAL_DESTROY_FAILED:
		return;
	case D3DERR_MATERIAL_SETDATA_FAILED:
		return;
	case D3DERR_MATERIAL_GETDATA_FAILED:
		return;
	case D3DERR_INVALIDPALETTE:
		return;
	case D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY:
		return;
	case D3DERR_ZBUFF_NEEDS_VIDEOMEMORY:
		return;
	case D3DERR_SURFACENOTINVIDMEM:
		return;
	case D3DERR_LIGHT_SET_FAILED:
		return;
	case D3DERR_LIGHTHASVIEWPORT:
		return;
	case D3DERR_LIGHTNOTINTHISVIEWPORT:
		return;
	case D3DERR_SCENE_IN_SCENE:
		return;
	case D3DERR_SCENE_NOT_IN_SCENE:
		return;
	case D3DERR_SCENE_BEGIN_FAILED:
		return;
	case D3DERR_SCENE_END_FAILED:
		return;
	case D3DERR_INBEGIN:
		return;
	case D3DERR_NOTINBEGIN:
		return;
	case D3DERR_NOVIEWPORTS:
		return;
	case D3DERR_VIEWPORTDATANOTSET:
		return;
	case D3DERR_VIEWPORTHASNODEVICE:
		return;
	case D3DERR_NOCURRENTVIEWPORT:
		return;
	case D3DERR_WRONGTEXTUREFORMAT:
		return;
	case D3DERR_UNSUPPORTEDCOLOROPERATION:
		return;
	case D3DERR_UNSUPPORTEDCOLORARG:
		return;
	case D3DERR_UNSUPPORTEDALPHAOPERATION:
		return;
	case D3DERR_UNSUPPORTEDALPHAARG:
		return;
	case D3DERR_TOOMANYOPERATIONS:
		return;
	case D3DERR_CONFLICTINGTEXTUREFILTER:
		return;
	case D3DERR_UNSUPPORTEDFACTORVALUE:
		return;
	case D3DERR_CONFLICTINGRENDERSTATE:
		return;
	case D3DERR_UNSUPPORTEDTEXTUREFILTER:
		return;
	case D3DERR_CONFLICTINGTEXTUREPALETTE:
		return;
	case D3DERR_DRIVERINTERNALERROR:
		return;
	case D3DERR_NOTFOUND:
		return;
	case D3DERR_MOREDATA:
		return;
	case D3DERR_DEVICELOST:
		return;
	case D3DERR_DEVICENOTRESET:
		return;
	case D3DERR_NOTAVAILABLE:
		return;
	case D3DERR_INVALIDDEVICE:
		return;
	case D3DERR_INVALIDCALL:
		return;
	case D3DERR_DRIVERINVALIDCALL:
		return;
		/* NOLINTEND(bugprone-branch-clone) */
	}
}
