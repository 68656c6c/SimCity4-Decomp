// flags: icl
// Gimex cmn\bmpwrite.cpp: writes one frame as a BMP file.
struct ARGB_00A0B740 { unsigned char b, g, r, a; };
struct GINFO_00A0B740 {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB_00A0B740 colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};
struct GINSTANCE_00A0B740 { int signature, size, frames, framenum; void *gstream; void *gref; };

#pragma pack(push, 1)
struct BMPHEADER_00A0B740 {
	char id[2];
	int filesize;
	short reserved1, reserved2;
	int offset;
	int headersize;
	int width, height;
	short planes, bpp;
	int compression, imagesize, xpelspermeter, ypelspermeter, coloursused, coloursimportant;
	int redmask, greenmask, bluemask, alphamask;
	int colourspace;
	int endpoints[9];
	int redgamma, greengamma, bluegamma;
};
#pragma pack(pop)

#define MIN_00A0B740(a, b) ((a) < (b) ? (a) : (b))

extern "C" void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)

void *__stdcall Gimex_Alloc_90CD3D_00A0B740(int size);
bool __stdcall Gimex_Free_90CD4A_00A0B740(void *block);
int __stdcall Gimex_Write_90CD8C_00A0B740(void *stream, const void *data, int size);
int BMP_PackRow_A0B270_00A0B740(const unsigned char *src, unsigned char *dst, int width, int bpp, int subtype, int packed,
	int alphabits, int redbits, int greenbits, int bluebits);

// Sets header size, compression, bits per channel and channel masks from the subtype (2 = Windows 95 header, 3 = bit fields). Always returns 1.
// Inferred: the binary has this code inside BMP_write. The constant result fits the code of the first row loop, which tests rowbuf only.
__forceinline int ChooseFormat_00A0B740(BMPHEADER_00A0B740 &header, const GINFO_00A0B740 *info, int subtype, int &bpp, int &headersize, int &masksize,
	int &packed, int &compression, int &alphabits, int &redbits, int &greenbits, int &bluebits)
{
	int alphamask, redmask, greenmask, bluemask;
	headersize = 40;
	masksize = 0;
	packed = 0;
	compression = 0;
	memset(&header, 0, sizeof(header));
	alphabits = info->alphabits;
	redbits = info->redbits;
	greenbits = info->greenbits;
	bluebits = info->bluebits;
	if (subtype == 2) {
		headersize = 108;
		if (alphabits == 0) {
			if (bpp == 16 && redbits <= 5 && bluebits <= 5 && greenbits <= 6) {
				compression = 3;
				bluebits = 5;
				redbits = 5;
				if (greenbits <= 5) {
					greenbits = 5;
					alphabits = 1;
					header.redmask = 0x7c00;
					header.greenmask = 0x3e0;
					header.bluemask = 0x1f;
					header.alphamask = 0;
				}
				else {
					greenbits = 6;
					alphabits = 0;
					header.redmask = 0xf800;
					header.greenmask = 0x7e0;
					header.bluemask = 0x1f;
					header.alphamask = 0;
				}
			}
			else if (bpp == 24) {
				greenbits = 8;
				bluebits = 8;
				redbits = 8;
				alphabits = 0;
				header.redmask = 0xff0000;
				header.greenmask = 0xff00;
				header.bluemask = 0xff;
				header.alphamask = 0;
			}
		}
		else if (bpp > 8) {
			bpp = 32;
			alphabits = 8;
			bluebits = 8;
			greenbits = 8;
			redbits = 8;
			header.redmask = 0xff0000;
			header.greenmask = 0xff00;
			header.bluemask = 0xff;
			header.alphamask = 0xff000000;
		}
		header.colourspace = 1;
		header.endpoints[0] = 0;
		header.endpoints[1] = 0;
		header.endpoints[2] = 0;
		header.endpoints[3] = 0;
		header.endpoints[4] = 0;
		header.endpoints[5] = 0;
		header.endpoints[6] = 0;
		header.endpoints[7] = 0;
		header.endpoints[8] = 0;
		header.redgamma = 0;
		header.greengamma = 0;
		header.bluegamma = 0;
		return 1;
	}
	if (subtype == 3) {
		compression = 3;
		masksize = 12;
		if (bpp == 16 && alphabits + redbits + greenbits + bluebits > 16) {
			bpp = 32;
		}
		alphabits = MIN_00A0B740(alphabits, 8);
		redbits = MIN_00A0B740(redbits, 8);
		greenbits = MIN_00A0B740(greenbits, 8);
		bluebits = MIN_00A0B740(bluebits, 8);
		alphamask = ((1 << alphabits) - 1) << (redbits + greenbits + bluebits);
		redmask = ((1 << redbits) - 1) << (greenbits + bluebits);
		greenmask = ((1 << greenbits) - 1) << bluebits;
		bluemask = (1 << bluebits) - 1;
		header.alphamask = alphamask;
		header.redmask = redmask;
		header.greenmask = greenmask;
		header.bluemask = bluemask;
		return 1;
	}
	if (bpp == 16) {
		bluebits = 5;
		redbits = 5;
		if (subtype != 4) {
			greenbits = 5;
			alphabits = 1;
		}
		else {
			greenbits = 6;
			alphabits = 0;
		}
	}
	else if (bpp == 32) {
		alphabits = 8;
		bluebits = 8;
		greenbits = 8;
		redbits = 8;
	}
	else if (bpp == 8) {
		if (info->packed) {
			packed = 1;
			compression = 1;
		}
	}
	return 1;
}

// Inferred: written out in BMP_write the condition gives other code.
__forceinline bool HasPalette_00A0B740(int bpp, int numcolours)
{
	return bpp <= 8 && numcolours;
}

#pragma code_seg(".text$00A0B740")
int __stdcall BMP_write_A0B740_00A0B740(GINSTANCE_00A0B740 *instance, const GINFO_00A0B740 *info, const unsigned char *image, int rowbytes)
{
	int i;
	int ok;
	BMPHEADER_00A0B740 header;
	ARGB_00A0B740 palette[256];
	int numcolours;
	int width;
	int height;
	int bpp;
	int subtype;
	int headersize;
	int masksize;
	int packed;
	int compression;
	int alphabits;
	int redbits;
	int greenbits;
	int bluebits;
	int rowsize;
	int palettesize;
	int imagesize;
	unsigned char *rowbuf;
	int size;

	ok = 1;
	numcolours = info->numcolours;
	width = info->width;
	height = info->height;
	if (info->bpp <= 8) {
		bpp = MIN_00A0B740(info->originalbpp, 8);
	}
	else {
		bpp = info->redbits + info->greenbits + info->bluebits + info->alphabits;
	}
	subtype = info->subtype;
	// codegen-only: ok is always 1 up to the first write, so the binary has no trace of the tests of ok before it (this one,
	// ok && ChooseFormat_00A0B740, the two at rowbuf). Without them two stack slots (0x498, 0x49c) change places.
	if (ok) {
		if (bpp <= 1) {
			bpp = 1;
		}
		else if (bpp <= 4) {
			bpp = 4;
		}
		else if (bpp <= 8) {
			bpp = 8;
		}
		else if (bpp <= 16) {
			bpp = 16;
		}
		else if (bpp <= 24) {
			bpp = 24;
		}
		else {
			bpp = 32;
		}
		if (bpp > 8) {
			numcolours = 0;
		}
		ok = ok && ChooseFormat_00A0B740(header, info, subtype, bpp, headersize, masksize, packed, compression,
			alphabits, redbits, greenbits, bluebits);
	}
	// rows are padded to 32 bits
	rowsize = ((bpp * width + 31) & ~31) / 8;
	palettesize = numcolours * 4;
	imagesize = 0;
	if (ok)
		rowbuf = static_cast<unsigned char *>(Gimex_Alloc_90CD3D_00A0B740(rowsize * 3 + 16));
	else
		rowbuf = 0;
	if (rowbuf && ok) {
		for (i = 0; i < height; i++) {
			rowsize = BMP_PackRow_A0B270_00A0B740(image + (height - i - 1) * rowbytes, rowbuf, width, bpp, subtype, packed,
				alphabits, redbits, greenbits, bluebits);
			imagesize += rowsize;
		}
	}
	header.id[0] = 'B';
	header.id[1] = 'M';
	header.filesize = masksize + headersize + palettesize + imagesize + 14;
	header.reserved1 = 0;
	header.reserved2 = 0;
	header.offset = masksize + headersize + palettesize + 14;
	header.headersize = headersize;
	header.width = width;
	header.height = height;
	header.planes = 1;
	header.bpp = bpp;
	header.compression = compression;
	header.imagesize = imagesize;
	header.ypelspermeter = header.xpelspermeter = static_cast<int>(info->dpi * 39.37008f + 0.5f);
	header.coloursused = numcolours;
	header.coloursimportant = 0;
	ok = Gimex_Write_90CD8C_00A0B740(instance->gstream, &header, masksize + headersize + 14);
	if (HasPalette_00A0B740(bpp, numcolours)) {
		for (i = 0; i < numcolours; i++) {
			palette[i].b = info->colourtbl[i].b;
			palette[i].g = info->colourtbl[i].g;
			palette[i].r = info->colourtbl[i].r;
			if (info->alphabits == 0) {
				palette[i].a = 255;
			}
			else {
				palette[i].a = info->colourtbl[i].a;
			}
		}
		ok = Gimex_Write_90CD8C_00A0B740(instance->gstream, palette, palettesize);
	}
	if (rowbuf) {
		// Bug of the original: rowsize is the packed size of the last row here, so if that row grew in RLE the memset overruns rowbuf.
		memset(rowbuf, 0, rowsize * 3 + 16);
		for (i = 0; i < height; i++) {
			if (!ok) {
				break;
			}
			size = BMP_PackRow_A0B270_00A0B740(image + (height - i - 1) * rowbytes, rowbuf, width, bpp, subtype, packed,
				alphabits, redbits, greenbits, bluebits);
			ok = Gimex_Write_90CD8C_00A0B740(instance->gstream, rowbuf, size);
		}
		Gimex_Free_90CD4A_00A0B740(rowbuf);
	}
	return ok;
}
#pragma code_seg()
