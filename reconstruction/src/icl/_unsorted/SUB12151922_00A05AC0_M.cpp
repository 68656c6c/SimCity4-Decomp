// flags: icl
// gen1: Gimex JP2 (JPeg2000 via external jp2enc/jp2dec) handler, typed with EAC gimex.h (v3.46) structs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#define GMAKEID(a,b,c,d) (((int)(a)<<24)|((int)(b)<<16)|((int)(c)<<8)|(int)(d))
typedef struct {
	int signature, size, version;
	unsigned int canimport : 1, canexport : 1, importpacked : 2, exportpacked : 2, import8 : 1, export8 : 1,
		import32 : 1, export32 : 1, multiframe : 1, multifile : 1, multisize : 1, framebuffer : 1, external : 1,
		usesfile : 1, globalpalette : 1, greyscale : 1, startcolour : 1, dotsubtype : 1, resizable : 1,
		reserved2 : 1, reserved3 : 1, importstream : 1, exportstream : 1, movie : 1, mipmap : 1, font : 1,
		obsolete : 1, file64 : 1, firstextension : 1, pad : 1;
	int maxcolours, maxframename, defaultquality;
	int mactype[8];
	char extensions[8][8];
	char authorstr[32], versionstr[8], shorttypestr[8], wordtypestr[16], longtypestr[32];
	unsigned int maxalphabits : 8, maxredbits : 8, maxgreenbits : 8, maxbluebits : 8;
	unsigned int maxwidth, maxheight, alignwidth, alignheight, pad2[4];
} GABOUT;
static __inline unsigned int ggetm(const void *src, int bytes)
{
	if (bytes == 1)
		return (unsigned int) *(const unsigned char *) src;
	else if (bytes == 2)
		return (((unsigned int) *(const unsigned char *) src) << 8) | (((unsigned int) *((const unsigned char *) src + 1)));
	else if (bytes == 4)
		return (((unsigned int) *(const unsigned char *) src) << 24) | (((unsigned int) *((const unsigned char *) src + 1)) << 16) | (((unsigned int) *((const unsigned char *) src + 2)) << 8) | (((unsigned int) *((const unsigned char *) src + 3)));
	else if (bytes == 3)
		return (((unsigned int) *(const unsigned char *) src) << 16) | (((unsigned int) *((const unsigned char *) src + 1)) << 8) | (((unsigned int) *((const unsigned char *) src + 2)));
	return 0;
}
extern "C" {
void *__stdcall gen1_Alloc_90CD3D(int n);
}
extern int gen1_jp2state;      // 0xBAE260
extern char *gen1_jp2enc;      // 0xB1AF98
extern char *gen1_jp2dec;      // 0xB1AF94
extern char gen1_jp2encbuf[];  // 0xBADE60
extern char gen1_jp2decbuf[];  // 0xBAE060
#pragma code_seg(".text$00A05AC0")
GABOUT *__stdcall gen1_A05AC0(void)
{
	GABOUT *a = (GABOUT *)gen1_Alloc_90CD3D(sizeof(GABOUT));
	if (a) {
		char path[512];
		memset(a, 0, sizeof(GABOUT));
		a->signature = GMAKEID('.', 'J', 'P', '2');
		a->size = sizeof(GABOUT);
		a->version = 345;
		a->canimport = 1;
		a->canexport = 1;
		a->importpacked = 1;
		a->exportpacked = 1;
		a->import8 = 0;
		a->export8 = 0;
		a->import32 = 1;
		a->export32 = 1;
		a->multiframe = 0;
		a->multifile = 0;
		a->multisize = 1;
		a->framebuffer = 1;
		a->external = 1;
		a->usesfile = 1;
		a->maxframename = 0;
		a->defaultquality = 75;
		a->mactype[0] = GMAKEID('.', 'J', 'P', '2');
		strcpy(a->extensions[0], ".jp2");
		strcpy(a->authorstr, "Frank Barchard");
		strcpy(a->versionstr, "1.04");
		strcpy(a->shorttypestr, "JP2");
		strcpy(a->wordtypestr, "JPeg2000");
		strcpy(a->longtypestr, "JPeg2000");
		if (gen1_jp2state == 0) {
			gen1_jp2state = 1;
			if (SearchPathA(0, "jp2enc.exe", 0, 0x200, path, 0) == 0) {
				gen1_jp2state = -1;
			} else {
				sprintf(gen1_jp2encbuf, "\"%s\"", path);
				gen1_jp2enc = gen1_jp2encbuf;
			}
			if (SearchPathA(0, "jp2dec.exe", 0, 0x200, path, 0) == 0) {
				gen1_jp2state = -1;
			} else {
				sprintf(gen1_jp2decbuf, "\"%s\"", path);
				gen1_jp2dec = gen1_jp2decbuf;
			}
		}
		if (gen1_jp2state < 0) {
			a->canimport = 0;
			a->importpacked = 0;
			a->import8 = 0;
			a->import32 = 0;
			a->canexport = 0;
			a->exportpacked = 0;
			a->export8 = 0;
			a->export32 = 0;
		}
	}
	return a;
}
#pragma code_seg()
// submitted: noratheexplora
// fixes-bug: when jp2enc/jp2dec are missing the best draft cleared only canimport/canexport; the original clears all import/export capability bits (importpacked, import8, import32 and the export ones too)
