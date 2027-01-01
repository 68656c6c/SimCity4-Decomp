// flags: o1
#include <string.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZVariant.h"
// The game's double formatter (cdecl, 0x0091052A).
void RZDoubleToString_00916E97(double value, char *buffer, uint32_t bufferSize, uint32_t digits);
void RZWideToNarrow_00916E97(const std::basic_string<unsigned short> &src, cRZString &dest);   // 0x0090E901

// Formats a pointer as "0x%08x" (file-static: the original passes dest in eax).
#pragma code_seg(".text$00916E97")
static void PointerToString_00916E97(cRZString &dest, const void *value)
{
	dest.Sprintf("0x%08x", value);
}

#pragma code_seg(".text$00916EAA")
bool cRZVariant::ConvertToString(const cRZVariant &src, cRZString &dest)
{
	switch (src.type)
	{
	case tagRZVariant::Void:
		dest.clear();
		break;
	case tagRZVariant::Bool:
		if (src.data.b)
		{
			cRZString text('1', 1);
			dest = text;
		}
		else
		{
			cRZString text('0', 1);
			dest = text;
		}
		break;
	case tagRZVariant::Uint8:   dest.Sprintf("%u", src.data.u8); break;
	case tagRZVariant::Sint8:   dest.Sprintf("%d", src.data.s8); break;
	case tagRZVariant::Uint16:  dest.Sprintf("%u", src.data.u16); break;
	case tagRZVariant::Sint16:  dest.Sprintf("%d", src.data.s16); break;
	case tagRZVariant::Uint32:  dest.Sprintf("%u", src.data.u32); break;
	case tagRZVariant::Sint32:  dest.Sprintf("%d", src.data.s32); break;
	case tagRZVariant::Uint64:  dest.Sprintf("%llu", src.data.u64); break;
	case tagRZVariant::Sint64:  dest.Sprintf("%lld", src.data.s64); break;
	case tagRZVariant::Float32:
	{
		char buffer[64];
		RZDoubleToString_00916E97(src.data.f32, buffer, 64, 24);
		{ cRZString text(buffer); dest = text; }
		break;
	}
	case tagRZVariant::Float64:
	{
		char buffer[64];
		RZDoubleToString_00916E97(src.data.f64, buffer, 64, 24);
		{ cRZString text(buffer); dest = text; }
		break;
	}
	case tagRZVariant::RZUnicodeChar:
	{
		uint16_t c = src.data.u16;
		if (c <= 0xFF)
		{
			cRZString text((char)c, 1);
			dest = text;
		}
		else
		{
			cRZString text('?', 1);
			dest = text;
		}
		break;
	}
	case tagRZVariant::Char:
	case tagRZVariant::RZChar:
		{ cRZString text(src.data.c, 1); dest = text; }
		// codegen-only: the jump to the end of the next case instead of a break of its own is inferred. The binary shows only its
		// effect: the '0' text shared by the array cases stands behind the first of them and ends in the last two instructions of this case.
		goto done;
	case tagRZVariant::VoidPtr:
		PointerToString_00916E97(dest, src.data.ptr);
	done:
		break;
	case tagRZVariant::IGZUnknown:
	{
		cIGZUnknown *unknown = src.data.unk;
		cIGZString *string = NULL;
		if (unknown && unknown->QueryInterface(0x089B7DC8, (void **)&string))   // GZIID_cIGZString
			dest = *string;
		else
			PointerToString_00916E97(dest, src.data.unk);
		if (string)
			string->Release();
		break;
	}
	case tagRZVariant::Array | tagRZVariant::Bool:
		if (src.count > 0 && *(const bool *)src.data.ptr)
			{ cRZString text('1', 1); dest = text; }
		else
			{ cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Uint8:
		if (src.count > 0) dest.Sprintf("%u", *(const uint8_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Sint8:
		if (src.count > 0) dest.Sprintf("%d", *(const int8_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Uint16:
		if (src.count > 0) dest.Sprintf("%u", *(const uint16_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Sint16:
		if (src.count > 0) dest.Sprintf("%d", *(const int16_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Uint32:
		if (src.count > 0) dest.Sprintf("%u", *(const uint32_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Sint32:
		if (src.count > 0) dest.Sprintf("%d", *(const int32_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Uint64:
		if (src.count > 0) dest.Sprintf("%llu", *(const uint64_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Sint64:
		if (src.count > 0) dest.Sprintf("%lld", *(const int64_t *)src.data.ptr);
		else { cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Float32:
		if (src.count > 0)
		{
			char buffer[64];
			RZDoubleToString_00916E97(*(const float *)src.data.ptr, buffer, 64, 24);
			{ cRZString text(buffer); dest = text; }
		}
		else
			{ cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Float64:
		if (src.count > 0)
		{
			char buffer[64];
			RZDoubleToString_00916E97(*(const double *)src.data.ptr, buffer, 64, 24);
			{ cRZString text(buffer); dest = text; }
		}
		else
			{ cRZString text('0', 1); dest = text; }
		break;
	case tagRZVariant::Array | tagRZVariant::Char:
	{
		const char *chars = (const char *)src.data.ptr;
		if (chars)
			dest.assign(chars, chars + src.count);
		else
			dest.clear();
		break;
	}
	case tagRZVariant::Array | tagRZVariant::RZUnicodeChar:
		if (src.data.ptr)
		{
			std::basic_string<unsigned short> wide((const unsigned short *)src.data.ptr, src.count);
			RZWideToNarrow_00916E97(wide, dest);
		}
		else
			dest.clear();
		break;
	case tagRZVariant::Array | tagRZVariant::RZChar:
	{
		const char *chars = (const char *)src.data.ptr;
		if (chars)
			dest.assign(chars, chars + src.count);
		else
			dest.clear();
		break;
	}
	case tagRZVariant::Array | tagRZVariant::VoidPtr:
		dest.resize(0);
		break;
	case tagRZVariant::Array | tagRZVariant::IGZUnknown:
	{
		cIGZUnknown **values = (cIGZUnknown **)src.data.ptr;
		if (values && src.count > 0)
		{
			cIGZString *string = NULL;
			if (*values && (*values)->QueryInterface(0x089B7DC8, (void **)&string))   // GZIID_cIGZString
				dest = *string;
			else
				PointerToString_00916E97(dest, *values);
			if (string)
				string->Release();
		}
		else
			PointerToString_00916E97(dest, values);
		break;
	}
	default:
		dest.Resize(0);
		break;
	}
	return true;
}
#pragma code_seg()
