#include "cParseError.h"
struct G321W { char unknown_0x00[0x18]; const char* s; };
struct G321Vec { G321W* b; G321W* e; };
struct G321B { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void Put(const char *s); };
struct G321X0 { virtual void x0(); int x0f; };
struct G321D : virtual G321X0, virtual G321B { virtual void own(); int x; };
struct G321H { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Set(G321B *b); };
struct cNamespaceCommand_00677B10 : G321H { void Parse(G321Vec *v, G321D *d); };
#pragma code_seg(".text$00677B10")
void cNamespaceCommand_00677B10::Parse(G321Vec *v, G321D *d)
{
    if (((char *)v->e - (char *)v->b) / 0x14 != 2) {
        throw nSCRes::cParseError("Expected (one) namespace name");
    }
    Set(d);
    d->Put(v->b->s);
}
#pragma code_seg()
