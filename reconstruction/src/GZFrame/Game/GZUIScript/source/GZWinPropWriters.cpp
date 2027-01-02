// flags: o1
// GZWin property text writers (names inferred): each formats "name=value " into a text buffer.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cBrowserString.h"
#include "cTextBuf.h"

extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);   // 0x0090F574

#define BEGIN(fmt) cBrowserString tmp; tmp.Construct(); RZStringSprintf((cRZString *)&tmp, fmt
#define END ); dst->text.append(tmp.Str()); tmp.Destroy();

#pragma code_seg(".text$0095BC92")
void script_tag_color(cTextBuf *dst, const cRZString *name, uint8_t a, uint8_t b, uint8_t c)
{
	BEGIN("%s=(%u,%u,%u) "), name->c_str(), a, b, c END
}
#pragma code_seg(".text$0095BCED")
void WriteProp6(cTextBuf *dst, const cRZString *name, uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e, uint8_t f)
{
	BEGIN("%s=(%u,%u,%u)(%u,%u,%u) "), name->c_str(), a, b, c, d, e, f END
}
#pragma code_seg(".text$0095BD57")
void WriteProp12(cTextBuf *dst, const cRZString *name, uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e, uint8_t f, uint8_t g, uint8_t h, uint8_t i, uint8_t j, uint8_t k, uint8_t l)
{
	BEGIN("%s=(%u,%u,%u)(%u,%u,%u)(%u,%u,%u)(%u,%u,%u) "), name->c_str(), a, b, c, d, e, f, g, h, i, j, k, l END
}
#pragma code_seg(".text$0095BDDF")
void script_tag_int(cTextBuf *dst, const cRZString *name, int v)
{
	BEGIN("%s=%d "), name->c_str(), v END
}
#pragma code_seg(".text$0095BE2E")
void script_tag_hex(cTextBuf *dst, const cRZString *name, uint32_t v)
{
	BEGIN("%s=0x%08x "), name->c_str(), v END
}
#pragma code_seg(".text$0095BE7D")
void WritePropHex2(cTextBuf *dst, const cRZString *name, uint32_t a, uint32_t b)
{
	BEGIN("%s={%08x,%08x} "), name->c_str(), a, b END
}
#pragma code_seg(".text$0095BECF")
void script_tag_pair(cTextBuf *dst, const cRZString *name, int a, int b)
{
	BEGIN("%s=(%d,%d) "), name->c_str(), a, b END
}
#pragma code_seg(".text$0095BF21")
void script_tag_quad(cTextBuf *dst, const cRZString *name, int a, int b, int c, int d)
{
	BEGIN("%s=(%d,%d,%d,%d) "), name->c_str(), a, b, c, d END
}
#pragma code_seg(".text$0095BF79")
void WritePropStr(cTextBuf *dst, const cRZString *name, const cRZString *value)
{
	BEGIN("%s=%s "), name->c_str(), value->c_str() END
}
#pragma code_seg(".text$0095BFCB")
void WritePropBool(cTextBuf *dst, const cRZString *name, bool value)
{
	BEGIN("%s=%s "), name->c_str(), value ? "yes" : "no" END
}
#pragma code_seg(".text$0095C028")
void script_tag_quoted(cTextBuf *dst, const cRZString *name, const cRZString *value)
{
	BEGIN("%s=\"%s\" "), name->c_str(), value->c_str() END
}
#pragma code_seg(".text$0095C130")
void script_tag_optgrpopt(cTextBuf *dst, const cRZString *name, uint32_t a, int b, int c)
{
	BEGIN("%s=\"%u:(%d,%d)\" "), name->c_str(), a, b, c END
}
#pragma code_seg()
