// flags: icl
// Origin: Gimex, the EA image library that is linked into the game; the property block follows ijl.h of the Intel JPEG Library.
// Gimex cmn\ijlread.cpp: reads the frame information of a JPEG through the Intel JPEG library.
#include <string.h>

struct ARGB_00A0F200 { unsigned char b, g, r, a; };
struct GINSTANCE_00A0F200 { int signature, size, frames, framenum; void *gstream; void *gref; };
struct GINFO_00A0F200 {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB_00A0F200 colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};

// The property block shared with the JPEG library; fields that are not identified are named after their offset.
struct IjlProperties_00A0F200 {
	int field_0x00;
	unsigned char *dibBytes;
	int dibWidth, dibHeight, dibPadBytes, dibChannels, dibColour;
	int field_0x1c, field_0x20;
	void *jpegBytes;
	int jpegSize, jpegWidth, jpegHeight, jpegChannels, jpegColour, jpegSubsampling;
	int field_0x40, field_0x44, field_0x48, field_0x4c;
	int quality;
	char pad_0x54[0x4e50 - 0x54];
	int hasDensity;
	unsigned short version;
	unsigned char densityUnits;
	unsigned short xDensity, yDensity;
	const char *comment;
	unsigned short commentSize;
	int field_0x4e64;
};

extern int (__stdcall *ijlInit_BB88CC)(IjlProperties_00A0F200 *props);
extern int (__stdcall *ijlRead_BB88D0)(IjlProperties_00A0F200 *props, int mode);
extern int (__stdcall *ijlFree_BB88D8)(IjlProperties_00A0F200 *props);
extern "C" {
void *__stdcall Gimex_Alloc_90CD3D_00A0F200(int size);
int __stdcall Gimex_Len_90CDCC_00A0F200(void *stream);
}

#pragma code_seg(".text$00A0F200")
// Returns a new description of a JPEG image that has been read into memory, or 0.
GINFO_00A0F200 *__stdcall IJL_info_00A0F200(GINSTANCE_00A0F200 *instance, int framenum)
{
	GINFO_00A0F200 *info = 0;
	int ok = 0;
	int width = 0;
	int height = 0;
	int quality = 0;
	int channels = 0;
	int density = 0;
	const char *comment = "";
	IjlProperties_00A0F200 props;

	memset(&props, 0, sizeof(props));
	if (ijlInit_BB88CC(&props) == 0) {
		props.jpegBytes = instance->gref;
		props.jpegSize = Gimex_Len_90CDCC_00A0F200(instance->gstream);
		if (ijlRead_BB88D0(&props, 1) == 0) {
			width = props.jpegWidth;
			height = props.jpegHeight;
			channels = props.jpegChannels;
			quality = props.quality;
			if (props.hasDensity && props.densityUnits)
				density = props.xDensity;
			if (props.commentSize)
				comment = props.comment;
			ok = 100;
		}
		if (ijlFree_BB88D8(&props) != 0)
			ok = 0;
	}
	if (ok) {
		info = static_cast<GINFO_00A0F200 *>(Gimex_Alloc_90CD3D_00A0F200(sizeof(GINFO_00A0F200)));
		if (info) {
			memset(info, 0, sizeof(GINFO_00A0F200));
			info->signature = 'IJPG';
			info->size = sizeof(GINFO_00A0F200);
			info->version = 345;
			info->framenum = 0;
			info->width = width;
			info->height = height;
			info->bpp = 32;
			info->originalbpp = 24;
			info->numcolours = 0;
			info->subtype = channels;
			info->packed = 1;
			info->quality = quality;
			info->alphabits = 0;
			info->redbits = 8;
			info->greenbits = 8;
			info->bluebits = 8;
			info->centerx = 0;
			info->centery = 0;
			info->defaultx = 0;
			info->defaulty = 0;
			info->numhotspots = 0;
			info->dpi = density;
			strcpy(info->comment, comment);
		}
	}
	return info;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
