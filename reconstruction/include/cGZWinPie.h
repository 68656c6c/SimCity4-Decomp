#ifndef SC4_CGZWINPIE_H
#define SC4_CGZWINPIE_H

#include <list>
#include "cGZWin.h"
#include "cIGZWinPie.h"
#include "cPieRect.h"
#include "cRZRect.h"
#include "cRZString.h"

class cHtmlCell;
class cIGZPieCanvas;
class cPieShape;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cGZGraph.
class cGZWinPie : public cGZWin, public cIGZWinPie
{
public:
	cGZWinPie();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual ~cGZWinPie();
	virtual void LoadDefaultFonts();   // 151
	virtual void V152(cIGZPieCanvas *c);   // 152
	virtual void V153(cIGZPieCanvas *c);   // 153
	virtual void V154(cIGZPieCanvas *win);   // 154
	virtual void V155(cIGZPieCanvas *c, int32_t a);   // 155
	virtual void V156(cIGZPieCanvas *c, int32_t a);   // 156
	virtual void V157(cIGZPieCanvas *c);   // 157
	virtual void V158(cIGZPieCanvas *c);   // 158
	virtual void V159(cIGZPieCanvas *c);   // 159
	virtual int32_t V160(int32_t axis, float v, int32_t flag);   // 160
	virtual float V161(int32_t axis, int32_t v, int32_t flag);   // 161
	virtual int32_t V162(int32_t i, float f);   // 162
	virtual float V163(int32_t i, int32_t v);   // 163
	virtual float V164(int32_t i);   // 164
	virtual float V165(int32_t i);   // 165
	virtual void V166(int32_t i);   // 166
	virtual int32_t V167(int32_t axis, int32_t v);   // 167
	virtual int32_t V168(int32_t axis, int32_t v);   // 168
	virtual int32_t V169(int32_t i);   // 169
	virtual void V170();   // 170
	virtual void V171(cRZRect *rect);   // 171
	virtual void V172(cRZRect *rect);   // 172
	virtual void V173(int32_t i, cRZRect *rect);   // 173
	virtual void V174(int32_t i, float *out);   // 174
	virtual void V175(int32_t i, float *out);   // 175
	virtual void V176(int32_t i, float *out);   // 176
	virtual void V177(int32_t i, float *out);   // 177
	virtual void SetByte54(uint8_t v);
	virtual void SetByte55(uint8_t v);
	virtual void SetInt50(int32_t v);
	virtual void SetInt58(int32_t v);
	virtual void SetObject6C(cIGZUnknown *obj);
	virtual void SetBytes64_5C(uint8_t a, uint8_t b);
	virtual void SetInt68(int32_t v);
	virtual void SetInt60(int32_t v);
	virtual void SetObject70(cIGZUnknown *obj);
	virtual void SetRect08(const cRZRect *rect);
	virtual void GetRect08(cRZRect *rect);
	virtual void CompleteRedraw(cIGZPieCanvas *win);
	virtual void SetFloat84(int32_t i, float v);
	virtual void SetFloat8C(int32_t i, float v);
	virtual void SetInt0C4(int32_t i, int32_t v);
	virtual void Slot18();
	virtual void Slot19();
	virtual void SetRectF4(int32_t i, const cRZRect *rect);
	virtual void SetObject11C(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetInt13C(int32_t i, int32_t v);
	virtual void SetFlag75(int32_t i, int32_t v);
	virtual void SetFloat94(int32_t i, float v);
	virtual void Slot25(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag79(int32_t i, int32_t v);
	virtual void SetByteA4(int32_t i, int32_t v);
	virtual void SetIntA8(int32_t i, int32_t v);
	virtual void SetObject12C(int32_t i, cIGZUnknown *obj, int32_t v);
	virtual void SetFlag7D(int32_t i, int32_t v);
	virtual void SetIntB8(int32_t v);
	virtual void SetFlag77(int32_t i, int32_t v);
	virtual void SetFloat9C(int32_t i, float v);
	virtual void Slot34(int32_t i, uint32_t n, bool flag);
	virtual void SetFlag7B(int32_t i, int32_t v);
	virtual void SetIntB0(int32_t i, int32_t v);
	virtual void Slot37();
	virtual void SetRect30(const cRZRect *rect);
	virtual void SetObject40(cIGZUnknown *obj, int32_t v);
	virtual void Slot40();
	virtual bool Slot41(uint32_t n);
	virtual void Slot42();
	virtual bool Slot43(cIGZPieCanvas *c, int32_t a, int32_t b, int32_t d, int32_t e, cIGZUnknown *o, int32_t f);
	virtual void Slot44(cIGZPieCanvas *c, const cRZRect *r, int32_t v, int32_t f);
	virtual void Slot45();
	virtual bool Slot46(cIGZUnknown *bmp, cIGZPieCanvas *c, const cRZRect *src, const cRZRect *dst);
	virtual void Slot47(cPieShape *shape);
	virtual void Slot48();
	virtual void Slot49();
	virtual cPieShape *Slot50();
	virtual cPieShape *Slot51();
	virtual cPieShape *Slot52();
	virtual cPieShape *AddMiscGraphPicture();
	virtual cGZWin *Slot54();

protected:
	int32_t m04;
	cRZRect rect08;               // +0xE0
	union { uint32_t value18; uint8_t byte18; };             // +0xF0
	cRZString str1C;              // +0xF4
	cRZRect rect30;               // +0x108
	cIGZUnknown *obj40;           // +0x118
	int32_t int44;                // +0x11C
	int32_t int48;                // +0x120
	int32_t m4C;
	int32_t int50;                // +0x128
	uint8_t b54;                     // +0x12C
	uint8_t b55;                     // +0x12D
	uint8_t gap56[2];
	int32_t int58;                // +0x130
	uint8_t b5C;                  // +0x134
	uint8_t gap5D[3];
	int32_t int60;                // +0x138
	uint8_t b64;                  // +0x13C
	uint8_t gap65[3];
	int32_t int68;                // +0x140
	cIGZUnknown *obj6C;           // +0x144
	cIGZUnknown *obj70;           // +0x148
	bool b74;                     // +0x14C
	bool flags75[2];              // +0x14D
	bool flags77[2];              // +0x14F
	bool flags79[2];              // +0x151
	bool flags7B[2];              // +0x153
	bool flags7D[2];              // +0x155
	uint8_t gap7F[1];
	cIGZUnknown *obj80;           // +0x158
	float f84[2];                 // +0x15C
	float f8C[2];                 // +0x164
	float f94[2];                 // +0x16C
	float f9C[2];                 // +0x174
	uint8_t bA4[2];               // +0x17C
	uint8_t gapA6[2];
	int32_t iA8[2];               // +0x180
	int32_t iB0[2];               // +0x188
	int32_t iB8;                  // +0x190
	int32_t mBC, mC0;
	int32_t iC4[2];               // +0x19C
	cRZString strsCC[2];          // +0x1A4
	cPieRect rectF4[2];           // +0x1CC
	int32_t m114, m118;
	cIGZUnknown *obj11C[2];       // +0x1F4
	int32_t i124[2];              // +0x1FC
	cIGZUnknown *obj12C[2];       // +0x204
	int32_t i134[2];              // +0x20C
	int32_t i13C[2];              // +0x214
	uint32_t g144;
	void *buf148;                 // +0x220
	uint32_t cap14C;              // +0x224
	std::list<cHtmlCell *> shapes;   // +0x228
};

#endif
