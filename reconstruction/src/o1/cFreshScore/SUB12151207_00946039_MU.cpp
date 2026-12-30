// flags: o1
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct cBrowserString_00946039
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	std::string &Str_00946039() { return *reinterpret_cast<std::string *>(data + 4); }
};

#include <stdio.h>
#include "cRZAutoRefCount.h"

#pragma code_seg()





#pragma code_seg()
#pragma code_seg()

unsigned long __cdecl RZStringToULong_00946039(const char *s);   // 0x0090FE93
void *__cdecl memset(void *, int, unsigned int);

struct sPoint2_00946039 { long x, y; };
class cPointVec_00946039   // list of (x, y) pairs (one node pointer)
{
public:
	void PushBack(const sPoint2_00946039 &p);   // 0x0089408D
	void *head_00946039;
};
struct cSkinCell_00946039   // one cell record (0x68 bytes; names inferred)
{
	uint8_t pad0[0xC];
	cBrowserString_00946039 name;   // +0x0C
	bool b20;              // +0x20
	uint8_t pad1[3];
	long f24, f28, f2c;
	bool b30, b31;
	uint8_t pad2[2];
	long f34, f38, f3c, f40;
	bool b44;
	uint8_t pad3[3];
	long f48, f4c;
	bool b50;
	uint8_t pad4[3];
	long f54, f58, f5c;
	bool b60;
	uint8_t pad5[3];
	cPointVec_00946039 points;      // +0x64 (object size 0x68)
	cSkinCell_00946039();           // 0x00945DCC
	~cSkinCell_00946039();          // 0x00945F24
};
class cSkinSheet_00946039   // names inferred
{
public:
	uint8_t pad_0x0[8];
	long f08, f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c;
	uint8_t pad_0x40[8];
	cSkinCell_00946039 *cells[16][64];   // +0x48, 0x100 bytes per row
	bool Parse(cRZString *text);
};

#define SKIN_CELL_NAME_00946039(cellptr, rowptr, buf, text, tok) \
	{ \
		bool more = true; \
		cRZString first; \
		cRZString head_00946039(tok.SplitToken("(")); \
		while (more) \
		{ \
			if (head_00946039.size()) \
			{ \
				first = tok.SplitToken(")"); \
				sPoint2_00946039 pt; \
				sscanf(first.c_str(), "%ld,%ld", &pt.x, &pt.y); \
				cellptr->points.PushBack(pt); \
				head_00946039.operator=(tok.SplitToken("(")); \
			} \
			else \
				more = false; \
		} \
		cRZString name(buf); \
		((cRZString *)&cellptr->name)->operator=(name); \
		name.MakeUpper(); \
		more = (std::string &)name == (std::string &)cRZString("NONE"); \
		if (more) \
		{ \
			cellptr->~cSkinCell_00946039(); \
			operator delete(cellptr); \
			*rowptr = 0; \
		} \
		else \
			*rowptr = cellptr; \
	}

#pragma code_seg(".text$00946039")
bool cSkinSheet_00946039::Parse(cRZString *textIn)
{
	cRZString tok;
	cRZString &text = *textIn;
	if (text.BeginsWith("version", 7))
	{
		tok.operator=(text.SplitToken("version"));
		tok.operator=(text.SplitToken("\n"));
		unsigned long version = RZStringToULong_00946039(tok.ToChar());
		if (version == 7)
		{
			tok.operator=(text.SplitToken("\n"));
			tok.operator=(text.SplitToken("\n"));
			sscanf(tok.c_str(), "\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\n",
			       &f08, &f0c, &f10, &f14, &f28, &f2c, &f30, &f34, &f24, &f20, &f38, &f3c, &f18, &f1c);
			tok.operator=(text.SplitToken("\n"));
			for (long r = 0; r < f28; r++)
			{
				for (long c = 0; c < f2c; c++)
				{
					cSkinCell_00946039 *cell = new cSkinCell_00946039();
					tok.operator=(text.SplitToken("\n"));
					char buf[0x104];
					memset(buf, 0, sizeof(buf));
					long a, b, d, e, g, h;
					sscanf(tok.c_str(), "\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%s",
					       &cell->f24, &a, &cell->f28, &cell->f2c, &b, &cell->f34, &cell->f38, &cell->f3c, &d,
					       &cell->f48, &e, &cell->f4c, &cell->f40, &cell->f54, &cell->f58, &g, &cell->f5c, &h, buf);
					cell->b31 = b != 0;
					cell->b30 = a != 0;
					cell->b44 = d != 0;
					cell->b50 = e != 0;
					cell->b20 = g != 0;
					cell->b60 = h != 0;
					SKIN_CELL_NAME_00946039(cell, (&cells[r][c]), buf, text, tok)
				}
			}
		}
		else if (version == 6 || version == 5)
		{
			tok.operator=(text.SplitToken("\n"));
			tok.operator=(text.SplitToken("\n"));
			sscanf(tok.c_str(), "\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\n",
			       &f08, &f0c, &f10, &f14, &f28, &f2c, &f30, &f34, &f24, &f20, &f38, &f3c, &f18, &f1c);
			tok.operator=(text.SplitToken("\n"));
			for (long r = 0; r < f28; r++)
			{
				for (long c = 0; c < f2c; c++)
				{
					cSkinCell_00946039 *cell = new cSkinCell_00946039();
					tok.operator=(text.SplitToken("\n"));
					char buf[0x104];
					memset(buf, 0, sizeof(buf));
					long a, b, d, e, g;
					sscanf(tok.c_str(), "\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%ld\t%s",
					       &cell->f24, &a, &cell->f28, &cell->f2c, &b, &cell->f34, &cell->f38, &cell->f3c, &d,
					       &cell->f48, &e, &cell->f4c, &cell->f40, &cell->f54, &cell->f58, &g, &cell->f5c, buf);
					cell->b31 = b != 0;
					cell->b30 = a != 0;
					cell->b44 = d != 0;
					cell->b50 = e != 0;
					cell->b20 = g != 0;
					cell->b60 = 0;
					SKIN_CELL_NAME_00946039(cell, (&cells[r][c]), buf, text, tok)
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
