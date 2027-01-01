// flags: o1
// Constructors of the HTML item classes (names inferred from the item ids
// they pass to the base constructor).  Container based items use vtables
// 0x00ACD614..0x00ACD8D4, plain items 0x00ACD530..0x00ACD588.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"

void RZSTLFree(void *p);   // 0x0090CF63

// ---- plain items ----
class cHtmlItem16 : public cHTMLElement
{
public:
	cHtmlItem16();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem05 : public cHTMLElement
{
public:
	cHtmlItem05();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
protected:
	int f1C;
	int f20;
	int f24;
	bool f28;
};

class cHtmlItem1D : public cHTMLElement
{
public:
	cHtmlItem1D();
};

// ---- container items ----
class cHtmlItem18 : public cHTMLContainerElement
{
public:
	cHtmlItem18();
protected:
	int f28;
};

class cHtmlItem22 : public cHTMLContainerElement
{
public:
	cHtmlItem22();
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem14 : public cHTMLContainerElement
{
public:
	cHtmlItem14();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem0A : public cHTMLContainerElement
{
public:
	cHtmlItem0A();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem13 : public cHTMLContainerElement
{
public:
	cHtmlItem13();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem09 : public cHTMLContainerElement
{
public:
	cHtmlItem09();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem1C : public cHTMLContainerElement
{
public:
	cHtmlItem1C();
};

class cHtmlItem02 : public cHTMLContainerElement
{
public:
	cHtmlItem02();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem0C : public cHTMLContainerElement
{
public:
	cHtmlItem0C();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem0C2 : public cHTMLContainerElement
{
public:
	cHtmlItem0C2();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem17 : public cHTMLContainerElement
{
public:
	cHtmlItem17();
protected:
	int f28;
};

class cHtmlItem1F : public cHTMLContainerElement
{
public:
	cHtmlItem1F();
};

class cHtmlItem15 : public cHTMLContainerElement
{
public:
	cHtmlItem15();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Draw(cHTMLDrawContext *ctx);
};

class cHtmlItem1E : public cHTMLContainerElement
{
public:
	cHtmlItem1E();
};

class cHtmlItem23 : public cHTMLContainerElement
{
public:
	cHtmlItem23();
};

#pragma code_seg(".text$008FF16E")
struct tRZBuf
{
	tRZBuf() : p(0) {}
	~tRZBuf() { if (p) RZSTLFree(p); }
	void *p;
};

class cHtmlItem0F : public cHTMLContainerElement
{
public:
	cHtmlItem0F();
	virtual void Layout(cHTMLDrawContext *ctx) {}
protected:
	tRZBuf ptr28;
	int f2C;
	int f30;
	int f34;
	bool f38;
};

class cHtmlItem11 : public cHTMLContainerElement
{
public:
	cHtmlItem11();
};

#pragma code_seg(".text$008FE5F9")
cHtmlItem16::cHtmlItem16() : cHTMLElement(0x16)
{
}

#pragma code_seg(".text$008FE60D")
cHtmlItem05::cHtmlItem05() : cHTMLElement(5), f1C(3), f20(1), f24(100), f28(true)
{
}

#pragma code_seg(".text$008FE63A")
cHtmlItem1D::cHtmlItem1D() : cHTMLElement(0x1D)
{
}

#pragma code_seg(".text$008FECE0")
cHtmlItem18::cHtmlItem18() : cHTMLContainerElement(0x18), f28(0)
{
}

#pragma code_seg(".text$008FECF8")
cHtmlItem22::cHtmlItem22() : cHTMLContainerElement(0x22)
{
}

#pragma code_seg(".text$008FED0C")
cHtmlItem14::cHtmlItem14() : cHTMLContainerElement(0x14)
{
}

#pragma code_seg(".text$008FED20")
cHtmlItem0A::cHtmlItem0A() : cHTMLContainerElement(0x0A)
{
}

#pragma code_seg(".text$008FED34")
cHtmlItem13::cHtmlItem13() : cHTMLContainerElement(0x13)
{
}

#pragma code_seg(".text$008FED48")
cHtmlItem09::cHtmlItem09() : cHTMLContainerElement(9)
{
}

#pragma code_seg(".text$008FED5C")
cHtmlItem1C::cHtmlItem1C() : cHTMLContainerElement(0x1C)
{
}

#pragma code_seg(".text$008FED70")
cHtmlItem02::cHtmlItem02() : cHTMLContainerElement(2)
{
}

#pragma code_seg(".text$008FED84")
cHtmlItem0C::cHtmlItem0C() : cHTMLContainerElement(0x0C)
{
}

#pragma code_seg(".text$008FED98")
cHtmlItem0C2::cHtmlItem0C2() : cHTMLContainerElement(0x0C)
{
}

#pragma code_seg(".text$008FEDAC")
cHtmlItem17::cHtmlItem17() : cHTMLContainerElement(0x17), f28(0)
{
}

#pragma code_seg(".text$008FEDC4")
cHtmlItem1F::cHtmlItem1F() : cHTMLContainerElement(0x1F)
{
}

#pragma code_seg(".text$008FEDD8")
cHtmlItem15::cHtmlItem15() : cHTMLContainerElement(0x15)
{
}

#pragma code_seg(".text$008FEDEC")
cHtmlItem1E::cHtmlItem1E() : cHTMLContainerElement(0x1E)
{
}

#pragma code_seg(".text$008FEE00")
cHtmlItem23::cHtmlItem23() : cHTMLContainerElement(0x23)
{
}

#pragma code_seg(".text$008FEE14")
cHtmlItem0F::cHtmlItem0F() : cHTMLContainerElement(0x0F), f2C(0), f30(0), f38(false)
{
}

#pragma code_seg(".text$008FEE36")
cHtmlItem11::cHtmlItem11() : cHTMLContainerElement(0x11)
{
}

#pragma code_seg()
