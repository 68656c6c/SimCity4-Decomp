// NEAR MISS (0x9885D0): same shape as 0x988270; the original keeps r/pt/src/dst in their stack slots (reloaded per use) and width in ebp, ours enregisters r and spills width
// Software surface blits using the blend helpers of 0x985470 (names inferred).
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

struct sPixFmt_009885D0 { int type; int bpp; };
struct sRect_009885D0 { int left, top, right, bottom; };

template<int N> struct SIdx_009885D0 {};
template<int N, class B> struct SF_009885D0 : SF_009885D0<N - 1, B> { virtual void f(SIdx_009885D0<N>) = 0; };
template<class B> struct SF_009885D0<0, B> : B {};
struct SurfBase_009885D0
{
	virtual void s0_009885D0() = 0; virtual void s1() = 0; virtual void s2() = 0; virtual void s3_009885D0() = 0;
	virtual void s4_009885D0() = 0; virtual void s5_009885D0() = 0;
	virtual bool Lock(uint32_t flags) = 0;     // 6
	virtual bool Unlock(uint32_t flags) = 0;   // 7
};
struct SurfB_009885D0 : SF_009885D0<7, SurfBase_009885D0> { virtual sPixFmt_009885D0 *GetFormat_009885D0(sPixFmt_009885D0 *out) = 0; };   // 15

struct sPoint_009885D0 { int x, y; };

// source surface with a colour key (slots 24 and 26)
struct SurfK_009885D0 : SurfB_009885D0
{
	virtual void s16_009885D0() = 0; virtual void s17_009885D0() = 0; virtual void s18_009885D0() = 0; virtual void s19_009885D0() = 0; virtual void s20_009885D0() = 0; virtual void s21_009885D0() = 0; virtual void s22_009885D0() = 0; virtual void s23_009885D0() = 0;
	virtual bool HasKey() = 0;   // 24
	virtual void s25_009885D0() = 0;
	virtual void GetKey(uint32_t *key) = 0;   // 26
	virtual void s27_009885D0() = 0; virtual void s28_009885D0() = 0; virtual void s29_009885D0() = 0; virtual void s30_009885D0() = 0; virtual void s31_009885D0() = 0; virtual void s32_009885D0() = 0; virtual void s33_009885D0() = 0;
	virtual void *GetData() = 0;      // 34
	virtual uint32_t GetPitch() = 0;  // 35
	__forceinline int Bpp() { sPixFmt_009885D0 f; return GetFormat_009885D0(&f)->bpp; }
	__forceinline bool Is(int t) { sPixFmt_009885D0 f; return GetFormat_009885D0(&f)->type == t; }
};


#pragma code_seg(".text$009885D0")
bool Blit9885D0_009885D0(SurfK_009885D0 *src, SurfK_009885D0 *dst, int unused, sRect_009885D0 *r, sPoint_009885D0 *pt)
{
    if (!src->Lock(0x8040))
    {
        return false;
    }
    if (!dst->Lock(0x8040))
    {
        src->Unlock(0x8040);
        return false;
    }
    if (dst->Bpp() == 16)
    {
        int width = r->right - r->left;
        int srcPitch = src->GetPitch() >> 1;
        int dstPitch = dst->GetPitch() >> 1;
        int srcSkip = srcPitch - width;
        int dstSkip = dstPitch - width;
        uint16_t *ps = (uint16_t *)src->GetData() + (r->top * srcPitch + r->left);
        uint16_t *pd = (uint16_t *)dst->GetData() + (pt->y * dstPitch + pt->x);
        uint16_t *rowEnd = ps + width;
        uint16_t *end = ps + (r->bottom - r->top) * srcPitch;
        if (src->HasKey())
        {
            uint32_t tmp;
            src->GetKey(&tmp);
            uint32_t key = tmp;
            if (dst->Is(4) || dst->Is(6))
            {
                for (; ps < end; ps += srcSkip, pd += dstSkip, rowEnd += srcPitch)
                {
                    for (; ps < rowEnd; ps++, pd++)
                    {
                        if (*ps != (uint16_t)key)
                        {
                            *pd = 0;
                        }
                    }
                }
            }
            else
            {
                if (dst->Is(5))
                {
                    for (; ps < end; ps += srcSkip, pd += dstSkip, rowEnd += srcPitch)
                    {
                        for (; ps < rowEnd; ps++, pd++)
                        {
                            if (*ps != (uint16_t)key)
                            {
                                *pd = 0;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (dst->Is(4) || dst->Is(6))
            {
                for (; ps < end; ps += srcSkip, pd += dstSkip, rowEnd += srcPitch)
                {
                    for (; ps < rowEnd; ps++, pd++)
                    {
                        *pd = 0;
                    }
                }
            }
            else
            {
                if (dst->Is(5))
                {
                    for (; ps < end; ps += srcSkip, pd += dstSkip, rowEnd += srcPitch)
                    {
                        for (; ps < rowEnd; ps++, pd++)
                        {
                            *pd = 0;
                        }
                    }
                }
            }
        }
    }
    dst->Unlock(0x8040);
    src->Unlock(0x8040);
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
