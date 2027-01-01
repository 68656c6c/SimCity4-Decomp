#ifndef SC4_EAMAD_H
#define SC4_EAMAD_H
// Decoder of Electronic Arts' MAD video codec (FFmpeg: "eamad"), 0x823F78-0x825B58, built with Intel C++ (icl /Od).
// All names here are ours, not the developers'. See docs/gimex_build.md, "Intel C++ outside this region".

namespace nEAMad
{
	// bit reader
	extern unsigned short *gBitStream;        // 0x00BB8AE0
	extern unsigned int gBitBuffer;           // 0x00BB8AE4, next bits from the top
	extern int gBitCount;                     // 0x00BB8AE8

	// tables
	extern int gTablesBuilt;                  // 0x00B50120
	extern int gDefaultIntraMatrix[64];       // 0x00B104A0, MPEG-1
	extern int gAanScales[64];                // 0x00BBD080
	extern double gAanScaleUnit;              // 0x00BBD000, 2^-16
	extern int gZigZag[];                     // 0x00BBD180
	extern int gVlcCodes1[];                  // 0x00B0FEA0, source of the coefficient tables
	extern int gVlcCodes2[];                  // 0x00B0F6A0
	extern int gVlcTable[];                   // 0x00BB8C00, by the next 9 bits
	extern int gVlcTableAfter9[];             // 0x00BB9400
	extern int gVlcTableAfter6[];             // 0x00BB9800
	extern int gMotionVlcTable[];             // 0x00BB9C00, by the next 6 bits
	extern unsigned char gClampTable[256];    // 0x00BB8B00

	// frame and macroblock state
	extern int gHasMotion;                    // 0x00B50124
	extern int gQuantScale[64];               // 0x00BB89E0
	extern int gBlock[64];                    // 0x00BB88E0, coefficients of one 8x8 block
	extern int gIdctTemp[64];                 // 0x00B50740
	extern int gLumaPixels[256];              // 0x00B50140
	extern int gCbPixels[64];                 // 0x00B50540
	extern int gCrPixels[64];                 // 0x00B50640

	void BuildTables();                                                                      // 0x00823F78
	int ReadMotion();                                                                        // 0x00824388
	void FillBlock(int *out, int stride);                                                    // 0x008243B8
	void CompensateLuma(int previous, int halfPixel, int stride, int out, int add);          // 0x00824448
	void CompensateChroma(int previous, int offset, int stride, int out, int add);           // 0x008245E8
	void StartFrame(unsigned short *bits, int hasMotion, int quantizer);                     // 0x008246C8
	void DecodeMacroblock(int *previous, int *current, int width);                           // 0x008247E8
	void IdctPass1(int *in, int *out);                                                       // 0x00824F08
	void IdctPass2(int *in, int *out);                                                       // 0x00825228
	void InverseDct(int *out, int stride);                                                   // 0x008254A8
	void SkipBits(int count);                                                                // 0x00825688
	int DecodeBlock();                                                                       // 0x008256E8
	void PackPixels(int *luma, int *chroma, int *out);                                       // 0x00825888
}

#endif
