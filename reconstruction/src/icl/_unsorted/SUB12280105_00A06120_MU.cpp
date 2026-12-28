// flags: icl
// Origin: Gimex, the EA image library that is linked into the game; this part follows giflib (names inferred).
// gen1: Gimex GIF handler (giflib 2.x/3.x style EGif*/DGif* adapted to EA streams); structs reconstructed.
#include <string.h>
typedef unsigned int u32_00A06120;
typedef struct GifPriv_00A06120 {
	u32_00A06120 Flags; int f1; int BitsPerPixel, ClearCode, EOFCode, RunningCode, RunningBits, MaxCode1, CrntCode,
		CrntShiftState; u32_00A06120 CrntShiftDWord; int PixelCount; void *File; unsigned char Buf[256];
	void *Hash; unsigned char CodeMask[9]; char pad2[3];
} GifPriv_00A06120;
typedef struct GifFile_00A06120 {
	int SWidth, SHeight, SColorRes, SBpp, SBg; int ImgLeft, ImgTop, ImgW, ImgH, ImgInterlace, ImgBpp; int i11, i12, i13, i14;
	void *ColorMap; void *ImgColorMap; int i17; GifPriv_00A06120 *Private;
} GifFile_00A06120;
extern "C" {
void *__stdcall gen1_Alloc_90CD3D_00A06120(int n);
int __stdcall gen1_Wr_90CD8C_00A06120(void *h, const void *buf, int n);
}
int gen1_A060B0_00A06120(void *h);
int gen1_A06660_00A06120(int v, void *h);
#pragma code_seg(".text$00A06120")
int gen1_A06120_00A06120(GifFile_00A06120 *f, int w, int h, int res, int bg, int bpp, unsigned char *cmap)
{
	GifPriv_00A06120 *p = f->Private;
	unsigned char buf[3];
	int n, i;
	if ((p->Flags & 2) != 0) return 0;
	if ((p->Flags & 1) == 0) goto fail;
	f->SWidth = w;
	f->SHeight = h;
	f->SColorRes = res;
	f->SBpp = bpp;
	f->SBg = bg;
	if (cmap != 0) {
		n = (1 << bpp) * 3;
		f->ColorMap = gen1_Alloc_90CD3D_00A06120(n);
		memcpy(f->ColorMap, cmap, n);
	}
	gen1_A06660_00A06120(w, p->File);
	gen1_A06660_00A06120(h, p->File);
	buf[0] = (cmap ? 0x80 : 0) | ((res - 1) << 4) | (bpp - 1);
	buf[1] = (unsigned char)bg;
	buf[2] = 0;
	gen1_Wr_90CD8C_00A06120(p->File, buf, 3);
	if (cmap != 0) {
		for (i = 0; i < (1 << bpp); i++) {
			buf[0] = cmap[i * 3]; buf[1] = cmap[i * 3 + 1]; buf[2] = cmap[i * 3 + 2];
			if (gen1_Wr_90CD8C_00A06120(p->File, buf, 3) == 0) return 0;
		}
	}
	if (gen1_A060B0_00A06120(p->File) == 0) return 0;
	p->Flags |= 2;
	return 1;
fail:
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
