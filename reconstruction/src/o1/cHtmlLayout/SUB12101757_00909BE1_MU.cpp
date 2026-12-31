// flags: o1
// Layout-item methods of the HTML view (inferred names; offsets exact).
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZRect.h"
#include "cIGZFont.h"

#define FLD(T, off) (*(T *)((char *)this + (off)))

// a cell on the current line (name inferred)

struct cRect2_00909BE1
{
	int l, t, r, b;
	char Width() const { return r - l; }
};

class cHtmlLayout_00909BE1
{
public:
	bool Measure(int width, int *out, bool allowBreak);   // 0x00909BE1
	int f0, f4;
	std::string text;      // +8
	int f14;
	cIGZFont *font;          // +0x18
	int f1c;
	bool pre;              // +0x20
	int f24;
	unsigned pos;          // +0x28
	int fit;               // +0x2C
};

#pragma code_seg(".text$00909BE1")
bool cHtmlLayout_00909BE1::Measure(int width, int *out, bool allowBreak)
{
    unsigned size = text.size();
    const char *p = text.data() + pos;
    int remaining = size - pos;
    if (pre)
    {
        unsigned n = text.find((char)10, pos);
        if (n >= size)
            n = size;
        else
            n++;
        *out = width;
        fit = n - pos;
    }
    else
    {
        *out = 0;
        for (;;)
        {
            fit = font->CalculateWordsToFitInWidth(p, remaining, width, 0, 0);
            if (fit != 0)
            {
                int w = font->GetStringWidth(p, fit);
                *out = w;
                if (w > width)
                    *out = width;
                break;
            }
            if (!allowBreak)
                break;
            uint32_t bw;
            fit = font->CalculateCharsToFitInWidth(p, remaining, width, &bw);
            if (fit != 0)
            {
                *out = std::min<int>(bw, width);
                break;
            }
            width++;
        }
    }
    return remaining > fit;
}
#pragma code_seg()
// submitted: e9-b; model claude-fable-5-2
