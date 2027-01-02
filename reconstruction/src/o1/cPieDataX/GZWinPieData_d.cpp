// flags: o1
// Loose members of the cGZWinPie family's later interfaces (the 0xADF2E8
// class): positions along the rows of a data interface (names inferred).
#include <stddef.h>
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"

template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<0> {};

class cPieTextObj : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual int32_t GetColor() = 0;   // 12
	virtual void Unused13() = 0;
	virtual void SetColor(int32_t c, int32_t f) = 0;   // 14
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual void Unused26() = 0;
	virtual void Unused27() = 0;
	virtual void Unused28() = 0;
	virtual void Unused29() = 0;
	virtual void Unused30() = 0;
	virtual void Unused31() = 0;
	virtual void Unused32() = 0;
	virtual void Unused33() = 0;
	virtual void Unused34() = 0;
	virtual void Unused35() = 0;
	virtual uint32_t Width(const char *s, int32_t n) = 0;   // 36
	virtual uint32_t Height(int32_t a, int32_t b) = 0;   // 37
	virtual void Unused38() = 0;
	virtual void Unused39() = 0;
	virtual void Unused40() = 0;
	virtual void Unused41() = 0;
	virtual void Unused42() = 0;
	virtual void Unused43() = 0;
	virtual void Unused44() = 0;
	virtual void Unused45() = 0;
	virtual void Unused46() = 0;
	virtual void Unused47() = 0;
	virtual void Unused48() = 0;
	virtual void Unused49() = 0;
	virtual void Unused50() = 0;
	virtual bool Render(int32_t dc, int32_t x, int32_t y, const char *s, int32_t n, int32_t a, int32_t b, int32_t c, int32_t d) = 0;   // 51
};

struct cPieElem36
{
	uint8_t b0;
	uint8_t pad1[3];
	int32_t i4;
	int32_t i8;
	uint8_t pad0C[0x18];
};

// the data interface (cPieDataC of GZWinPieData.cpp) with its text object at +0x20
class cPieDataCText
{
public:
	virtual void S0();
	void DrawSymbol(int32_t dc, const cRZPoint *pt, uint32_t idx);   // 0x009B5715
	uint8_t pad04[0x10];
	std::vector<cPieElem36> elems;   // +0x14
	cPieTextObj *text;   // +0x20
};

struct cPieElemX
{
	bool b0;
	uint8_t b1;
	uint8_t pad2[0xA];
	int32_t iC;
	int32_t i10;
	uint8_t pad14[0x14];
};

// (the window the data interface sits in: slot 43 is the line draw)
class cPieWinX : public Fill<43>
{
public:
	virtual bool Slot43(int32_t c, int32_t a, int32_t b, int32_t d, int32_t e, int32_t o, int32_t f) = 0;
};

// the data interface at +0x154 of the 0xADF2E8 class: a vector of 0x28-byte elements
class cPieDataX
{
public:
	virtual void S0();
	void DrawLine(int32_t c, const cRZRect *r, uint32_t idx);   // 0x009B4585
	void DrawSymbol(int32_t dc, const cRZPoint *pt, uint32_t idx);   // 0x009B447C
	uint8_t pad04[0x10];
	std::vector<cPieElemX> elems;   // +0x14
	uint8_t pad20[0x0C];
	cPieTextObj *text;   // +0x2C
};

// the interface at +0x22C of the 0xADE648 class (the f10 stand-in cPieIfaceB has the same head)
class cPieIfaceRows2
{
public:
	virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04();
	virtual void S05(); virtual void S06(); virtual void S07(); virtual void S08(); virtual void S09();
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
	virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
	virtual int32_t GetLeftOfBar(int32_t a, int32_t b);
	bool GetRectOfBar(uint32_t col, uint32_t row, cRZRect *out);   // 0x009B4BFE
	int32_t mode;   // +4
	int32_t flag;   // +8
	std::vector<std::vector<float> > rows;   // +0xC
	uint8_t gap18[0x30 - 0x18];
	float f30;
	float f34;
};

// the data interface at +0x154 of the 0xADE648 class: rows of values; slot 27 gives
// the rectangle of one item
class cPieIfaceRows3
{
public:
	virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04();
	virtual void S05(); virtual void S06(); virtual void S07(); virtual void S08(); virtual void S09();
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
	virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24();
	virtual void S25(); virtual void S26();
	virtual bool GetRectOfBar(uint32_t col, uint32_t row, cRZRect *out);   // 27
	bool GetRectOfBarsInCategory(uint32_t col, cRZRect *out);   // 0x009B4D9E
	int32_t mode;   // +4
	int32_t flag;   // +8
	std::vector<std::vector<float> > rows;   // +0xC
};

struct cPieSelection { int32_t pad0; int32_t row; int32_t col; };

// the cGZWinPie window of the 0xADE648 class, with its data interface at +0x154
class cPieWinHit
{
public:
	virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03(); virtual void S04();
	virtual void S05(); virtual void S06(); virtual void S07(); virtual void S08(); virtual void S09();
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14();
	virtual void S15(); virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
	virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24();
	virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28(); virtual void S29();
	virtual void S30(); virtual void S31(); virtual void S32(); virtual void S33(); virtual void S34();
	virtual void S35(); virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
	virtual void S40();
	virtual void V41(int32_t v);
	bool DoHitTest(const cRZPoint *pt, int32_t *outId);   // 0x009B4E24
	uint8_t gap04[0x148 - 4];
	cPieSelection *selection;   // +0x148
	uint8_t gap14C[8];
	cPieIfaceRows3 data;   // +0x154
};

#define PRIM(off) (*(int32_t *)((char *)this - (0x22C - (off))))

// the interface at +0x22C of the 0xADF2E8 class
class cPieIfaceRows
{
public:
	virtual void S0();
	int32_t GetCenterOfDataPoint(uint32_t index);   // 0x009B43C6
	int32_t mode;   // +4
	std::vector<std::vector<float> > rows;   // +8
};

#pragma code_seg(".text$009B4585")
void cPieDataX::DrawLine(int32_t c, const cRZRect *r, uint32_t idx)
{
	if (idx < elems.size())
		((cPieWinX *)((char *)this - 0x154))->Slot43(c, r->left, r->top, r->right, r->bottom, elems[idx].iC, elems[idx].i10);
}

#pragma code_seg(".text$009B447C")
void cPieDataX::DrawSymbol(int32_t dc, const cRZPoint *pt, uint32_t idx)
{
	if (idx < elems.size() && text)
	{
		uint8_t ch = elems[idx].b1;
		int32_t color = elems[idx].iC;
		uint32_t w = text->Width((const char *)&ch, 1);
		uint32_t h = text->Height(0, 0);
		if (color == 0x80000000)
			text->Render(dc, pt->x - (w >> 1), pt->y - (h >> 1), (const char *)&ch, 1, 0x8000000, 0x8000000, 0, 0);
		else
		{
			int32_t saved = text->GetColor();
			text->SetColor(color, 0x8000000);
			text->Render(dc, pt->x - (w >> 1), pt->y - (h >> 1), (const char *)&ch, 1, 0x8000000, 0x8000000, 0, 0);
			text->SetColor(saved, 0x8000000);
		}
	}
}


#pragma code_seg(".text$009B4D9E")
bool cPieIfaceRows3::GetRectOfBarsInCategory(uint32_t col, cRZRect *out)
{
	if (rows.begin() != rows.end() && col < rows[0].size())
	{
		uint32_t n = rows.size();
		for (uint32_t i = 0; i < n; i++)
		{
			if (i == 0)
				GetRectOfBar(col, i, out);
			else
			{
				cRZRect t;
				GetRectOfBar(col, i, &t);
				out->Unite(out, &t);
			}
		}
		return true;
	}
	out->left = 0;
	out->top = 0;
	out->right = 0;
	out->bottom = 0;
	return false;
}

#pragma code_seg(".text$009B4E24")
bool cPieWinHit::DoHitTest(const cRZPoint *pt, int32_t *outId)
{
	uint32_t n = data.rows.size();
	for (uint32_t i = 0; i < n; i++)
	{
		for (uint32_t j = 0, m = data.rows[i].size(); j < m; j++)
		{
			cRZRect r;
			data.GetRectOfBar(j, i, &r);
			if (r.ContainsInclusive(pt))
			{
				V41(0xC);
				cPieSelection *sel = selection;
				sel->row = i;
				sel->col = j;
				*outId = 0x3E9;
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$009B5715")
void cPieDataCText::DrawSymbol(int32_t dc, const cRZPoint *pt, uint32_t idx)
{
	if (idx < elems.size() && text)
	{
		uint8_t ch = elems[idx].b0;
		int32_t color = elems[idx].i8;
		uint32_t w = text->Width((const char *)&ch, 1);
		uint32_t h = text->Height(0, 0);
		if (color == 0x80000000)
			text->Render(dc, pt->x - (w >> 1), pt->y - (h >> 1), (const char *)&ch, 1, 0x8000000, 0x8000000, 0, 0);
		else
		{
			int32_t saved = text->GetColor();
			text->SetColor(color, 0x8000000);
			text->Render(dc, pt->x - (w >> 1), pt->y - (h >> 1), (const char *)&ch, 1, 0x8000000, 0x8000000, 0, 0);
			text->SetColor(saved, 0x8000000);
		}
	}
}
#pragma code_seg()
