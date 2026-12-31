struct G14p_Tag_0044AA50 {};
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
char* G14p_UCopy_0044AA50(const char* f, const char* l, char* r);
extern "C" void* __cdecl memmove(void*, const void*, unsigned int);
template <class T> __forceinline const T& G14p_max_0044AA50(const T& a, const T& b) { return a < b ? b : a; }
template <class I, class O> inline O Cp_AA50_0044AA50(I f, I l, O r) { for (int n = l - f; n > 0; --n) { *r = *f; ++f; ++r; } return r; }
struct G14p_Str_0044AA50 {
    char* start; char* finish; char* eos;
    void Copy(const char* f, const char* l, char* p);
    void insert(char* pos, const char* first, const char* last, G14p_Tag_0044AA50);
};
#pragma code_seg(".text$0044AA50")
void G14p_Str_0044AA50::insert(char* pos, const char* first, const char* last, G14p_Tag_0044AA50)
{
    if (first != last)
    {
        int n;
        n = last - first;
        if (eos - finish >= n + 1)
        {
            int after = finish - pos;
            char* old_finish = finish;
            if (after >= n)
            {
                G14p_UCopy_0044AA50(finish - n + 1, finish + 1, finish + 1);
                finish += n;
                unsigned cnt = after - n + 1;
                if (cnt)
                {
                    memmove(pos + n, pos, cnt);
                }
                Copy(first, last, pos);
            }
            else
            {
                const char* mid = first + after + 1;
                G14p_UCopy_0044AA50(mid, last, finish + 1);
                finish += n - after;
                G14p_UCopy_0044AA50(pos, old_finish + 1, finish);
                finish += after;
                Copy(first, mid, pos);
            }
        }
        else
        {
            unsigned old = finish - start;
            unsigned nn = n;
            unsigned m = G14p_max_0044AA50(old, nn);
            unsigned len = old + m + 1;
            char* ns = len != 0 ? (char*)RZSTLAlloc(len) : 0;
            char* d = Cp_AA50_0044AA50((const char*)start, (const char*)pos, ns);
            d = Cp_AA50_0044AA50(first, last, d);
            d = Cp_AA50_0044AA50((const char*)pos, (const char*)finish, d);
            *d = 0;
            if (start)
            {
                RZSTLFree(start);
            }
            start = ns;
            finish = d;
            eos = ns + len;
        }
    }
}
#pragma code_seg()
