typedef long long longlong;
typedef int code();
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)

/* mac: cSC4NetworkPreview::SetVertexPositions (mac 004cae48, fp) */

struct gm1277_Sec_623 { virtual void s0(); };
struct gm1277_A_623 { virtual bool QueryInterface(unsigned id, void **out); virtual void AddRef(); };
struct gm1277_B_623 : gm1277_A_623, gm1277_Sec_623 {
    bool QueryInterface(unsigned id, void **out);
    void AddRef();
};
#pragma code_seg(".text$00623290")
bool gm1277_B_623::QueryInterface(unsigned id, void **out)
{
    switch (id) {
    case 1:
    case 0xa74ca15: *out = (gm1277_A_623 *)this; AddRef(); return true;
    case 0x452294aa: *out = (gm1277_Sec_623 *)this; AddRef(); return true;
    }
    return false;
}
#pragma code_seg()




