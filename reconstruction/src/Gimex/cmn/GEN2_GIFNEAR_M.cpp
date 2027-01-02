// flags: icl
// gen1: Gimex GIF handler (giflib 2.x/3.x style EGif*/DGif* adapted to EA streams); structs reconstructed.
#include <string.h>
typedef unsigned int u32;
typedef struct GifPriv {
	u32 Flags; int f1; int BitsPerPixel, ClearCode, EOFCode, RunningCode, RunningBits, MaxCode1, CrntCode,
		CrntShiftState; u32 CrntShiftDWord; int PixelCount; void *File; unsigned char Buf[256];
	void *Hash; unsigned char CodeMask[9]; char unknown_0x141[3];
} GifPriv;
typedef struct GifFile {
	int SWidth, SHeight, SColorRes, SBpp, SBg; int ImgLeft, ImgTop, ImgW, ImgH, ImgInterlace, ImgBpp; int i11, i12, i13, i14;
	void *ColorMap; void *ImgColorMap; int i17; GifPriv *Private;
} GifFile;
int gen1_A067B0(GifFile *f, unsigned char *line, int len);
#pragma pack(push, 1)
#pragma pack(pop)
#pragma code_seg(".text$00A064B0")
int gen1_A064B0(GifFile *f, unsigned char *line, int len)
{
	GifPriv *p = f->Private;
	do {
		if ((p->Flags & 1) == 0) break;
		if (len == 0) len = f->ImgW;
		int left = p->PixelCount;
		p->PixelCount = left - len;
		if (left - len < 0) break;
		unsigned char mask = p->CodeMask[p->BitsPerPixel];
		for (int i = 0; i < len; i++) line[i] &= mask;
		return gen1_A067B0(f, line, len);
	} while (0);
	return 0;
}

