typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
uint FUN_004089b0(...);

/* mac: cSC4HTMLLinkHandler::DoURL (mac 0016982c, fp) */

struct Q79Z { char d[12]; void FUN_004089b0(const Q79Z *, int, int, void *); };
struct Q79H { void *vp; };
struct Q79I : Q79H, Q79Z { int x; };
struct Q79Rf { virtual void q0(); virtual void AddRef(); };
struct Q79O {
    Q79I i[5];
    char c64;
    Q79Rf *r;
    char c6c;
    Q79O *Copy(const Q79O *s);
};
#pragma code_seg(".text$00793710")
Q79O *Q79O::Copy(const Q79O *s)
{
    int tmp;
    Q79I *p = (Q79I *)s;
    i[0].FUN_004089b0(p, 0, -1, &tmp);
    i[0].vp = (void *)0xa80810;
    i[0].x = 0;
    p = (Q79I *)((char *)s + 0x14);
    i[1].FUN_004089b0(p, 0, -1, &tmp);
    i[1].vp = (void *)0xa80810;
    i[1].x = 0;
    p = (Q79I *)((char *)s + 0x28);
    i[2].FUN_004089b0(p, 0, -1, &tmp);
    i[2].vp = (void *)0xa80810;
    i[2].x = 0;
    p = (Q79I *)((char *)s + 0x3c);
    i[3].FUN_004089b0(p, 0, -1, &tmp);
    i[3].vp = (void *)0xa80810;
    i[3].x = 0;
    p = (Q79I *)((char *)s + 0x50);
    i[4].FUN_004089b0(p, 0, -1, &tmp);
    i[4].vp = (void *)0xa80810;
    i[4].x = 0;
    c64 = s->c64;
    Q79Rf *rr = s->r;
    r = rr;
    if (rr) rr->AddRef();
    c6c = s->c6c;
    return this;
}
#pragma code_seg()



