// (default flags, /O2)
// Window of the graphics system (vtable 0x00ADB418, name inferred): clear a rectangle.
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
template<int N> struct Idx {};
template<int N, class B> struct FillOn : FillOn<N - 1, B> { virtual void f(Idx<N>) = 0; };
template<class B> struct FillOn<0, B> : B {};

struct sRectF { int l, t, r, b; };
struct sSize2 { int w, h; };

struct cTargetF {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
	virtual void Draw(int a, const sRectF *r, int c) = 0;   // +0x34
	virtual void s38() = 0; virtual void s3c() = 0;
	virtual void Flush() = 0;                               // +0x40
};

class cGfxWin
{
public:
	char pad_0x4[0x20 - 4];
	int height;   // +0x20
	char pad_0x24[0x3c - 0x24];
	uint32_t f3c;
	char pad_0x40[0x78 - 0x40];
	cTargetF *t78;
	virtual void v0();
	bool Blit(int a, const sRectF *r, int c, int d);   // 0x00826AD0
	bool FillRect(const sRectF *r, uint32_t color);
	bool Forward(int a, int b, int c, int d);
	virtual bool Prep(cGfxWin *self, sSize2 *size, sRectF *rect, uint32_t arg);   // +0xA4
	virtual void UnpackColor(uint32_t color, uint8_t *r, uint8_t *g, uint8_t *b);  // +0x7C
};

#pragma code_seg(".text$00991BA0")
bool cGfxWin::Forward(int a, int b, int c, int d)
{
	if (f3c)
		return Blit(a, (const sRectF *)b, c, d);
	const sRectF *r = (const sRectF *)b;
	if (r->r > r->l && r->b > r->t)
	{
		t78->Draw(a, r, c);
		t78->Flush();
	}
	return true;
}

#pragma code_seg()
