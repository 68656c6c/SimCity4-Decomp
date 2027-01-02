// sc4_asm.h - the one place for inline assembly (owner's asm policy, 11 and 28 Dec 2026)
//
// A few functions of the original contain instructions that no C++ gives with the original compilers. A source
// file never writes __asm itself: it includes this header and calls a helper that is named after what it does.
// The MMX kernels of the 406 span loops stay in sc4_mmx.h, included below, so one include reaches every helper.
//
// Every helper has two forms:
//     #ifdef SC4_SUPPORTS_<NAME>  ...the original instructions...  #else  ...portable C++, same meaning...  #endif
//     SC4_SUPPORTS_X86    fld/fistp, bswap, ud2, bsf    SC4_SUPPORTS_RDTSC    cpuid, rdtsc
//     SC4_SUPPORTS_MMX    the matrix of an MPEG audio filter
//     SC4_SUPPORTS_SSE    pminsw (processor test)    SC4_SUPPORTS_3DNOW   two sample loops of the sound library
// The exact build (reconstruction/flags*.rsp and `./sc4 check`) defines the macros. A build without them gets the
// portable forms (same results, other bytes).
//
// POLICY: work/gx/asmok.txt names, for each function, the helpers it may use; `./sc4 submit` refuses any other use.
// A new helper needs the owner's approval, covers only the instructions that C++ cannot give, and is never a general
// "emit this instruction".
//
// A helper is an inline function where that keeps the bytes. The SC4_... macros below cannot be functions: they
// store into locals of the caller by name, and two of them test what the caller's last statement left in eax.
// Unused inline functions emit no code.

#ifndef SC4_ASM_H
#define SC4_ASM_H

#include "sc4_mmx.h"

#if !defined(SC4_SUPPORTS_X86) || !defined(SC4_SUPPORTS_RDTSC) || !defined(SC4_SUPPORTS_SSE)
#include <windows.h>        // for the portable forms
#include <math.h>
#endif

//------------------------------------------------------------------------------------------------------------------
// SC4_SUPPORTS_X86

#ifdef SC4_SUPPORTS_X86

// Rounds to the nearest integer, halves to the even one (a cast truncates and calls __ftol).
inline int RoundToInt(float value)
{
	int result;
	__asm
	{
		fld value
		fistp result
	}
	return result;
}

// RoundToInt with a 16-bit result: -32768 for a value that does not fit.
inline short RoundToShort(float value)
{
	short result;
	__asm
	{
		fld value
		fistp result
	}
	return result;
}

// Reverse the byte order (between little and big endian). (_byteswap_ulong keeps the value in a register; the original
// sends it through a stack slot.)
inline unsigned RZSwap32(unsigned value)
{
	__asm
	{
		mov eax, value
		bswap eax
		mov value, eax
	}
	return value;
}

#pragma warning(push)
#ifdef __INTEL_COMPILER
#pragma warning(disable: 1011)       // the result is left in eax by the instruction
#else
#pragma warning(disable: 4035)
#endif
// The same, for code that takes the result from the register: no store after the instruction (Gimex, MPEG audio).
inline unsigned RZSwap32Result(unsigned value)
{
	__asm
	{
		mov eax, value
		bswap eax
	}
}

// RoundToInt for code that takes the result from the register: it goes through a pushed slot, not through a local.
inline int RoundToIntResult(float value)
{
	__asm
	{
		fld value
		push eax
		fistp dword ptr [esp]
		pop eax
	}
}
#pragma warning(pop)

// Crashes on purpose with an illegal instruction, to test the crash handler.
inline void RaiseIllegalInstruction()
{
	__asm ud2
}

// Keeps the processor busy with 4000 bit scans (bsf) of the slowest kind, only bit 31 set, to time them.
__forceinline void RunBitScans()
{
	__asm
	{
		mov eax, 0x80000000
		mov bx, 4000
	next:
		bsf ecx, eax
		dec bx
		jne next
	}
}

#else

inline int RoundToInt(float value)
{
	if (!(value >= -2147483648.0f && value < 2147483648.0f))
		return (int)0x80000000;                 // what fistp stores for a value out of range
	double whole = floor((double)value);
	double rest = value - whole;
	int result = (int)whole;
	if (rest > 0.5 || (rest == 0.5 && (result & 1)))
		result++;
	return result;
}

inline short RoundToShort(float value)
{
	union
	{
		float value;
		unsigned bits;
		short low;
	} sample, rounded;
	sample.value = value;
	// Adding 1.5 * 2^23 leaves the integer in the low bits of the mantissa.
	rounded.value = value + 12582912.0f;
	if ((sample.bits & 0x7fffffff) >= 0x47000000)   // 32768.0f and above, infinities and NaN
		return -32768;
	return rounded.low;
}

inline unsigned RZSwap32(unsigned value)
{
	return value << 24 | (value & 0xff00) << 8 | (value >> 8 & 0xff00) | value >> 24;
}

inline unsigned RZSwap32Result(unsigned value)
{
	return RZSwap32(value);
}

inline int RoundToIntResult(float value)
{
	return RoundToInt(value);
}

inline void RaiseIllegalInstruction()
{
	RaiseException(EXCEPTION_ILLEGAL_INSTRUCTION, 0, 0, 0);
}

extern "C" unsigned char _BitScanForward(unsigned long *index, unsigned long mask);
#pragma intrinsic(_BitScanForward)
__forceinline void RunBitScans()
{
	unsigned long index;
	for (int count = 4000; count != 0; count--)
		_BitScanForward(&index, 0x80000000);
}

#endif

inline unsigned short RZSwap16(unsigned short value)
{
	return (unsigned short)(RZSwap32(value) >> 16);
}

//------------------------------------------------------------------------------------------------------------------
// SC4_SUPPORTS_MMX (besides the span loop kernels of sc4_mmx.h)
// The matrix step of an MPEG audio synthesis filter in 16-bit fixed point: one whole function written by hand in
// assembly. It saves and restores ecx and edx, which compiled code leaves to the caller, loads the table addresses with
// lea, and overlaps each row of the matrix with the next; the MMX intrinsics give none of that (cl 13.10 and icl).
// One use. The macro defines the complete function (naked) under the name it gets:
//     void name(short *high, short *low, const short *bands)
// For k = 0 to 31, with one value per subband in bands[0..31]:
//     value(k) = sum over i of bands[i] * cos(pi / 64 * (2 * i + 1) * k)
//     value(0..16) goes to high[256], high[240], ... high[0]; value(16..31) to low[0], low[16], ... low[240]
// The cosine is the same for i and 31 - i if k is even, and has the other sign if k is odd. So 16 products are enough:
// evenRows[k / 2] times bands[i] + bands[31 - i], oddRows[k / 2] times bands[i] - bands[31 - i] (const short [16][16],
// the cosines with 14 fraction bits). Nothing saturates: sums and differences of bands wrap at 16 bits, the sum of the
// products wraps at 32 bits, and a value is the low 16 bits of it after >> 14.
// The function leaves the MMX state in use: its caller has to clear it (SC4_EMMS).

#ifdef SC4_SUPPORTS_MMX

#pragma warning(disable: 4799)        // no emms at the end of the function, as in the original

// The product of one row (16 shorts at eax + row * 32) and the 16 shorts in mm0 to mm3; the value is left in dx.
// The rows overlap: at the start mm4 and mm5 hold the first half of this row, and dx still the value of the row before.
// storeBefore stores that one, storeAgain a second time (row 8 has two places); next4 and next5 load the first half of the
// row after.
#define SC4_SYNTHESIS_ROW(row, storeBefore, storeAgain, next4, next5) \
	__asm pmaddwd mm4, mm0 \
	__asm movq mm6, qword ptr [eax + row*32 + 16] \
	__asm pmaddwd mm5, mm1 \
	__asm movq mm7, qword ptr [eax + row*32 + 24] \
	__asm pmaddwd mm6, mm2 \
	storeBefore \
	__asm pmaddwd mm7, mm3 \
	storeAgain \
	__asm paddd mm6, mm4 \
	next4 \
	__asm paddd mm7, mm5 \
	next5 \
	__asm paddd mm6, mm7 \
	__asm movq mm7, mm6 \
	__asm psrlq mm6, 32 \
	__asm paddd mm6, mm7 \
	__asm psrad mm6, 14 \
	__asm movd edx, mm6
// The pieces a row takes: the first half of a row; dx to output[index] (ebx: high, ecx: low); nothing.
#define SC4_SYNTHESIS_LOAD4(row)            __asm movq mm4, qword ptr [eax + row*32]
#define SC4_SYNTHESIS_LOAD5(row)            __asm movq mm5, qword ptr [eax + row*32 + 8]
#define SC4_SYNTHESIS_STORE(output, index)  __asm mov word ptr [output + index*2], dx
#define SC4_SYNTHESIS_NONE
// A row with another one after it.
#define SC4_SYNTHESIS_ROW_NEXT(row, after, storeBefore) \
	SC4_SYNTHESIS_ROW(row, storeBefore, SC4_SYNTHESIS_NONE, SC4_SYNTHESIS_LOAD4(after), SC4_SYNTHESIS_LOAD5(after))

#define SC4_DEFINE_SYNTHESIS_MATRIX(name, evenRows, oddRows) \
	extern "C" __declspec(naked) void __cdecl name(short *high, short *low, const short *bands) \
	{ __asm { \
		__asm push ebx \
		__asm push ecx \
		__asm push edx \
		__asm mov edx, [esp + 24]                   /* bands */ \
		__asm lea eax, evenRows \
		__asm mov ebx, [esp + 16]                   /* high */ \
		__asm mov ecx, [esp + 20]                   /* low */ \
		__asm sub esp, 32                           /* the 16 differences */ \
		/* mm4 to mm7 = bands[31..16], the upper half in reverse order */ \
		__asm movq mm4, qword ptr [edx + 56] \
		__asm movq mm5, qword ptr [edx + 48] \
		__asm movq mm0, mm4 \
		__asm movq mm6, qword ptr [edx + 40] \
		__asm movq mm1, mm5 \
		__asm movq mm7, qword ptr [edx + 32] \
		__asm movq mm2, mm6 \
		__asm movq mm3, mm7 \
		__asm punpckhdq mm4, mm4 \
		__asm punpckhdq mm5, mm5 \
		__asm punpckhdq mm6, mm6 \
		__asm punpckhdq mm7, mm7 \
		__asm psrlq mm4, 16 \
		__asm punpckldq mm0, mm0 \
		__asm psrlq mm5, 16 \
		__asm punpckldq mm1, mm1 \
		__asm psrlq mm6, 16 \
		__asm punpckldq mm2, mm2 \
		__asm psrlq mm7, 16 \
		__asm punpckldq mm3, mm3 \
		__asm psrlq mm0, 16 \
		__asm punpckldq mm4, mm0 \
		__asm psrlq mm1, 16 \
		__asm movq mm0, qword ptr [edx] \
		__asm punpckldq mm5, mm1 \
		__asm movq mm1, qword ptr [edx + 8] \
		__asm psrlq mm2, 16 \
		__asm punpckldq mm6, mm2 \
		__asm psrlq mm3, 16 \
		__asm movq mm2, qword ptr [edx + 16] \
		__asm punpckldq mm7, mm3 \
		__asm movq mm3, qword ptr [edx + 24] \
		/* the differences, for the odd rows */ \
		__asm psubw mm0, mm4 \
		__asm movq qword ptr [esp], mm0 \
		__asm psubw mm1, mm5 \
		__asm movq qword ptr [esp + 8], mm1 \
		__asm psubw mm2, mm6 \
		__asm movq qword ptr [esp + 16], mm2 \
		__asm psubw mm3, mm7 \
		__asm movq qword ptr [esp + 24], mm3 \
		/* mm0 to mm3 = the sums, for the even rows */ \
		__asm movq mm0, qword ptr [edx] \
		__asm movq mm1, qword ptr [edx + 8] \
		__asm paddw mm0, mm4 \
		__asm movq mm2, qword ptr [edx + 16] \
		__asm paddw mm1, mm5 \
		__asm movq mm3, qword ptr [edx + 24] \
		__asm paddw mm2, mm6 \
		SC4_SYNTHESIS_LOAD4(0) \
		__asm paddw mm3, mm7 \
		SC4_SYNTHESIS_LOAD5(0) \
		SC4_SYNTHESIS_ROW_NEXT(0, 1, SC4_SYNTHESIS_NONE) \
		SC4_SYNTHESIS_STORE(ebx, 256) \
		SC4_SYNTHESIS_ROW_NEXT(1, 2, SC4_SYNTHESIS_NONE) \
		SC4_SYNTHESIS_ROW_NEXT(2, 3, SC4_SYNTHESIS_STORE(ebx, 224)) \
		SC4_SYNTHESIS_ROW_NEXT(3, 4, SC4_SYNTHESIS_STORE(ebx, 192)) \
		SC4_SYNTHESIS_ROW_NEXT(4, 5, SC4_SYNTHESIS_STORE(ebx, 160)) \
		SC4_SYNTHESIS_ROW_NEXT(5, 6, SC4_SYNTHESIS_STORE(ebx, 128)) \
		SC4_SYNTHESIS_ROW_NEXT(6, 7, SC4_SYNTHESIS_STORE(ebx, 96)) \
		SC4_SYNTHESIS_ROW_NEXT(7, 8, SC4_SYNTHESIS_STORE(ebx, 64)) \
		SC4_SYNTHESIS_ROW_NEXT(8, 9, SC4_SYNTHESIS_STORE(ebx, 32)) \
		SC4_SYNTHESIS_ROW(9, SC4_SYNTHESIS_STORE(ebx, 0), SC4_SYNTHESIS_STORE(ecx, 0), SC4_SYNTHESIS_LOAD4(10), SC4_SYNTHESIS_LOAD5(10)) \
		SC4_SYNTHESIS_ROW_NEXT(10, 11, SC4_SYNTHESIS_STORE(ecx, 32)) \
		SC4_SYNTHESIS_ROW_NEXT(11, 12, SC4_SYNTHESIS_STORE(ecx, 64)) \
		SC4_SYNTHESIS_ROW_NEXT(12, 13, SC4_SYNTHESIS_STORE(ecx, 96)) \
		SC4_SYNTHESIS_ROW_NEXT(13, 14, SC4_SYNTHESIS_STORE(ecx, 128)) \
		SC4_SYNTHESIS_ROW_NEXT(14, 15, SC4_SYNTHESIS_STORE(ecx, 160)) \
		SC4_SYNTHESIS_ROW(15, SC4_SYNTHESIS_STORE(ecx, 192), SC4_SYNTHESIS_NONE, SC4_SYNTHESIS_NONE, SC4_SYNTHESIS_NONE) \
		/* the odd rows with the differences */ \
		__asm lea eax, oddRows \
		__asm movq mm0, qword ptr [esp] \
		__asm movq mm1, qword ptr [esp + 8] \
		__asm movq mm2, qword ptr [esp + 16] \
		__asm movq mm3, qword ptr [esp + 24] \
		SC4_SYNTHESIS_LOAD4(0) \
		SC4_SYNTHESIS_LOAD5(0) \
		SC4_SYNTHESIS_ROW_NEXT(0, 1, SC4_SYNTHESIS_STORE(ecx, 224)) \
		SC4_SYNTHESIS_ROW_NEXT(1, 2, SC4_SYNTHESIS_STORE(ebx, 240)) \
		SC4_SYNTHESIS_ROW_NEXT(2, 3, SC4_SYNTHESIS_STORE(ebx, 208)) \
		SC4_SYNTHESIS_ROW_NEXT(3, 4, SC4_SYNTHESIS_STORE(ebx, 176)) \
		SC4_SYNTHESIS_ROW_NEXT(4, 5, SC4_SYNTHESIS_STORE(ebx, 144)) \
		SC4_SYNTHESIS_ROW_NEXT(5, 6, SC4_SYNTHESIS_STORE(ebx, 112)) \
		SC4_SYNTHESIS_ROW_NEXT(6, 7, SC4_SYNTHESIS_STORE(ebx, 80)) \
		SC4_SYNTHESIS_ROW_NEXT(7, 8, SC4_SYNTHESIS_STORE(ebx, 48)) \
		SC4_SYNTHESIS_ROW_NEXT(8, 9, SC4_SYNTHESIS_STORE(ebx, 16)) \
		SC4_SYNTHESIS_ROW_NEXT(9, 10, SC4_SYNTHESIS_STORE(ecx, 16)) \
		SC4_SYNTHESIS_ROW_NEXT(10, 11, SC4_SYNTHESIS_STORE(ecx, 48)) \
		SC4_SYNTHESIS_ROW_NEXT(11, 12, SC4_SYNTHESIS_STORE(ecx, 80)) \
		SC4_SYNTHESIS_ROW_NEXT(12, 13, SC4_SYNTHESIS_STORE(ecx, 112)) \
		SC4_SYNTHESIS_ROW_NEXT(13, 14, SC4_SYNTHESIS_STORE(ecx, 144)) \
		SC4_SYNTHESIS_ROW_NEXT(14, 15, SC4_SYNTHESIS_STORE(ecx, 176)) \
		SC4_SYNTHESIS_ROW(15, SC4_SYNTHESIS_STORE(ecx, 208), SC4_SYNTHESIS_NONE, SC4_SYNTHESIS_NONE, SC4_SYNTHESIS_NONE) \
		SC4_SYNTHESIS_STORE(ecx, 240) \
		__asm add esp, 32 \
		__asm pop edx \
		__asm pop ecx \
		__asm pop ebx \
		__asm ret \
	} }

#else

#define SC4_DEFINE_SYNTHESIS_MATRIX(name, evenRows, oddRows) \
	inline short name##Row(const short *row, const short *values) \
	{ \
		unsigned sum = 0;                           /* unsigned: wraps */ \
		for (int i = 0; i < 16; i++) \
			sum += (unsigned)(row[i] * values[i]); \
		return (short)((int)sum >> 14); \
	} \
	extern "C" void __cdecl name(short *high, short *low, const short *bands) \
	{ \
		short sums[16], differences[16]; \
		int i, row; \
		for (i = 0; i < 16; i++) \
		{ \
			sums[i] = (short)(bands[i] + bands[31 - i]); \
			differences[i] = (short)(bands[i] - bands[31 - i]); \
		} \
		for (row = 0; row < 8; row++) \
			high[256 - row * 32] = name##Row(evenRows[row], sums); \
		high[0] = low[0] = name##Row(evenRows[8], sums); \
		for (row = 9; row < 16; row++) \
			low[(row - 8) * 32] = name##Row(evenRows[row], sums); \
		for (row = 0; row < 8; row++) \
			high[240 - row * 32] = name##Row(oddRows[row], differences); \
		for (row = 8; row < 16; row++) \
			low[(row - 8) * 32 + 16] = name##Row(oddRows[row], differences); \
	}

#endif

//------------------------------------------------------------------------------------------------------------------
// SC4_SUPPORTS_SSE

// Raises an illegal instruction exception on a processor without the SSE integer instructions; call it inside __try.
// (The intrinsic _m_pminsw works on __m64 temporaries: it adds register copies, a store and an aligned stack frame.)
inline void ProbeSSE()
{
#ifdef SC4_SUPPORTS_SSE
	__asm pminsw mm0, mm0
#else
	if (!IsProcessorFeaturePresent(PF_XMMI_INSTRUCTIONS_AVAILABLE))
		RaiseException(EXCEPTION_ILLEGAL_INSTRUCTION, 0, 0, 0);
#endif
}

//------------------------------------------------------------------------------------------------------------------
// SC4_SUPPORTS_3DNOW
// Two whole functions of the sound library, written by hand in assembly: they save the registers themselves, in an order
// no compiler gives, so the macros define the complete function (naked) under the name they get. One use each. From the
// end to the start: single samples until the count is a multiple of 8, then eight at a time.

#ifdef SC4_SUPPORTS_3DNOW

// dst[i] = src[i] for count samples of 16 bits (the pxor is never reached; what it would clear is shifted out later)
#define SC4_DEFINE_SAMPLES_TO_FLOAT(name) \
	extern "C" __declspec(naked) void __cdecl name(int count, const short *src, float *dst) \
	{ __asm { \
		__asm push ebp \
		__asm mov ebp, esp \
		__asm push ecx \
		__asm push esi \
		__asm push edi \
		__asm mov ecx, count \
		__asm mov esi, src \
		__asm mov edi, dst \
		__asm single: \
		__asm test ecx, 7 \
		__asm je eight \
		__asm movd mm1, dword ptr [esi + ecx*2 - 2] \
		__asm pslld mm1, 16 \
		__asm psrad mm1, 16 \
		__asm pi2fd mm1, mm1 \
		__asm movd dword ptr [edi + ecx*4 - 4], mm1 \
		__asm sub ecx, 1 \
		__asm je done \
		__asm jmp single \
		__asm pxor mm0, mm0 \
		__asm eight: \
		__asm movq mm1, qword ptr [esi + ecx*2 - 16] \
		__asm movq mm3, qword ptr [esi + ecx*2 - 8] \
		__asm movq mm2, mm1 \
		__asm movq mm4, mm3 \
		__asm punpcklwd mm1, mm0 \
		__asm punpckhwd mm2, mm0 \
		__asm punpcklwd mm3, mm0 \
		__asm punpckhwd mm4, mm0 \
		__asm pslld mm1, 16 \
		__asm pslld mm2, 16 \
		__asm pslld mm3, 16 \
		__asm pslld mm4, 16 \
		__asm psrad mm1, 16 \
		__asm psrad mm2, 16 \
		__asm psrad mm3, 16 \
		__asm psrad mm4, 16 \
		__asm pi2fd mm1, mm1 \
		__asm pi2fd mm2, mm2 \
		__asm pi2fd mm3, mm3 \
		__asm pi2fd mm4, mm4 \
		__asm movq qword ptr [edi + ecx*4 - 32], mm1 \
		__asm movq qword ptr [edi + ecx*4 - 24], mm2 \
		__asm movq qword ptr [edi + ecx*4 - 16], mm3 \
		__asm movq qword ptr [edi + ecx*4 - 8], mm4 \
		__asm sub ecx, 8 \
		__asm jg eight \
		__asm done: \
		__asm femms \
		__asm pop edi \
		__asm pop esi \
		__asm pop ecx \
		__asm leave \
		__asm ret \
	} }

// dst[i] += level * src[i] for count samples
#define SC4_DEFINE_MIX_SAMPLES(name) \
	extern "C" __declspec(naked) void __cdecl name(int count, float level, const float *src, float *dst) \
	{ __asm { \
		__asm push ebp \
		__asm mov ebp, esp \
		__asm push ecx \
		__asm push esi \
		__asm push edi \
		__asm mov ecx, count \
		__asm mov esi, src \
		__asm mov edi, dst \
		__asm movd mm0, level \
		__asm movq mm1, mm0 \
		__asm psllq mm0, 32 \
		__asm por mm0, mm1 \
		__asm single: \
		__asm test ecx, 7 \
		__asm je eight \
		__asm movd mm1, dword ptr [esi + ecx*4 - 4] \
		__asm pfmul mm1, mm0 \
		__asm movd mm2, dword ptr [edi + ecx*4 - 4] \
		__asm pfadd mm1, mm2 \
		__asm movd dword ptr [edi + ecx*4 - 4], mm1 \
		__asm sub ecx, 1 \
		__asm je done \
		__asm jmp single \
		__asm eight: \
		__asm movq mm1, qword ptr [esi + ecx*4 - 32] \
		__asm movq mm2, qword ptr [esi + ecx*4 - 24] \
		__asm movq mm3, qword ptr [esi + ecx*4 - 16] \
		__asm movq mm4, qword ptr [esi + ecx*4 - 8] \
		__asm pfmul mm1, mm0 \
		__asm pfmul mm2, mm0 \
		__asm pfmul mm3, mm0 \
		__asm pfmul mm4, mm0 \
		__asm pfadd mm1, qword ptr [edi + ecx*4 - 32] \
		__asm movq qword ptr [edi + ecx*4 - 32], mm1 \
		__asm pfadd mm2, qword ptr [edi + ecx*4 - 24] \
		__asm movq qword ptr [edi + ecx*4 - 24], mm2 \
		__asm pfadd mm3, qword ptr [edi + ecx*4 - 16] \
		__asm movq qword ptr [edi + ecx*4 - 16], mm3 \
		__asm pfadd mm4, qword ptr [edi + ecx*4 - 8] \
		__asm movq qword ptr [edi + ecx*4 - 8], mm4 \
		__asm sub ecx, 8 \
		__asm jg eight \
		__asm done: \
		__asm pop edi \
		__asm pop esi \
		__asm pop ecx \
		__asm femms \
		__asm leave \
		__asm ret \
	} }

#else

#define SC4_DEFINE_SAMPLES_TO_FLOAT(name) \
	extern "C" void __cdecl name(int count, const short *src, float *dst) \
	{ \
		while (count & 7) \
		{ \
			count--; \
			dst[count] = (float)src[count]; \
			if (count == 0) \
				return; \
		} \
		do \
		{ \
			count -= 8; \
			for (int i = 7; i >= 0; i--) \
				dst[count + i] = (float)src[count + i]; \
		} while (count > 0); \
	}

#define SC4_DEFINE_MIX_SAMPLES(name) \
	extern "C" void __cdecl name(int count, float level, const float *src, float *dst) \
	{ \
		while (count & 7) \
		{ \
			count--; \
			dst[count] += level * src[count]; \
			if (count == 0) \
				return; \
		} \
		do \
		{ \
			count -= 8; \
			for (int i = 7; i >= 0; i--) \
				dst[count + i] += level * src[count + i]; \
		} while (count > 0); \
	}

#endif

//------------------------------------------------------------------------------------------------------------------
// SC4_SUPPORTS_RDTSC
// Portable time stamps: the performance counter stands for the time stamp counter. It counts in
// QueryPerformanceFrequency ticks, not in processor cycles, so a factor from cycles to time must be measured with
// the same readings (cClockCalibrator, 0088FF4E, does that).

#ifdef SC4_SUPPORTS_RDTSC

#pragma warning(push)
#pragma warning(disable: 4035)       // the result is left in edx:eax by the instruction
// The processor's time stamp counter.
__forceinline __int64 ReadTimeStampCounter()
{
	__asm rdtsc
}
#pragma warning(pop)

// The same, with cpuid first: it serializes, so earlier instructions are complete before the reading.
__forceinline void QueryTimeStampCounter(__int64 *ticks)
{
	__asm {
		mov esi, ticks
		cpuid
		rdtsc
		mov [esi], eax
		mov [esi + 4], edx
	}
}

// clocks = time stamp counter (clocks: an __int64 local)
#define SC4_START_CLOCKS(clocks) __asm { \
	__asm rdtsc \
	__asm mov dword ptr [clocks], eax \
	__asm mov dword ptr [clocks + 4], edx }

// clocks = time stamp counter - clocks
#define SC4_STOP_CLOCKS(clocks) __asm { \
	__asm rdtsc \
	__asm sub eax, dword ptr [clocks] \
	__asm sbb edx, dword ptr [clocks + 4] \
	__asm mov dword ptr [clocks], eax \
	__asm mov dword ptr [clocks + 4], edx }

// vendor = the 12 letters of the processor's maker, e.g. "GenuineIntel" (vendor: a char array local; cpuid leaf 0)
#define SC4_CPUID_VENDOR(vendor) __asm { \
	__asm xor edx, edx \
	__asm xor ecx, ecx \
	__asm xor ebx, ebx \
	__asm xor eax, eax \
	__asm cpuid \
	__asm mov dword ptr [vendor], ebx \
	__asm mov dword ptr [vendor + 4], edx \
	__asm mov dword ptr [vendor + 8], ecx }

// if (eaxValue >= 1) features = the feature bits (features: an unsigned long local; cpuid leaf 1).
// The instructions test eax itself, not the argument: pass what the statement before leaves in eax, for the
// portable form. Once per function (label).
#define SC4_CPUID_FEATURES(eaxValue, features) __asm { \
	__asm cmp eax, 1 \
	__asm jl no_leaf_1 \
	__asm xor edx, edx \
	__asm xor ecx, ecx \
	__asm xor ebx, ebx \
	__asm xor eax, eax \
	__asm inc eax \
	__asm cpuid \
	__asm mov features, edx \
	__asm no_leaf_1: \
	__asm mov eax, features }

// features = the feature bits (cpuid leaf 1), without a test for the highest leaf: the caller catches the exception
// of a processor without cpuid.
#define SC4_CPUID_LEAF1_FEATURES(features) __asm { \
	__asm mov eax, 1 \
	__asm xor edx, edx \
	__asm xor ecx, ecx \
	__asm xor ebx, ebx \
	__asm cpuid \
	__asm mov features, edx }

// if (eaxValue >= 1) set stepping, model (unsigned char locals) and family (an unsigned short local) of the
// processor; cpuid leaf 1. eaxValue as above. Once per function (label).
#define SC4_CPUID_SIGNATURE(eaxValue, stepping, model, family) __asm { \
	__asm cmp eax, 1 \
	__asm jl no_leaf_1 \
	__asm xor edx, edx \
	__asm xor ecx, ecx \
	__asm xor ebx, ebx \
	__asm xor eax, eax \
	__asm inc eax \
	__asm cpuid \
	__asm mov stepping, al \
	__asm and stepping, 0xf \
	__asm and al, 0xf0 \
	__asm shr al, 4 \
	__asm mov model, al \
	__asm and eax, 0xf00 \
	__asm shr eax, 8 \
	__asm and eax, 0xf \
	__asm mov family, ax \
	__asm no_leaf_1: \
	__asm mov ax, family }

#else

__forceinline __int64 ReadTimeStampCounter()
{
	LARGE_INTEGER ticks;
	QueryPerformanceCounter(&ticks);
	return ticks.QuadPart;
}
__forceinline void QueryTimeStampCounter(__int64 *ticks)
{
	QueryPerformanceCounter((LARGE_INTEGER *)ticks);
}
#define SC4_START_CLOCKS(clocks) ((void)(clocks = ReadTimeStampCounter()))
#define SC4_STOP_CLOCKS(clocks) ((void)(clocks = ReadTimeStampCounter() - clocks))

// Windows keeps the maker's name in the registry; the buffer stays as it is if that fails
inline void Sc4GetCpuVendor(char *vendor)
{
	HKEY key;
	char name[16];
	DWORD size = sizeof(name);
	if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_READ, &key) != ERROR_SUCCESS)
		return;
	if (RegQueryValueExA(key, "VendorIdentifier", 0, 0, (BYTE *)name, &size) == ERROR_SUCCESS && size >= 12)
		memcpy(vendor, name, 12);
	RegCloseKey(key);
}
// only the bits Windows can tell: TSC, CMPXCHG8B, MMX and SSE
inline unsigned long Sc4GetCpuFeatures()
{
	return (IsProcessorFeaturePresent(PF_RDTSC_INSTRUCTION_AVAILABLE) ? 1 << 4 : 0)
		| (IsProcessorFeaturePresent(PF_COMPARE_EXCHANGE_DOUBLE) ? 1 << 8 : 0)
		| (IsProcessorFeaturePresent(PF_MMX_INSTRUCTIONS_AVAILABLE) ? 1 << 23 : 0)
		| (IsProcessorFeaturePresent(PF_XMMI_INSTRUCTIONS_AVAILABLE) ? 1 << 25 : 0);
}
inline void Sc4GetCpuSignature(unsigned char *stepping, unsigned char *model, unsigned short *family)
{
	SYSTEM_INFO info;
	GetSystemInfo(&info);
	*stepping = (unsigned char)(info.wProcessorRevision & 0xf);
	*model = (unsigned char)(info.wProcessorRevision >> 8 & 0xf);
	*family = info.wProcessorLevel < 0xf ? info.wProcessorLevel : 0xf;      // cpuid's field ends at 15
}
#define SC4_CPUID_VENDOR(vendor) Sc4GetCpuVendor(vendor)
#define SC4_CPUID_FEATURES(eaxValue, features) \
	((void)((eaxValue) >= 1 ? features = Sc4GetCpuFeatures() : 0))
#define SC4_CPUID_LEAF1_FEATURES(features) ((void)(features = Sc4GetCpuFeatures()))
#define SC4_CPUID_SIGNATURE(eaxValue, stepping, model, family) \
	((eaxValue) >= 1 ? Sc4GetCpuSignature(&stepping, &model, &family) : (void)0)

#endif

#endif
