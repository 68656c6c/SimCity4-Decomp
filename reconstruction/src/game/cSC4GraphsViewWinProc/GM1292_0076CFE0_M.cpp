//@@block 0076CFE0
#include <vector>
#include <map>
#include "gzcom.h"
struct __declspec(novtable) cIGZWinProc_G : cIGZUnknown { virtual bool DoWinProcMessage(void *, void *) = 0; };
struct cIGZWinMsg_G { virtual void m0(); };
struct cSC4GraphsViewWinProc : cIGZWinProc_G, cIGZWinMsg_G {
    int a; bool b; int c; int d;
    struct P { cIGZUnknown *p; P(cIGZUnknown *x) : p(x) { if (p) p->AddRef(); } } p18;
    std::vector<int> v1c;
    bool b28, b29;
    std::vector<int> v2c;
    std::map<int, int> m38;
    int f44, f48, f4c;
    cSC4GraphsViewWinProc(cIGZUnknown *x);
    virtual bool QueryInterface(unsigned, void **);
    virtual unsigned AddRef();
    virtual unsigned Release();
    virtual bool DoWinProcMessage(void *, void *);
    virtual void m0();
};
#pragma code_seg(".text$0076CFE0")
cSC4GraphsViewWinProc::cSC4GraphsViewWinProc(cIGZUnknown *x)
    : a(0), b(0), c(0), d(1), p18(x), b28(0), b29(1), f4c(0)
{
}
#pragma code_seg()





